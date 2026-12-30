# 明暗摘要：每格每類鋪面／牆的 20、50、80 百分位亮度，原／製。用來同時看日照與陰影
import re,sys
want=sys.argv[1].split(',') if len(sys.argv)>1 else ['4001','4002','4003','4004','5'];h=None
for l in open('out/scratch/calib.txt'):
    if l[0]=='#':h=re.match(r'#(\d+)',l)[1];continue
    if h not in want:continue
    q=[[int(v) for v in p.split(',')] for p in re.findall(r'(\d+,\s*\d+,\s*\d+)',l)];L=[round(.25*c[0]+.65*c[1]+.1*c[2]) for c in q];b=[round(c[2]/max(1,c[0]),2) for c in q]
    print(f'{h} {l.split()[0]:>5}  原 {L[0]:3d} {L[1]:3d} {L[2]:3d}  製 {L[3]:3d} {L[4]:3d} {L[5]:3d}   暗部藍/紅 {b[0]} {b[3]}')
