# mktable.py <module> <Unit> <comment>: writes src/<module>/<Unit>.cpp (a table unit)
import subprocess, sys
mod, unit, comment = sys.argv[1], sys.argv[2], sys.argv[3]
body = subprocess.run(['python3', 'tools/codegen/data2c.py', mod, unit], capture_output=True, text=True, check=True).stdout
hdr = '\n'.join('// ' + l if l else '//' for l in comment.split('\n'))
open('src/%s/%s.cpp' % (mod, unit), 'w').write(hdr + '''
// Generated from the original's bytes (tools/codegen/data2c.py).
#include "types.h"
#include "game/common.h"
#include "game/SCreature.h"

''' + body)
