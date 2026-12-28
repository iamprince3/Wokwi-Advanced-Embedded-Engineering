"""Independent calculation checks of actual serial transcript; no simulation by this tool."""
import sys,json,math,re
from pathlib import Path
s=Path(sys.argv[1]).read_text(encoding='utf-8',errors='strict')
rows=[]
for line in s.splitlines():
 if not line.startswith('METER mode='):continue
 fields=dict(re.findall(r'(\w+)=([^\s]+)',line))
 try:
  a=float(fields['set_A']);vr=float(fields['Vrms']);ir=float(fields['Irms'])
  w=float(fields['W']);va=float(fields['VA']);pf=fields['PF'];mode=fields['mode']
  imp=float(fields['import_Wh']);exp=float(fields['export_Wh'])
  windows=int(fields['windows']);seconds=float(fields['synthetic_s'])
 except (KeyError,ValueError):raise AssertionError('Malformed actual meter row: '+line)
 ph={'UNITY':1,'LAG60':.5,'LEAD60':.5,'REVERSE':-1}[mode]
 assert abs(vr-230)<.03 and abs(ir-a)<.003 and abs(w-230*a*ph)<.3 and abs(va-230*a)<.3,line
 assert (pf=='NA' if a==0 else abs(float(pf)-ph)<.001),line
 assert imp>=0 and exp>=0 and abs(seconds-.08*windows)<.02,line
 rows.append((mode,a,windows,imp,exp))
assert rows,'No meter rows in supplied transcript'
print(json.dumps({'numerical_rows_verified':len(rows),'modes_observed':sorted({r[0] for r in rows}),'current_min':min(r[1] for r in rows),'current_max':max(r[1] for r in rows),'last_import_Wh':rows[-1][3],'last_export_Wh':rows[-1][4],'native_selftest_messages':re.findall(r'SELFTEST \d+/\d+',s),'scope':'Independent arithmetic check of recorded synthetic firmware rows only, not real metrology'},indent=2))
