// Erdős #368: F(n)=largest prime factor of n(n+1), exact segmented census n<=N.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
int main(int argc,char**argv){
 uint64_t N=strtoull(argv[1],0,10);
 uint64_t LIM=sqrt((double)N+1)+1;
 unsigned char*small=malloc(LIM+1); memset(small,1,LIM+1); small[0]=small[1]=0;
 for(uint64_t i=2;i*i<=LIM;i++) if(small[i]) for(uint64_t j=i*i;j<=LIM;j+=i) small[j]=0;
 uint64_t *primes=malloc((LIM+100)*8); int np=0;
 for(uint64_t i=2;i<=LIM;i++) if(small[i]) primes[np++]=i;
 const uint64_t SEG=1<<20;
 uint32_t*rem=malloc(SEG*4),*lpf=malloc(SEG*4);
 double bestratio=1e9; uint64_t bestn=0,bestF=0;
 uint64_t decade=10; double decmin=1e9; uint64_t decn=0,decF=0,decminF=~0ULL,decminFn=0;
 uint64_t cnt100=0,cnt200=0,cnt500=0,cnt1000=0;
 uint64_t prevlpf=0; // lpf of n (carried)
 for(uint64_t lo=1; lo<=N+1; lo+=SEG){
   uint64_t hi=lo+SEG-1; if(hi>N+1)hi=N+1; uint64_t cnt=hi-lo+1;
   for(uint64_t i=0;i<cnt;i++){rem[i]=lo+i;lpf[i]=1;}
   for(int i=0;i<np;i++){ uint64_t p=primes[i]; if(p*p>hi && p>hi)break;
     uint64_t s=(lo+p-1)/p*p;
     for(uint64_t j=s;j<=hi;j+=p){ uint32_t r=rem[j-lo];
       while(r%p==0){r/=p;lpf[j-lo]=p;} rem[j-lo]=r; } }
   for(uint64_t i=0;i<cnt;i++){ if(rem[i]>1)lpf[i]=rem[i]; }
   for(uint64_t i=0;i<cnt;i++){
     uint64_t m=lo+i;
     if(m>=2 && m-1<=N){
       uint64_t n=m-1; uint64_t F=prevlpf>lpf[i]?prevlpf:lpf[i];
       if(F<=100)cnt100++; if(F<=200)cnt200++; if(F<=500)cnt500++; if(F<=1000)cnt1000++;
       if(n>=100){ double ratio=F/(log((double)n)*log((double)n));
         if(ratio<bestratio){bestratio=ratio;bestn=n;bestF=F;
           printf("record n=%llu F=%llu ratio=%.9f\n",(unsigned long long)n,(unsigned long long)F,ratio);fflush(stdout);}
         if(ratio<decmin){decmin=ratio;decn=n;decF=F;}
         if(F<decminF){decminF=F;decminFn=n;}
       }
       if(n+1==decade*10 || n==N){
         printf("decade up to %llu: minratio=%.9f at n=%llu F=%llu ; minF=%llu at n=%llu ; counts<=100,200,500,1000: %llu %llu %llu %llu\n",
          (unsigned long long)n,decmin,(unsigned long long)decn,(unsigned long long)decF,
          (unsigned long long)decminF,(unsigned long long)decminFn,
          (unsigned long long)cnt100,(unsigned long long)cnt200,(unsigned long long)cnt500,(unsigned long long)cnt1000);
         fflush(stdout); decade*=10; decmin=1e9; decminF=~0ULL;
       }
     }
     prevlpf=lpf[i];
   }
 }
 printf("FINAL N=%llu bestratio=%.9f at n=%llu F=%llu counts %llu %llu %llu %llu\n",
  (unsigned long long)N,bestratio,(unsigned long long)bestn,(unsigned long long)bestF,
  (unsigned long long)cnt100,(unsigned long long)cnt200,(unsigned long long)cnt500,(unsigned long long)cnt1000);
 return 0;
}
