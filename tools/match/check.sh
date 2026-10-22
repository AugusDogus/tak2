cd "$(dirname "$0")/../.."
export PATH="$PWD/.venv/bin:$PATH"
python3 configure.py >/dev/null 2>&1
ninja 2>&1 | grep -E "CHECK|: OK|FAILED|rror" | tail -3
python3 -c "
import json,re
r=json.load(open('build/G2FE78/report.json'))
eq=set(re.findall(r'Object\((?:Equivalent|NonMatching), \"game/(fn_[0-9A-F]{8})\.cpp\"\)',open('configure.py').read()))
fs=[(f['name'],f.get('fuzzy_match_percent')) for u in r['units'] if u['name'].startswith('main/game/') for f in u.get('functions',[])]
m=[x for x in fs if x[0] not in eq]; e=[x for x in fs if x[0] in eq]
print(len(m),'game functions; not 100%:',[x for x in m if x[1]!=100.0])
print(len(e),'equivalent functions; scores:',sorted((x[0],round(x[1] or 0,1)) for x in e))"
