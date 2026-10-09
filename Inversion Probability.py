# int n;
# cin>>n;
# vi ar(n);
# fore(i, 0, n) cin>>ar[i];
# ld res = 0;
# fore(i, 0, n){
# 	ld ra = 0;
# 	fore(j, i + 1, n){
# 		int pirilinchu = 0;
# 		int pichon = min(ar[j], ar[i] - 1);
# 		pirilinchu += pichon * (pichon + 1) / 2;
# 		if(pichon == ar[j])
# 			pirilinchu += (ar[i] - 1 - ar[j]) * pichon;
# 		res += (ld) pirilinchu / ar[j] / ar[i];
# 	}
# }
from decimal import Decimal, getcontext
getcontext().prec = 100
n = int(input())
ar = list(map(int, input().split()))
res = Decimal(0)
for i in range(n):
	for j in range(i + 1, n):
		pichon = min(ar[j], ar[i] - 1)
		res += Decimal(pichon * (pichon + 1) // 2) / Decimal(ar[i]) / Decimal(ar[j])
		if pichon == ar[j]:
			res += Decimal((ar[i] - 1 - ar[j]) * pichon) / Decimal(ar[i]) / Decimal(ar[j])
print(f"{res:.6f}")
