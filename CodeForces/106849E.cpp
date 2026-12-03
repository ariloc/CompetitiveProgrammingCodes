#include<bits/stdc++.h>

#define forn(i,n) for(int i = 0; i < int(n); i++)
#define dforn(i,n) for(int i = int(n)-1; i >= 0; i--)
#define forsn(i,s,n) for(int i = int(s); i < int(n); i++)
#define dforsn(i,s,n) for(int i = int(n)-1; i >= 0; i--)
#define fst first
#define snd second
#define pb push_back
#define all(c) (c).begin(),(c).end()
#define sz(c) (int)c.size()
#define FAST_IO ios::sync_with_stdio(false);cin.tie(nullptr);

using namespace std;
typedef vector<int> vi;
typedef pair<int,int> ii;
typedef long long ll;
typedef pair<int,ll> pll;

int const MAXN =  5e5+5;

vi G[MAXN];
int asg[MAXN];
bitset<MAXN> done;
bool posib = true;

vi pend;
void dfs(int st, int cur) {
    done[st] = true;

    vi chi;
    for (auto &i : G[st]) {
        if (!done[i]) chi.pb(i);
    }
    if (chi.empty()) {
        asg[st] = cur;
        return;
    }
    else pend.pb(st);

    dfs(chi.back(),cur);
    chi.pop_back();
    for (auto &i : chi) {
        if (pend.empty()) {posib = false; break;}
        else {
            int v = pend.back();
            pend.pop_back();
            dfs(i,v);
        }
    }
    if (!posib) return;
    if (!pend.empty() && pend.back() == st)
        pend.pop_back();
}

int main() {
    FAST_IO;

    int n; cin >> n;

    int c1 = 0;
    forn(i,n-1) {
        int pi; cin >> pi;
        G[pi].pb(i+2), G[i+2].pb(pi);
        if (pi == 1) ++c1;
    }

    if (c1 > 1) return cout << "*\n", 0;

    done[1] = true;
    for (auto &i : G[1]) dfs(i,1); // only one

    if (!posib) cout << "*\n";
    else {
        forsn(i,1,n+1) cout << asg[i] << ' ';
        cout << '\n';
    }

    return 0;
}