#!/bin/sh
# cc.sh <unit>: compile src/avetcp/<unit>.c with the AVE-TCP flags (taken
# from build.ninja) but up to 500 errors shown, into a scratch object. For
# autofix.py and quick compile checks while drafting. Works before
# configure.py has seen the new source (it borrows api.o's command).
cd "$(dirname "$0")/../.."
u=$1
cmd=$(ninja -t commands build/GHEE91/src/avetcp/$u.o 2>/dev/null | tail -1)
[ -n "$cmd" ] || cmd=$(ninja -t commands build/GHEE91/src/avetcp/api.o | tail -1 | sed "s|src/avetcp/api.c|src/avetcp/$u.c|")
cmd=$(echo "$cmd" | sed 's/ && .*//; s/-maxerrors 1/-maxerrors 500/; s/ -MMD//; s| -o build/GHEE91/src/avetcp| -o /tmp/claude-1000/avetcp_cc.o|')
eval "$cmd" 2>&1
