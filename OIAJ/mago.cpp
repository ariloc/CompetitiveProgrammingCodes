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
        if(r[x] > r[y]) swap(x,y);
        p[x] = y;
        if (r[x]==r[y]) r[y]++;
        return true;
    }
};

DS UF;
vi G[MAXN];
bitset<MAXN> done;
vi recor;

void dfs(int st) {
    done[st] = true;
    recor.pb(st);
    for (auto &i : G[st]) if (!done[i]) dfs(i);
}

bool mago(vector<int> cantInicial, vector<int> cantFinal, vector<int> a, vector<int> b, vector<int> &hechizos) {
    vector<ii> edges;
    int n = sz(cantInicial), m = sz(a);
    UF.init(n);
    vi rta;
    forn(i,m) if (UF.join(a[i],b[i])) {
        rta.pb(i);
        G[a[i]].pb(b[i]), G[b[i]].pb(a[i]);
    }
    bool ok = true;
    forn(i,n) if (!done[i]) {
        recor.clear();
        dfs(i);
        map<int,int> h1,h2;
        for (auto &j : recor) h1[cantInicial[j]]++, h2[cantFinal[j]]++;
        for (auto &j : h1) if (!h2.count(j.fst) || h2[j.fst] != j.snd) ok = false;
        for (auto &j : h2) if (!h1.count(j.fst) || h1[j.fst] != j.snd) ok = false;
    }
    if (!ok) return false;
    hechizos = rta;
    return true;
}

#ifndef EVAL
    #include <iostream>

    int main() {
        int N;
        cin >> N;
        vector<int> cantInicial, cantFinal;
        cantInicial.reserve(N);
        for (int i=0;i<N;i++) {
            int x; cin >> x;
            cantInicial.push_back(x);
        }
        cantFinal.reserve(N);
        for (int i=0;i<N;i++) {
            int x; cin >> x;
            cantFinal.push_back(x);
        }
        int K; 
        cin >> K;
        vector<int> a, b;
        a.reserve(K);
        b.reserve(K);
        for (int i=0;i<K;i++) {
            int ai, bi; cin >> ai >> bi;
            a.push_back(ai);
            b.push_back(bi);
        }
        
        vector<int> hechizos;
        cout << (const char *[]){"NO", "SI"}[mago(cantInicial, cantFinal, a, b, hechizos)] << endl;
        for (int i=0;i<int(hechizos.size());i++) {
            if (i > 0)
                cout << " ";
            cout << hechizos[i];
        }
        cout << endl;
    }
#endif
