#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
static unsigned long long rngs;
static unsigned rnd(){rngs^=rngs<<13;rngs^=rngs>>7;rngs^=rngs<<17;return rngs>>32;}
int r,n,k,s,M,NE,NK;
int *emask,*kmask,*cntk,*inset,*sel;
int **inc; int *incn; // ksets containing edge
long cost;
static inline long Cnk(int a,int b){ if(a<b)return 0; long v=1; for(int i=0;i<b;i++)v=v*(a-i)/(i+1); return v;}
static inline long delta_remove(int e){ long d=0; for(int i=0;i<incn[e];i++) d+=Cnk(cntk[inc[e][i]]-1,s-1); return d;}
static inline long delta_add(int e){ long d=0; for(int i=0;i<incn[e];i++) d+=Cnk(cntk[inc[e][i]],s-1); return d;}
static inline void apply_remove(int e){ for(int i=0;i<incn[e];i++) cntk[inc[e][i]]--; inset[e]=0;}
static inline void apply_add(int e){ for(int i=0;i<incn[e];i++) cntk[inc[e][i]]++; inset[e]=1;}
int main(int argc,char**argv){
 r=atoi(argv[1]);n=atoi(argv[2]);k=atoi(argv[3]);s=atoi(argv[4]);M=atoi(argv[5]);long seed=atol(argv[6]);double secs=atof(argv[7]);
 rngs=seed*2654435761ULL+31337;
 int cap=200000; emask=malloc(cap*sizeof(int)); kmask=malloc(cap*sizeof(int)); NE=0;NK=0;
 for(int mask=0;mask<(1<<n);mask++){int pc=__builtin_popcount(mask);
   if(pc==r)emask[NE++]=mask; if(pc==k)kmask[NK++]=mask;}
 inc=malloc(NE*sizeof(int*)); incn=calloc(NE,sizeof(int));
 for(int e=0;e<NE;e++){inc[e]=malloc(NK*sizeof(int));
   for(int i=0;i<NK;i++) if((emask[e]&~kmask[i])==0) inc[e][incn[e]++]=i;}
 cntk=calloc(NK,sizeof(int)); inset=calloc(NE,sizeof(int)); sel=malloc(M*sizeof(int));
 struct timespec ts0;clock_gettime(CLOCK_MONOTONIC,&ts0);
 long globalbest=1e18; int *gsel=malloc(M*sizeof(int));
 for(long restart=0;;restart++){
  memset(cntk,0,NK*sizeof(int)); memset(inset,0,NE*sizeof(int));
  for(int i=0;i<M;i++){int e;do{e=rnd()%NE;}while(inset[e]);sel[i]=e;apply_add(e);}
  cost=0; for(int i=0;i<NK;i++)cost+=Cnk(cntk[i],s);
  long best=cost; int *bsel=malloc(M*sizeof(int));memcpy(bsel,sel,M*sizeof(int));
  long iters=3000000;
  for(long it=0;it<iters&&best>0;it++){
   double frac=(double)it/iters; double T=0.5*pow(0.005/0.5,frac);
   int si=rnd()%M;
   // focus: try find selected edge in violated kset
   for(int tr=0;tr<6;tr++){int cand=rnd()%M; if(delta_remove(sel[cand])>0){si=cand;break;}}
   int eout=sel[si];
   long d1=delta_remove(eout); apply_remove(eout);
   // best of 6 candidates in
   int ein=-1; long bestd2=1e18;
   for(int tr=0;tr<6;tr++){int cand=rnd()%NE; if(inset[cand])continue;
     long d2=delta_add(cand); if(d2<bestd2){bestd2=d2;ein=cand;}}
   if(ein<0){apply_add(eout);continue;}
   long delta=bestd2-d1;
   if(delta<=0||(rnd()%1000000)/1e6<exp(-delta/T)){
     apply_add(ein); sel[si]=ein; cost+=delta;
     if(cost<best){best=cost;memcpy(bsel,sel,M*sizeof(int));}
   } else apply_add(eout);
  }
  if(best<globalbest){globalbest=best;memcpy(gsel,bsel,M*sizeof(int));
   printf("restart %ld cost %ld edges",restart,best);
   for(int i=0;i<M;i++){printf(" [");int f=1;for(int v=0;v<n;v++)if(emask[gsel[i]]>>v&1){printf(f?"%d":",%d",v);f=0;}printf("]");}
   printf("\n");fflush(stdout);}
  free(bsel);
  struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);
  double el=(ts.tv_sec-ts0.tv_sec)+(ts.tv_nsec-ts0.tv_nsec)/1e9;
  if(globalbest==0||el>secs){printf("done cost=%ld restarts=%ld elapsed=%.1f\n",globalbest,restart+1,el);break;}
 }
}
