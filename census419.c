// Census of r(m)=tau(m!)/tau((m-1)!) for 2<=m<=N (Erdos #419 finite table).
// r(m)=prod_{p^e||m} (v_p((m-1)!)+e+1)/(v_p((m-1)!)+1), exact formula,
// evaluated in long double for screening; record m are rechecked exactly
// with rational arithmetic in verify_independent.py.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef long long ll;
static ll vp_fact(ll p,ll m){ll s=0;while(m){m/=p;s+=m;}return s;}
int main(int argc,char**argv){
  ll N=argc>1?atoll(argv[1]):100000000LL;
  int lim=(int)sqrt((long double)N)+1;
  char*comp=calloc(lim+1,1); int primes[100000]; int np=0;
  for(int i=2;i<=lim;i++) if(!comp[i]){primes[np++]=i; if((ll)i*i<=lim) for(int j=i*i;j<=lim;j+=i)comp[j]=1;}
  const int B=1<<20;
  int*rem=malloc(B*sizeof(int)); long double*ratio=malloc(B*sizeof(long double));
  // targets k=0..10: 1, 2, 3/2, ..., 11/10 ; keep best and runner-up
  long double bestd[11],secd[11]; ll bestm[11],secm[11]; long double bestr[11];
  for(int k=0;k<11;k++){bestd[k]=secd[k]=1e30L;bestm[k]=secm[k]=-1;bestr[k]=0;}
  long double maxr=0; ll maxm=-1; ll cnt_eq2=0,cnt_prime=0;
  for(ll lo=2;lo<=N;lo+=B){
    ll hi=lo+B-1; if(hi>N)hi=N; int sz=(int)(hi-lo+1);
    for(int i=0;i<sz;i++){rem[i]=(int)(lo+i);ratio[i]=1.0L;}
    for(int pi=0;pi<np;pi++){
      ll p=primes[pi]; if(p*p>N && p>hi) break;
      ll curV=vp_fact(p,lo-1); // v_p((lo-1)!)
      ll start=((lo+p-1)/p)*p;
      // multiples before start in block: none; curV must advance over
      // multiples < start? start is first multiple >=lo, fine.
      for(ll m=start;m<=hi;m+=p){
        int i=(int)(m-lo); int e=0;
        while(rem[i]%p==0){rem[i]/=(int)p;e++;}
        if(e) ratio[i]*=(long double)(curV+e+1)/(long double)(curV+1);
        curV+=e;
      }
    }
    for(int i=0;i<sz;i++){
      ll m=lo+i;
      if(rem[i]>1){ // residual prime q, v_q((m-1)!)=(m-1)/q
        ll q=rem[i]; ll v=(m-1)/q;
        ratio[i]*=(long double)(v+2)/(long double)(v+1);
        if(q==m) cnt_prime++;
      }
      long double r=ratio[i];
      if(r>maxr){maxr=r;maxm=m;}
      if(r>2.0L-1e-18L) cnt_eq2++;
      for(int k=0;k<11;k++){
        long double t=k==0?1.0L:(long double)(k+1)/k;
        long double d=fabsl(r-t);
        if(d<bestd[k]){secd[k]=bestd[k];secm[k]=bestm[k];bestd[k]=d;bestm[k]=m;bestr[k]=r;}
        else if(d<secd[k] && m!=bestm[k]){secd[k]=d;secm[k]=m;}
      }
    }
  }
  printf("N=%lld primes_gt_sqrt=%lld max=%.18Lf at m=%lld count_r_ge_2minus1e-18=%lld\n",N,cnt_prime,maxr,maxm,cnt_eq2);
  printf("k,target,best_m,ratio,distance,runner_m,runner_distance\n");
  for(int k=0;k<11;k++)
    printf("%d,%.18Lf,%lld,%.18Lf,%.6Le,%lld,%.6Le\n",k,k==0?1.0L:(long double)(k+1)/k,bestm[k],bestr[k],bestd[k],secm[k],secd[k]);
  return 0;
}
