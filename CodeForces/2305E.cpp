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
typedef pair<ll,ll> pll;

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n; cin >> n;

        map<pair<pll,bool>,int> cnt;
        cnt[{{0,0},0}]++;

        pll sco = {0,0}; bool swa = false;
        ll rta = 0;
        forn(i,n) {
            char c; cin >> c;

            if (c == 'S') swa = !swa;
            else {
                int v; cin >> v;
                if (!swa) sco.fst += v, sco.snd -= v;
                else sco.fst -= v, sco.snd += v;
            }

            auto it = cnt.find({sco,swa ? swa : false});
            if (it != cnt.end()) rta += (*it).snd;

            cnt[{sco,swa}]++;
        }

        cout << rta << '\n';
    }
    
    return 0;
}
