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

int main() {
    FAST_IO;

    int c,n; cin >> c >> n;

    vi rta;
    int maxi = -1;

    auto upd = [&](int idx, int val) {
        if (val > maxi) rta.clear(), maxi = val;
        if (val == maxi) rta.pb(idx);
    };

    forn(i,c) {
        int v; cin >> v;
        
        vi ve;
        forn(j,v) {int x; cin >> x; ve.pb(x);}

        if (v < n) continue;

        int acc = 0;
        forn(j,n) acc += ve[j];
        upd(i,acc);
        forsn(j,n,v) {acc -= ve[j-n]; acc += ve[j]; upd(i,acc);}
    }

    if (maxi == -1) return cout << "No hay ganadoras\n", 0;

    sort(all(rta));
    rta.erase(unique(all(rta)),rta.end());
    
    cout << maxi << '\n';
    cout << sz(rta) << '\n';
    for (auto &i : rta) cout << i+1 << '\n';

    return 0;
}
