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

int const K = 20;

int id,leaves,maxdep;
bitset<1<<K> leaf;
int F[K][1<<K],D[1<<K];


int lca(int x, int y){
	if(D[x]<D[y])swap(x,y);
	for(int k=K-1;k>=0;--k)if(D[x]-(1<<k)>=D[y])x=F[k][x];
	if(x==y)return x;
	for(int k=K-1;k>=0;--k)if(F[k][x]!=F[k][y])x=F[k][x],y=F[k][y];
	return F[0][x];
}

void inicializar() {
    id = 1;
    leaves = 1;
    maxdep = 0;
    leaf[0] = true;
}

void mutacion(int madre) {
    if (leaf[madre]) leaf[madre] = false;
    else leaves++;
    F[0][id] = madre;
    D[id] = D[madre]+1;
    maxdep = max(maxdep,D[id]);
    leaf[id] = true;
    forsn(k,1,K) F[k][id] = F[k-1][F[k-1][id]];
    ++id;
}

int madres() {
    return id - leaves;
}

int maxgen() {
    return maxdep;
}

int originaria(vector<int> &cepas) {
    int l = cepas[0];
    forsn(i,1,sz(cepas)) l = lca(l,cepas[i]);
    return l;
}
