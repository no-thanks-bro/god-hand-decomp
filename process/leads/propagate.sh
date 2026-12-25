#!/usr/bin/env bash
# Starts tools/propagate.py, which looks for near-copies of finished functions; tools/land.sh calls this in the background after each landing.
#
#   tools/propagate.sh [COMMIT]     COMMIT is not needed: a run always takes the current main
#
# The Python of the PC is needed (3.8 or newer, nothing but its standard library). Without one the log says so, and nothing is done.
# A second run at the same time ends by itself, and one after a stop too: see tools/propagate.py.
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 1
for py in python python3 py; do           # `python3` can be a stub that only opens a shop
    "$py" -c 'import sys; sys.exit(sys.version_info < (3, 8))' >/dev/null 2>&1 && exec "$py" tools/propagate.py --quiet
done
mkdir -p build
echo "$(date -u '+%Y-%m-%d %H:%M:%S')  no Python on this PC: nothing done after ${1:-a call}" >> build/propagate.log
exit 1
