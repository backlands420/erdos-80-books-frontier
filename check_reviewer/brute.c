// Non-SAT brute force of M_k(n).
// Level 8: all sb-satisfying graphs on 8 vertices (shown by sbtest to cover all 12346 classes).
// n=9: ALL extensions (256 masks) of level-8 set (no sb on level 9) -> covers all 9-vertex classes w/o relying on any theorem.
// n=10 (optional arg): extensions of sb-satisfying 9-graphs filtered by sb on 10 vertices (relies on sb soundness theorem).
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint16_t row;
static int sbrows(row*a,int n){ // check sb for all adjacent pairs
  for(int i=0;i<n-1;i++){ for(int j=0;j<n;j++){ if(j==i||j==i+1) continue;
      int p=(a[i]>>j)&1,q=(a[i+1]>>j)&1; if(p!=q){ if(p<q) return 0; break; } } }
  return 1; }
static int best[11][11]; // best[n][k]
static void evalg(row*a,int n){
  int m=0,tmin=99,tmax=-1;
  for(int u=0;u<n;u++) for(int v=u+1;v<n;v++) if(a[u]>>v&1){ m++; int t=__builtin_popcount(a[u]&a[v]); if(t<tmin)tmin=t; if(t>tmax)tmax=t; if(tmin==0) return; }
  if(m==0) return;
  for(int k=tmax;k<=n-2;k++) if(m>best[n][k]) best[n][k]=m;
}
static row A[11]; static int N; static long cnt[11];
static void rec(int n, int sbfilter_upto){ // A has n vertices (rows), sb-satisfying; extend
  cnt[n]++;
  if(n>=3) evalg(A,n);
  if(n==N) return;
  for(int mask=0;mask<(1<<n);mask++){
    for(int i=0;i<n;i++) if(mask>>i&1) A[i]|=1<<n;
    A[n]=mask;
    if(n+1<=sbfilter_upto ? sbrows(A,n+1) : 1){
      if(n+1<=sbfilter_upto) rec(n+1,sbfilter_upto); else { cnt[n+1]++; evalg(A,n+1); }
    }
    for(int i=0;i<n;i++) A[i]&=~(1<<n);
  }
}
int main(int argc,char**argv){
  N=atoi(argv[1]); int sbup=atoi(argv[2]); // sb filtering applied up to level sbup; level N=sbup+1 unfiltered if N>sbup
  A[0]=0; rec(1,sbup);
  for(int n=3;n<=N;n++){ printf("n=%d graphs_examined=%ld M_k:",n,cnt[n]); for(int k=1;k<=n-2;k++) printf(" %d",best[n][k]); printf("\n"); }
}
