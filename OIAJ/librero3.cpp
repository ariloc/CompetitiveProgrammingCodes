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

int const MOD = 1e9+7;
int const MAXN = 1e5+5;

int fact[MAXN];

vector<int> librero(vector<int> bases, vector<int> libros, vector<int> &orden) {
    fact[0] = 1;
    forsn(i,1,MAXN) fact[i] = fact[i-1] * (ll)i % MOD;

    int n = sz(bases);
    vector<ii> ba,bo;
    forn(i,n) ba.pb({bases[i],i}), bo.pb({libros[i],i});
    sort(all(ba));
    sort(all(bo),greater<ii>());
    vi ord(n);
    forn(i,n) ord[ba[i].snd] = bo[i].snd+1;
    int hei = bo[0].fst+ba[0].fst;
    forn(i,n) if (hei != bo[i].fst+ba[i].fst) return {-1,0};
    orden = ord;
    map<int,int> histo;
    for (auto &i : ba) histo[i.fst]++;
    int ways = 1;
    for (auto &i : histo) ways = ways * (ll)fact[i.snd] % MOD;
    return {hei,ways};
}
