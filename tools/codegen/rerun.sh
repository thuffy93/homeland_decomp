#!/bin/bash
# rerun.sh <alone unit> <server unit> <prefix> <source name> <comment>
# Resets the two modules' symbols and the callee table to HEAD, regenerates
# src/shared/<source name>.cpp for the unit pair and reports per-module results.
# Commit (land) after each unit: the next run resets uncommitted config.
cd "$(dirname "$0")/../.."
D=tools/codegen
git checkout config/GHEE91/alone/symbols.txt config/GHEE91/server/symbols.txt config/GHEE91/script_callees.tsv 2>/dev/null
rm -f src/alone/$1.cpp src/server/$2.cpp src/shared/$4.cpp
python3 tools/gen_script_callees.py; python3 configure.py >/dev/null; ninja >/dev/null 2>&1
python3 $D/wrapdrive.py "$@" | tail -4
python3 configure.py >/dev/null; ninja 2>&1 | grep -A5 "Error" | head -12
python3 - "$1" "$2" <<'P'
import json,sys
r=json.load(open('build/GHEE91/report.json'))
for u in r['units']:
    if u['name'] in ('alone/alone/'+sys.argv[1],'server/server/'+sys.argv[2]):
        fs=[f for f in u['functions'] if not f['name'].startswith('fn_')]
        print(u['name'],'total',len(u['functions']),'written',len(fs),'full',sum(1 for f in fs if f.get('fuzzy_match_percent',0)==100), sorted(round(f.get('fuzzy_match_percent',0)) for f in fs if f.get('fuzzy_match_percent',0)<100))
P
