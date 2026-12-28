/* Independent verifier (implementation 2: bitmask counting).
   Reads witnesses.txt: lines "n k s m" then m lines "a b c". */
#include <stdio.h>
#include <stdlib.h>
int main(){
 FILE*f=fopen("witnesses.txt","r"); if(!f){perror("open");return 1;}
 int n,k,s,m,all=1;
 while(fscanf(f,"%d %d %d %d",&n,&k,&s,&m)==4){
  int em[512];
  for(int i=0;i<m;i++){int a,b,c; if(fscanf(f,"%d %d %d",&a,&b,&c)!=3)return 1;
   if(a<0||b<0||c<0||a>=n||b>=n||c>=n||a==b||b==c||a==c){printf("BAD edge\n");all=0;}
   em[i]=(1<<a)|(1<<b)|(1<<c);}
  for(int i=0;i<m;i++)for(int j=i+1;j<m;j++)if(em[i]==em[j]){printf("DUP\n");all=0;}
  int mx=0;
  for(int mask=0;mask<(1<<n);mask++){ if(__builtin_popcount(mask)!=k)continue;
   int c=0; for(int i=0;i<m;i++) if((em[i]&~mask)==0)c++;
   if(c>mx)mx=c; }
  printf("f_3(%d;%d,%d) >= %d  max-in-%d-set=%d (allowed %d)  %s\n",n,k,s,m,k,mx,s-1,mx<=s-1?"PASS":"FAIL");
  if(mx>s-1)all=0;
 }
 printf(all?"ALL PASS (C)\n":"FAIL (C)\n"); return all?0:1;
}
