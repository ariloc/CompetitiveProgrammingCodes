#include<bits/stdc++.h>
#include<cassert>

#define forn(i,n) for(int i = 0; i < int(n); i++)
#define forsn(i,s,n) for(int i = int(s); i < int(n); i++)
#define dforn(i,n) for(int i = int(n)-1; i >= 0; i--)
#define dforsn(i,s,n) for(int i = int(n)-1; i >= int(s); i--)
#define fst first
#define snd second
#define pb push_back
#define sz(c) ((int)c.size())
#define all(c) (c).begin(),(c).end()
#define FAST_IO ios::sync_with_stdio(false);cin.tie(nullptr)

using namespace std;
typedef vector<int> vi;
typedef long long ll;
typedef pair<int,int> ii;
typedef long double ld;

int const MAXN = 1e5+5;

vector<int> g[MAXN];
int N,lw[MAXN],idx[MAXN],qidx,cmp[MAXN],qcmp;
stack<int> st;
void tjn(int u){
    lw[u]=idx[u]=++qidx;
    st.push(u);cmp[u]=-2;
    for(int v:g[u]){
        if(!idx[v]||cmp[v]==-2){
            if(!idx[v]) tjn(v);
            lw[u]=min(lw[u],lw[v]);
        }
    }
    if(lw[u]==idx[u]){
        int x;
        do{x=st.top();st.pop();cmp[x]=qcmp;}
        while(x!=u);
        qcmp++;
    }
}
void scc(){
    memset(idx,0,sizeof(idx));qidx=0;
    memset(cmp,-1,sizeof(cmp));qcmp=0;
    forn(i,N)if(!idx[i])tjn(i);
}

int correocentral(int n, vector<int> a, vector<int> b) {
    N = n;
    forn(i,sz(a)) g[a[i]-1].pb(b[i]-1);
    scc();
    vi percmp(qcmp,0);
    forn(i,n) percmp[cmp[i]]++;
    int maxi = 1;
    forn(i,qcmp) maxi = max(maxi,percmp[i]);
    return maxi;
}
