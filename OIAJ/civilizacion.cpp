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

int const MAXN = 2e5+5;
int const MOD = 1e9+7;

vi G[MAXN];
int asg[MAXN];

void dfs(int st, int col = 0) {
    asg[st] = col;
    for (auto &i : G[st]) if (asg[i] == -1) dfs(i,1-col);
}

int civilizacion(int N, vector<vector<int>> &palabras, vector<int> &vocales, vector<int> &consonantes) {
    for (auto &s : palabras) 
        forsn(j,1,sz(s))
            G[s[j-1]-1].pb(s[j]-1), G[s[j]-1].pb(s[j-1]-1);

    fill(asg,asg+N,-1);

    int cnt = 1;
    forn(i,N) if (asg[i] == -1) {
        dfs(i);
        cnt = cnt * 2LL % MOD;
    }
    vi voc,cons;
    forn(i,N) if (!asg[i]) voc.pb(i+1); else cons.pb(i+1);
    vocales = voc, consonantes = cons;
    return cnt;
}
