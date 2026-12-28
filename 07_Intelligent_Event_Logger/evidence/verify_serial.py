"""Independent verification of actual serial transcripts only, not synthetic test generation.
Usage: python verify_serial.py SERIAL_CAPTURE.txt
"""
import sys,json,zlib,re
from pathlib import Path
s=Path(sys.argv[1]).read_text(encoding='utf-8',errors='strict')
pattern=r'(?m)^\s*(?:COMMIT|RECORD)\s+(\d+,\d+,\d+,\d+,-?\d+,[A-F0-9]{8})\s*$'
records={}
for m in re.finditer(pattern,s):
    row=m.group(1);prefix,crc=row.rsplit(',',1)
    assert zlib.crc32(prefix.encode())==int(crc,16), 'CRC invalid: '+row
    seq,boot,ms,code,val=map(int,prefix.split(','))
    assert 1<=seq<=512 and 1<=boot<=512 and ms>=0 and code in (1,2,3,4)
    new=(boot,ms,code,val)
    assert seq not in records or records[seq]==new, 'Inconsistent duplicate sequence'
    records[seq]=new
assert records,'No actual journal records in supplied transcript'
last_seq=last_boot=last_ms=0
for seq,(boot,ms,code,val) in sorted(records.items()):
    assert seq==last_seq+1, 'Missing sequence or transcript truncated'
    if code==1:assert boot==last_boot+1 and val==0
    else:
        assert boot==last_boot and ms>=last_ms
        if code==2:assert val==1
        if code==4:assert val>0
    last_seq,last_boot,last_ms=seq,boot,ms
print(json.dumps({'records_verified':len(records),'last_seq':last_seq,'boot_generations':last_boot,'codes':{c:sum(x[2]==c for x in records.values()) for c in range(1,5)},'dropped_events_recorded':sum(x[3] for x in records.values() if x[2]==4),'scope':'Serial transcript consistency only; not physical storage or power-loss validation'},indent=2))
