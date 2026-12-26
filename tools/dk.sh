#!/usr/bin/env bash
# Run a command inside this checkout's toolchain container.
#
#   tools/dk.sh <cmd> [args...]        e.g. tools/dk.sh python3 tools/x.py ; tools/dk.sh ninja
#   tools/dk.sh -i <cmd> [args...]     the same with stdin connected (needed for a heredoc or a pipe)
#   tools/dk.sh --build                build the image            tools/dk.sh --versions
#   tools/dk.sh --reset [--wipe]       remove this checkout's container (--wipe: its asm/ and build/ too)
#   tools/dk.sh --ps                   every container of this project
#   tools/dk.sh --first                this checkout's container goes before the others when the processor is full (tools/land.sh)
#
# How it is built, and why:
#  - Every checkout (the clone and each git worktree of it) has ONE container that stays up, so a call costs a few
#    tenths of a second instead of a container start each time.
#  - A look at a file through a shared folder takes 5 to 20 ms, so nothing works on one. /work is a volume with a copy of the
#    checkout; before each command tools/look.py brings it up to date, and what the command writes comes back to the
#    checkout (also every 5 seconds meanwhile). The checkout itself is mounted as /host.
#  - asm/ and build/ are Docker volumes too, and are visible only from inside the container (tools/dk.sh cat build/x.map).
#  - The volume godhand-cache is mounted as /cache in every container: finished results that all checkouts
#    share (tools/store.py). It may be removed at any time when no container of the project exists.
#  - A container made by an older version of this file is made anew by the first call that finds
#    nothing running in it. Its volumes stay as they are and its /tmp is taken along.
#  - disc/ and tools/compilers/ exist once, in the clone; its worktrees get their copies from there.
#  - `ninja` and configure.py work in build/tree/, a second copy that stands still while a build runs
#    (tools/tree.py); verify.sh does the same.
#  - A container gets MEMORY and no more. Over it the kernel ends the largest program in this container, and the call says so;
#    without a limit one call could take the memory of everything that runs in Docker. Heavy work of all checkouts
#    together is kept in bounds by tools/heavy.py.
#  - stdin is closed unless -i is given, and every command has a time limit, so that a
#    command that waits for input can never hang. With -i the input is read to its end first.
#  - The host needs bash and Python 3.
#
# Env: DK_TIMEOUT seconds (default 900).
#      DK_PREFIX  first part of the names of image, containers and volumes (default godhand). A second clone on the same
#                 PC needs one of its own, or it would use the container of the first.
set -euo pipefail
export MSYS_NO_PATHCONV=1 MSYS2_ARG_CONV_EXCL='*'

PREFIX="${DK_PREFIX:-godhand}"
IMAGE="$PREFIX-decomp-toolchain:latest"
SETUP=4                 # raise it when start() changes in a way that existing containers need
MEMORY=3g               # raise SETUP with it
here="$PWD"             # no other program is started up to the call of look.py: each costs 50 ms
case "${BASH_SOURCE[0]}" in */*) cd -P "${BASH_SOURCE[0]%/*}/.." ;; *) cd -P .. ;; esac
ROOT="$PWD"; clone=.
if [ -d .git ]; then
    ID=main; MAIN="$ROOT"
else                    # a worktree: "gitdir: <clone>/.git/worktrees/<name>"
    read -r _ MAIN < .git; MAIN="${MAIN%/.git/worktrees/*}"; ID="lane-${ROOT##*/}"; clone="$MAIN"
fi
NAME="$PREFIX-$ID"
host() { if command -v cygpath >/dev/null 2>&1; then cygpath -m "$1"; else printf '%s\n' "$1"; fi; }

STDIN=no
case "${1:-}" in
ninja)      set -- python3 /work/tools/tree.py "$@" ;;      # the build works on its own copy of the source
--build)    shift; exec docker build -t "$IMAGE" -f "$(host "$ROOT/docker/Dockerfile")" "$@" "$(host "$ROOT/docker")" ;;
--ps)       exec docker ps -a --filter "name=^$PREFIX-" --format '{{.Names}}\t{{.Status}}' ;;
--reset)    docker rm -f "$NAME" "$NAME-old" "$NAME-new" >/dev/null 2>&1 || true
            [ "${2:-}" = "--wipe" ] && { docker volume rm "$NAME-asm" "$NAME-build" "$NAME-work" >/dev/null 2>&1 || true; }
            echo "container $NAME removed"; exit 0 ;;
--first)    exec docker update --cpu-shares 2048 "$NAME" ;;
--versions) set -- cat /opt/toolchain-versions.txt ;;
-i)         shift; STDIN=yes ;;
-h|--help|"") sed -n '2,/^set -/p' tools/dk.sh | sed '$d; s/^# \{0,1\}//'; exit 0 ;;
esac

