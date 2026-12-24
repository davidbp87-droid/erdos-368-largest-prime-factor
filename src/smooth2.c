// Generate B-smooth numbers <=N+1 as packed keys (v<<8)|lpf, sort, consecutive pairs.
// Exact census of n<=N with F(n)<=B (B<256). Usage: smooth2 N B outfile
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
static uint64_t N; static int B; static int primes[1000],np;
static uint64_t *keys; static size_t cnt,cap;
static void push(uint64_t v,uint32_t l){
 if(cnt==cap){cap=cap?cap*2:1<<20; keys=realloc(keys,cap*8);}
 keys[cnt++]=(v<<8)|l;
}
static void gen(int idx,uint64_t v,uint32_t l){
 push(v,l);
 for(int i=idx;i<np;i++){
   if(v>(N+1)/(uint64_t)primes[i]) break;
   gen(i,v*primes[i],primes[i]);
 }
}
static int cmp(const void*a,const void*b){
 uint64_t x=*(const uint64_t*)a,y=*(const uint64_t*)b;
 return x<y?-1:x>y?1:0;
}
int main(int argc,char**argv){
 N=strtoull(argv[1],0,10); B=atoi(argv[2]);
 unsigned char*small=malloc(B+1); memset(small,1,B+1); small[0]=small[1]=0;
 for(int i=2;i*i<=B;i++) if(small[i]) for(int j=i*i;j<=B;j+=i) small[j]=0;
 for(int i=2;i<=B;i++) if(small[i]) primes[np++]=i;
 gen(0,1,1);
 fprintf(stderr,"smooth count=%zu\n",cnt); fflush(stderr);
 qsort(keys,cnt,8,cmp);
 double best=1e9; uint64_t bestn=0,bestF=0;
 uint64_t c100=0,c200=0;
 // decade minima of ratio among F<=B pairs
 double decbest[20]; uint64_t decn[20],decF[20];
 for(int i=0;i<20;i++){decbest[i]=1e9;decn[i]=0;decF[i]=0;}
 FILE*out=fopen(argv[3],"w");
 fprintf(out,"n,F,ratio\n");
 for(size_t i=0;i+1<cnt;i++){
   uint64_t v=keys[i]>>8,w=keys[i+1]>>8;
   if(w==v+1 && v>=1 && v<=N){
     uint64_t F=(keys[i]&255)>(keys[i+1]&255)?(keys[i]&255):(keys[i+1]&255);
     if(F<=100)c100++; if(F<=200)c200++;
     double ratio = v>=100? F/(log((double)v)*log((double)v)) : 1e9;
     if(ratio<best){best=ratio;bestn=v;bestF=F;
       printf("record n=%llu F=%llu ratio=%.9f\n",(unsigned long long)v,(unsigned long long)F,ratio);fflush(stdout);}
     int d=0; uint64_t t=v; while(t>=10){t/=10;d++;}
     if(ratio<decbest[d]){decbest[d]=ratio;decn[d]=v;decF[d]=F;}
     fprintf(out,"%llu,%llu,%.9f\n",(unsigned long long)v,(unsigned long long)F,ratio);
   }
 }
 fclose(out);
 for(int d=2;d<20;d++) if(decn[d])
   printf("decade 10^%d..10^%d minratio(F<=%d)=%.9f at n=%llu F=%llu\n",d,d+1,B,decbest[d],
    (unsigned long long)decn[d],(unsigned long long)decF[d]);
 printf("FINAL N=%llu B=%d smooth=%zu pairs F<=100: %llu F<=200: %llu bestratio=%.9f at n=%llu F=%llu\n",
  (unsigned long long)N,B,cnt,(unsigned long long)c100,(unsigned long long)c200,
  best,(unsigned long long)bestn,(unsigned long long)bestF);
 return 0;
}
