#!/usr/bin/env python3
"""Independent exact-rational check: records from data.csv recomputed with
Fraction; full census to 200000 in pure Python compared with the C census
at the same bound; negative controls."""
from fractions import Fraction
RECORDS={0:95551488,2:99999982,3:16,4:99999932,5:99999995,6:99999786,
         7:99999851,8:99999992,9:99999909,10:99999910}
def factor(m):
    f={}; d=2
    while d*d<=m:
        while m%d==0: f[d]=f.get(d,0)+1; m//=d
        d+=1 if d==2 else 2
    if m>1: f[m]=f.get(m,0)+1
    return f
def vp_fact(p,m):
    s=0
    while m: m//=p; s+=m
    return s
def ratio(m):
    r=Fraction(1)
    for p,e in factor(m).items():
        v=vp_fact(p,m-1); r*=Fraction(v+e+1,v+1)
    return r
for k,m in RECORDS.items():
    r=ratio(m); t=Fraction(1) if k==0 else Fraction(k+1,k)
    print(f"k={k} m={m} r={r} = {float(r):.15f} dist={float(abs(r-t)):.6e}")
# exact hits / controls
assert ratio(2)==2 and ratio(97)==2 and ratio(4)==2
assert ratio(6)==Fraction(15,8) and ratio(16)==Fraction(4,3)
assert ratio(3)==2
# full independent census to 200000 (spf sieve, exact fractions)
N=200000; spf=list(range(N+1))
for i in range(2,int(N**.5)+1):
    if spf[i]==i:
        for j in range(i*i,N+1,i):
            if spf[j]==j: spf[j]=i
best={}
for m in range(2,N+1):
    x=m; r=Fraction(1)
    while x>1:
        p=spf[x]; e=0
        while x%p==0: x//=p; e+=1
        v=vp_fact(p,m-1); r*=Fraction(v+e+1,v+1)
    assert r<=2, m
    for k in range(11):
        t=Fraction(1) if k==0 else Fraction(k+1,k)
        d=abs(r-t)
        if k not in best or d<best[k][0]: best[k]=(d,m)
expected={0:196608,2:199982,3:16,4:199996,5:199945,6:199986,7:199997,
          8:199912,9:199737,10:199970}
for k,m in expected.items():
    assert best[k][1]==m,(k,best[k],m)
print("independent census N=200000: max<=2 everywhere, record m match C census")
print("negative controls: r(6)=15/8 != 2, r(16)=4/3 exact hit distinguished")
print("ALL PASS")
