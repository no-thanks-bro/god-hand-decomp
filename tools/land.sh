#!/usr/bin/env bash
# Land this lane's work on main: snapshot, join with main, check, commit, publish.
# The only way anything reaches main. Every lane does it for itself, so there is no separate
# "build agent" that finished work has to wait for.
#
#   .lanes/<N>/tools/land.sh "<what was done>"       from a lane
#   tools/land.sh --main "<what>" <paths...>         the main session: commits only these paths
#                                                    (docs and planning; nothing is built)
#   tools/lane.sh sync <N>                           only bring a lane up to main (calls this file with --sync)
#
# The lane may be edited while this runs. In its first second it takes a snapshot of the lane's files (the line
# "snapshot taken"); everything after that works on the snapshot, without touching a file of the lane:
#   - It is joined with main in git's store and looked at by itself: conflicts, protected files, personal details, old files, the rules.
#   - Its changed source files, joined with main, are compiled and compared in the lane's own container (tools/quick.py, some seconds). What is
#     wrong there is refused at once and never reaches the others.
#   - It goes into the queue, .git/land.queue/. One landing at a time has the lock; it takes all that wait, makes one commit of
#     each, one on top of the other, and checks the last state once, in a checkout of its own (build/land/ in the container of the main
#     folder, whose build is always near main). When that is right, all of them go to main, and each landing brings up its own lane.
#   - When it is not right and what failed names a file that some of them change, the others are checked without these, and these for themselves
#     afterwards. When nothing is named, the two halves are checked each for itself. So down to the one that is wrong: only that one is refused,
#     and only by a check of its own.
#   - What changes tools/, configure.py or config/compiler.json also has to pass tools/selftest.py; it is checked after the others, so they
#     do not wait for these tests. Two that wait and do not fit together: the later one stays in the queue until the first has landed.
#   - Nothing goes to main but what was checked; the only difference is the progress display in the last commit.
#   - A landing that is ended leaves the queue. When it had the lock, the next one goes on.
# Where the join has a conflict, tools/joinlines.py tries again line by line: git calls it a conflict when the two sides changed lines
# next to each other or added lines at the same place. What it joins goes through the same check as everything else. Before that check, which
# may have to wait for its turn, the rules of tools/check_rules.py are looked at in a second or two, beside tools/quick.py.
# After a landing that changes include/, tools/retry_parked.py tells which saved versions of functions became better.
# At the end the lane is brought up to the new main, and what was edited meanwhile stays as uncommitted work. The same
# happens when the landing failed on a main that is newer than the lane. Where both sides changed the same lines, the
# files get git's conflict marks, and their names are printed.
#
# The credit line at the end of each commit is the one of process/coauthor.txt.
# Env:
#      ALLOW_PROTECTED=1                only when the task itself says to change a protected file
#
# Last line: "RESULT: LANDED <hash> | <message>"  or  "RESULT: NOT LANDED - <why>" (work stays
# in the lane; fix it and run this again).
set -u
export TZ=UTC GIT_ASK_YESNO=false
if [ -z "${LAND_COPY:-}" ]; then     # run from a copy: this file itself can change during a landing
    copy="$(mktemp)" && cat "${BASH_SOURCE[0]}" > "$copy" || { echo "RESULT: NOT LANDED - no space for a temporary file"; exit 1; }
    root="${LAND_ROOT:-$(dirname "${BASH_SOURCE[0]}")/..}"
    LAND_COPY="$copy" LAND_ROOT="$root" exec bash "$copy" "$@"