if [ "${1:-}" != --up ]; then
    PY=python; command -v python >/dev/null 2>&1 || PY=python3
    cwd=""; case "$here/" in "$ROOT"/.lanes/*) ;; "$ROOT"/*) cwd="${here#"$ROOT"}" ;; esac
    call() { "$PY" -IS tools/look.py "$NAME" "$SETUP" "$MEMORY" "$clone" "$cwd" "$STDIN" "$@"; }
    rc=0; call "" "$@" || rc=$?
    [ $rc = 221 ] || exit $rc
    bash tools/dk.sh --up </dev/null
    rc=0; call again "$@" || rc=$?
    exit $rc
fi

# --up: the container does not run, or an older version of this file made it.
make() {          # a container that does not run yet: make NAME
    docker image inspect "$IMAGE" >/dev/null 2>&1 || { echo "dk.sh: no image - run: tools/dk.sh --build" >&2; exit 1; }
    mkdir -p "$MAIN/disc" "$MAIN/tools/compilers" "$ROOT/asm" "$ROOT/build"
    rm -f "$ROOT/build/look.json"           # the volume /work may be a new one: look.py has to send everything
    local args=(--init --name "$1" --label "godhand.setup=$SETUP" --cpu-shares=256 --memory "$MEMORY" --memory-swap "$MEMORY" -w /work -v "$(host "$ROOT"):/host"
                -v "$NAME-work:/work" -v "$NAME-asm:/work/asm" -v "$NAME-build:/work/build" -v "$PREFIX-cache:/cache")
    if [ "$ID" != main ]; then
        mkdir -p "$ROOT/disc" "$ROOT/tools/compilers"
        args+=(-v "$(host "$MAIN/disc"):/host/disc:ro" -v "$(host "$MAIN/tools/compilers"):/host/tools/compilers:ro")
    fi
    # All containers of the project share the same cores; four stay free for the rest of the PC.
    local n; n="$(nproc)"; [ "$n" -gt 8 ] && args+=(--cpuset-cpus "0-$((n - 5))")
    docker create "${args[@]}" "$IMAGE" sleep infinity >/dev/null 2>&1
}
start() { make "$NAME" || true; docker start "$NAME" >/dev/null; }     # a second caller may have won the race
look() { docker inspect -f '{{.State.Running}} {{index .Config.Labels "godhand.setup"}}' "$NAME" 2>/dev/null || true; }

# Only its own two processes (docker-init and sleep) run in it. When in doubt: something runs.
idle() { [ "$(docker top "$NAME" 2>/dev/null | tail -n +2 | wc -l)" -eq 2 ]; }

# A container of an older version. Whoever starts something in the old one keeps the lock for two seconds more, so that
# the next caller sees it running.
LOCK="$MAIN/.git/$NAME.renew"
renew() {
    local i=0
    until mkdir "$LOCK" 2>/dev/null; do
        [ -n "$(find "$LOCK" -maxdepth 0 -mmin +2 2>/dev/null)" ] && rmdir "$LOCK" 2>/dev/null
        i=$((i + 1)); [ $i -le 600 ] || { echo "dk.sh: waited too long for $LOCK" >&2; exit 1; }
        sleep 0.2
    done
    case "$(look)" in
    "true $SETUP") rmdir "$LOCK"; return ;;             # another caller has done it
    "true "*) if ! idle; then ( sleep 2; rmdir "$LOCK" ) >/dev/null 2>&1 & return; fi ;;
    esac
    # The new one gets the /tmp of the old one and then its name. The old one goes when the new one runs.
    local new="$NAME-new" old="$NAME-old"
    docker inspect "$old" >/dev/null 2>&1 && old="$old-$(date +%s)"
    docker rm "$new" >/dev/null 2>&1 || true            # never started: left by a call that was stopped
    if make "$new" && { docker cp "$NAME:/tmp" - | docker cp - "$new:/"; } >/dev/null 2>&1 &&
       docker rename "$NAME" "$old" && docker rename "$new" "$NAME" && docker start "$NAME" >/dev/null; then
        docker rm -f "$old" >/dev/null
    else
        echo "dk.sh: $NAME could not be made anew" >&2
        docker inspect "$old" >/dev/null 2>&1 && { docker rename "$NAME" "$new" 2>/dev/null; docker rename "$old" "$NAME"; } || true
    fi
    rmdir "$LOCK"
}
case "$(look)" in
"true $SETUP") ;;
"")      for _ in $(seq 100); do [ -d "$LOCK" ] || break; sleep 0.2; done      # just now between two names
         start ;;
"false $SETUP") docker start "$NAME" >/dev/null ;;
"false "*) docker start "$NAME" >/dev/null; renew ;;
*)       renew ;;
esac
