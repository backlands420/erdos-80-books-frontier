// For n<=8: enumerate all labelled graphs; for those satisfying enc80's sb (row i >=lex row i+1, cols i,i+1 removed),
// compute canonical form; count distinct classes hit; compare with number of iso classes (computed same way over all graphs).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
int n, P; int pu[28], pv[28]; int pidx[8][8];
static int sb(uint32_t g){
  int a[8]={0};
  for(int p=0;p<P;p++) if(g>>p&1){a[pu[p]]|=1<<pv[p];a[pv[p]]|=1<<pu[p];}
  for(int i=0;i<n-1;i++){
    for(int j=0;j<n;j++){ if(j==i||j==i+1) continue;
      int p=(a[i]>>j)&1, q=(a[i+1]>>j)&1;
      if(p!=q){ if(p<q) return 0; else break; } }
  }
  return 1;
}
int perm[8], used[8], deg[8], adjm[8]; uint32_t best;
static void rec(int pos){ // perm[pos]=old vertex placed at new position pos; degree non-increasing
  if(pos==n){ uint32_t c=0; int inv[8]; for(int i=0;i<n;i++) inv[perm[i]]=i;
    for(int p=0;p<P;p++){ if((adjm[pu[p]]>>pv[p])&1){ int x=inv[pu[p]], y=inv[pv[p]]; if(x>y){int t=x;x=y;y=t;} c|=1u<<pidx[x][y]; } }
    if(c<best) best=c; return; }
  for(int v=0;v<n;v++) if(!used[v]){
    if(pos>0 && deg[v]>deg[perm[pos-1]]) continue;
    // must place max remaining degree
    int mx=-1; for(int w=0;w<n;w++) if(!used[w]&&deg[w]>mx) mx=deg[w];
    if(deg[v]!=mx) continue;
    used[v]=1; perm[pos]=v; rec(pos+1); used[v]=0; }
}
static uint32_t canon(uint32_t g){
  memset(adjm,0,sizeof adjm); memset(deg,0,sizeof deg); memset(used,0,sizeof used);
  for(int p=0;p<P;p++) if(g>>p&1){adjm[pu[p]]|=1<<pv[p];adjm[pv[p]]|=1<<pu[p];deg[pu[p]]++;deg[pv[p]]++;}
  best=0xffffffffu; rec(0); return best;
}
int main(int argc,char**argv){
  n=atoi(argv[1]); P=0; for(int u=0;u<n;u++) for(int v=u+1;v<n;v++){pu[P]=u;pv[P]=v;pidx[u][v]=P;P++;}
  uint64_t N=1ull<<P; uint8_t *isc=calloc(N/8+1,1), *hit=calloc(N/8+1,1);
  long nsb=0, ncls=0, nhit=0;
  for(uint64_t g=0;g<N;g++){
    uint32_t c; int s=sb(g);
    if(s){ nsb++; c=canon(g); if(!(hit[c>>3]>>(c&7)&1)){hit[c>>3]|=1<<(c&7); nhit++;} }
  }
  // count classes: g is a class rep iff canon(g)==g (only feasible for n<=7 quickly; for n=8 use known 12346)
  if(n<=7){ for(uint64_t g=0;g<N;g++) if(canon(g)==g) ncls++; }
  printf("n=%d labelled=%llu sb_satisfying=%ld classes_hit=%ld classes_total=%ld\n",n,(unsigned long long)N,nsb,nhit,ncls);
  return 0;
}