fi
trap 'rm -f "$LAND_COPY"' EXIT
cd "$LAND_ROOT" || exit 1
ROOT="$(pwd -P)"; MAIN="$(cd "$(git rev-parse --git-common-dir)/.." && pwd -P)"
unset LAND_ROOT; export -n LAND_COPY
LOCK="$MAIN/.git/land.lock"; HELD=0; MINE=""; WORKDIR=""; ENTRY=""; TRIES=0
QUEUE="$MAIN/.git/land.queue"; FIRST="$MAIN/.git/land.main"         # FIRST: the main session waits, nobody else takes the lock
PROTECTED='^(CLAUDE\.md|\.claude/|config/(checksums\.sha1|compiler\.json|vector_functions\.csv)|include/(vu0|eectrl)|tools/(verify|land|lane|push|check_personal|get_compilers)\.sh|tools/(check_rules|check_files|objcmp|progress|selftest|tree|compiler_copy|late_loads)\.py|docker/)'
release() { [ $HELD = 1 ] && rm -rf "$LOCK"; HELD=0; }
finish() { release; [ -z "$ENTRY" ] || rm -rf "$ENTRY"; [ -z "$MINE" ] || rm -rf "$MINE"; [ -z "$WORKDIR" ] || rm -rf "$WORKDIR"; rm -f "$LAND_COPY"; }
trap finish EXIT
no() { echo "RESULT: NOT LANDED - $*"; exit 1; }
owner() { echo "$1 $(cut -d' ' -f22 "/proc/$1/stat" 2>/dev/null)"; }     # process number and start: after a restart the number can be another's
dead() {   # dead LOCK MINUTES: its owner is gone, or it does not name one and is older than that
    local p; p="$(tr -dc '0-9 ' < "$1/pid" 2>/dev/null)"
    if [ -n "${p// /}" ]; then ! kill -0 "${p%% *}" 2>/dev/null || [ "$(owner "${p%% *}")" != "$p" ]; else [ -n "$(find "$1" -maxdepth 0 -mmin "+$2" 2>/dev/null)" ]; fi
}
grab() {   # the lock, if it is free. It is taken when our own number stands in it.
    TRIES=$((TRIES + 1))
    if [ ! -d "$LOCK" ]; then
        mkdir "$LOCK" 2>/dev/null || return 1
        ( set -C; owner $$ > "$LOCK/pid" ) 2>/dev/null && { HELD=1; return 0; }
        rmdir "$LOCK" 2>/dev/null
    elif [ $((TRIES % 10)) = 1 ] && dead "$LOCK" 30 && mv "$LOCK" "$LOCK.$$" 2>/dev/null; then
        # two may find it dead at the same moment: whoever moves it away looks once more
        if dead "$LOCK.$$" 30; then rm -rf "$LOCK.$$"; else mv -T "$LOCK.$$" "$LOCK"; fi
    fi
    return 1
}
usage() { sed -n '2,/^set -u/p' "$LAND_COPY" | sed '$d; s/^# \{0,1\}//'; no "$1"; }
case "${1:-}" in --main) case "${2:-}" in -*) usage "a message does not begin with '-'" ;; esac ;;
--sync) ;; -*) usage "this was only the description: a message does not begin with '-'" ;;
*) [ $# -le 1 ] || usage "a lane's landing takes the message alone" ;; esac
CREDIT="$(head -1 process/coauthor.txt 2>/dev/null || true)"
msgargs() { ARGS=(-m "$1"); [ -n "$CREDIT" ] && ARGS+=(-m "$CREDIT"); return 0; }

if [ "${1:-}" = --main ]; then
    [ "$ROOT" = "$MAIN" ] || no "--main is for the main folder"
    [ $# -ge 3 ] || no "usage: tools/land.sh --main \"<what>\" <paths...>"
    what="$2"; shift 2
    for p in "$@"; do case "$p" in src/*|include/*|src|include|config/*|config) no "code lands from a lane, not from the main folder ($p)" ;; esac; done
    mkdir -p "$FIRST" && owner $$ > "$FIRST/pid"; MINE="$FIRST"; i=0
    until grab; do i=$((i + 1)); [ $i -le 1800 ] || no "waited 30 minutes for another landing; run it again"; sleep 1; done
    git add -A -- "$@" || no "git add failed"
    msgargs "$what"
    git commit -q --only "${ARGS[@]}" -- "$@" || no "git commit failed (see above)"
    release; tools/push.sh | tail -1
    echo "RESULT: LANDED $(git rev-parse --short HEAD) | $what"; exit 0
fi

[ "$ROOT" != "$MAIN" ] || no "run a lane's own copy: .lanes/<N>/tools/land.sh"
[ $# -eq 1 ] && [ -n "$1" ] || no "usage: tools/land.sh \"<what was done>\""
what="$1"; branch="$(git rev-parse --abbrev-ref HEAD)"; lane="${branch#lane/}"
case "$branch" in lane/*) ;; *) no "this folder is on '$branch', not on a lane branch (a rebase or merge that is not finished?)" ;; esac
GD="$(git rev-parse --absolute-git-dir)"; INDEX="$GD/index.landing"
until mkdir "$GD/landing" 2>/dev/null; do
    dead "$GD/landing" 60 || no "another landing of this lane is still running; wait for its RESULT line"
    rm -rf "$GD/landing"
done; MINE="$GD/landing"; owner $$ > "$MINE/pid"

tree() { git rev-parse -q --verify "$1^{tree}"; }
commit() { git commit-tree "$@"; }
like() {   # like COMMIT TREE PARENT: a commit with the author and the message of COMMIT
    git cat-file commit "$1" | sed '1,/^$/d' | GIT_AUTHOR_NAME="$(git log -1 --format=%an "$1")" GIT_AUTHOR_EMAIL="$(git log -1 --format=%ae "$1")" \
        GIT_AUTHOR_DATE="$(git log -1 --format=%aI "$1")" git commit-tree "$2" -p "$3" -F -
}
snap() {   # the files of the lane as they are now -> SNAP (a tree); INDEX fits to them. The lane's own index stays as it is.
    rm -f "$INDEX" "$INDEX.lock"; cp -p "$GD/index" "$INDEX" 2>/dev/null
    GIT_INDEX_FILE="$INDEX" git add -A && SNAP="$(GIT_INDEX_FILE="$INDEX" git write-tree)"
}
join() {   # join BASE OURS THEIRS (commits) -> JOINED (a tree), CLASH (files with conflict marks), BYLINE (those joined line by line)
    local o rc
    BYLINE=""
    o="$(git merge-tree --write-tree --name-only --no-messages --merge-base="$1" "$2" "$3")"; rc=$?
    [ $rc -le 1 ] || { JOINED=""; CLASH=""; return 1; }
    JOINED="$(echo "$o" | head -1)"; CLASH="$(echo "$o" | tail -n +2 | grep . | sort -u | tr '\n' ' ')"
    [ $rc -eq 0 ] || [ -n "$CLASH" ] || CLASH="(unnamed files) "
    [ $rc -eq 0 ] || lines "$@"
}
lines() {  # the files of CLASH once more, line by line. What cannot be joined so either stays in CLASH, with its marks in JOINED.
    local d side f info id left="" index="$GD/index.lines"
    local -a has; d="$(mktemp -d)" && mkdir "$d/new" || return 0
    for side in "base $1" "ours $2" "theirs $3"; do
        has=(); for f in $CLASH; do git cat-file -e "${side#* }:$f" 2>/dev/null && has+=("$f"); done
        [ ${#has[@]} = 0 ] || git -c core.autocrlf=false archive --format=tar --prefix="${side%% *}/" "${side#* }" -- "${has[@]}"
    done | tools/dk.sh -i python3 tools/joinlines.py --all 2>"$d/why" >"$d/new.tar" && tar xf "$d/new.tar" -C "$d/new" 2>/dev/null
    rm -f "$index" "$index.lock"; GIT_INDEX_FILE="$index" git read-tree "$JOINED" || return 0
    for f in $CLASH; do
        info="$(git ls-tree "$JOINED" -- "$f")"
        if [ -f "$d/new/$f" ] && [ -n "$info" ] && id="$(git hash-object -w --no-filters "$d/new/$f")" &&
           GIT_INDEX_FILE="$index" git update-index --cacheinfo "${info%% *},$id,$f"; then BYLINE="$BYLINE$f "; else left="$left$f "; fi
    done
    if f="$(GIT_INDEX_FILE="$index" git write-tree)"; then JOINED="$f"; CLASH="$left"; else BYLINE=""; fi
    [ -z "$CLASH" ] || cut -c1-300 "$d/why"
    rm -rf "$d" "$index"
}
# Bring the lane up to NEW; BASE is the commit both come from. Edits stay, as uncommitted work. "git read-tree -m -u" writes only
# the files that differ, and nothing at all when a file was changed since the snapshot: then once more from the start.
bring() {
    local i
    for i in 1 2 3 4 5 6 7 8; do
        [ $i = 1 ] || sleep 2
        snap || continue
        join "$1" "$(commit "$SNAP" -m lane)" "$2"
        GIT_INDEX_FILE="$INDEX" git read-tree -m -u "$SNAP" "$JOINED" || continue
        git update-ref "refs/heads/$branch" "$2" || continue
        for i in 1 2 3 4 5 6 7 8; do git reset -q && break; sleep 1; done      # another git call may hold the index
        rm -f "$INDEX"
        echo "lane $lane is on main $(git rev-parse --short "$2")${CLASH:+; CONFLICT MARKS in: $CLASH- keep the work of both sides and take the marks out}"
        return 0
    done
    CLASH=""; echo "lane $lane could not be brought up to main (see above); its files are as they were: tools/lane.sh sync $lane"; return 1
}

from="$(git merge-base main HEAD)"
if [ "$what" = --sync ]; then
    if bring "$from" "$(git rev-parse main)"; then echo "SYNC: OK lane $lane is on $(git rev-parse --short HEAD)${CLASH:+, with conflict marks in: $CLASH}"; exit 0; fi
    echo "SYNC: FAILED - see above"; exit 1
fi

# Files that this landing would set back to a state main had before: the sign of old files put on top
# of a newer main (after "git reset --soft main", for example), which takes back what others landed.
# A file that is deleted is none of them when the lane had it as it is in main. What the lane had tells the last commit that the lane was
# made from or brought up to by this file (the reflog of its branch, the third argument), not its HEAD: "git reset --soft" moves that one without the files.
undone() {
    local base old start; base="$1"
    start="$(git reflog show --format='%H %gs' "$3" -- | awk '$2 == "" || /^[0-9a-f]+ branch: Created/ {print $1; exit}')"
    old="$(git rev-parse -q --verify "$base~60" || git rev-list --max-parents=0 "$base" | tail -1)"
    { git log --raw --no-abbrev --no-renames --format= "$old..$base"; echo =; git diff --raw --no-abbrev --no-renames "$base" "$2"
    } | awk -F'\t' -v had_all="$([ -z "$start" ] || git ls-tree -r "$start" | awk '{sub(/^[^ ]+ [^ ]+ /, ""); print}' > "$MINE/had"; echo "$MINE/had")" '
        function had(f, blob) {return (f "\t" blob) in has}
        BEGIN {while ((getline line < had_all) > 0) {split(line, y, "\t"); has[y[2] "\t" y[1]] = 1}}
        /^=$/ {now = 1; next} !/^:/ {next} {split($1, x, " ")}
        !now {was[$2 "\t" x[3]] = 1; next}
        $1 ~ / D$/ && had($2, x[3]) {next}
        $2 !~ /^(README\.md|docs\/progress-|process\/parked\/)/ && ($2 "\t" x[4]) in was {print $2}'
}
# The commit as a checkout of its own in the container, next to the lane's: build/land/ with its own build/ and asm/.
# Its own scripts check it, so nothing that is edited in the lane meanwhile has a part in the result.
# With the argument "tools" the tests of the tools run beside it. What they print stands behind the line "=== tools/selftest.py".
INSIDE='set -e; mkdir -p build/land; cd build/land; exec 9>>/tmp/land.lock
end() { kill "$1" -- "-$(cat /tmp/land.group)" 2>/dev/null || true; }     # who still works here belongs to a landing that was ended
flock -n 9 || { end -TERM; flock -w 30 9; } || { end -KILL; flock 9; }
cut -d" " -f5 /proc/$$/stat >/tmp/land.group
find . -mindepth 1 -maxdepth 1 ! -name build ! -name asm -exec rm -rf {} +
tar xf -; mkdir -p build asm; ln -s /work/disc disc; ln -s /work/tools/compilers tools/compilers
export HEAVY_HELD=landing VERIFY_JOBS=12                 # there is only one: it does not wait for the memory of others (tools/heavy.py)
[ "$1" = tools ] || exec python3 tools/tree.py bash tools/verify.sh --inside
python3 tools/tree.py bash tools/verify.sh --inside >build/check.txt 2>&1 & v=$!
python3 tools/selftest.py >build/selftest.txt 2>&1 & s=$!
trap "kill $v $s 2>/dev/null; exit 124" TERM INT
a=0; b=0; wait $v || a=$?; wait $s || b=$?
cat build/check.txt; echo "=== tools/selftest.py"; cat build/selftest.txt; [ $a = 0 ] || exit $a; exit $b'
TOOLS='^(tools/|configure\.py$|config/compiler\.json$)'
touches_tools() { git diff --name-only --no-renames "$1" "$2" | grep -qE "$TOOLS"; }
# check COMMIT BASE -> 0, or 1 and FAILED (what failed, for the last line)
check() {
    local i rc all own tests with=""
    touches_tools "$2" "$1" && with=tools
    for i in 1 2; do
        FAILED="the check failed"
        all="$(git -c core.autocrlf=false archive --format=tar "$1" | DK_TIMEOUT=1800 "$MAIN/tools/dk.sh" -i sh -c "$INSIDE" - $with 2>&1)"; rc=$?
        out="${all%%=== tools/selftest.py*}"; tests="${all#"$out"}"; own="$(echo "$out" | grep . | tail -1)"
        echo "$out" | tail -25 | cut -c1-1500
        case "$own" in "VERIFY FAIL - "*) echo "$tests" | grep '^FAILED in ' | cut -c1-400; return 1 ;; esac
        if [ -z "$with" ]; then
            case "$rc $own" in "0 VERIFY PASS - "*) return 0 ;; esac
        else
            echo "$tests" | tail -45 | cut -c1-600
            case "$own|$rc $(echo "$tests" | tail -1)" in
            "VERIFY PASS - "*"|0 SELFTEST OK") return 0 ;;
            "VERIFY PASS - "*"SELFTEST FAILED") FAILED="tests of the tools (tools/selftest.py): $(echo "$tests" | sed -n 's/^FAILED in //p' | cut -c1-200 | paste -sd'|' - | cut -c1-900)"; return 1 ;;
            esac
        fi
        [ $i = 2 ] || echo "the check did not come to its end (exit $rc, no word about the source): once more"
    done
    FAILED="the check did not come to its end, twice"
    return 1
}
# The rules alone, without the game's files and without waiting for a turn. They stand in the check too: this only tells it sooner.
RULES='d="$(mktemp -d)" && cd "$d" && tar xf - && python3 tools/check_rules.py; rc=$?; cd /; rm -rf "$d"; exit $rc'
rules() {
    local o; o="$(git -c core.autocrlf=false archive --format=tar "$1" README.md config include src tools | tools/dk.sh -i sh -c "$RULES" 2>&1)" && return 0
    echo "$o" | tail -45 | cut -c1-600
    echo "$o" | grep -q '^rules: [1-9]' || return 0         # it did not come to its end: the check itself decides
    return 1
}
# The changed sources alone, in the lane's container: build/quick/ there is a checkout with caches of its own. What does not come to its end
# says nothing: the check itself decides.
QUICK='set -e; mkdir -p build/quick; cd build/quick; exec 9>>/tmp/quick.lock; flock 9
find . -mindepth 1 -maxdepth 1 ! -name build ! -name asm -exec rm -rf {} +
tar xf -; mkdir -p build asm; ln -s /work/disc disc; ln -s /work/tools/compilers tools/compilers; exec python3 tools/quick.py "$@"'
quick() {   # quick COMMIT BASE -> 0, or 1 with "QUICK FAIL - <why>" as the last line
    local o last; local -a files
    mapfile -t files < <(git diff --name-only --no-renames --diff-filter=d "$2" "$1" -- src include config/symbols config/symbols.csv)
    [ ${#files[@]} -gt 0 ] || return 0
    o="$(git -c core.autocrlf=false archive --format=tar "$1" README.md configure.py config include src tools |
         DK_TIMEOUT=200 tools/dk.sh -i bash -c "$QUICK" - "${files[@]}" 2>&1)"
    last="$(echo "$o" | grep . | tail -1)"
    case "$last" in
    "QUICK OK - "*) echo "$last" ;;
    "QUICK FAIL - "*) echo "$o" | tail -45 | cut -c1-1500; return 1 ;;
    *) echo "the check of the changed files did not come to its end: the full check decides" ;;
    esac
}
# The number in README.md changes only here. -> LAND: the checked commit with the progress display of its own check
display() {
    local f mode id; LAND="$1"
    prog="$(echo "$out" | grep '^progress:' | tail -1)"; apart="$(echo "$out" | grep '^apart:' | tail -1)"
    case "$prog" in *functions*) ;; *) return 0 ;; esac
    WORKDIR="$(mktemp -d)"
    "$MAIN/tools/dk.sh" sh -c 'cd build/land && python3 tools/progress_svg.py "$1" "$2" >&2 && tar cf - README.md docs/progress-dark.svg docs/progress-light.svg' \
        - "$prog" "$apart" 2>/dev/null | tar xmf - -C "$WORKDIR" || return 1
    rm -f "$INDEX"; GIT_INDEX_FILE="$INDEX" git read-tree "$1" || return 1
    for f in README.md docs/progress-dark.svg docs/progress-light.svg; do
        [ -s "$WORKDIR/$f" ] && id="$(git hash-object -w --no-filters "$WORKDIR/$f")" || return 1
        GIT_INDEX_FILE="$INDEX" git update-index --add --cacheinfo "100644,$id,$f" || return 1
    done
    rm -rf "$WORKDIR"; WORKDIR=""
    LAND="$(like "$1" "$(GIT_INDEX_FILE="$INDEX" git write-tree)" "$1^")" && [ -n "$LAND" ]
}

snap || no "git could not read the files of the lane (see above)"
[ "$SNAP" != "$(tree "$from")" ] || no "nothing to land"
msgargs "$what"
work="$(commit "$SNAP" -p "$from" "${ARGS[@]}")" && [ -n "$work" ] || no "git commit-tree failed (see above)"
echo "snapshot taken: the lane can be edited again"

# fits FROM WORK ON BRANCH PROTECTED UNDO: the snapshot WORK, made on FROM, as a commit on top of ON -> 0 and NEW, or 1 and WHY.
# PROTECTED, UNDO: ALLOW_PROTECTED and ALLOW_UNDO of its landing. What it prints is for that landing.
fits() {
    local bad u
    join "$1" "$2" "$3"
    [ -n "$JOINED" ] || { WHY="git merge-tree failed (see above)"; return 1; }
    [ -z "$CLASH" ] || { WHY="conflict with main in: $CLASH"; return 1; }
    [ "$JOINED" != "$(tree "$3")" ] || { WHY="nothing to land: main has all of it already"; return 1; }
    NEW="$(like "$2" "$JOINED" "$3")" && [ -n "$NEW" ] || { WHY="git commit-tree failed (see above)"; return 1; }
    bad="$(git diff --name-only --no-renames "$3" "$NEW" | grep -E "$PROTECTED" || true)"
    [ -z "$bad" ] || [ "$5" = 1 ] || { WHY="protected files changed: $(echo $bad)"; return 1; }
    bad="$(git diff --no-renames --no-color "$3" "$NEW" | awk '/^\+\+\+ / {f = substr($0, 7)} /^\+(<<<<<<<|>>>>>>>) / {print f}' | sort -u)"
    [ -z "$bad" ] || { WHY="conflict marks (<<<<<<<) are still in: $(echo $bad)"; return 1; }
    tools/check_personal.sh --commit "$NEW" || { WHY="a personal detail (above: the file and line)"; return 1; }
    u="$(undone "$3" "$NEW" "$4")"
    [ -z "$u" ] || [ "$6" = 1 ] || { echo "$u" | head -20
        WHY="$(echo "$u" | wc -l) files (above) would go back to an older state and undo what others landed; if it is meant: ALLOW_UNDO=1"; return 1; }
    [ -z "$BYLINE" ] || echo "joined with main line by line (both sides changed lines next to each other): $BYLINE"
}

# ---------------------------------------------------------------- the landing that has the lock
# An entry of the queue is a folder <time>.<lane>/: pid, and item: FROM WORK BRANCH PROTECTED UNDO. Its landing gets there
#   text     what it shall print
#   plan     the commit that is just going to main for it: when we are ended there, the next one knows what became of it
#   result   LANDED COMMIT or REFUSED BASE; in the second line the progress or the reason. When it is there, that landing goes on by itself.
answer() { printf '%s\n' "$2" "$3" > "$1/result.new" && mv "$1/result.new" "$1/result"; }
refuse() { cat "$MINE/text" >> "$1/text"; answer "$1" "REFUSED $2" "$3"; }
name_of() { local n="${1##*/}"; echo "${n#*.}"; }

# named TEXT COMMIT: does what a failed check says name a file that the commit changes, by its path or as the unit or object of this name?
named() {
    { echo "$1"; echo "=files="; git diff --name-only --no-renames "$2^" "$2" -- src include config; } | awk '
        function stem(p) {sub(/^.*\//, "", p); sub(/\..*$/, "", p); return p}
        /^=files=$/ {files = 1; next}
        !files {gsub(/[^A-Za-z0-9_.\/]+/, " "); n = split($0, w, " "); for (i = 1; i <= n; i++) {sub(/\.+$/, "", w[i]); said[w[i]] = unit[stem(w[i])] = 1}; next}
        $0 in said || /^(src|config\/symbols)\// && stem($0) in unit {hit = 1}
        END {exit !hit}'
}

# The wrong leftovers (tools/deadstrip.py) that main did not have before this landing -> MORE, for the last line. They are no reason to refuse:
# the files are the game's all the same. .git/land.leftovers has those of main.
leftovers() {
    local now new list="$MAIN/.git/land.leftovers"
    now="$(echo "$out" | sed -n 's/^leftovers: \(.*: WRONG after .*\): the source gives .*/\1/p' | sort -u)"
    new="$(echo "$now" | grep -vxF -f <(cat "$list" 2>/dev/null; echo) | paste -sd';' -)"
    MORE="${new:+ | NEW WRONG LEFTOVERS, please repair: $new}"
    echo "$now" > "$list"
}

together() {   # together ENTRY...: join them, check the last state, land them; or find out which one is wrong
    local e f i base state half said from work of p u try
    local -a take news they rest
    for try in 1 2 3; do
        take=(); news=(); base="$(git rev-parse main)"; state="$base"
        for e in "$@"; do
            [ ! -f "$e/result" ] && read -r from work of p u 2>/dev/null < "$e/item" || continue
            if ! fits "$from" "$work" "$state" "$of" "$p" "$u" > "$MINE/text" 2>&1; then
                # with main alone it may fit: then it waits until the others have landed
                [ "$state" != "$base" ] && fits "$from" "$work" "$base" "$of" "$p" "$u" > "$MINE/text" 2>&1 && continue
                refuse "$e" "$base" "$WHY"; continue
            fi
            cat "$MINE/text" > "$e/text"; take+=("$e"); news+=("$NEW"); state="$NEW"
        done
        [ ${#take[@]} -gt 0 ] || return 0
        echo "on $(git rev-parse --short "$base") the work of ${#take[@]}:$(for e in "${take[@]}"; do printf ' %s' "$(name_of "$e")"; done)"
        if ! rules "$state" > "$MINE/text" 2>&1; then f="the rules for the source (above)"; said="$(cat "$MINE/text")"
        elif ! check "$state" "$base" > "$MINE/text" 2>&1; then f="$FAILED"; said="$(echo "$out" | grep -vE '^(leftovers|timing|store|progress|apart|configure|rules):')"
        else f=""; fi
        if [ -n "$f" ]; then
            if [ ${#take[@]} = 1 ]; then refuse "${take[0]}" "$base" "$f"; return 0; fi
            echo "not right together: $f"
            they=(); rest=()
            for i in "${!take[@]}"; do if named "$said" "${news[i]}"; then they+=("${take[i]}"); else rest+=("${take[i]}"); fi; done
            if [ ${#they[@]} -gt 0 ] && [ ${#rest[@]} -gt 0 ]; then
                echo "what failed names a file of:$(for e in "${they[@]}"; do printf ' %s' "$(name_of "$e")"; done); first the others without it"
                together "${rest[@]}"; together "${they[@]}"; return 0
            fi
            half=$(((${#take[@]} + 1) / 2))
            together "${take[@]:0:half}"; together "${take[@]:half}"; return 0
        fi
        display "$state" || { for e in "${take[@]}"; do refuse "$e" "" "the progress display could not be made"; done; return 0; }
        [ "$(git rev-parse main)" != "$base" ] || break     # only somebody who does not ask for the lock can have moved it
        echo "main has moved: once more on top of it"
    done
    news[${#news[@]}-1]="$LAND"; f=""
    [ "$(git -C "$MAIN" symbolic-ref -q HEAD)" = refs/heads/main ] || f="the main folder is not on the branch main"
    if [ -z "$f" ]; then
        for i in "${!take[@]}"; do echo "${news[i]}" > "${take[i]}/plan"; done
        git -C "$MAIN" merge -q --ff-only "$LAND" || f="main could not take the commit (uncommitted changes in the main folder touch the same files?)"
    fi
    [ -n "$f" ] || leftovers
    for i in "${!take[@]}"; do
        if [ -n "$f" ]; then refuse "${take[i]}" "" "$f"; continue; fi
        grep -E '^(leftovers|timing|store):' "$MINE/text" >> "${take[i]}/text"
        answer "${take[i]}" "LANDED ${news[i]}" "${prog#progress: }${apart:+ | $apart}$MORE"
    done
    [ -n "$f" ] || PUSH=1
}

lead() {   # one round: all that wait now
    local e from work rest
    local -a source=() tools=()
    "$MAIN/tools/dk.sh" --first >/dev/null 2>&1
    for e in "$QUEUE"/[0-9]*/; do
        e="${e%/}"
        [ -d "$e" ] && [ ! -f "$e/result" ] || continue
        if [ -s "$e/plan" ] && git merge-base --is-ancestor "$(cat "$e/plan")" main 2>/dev/null; then
            answer "$e" "LANDED $(cat "$e/plan")" "together with others"; PUSH=1; continue
        fi
        if dead "$e" 30; then rm -rf "$e"; continue; fi
        read -r from work rest 2>/dev/null < "$e/item" || continue
        if touches_tools "$from" "$work"; then tools+=("$e"); else source+=("$e"); fi
    done
    [ ${#source[@]} = 0 ] || together "${source[@]}"
    [ ${#tools[@]} = 0 ] || together "${tools[@]}"
}

# ---------------------------------------------------------------- this landing
behind() {   # behind BASE REASON: refused; the lane is brought up to the main that it was looked at with
    [ -n "$1" ] && [ "$1" != "$from" ] || no "$2"
    bring "$from" "$1"
    no "$2 | on top of the current main, which the lane was behind; the lane is on it now"
}
clash() {    # clash BASE REASON
    bring "$from" "$1"
    no "$2(the lane is on the current main now and has git's conflict marks there: keep the work of both sides, take the marks out, land again)"
}
base="$(git rev-parse main)"
fits "$from" "$work" "$base" "$branch" "${ALLOW_PROTECTED:-0}" "${ALLOW_UNDO:-0}" || { case "$WHY" in "conflict with"*) clash "$base" "$WHY" ;; esac; no "$WHY"; }
quick "$NEW" "$base" > "$MINE/quick" 2>&1 & looked=$!                      # both at the same time: neither needs the other
rules "$NEW" || { wait $looked; behind "$base" "the rules for the source (above)"; }
wait $looked; ok=$?; cat "$MINE/quick"
[ $ok = 0 ] || behind "$base" "$(grep '^QUICK FAIL - ' "$MINE/quick" | tail -1 | sed 's/^QUICK FAIL - /the check of the changed files: /')"

mkdir -p "$QUEUE"; name="$(date +%s%N).$lane"; ENTRY="$QUEUE/making.$name"
mkdir "$ENTRY" && owner $$ > "$ENTRY/pid" && echo "$from $work $branch ${ALLOW_PROTECTED:-0} ${ALLOW_UNDO:-0}" > "$ENTRY/item" &&
    mv "$ENTRY" "$QUEUE/$name" || no "no entry in the queue could be made"
ENTRY="$QUEUE/$name"; told=0
until [ -f "$ENTRY/result" ]; do
    if { [ ! -d "$FIRST" ] || dead "$FIRST" 5; } && grab; then
        PUSH=0
        [ -f "$ENTRY/result" ] || lead
        release
        [ $PUSH = 0 ] || tools/push.sh | tail -1
    else
        [ $told = 1 ] || { told=1; echo "waiting for the landing that has the lock; in the queue: $(ls "$QUEUE" | wc -l)"; }
        [ -d "$ENTRY" ] || no "the entry in the queue is gone; run it again"
        sleep 1
    fi
done
{ read -r verdict hash; read -r reason; } < "$ENTRY/result"
[ ! -f "$ENTRY/text" ] || cat "$ENTRY/text"
rm -rf "$ENTRY"; ENTRY=""
if [ "$verdict" != LANDED ]; then
    case "$reason" in
    "conflict with"*) clash "$hash" "$reason" ;;
    "the rules"*|"the check"*|"tests of the tools"*) behind "$hash" "$reason" ;;
    *) no "$reason" ;;
    esac
fi
bring "$work" "$(git rev-parse main)"; note="$([ $? = 0 ] && [ -z "$CLASH" ] || echo " | the lane needs a look, see above")"
# The saved versions that became better: looked for in the background, never two at once in a lane; what the last search found is said now, once.
if [ -f tools/retry_parked.py ]; then
    tools/dk.sh sh -c '[ ! -s build/retry.txt ] || { cat build/retry.txt; rm -f build/retry.txt; }' 2>/dev/null | cut -c1-300
    if git diff --name-only "$hash^" "$hash" | grep -q '^include/'; then
        ( unset LAND_COPY; DK_TIMEOUT=300 nohup tools/dk.sh flock -n build/retry.lock \
            sh -c 'python3 tools/retry_parked.py 2>&1 | grep "^BETTER" > build/retry.new; mv build/retry.new build/retry.txt' </dev/null >/dev/null 2>&1 & )
    fi
fi
# Near-copies of what has landed, written without anybody (tools/propagate.sh): it runs on by itself, and keeps a second run out itself.
[ "$lane" = propagate ] || [ ! -f "$MAIN/tools/propagate.sh" ] ||
    ( cd "$MAIN" && unset LAND_COPY && nohup bash tools/propagate.sh "$hash" </dev/null >/dev/null 2>&1 & )
echo "RESULT: LANDED $(git rev-parse --short "$hash") | $what | $reason$note"
