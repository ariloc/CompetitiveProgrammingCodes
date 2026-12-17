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

struct DS {
    vi p,r;
    void init(int N) {
        p.assign(N,0);
        r.assign(N,0);
        iota(all(p),0);
    }
    int find(int x){return p[x]==x?x:p[x]=find(p[x]);}
    bool join(int a, int b){
        int x=find(a),y=find(b);
        if(x==y)return false;
        if(r[x]>r[y])swap(x,y);
        p[x]=y;
        if(r[x]==r[y])r[y]++;
        return true;
    }
};

DS UF;
vector<pair<ll,ii>> edges;

long long escribiendo(long long C, vector<long long> &numeros) {
    int n=sz(numeros);
    forn(i,n)forsn(j,i+1,n){
        ll g=__gcd(numeros[i],numeros[j]);
        edges.pb({min(C,numeros[i]/g+numeros[j]/g),{i,j}});
    }
    sort(all(edges));
    ll tot=C;
    UF.init(n);
    for(auto &i:edges) if (UF.join(i.snd.fst,i.snd.snd)) tot+=i.fst;
    return tot;
}
