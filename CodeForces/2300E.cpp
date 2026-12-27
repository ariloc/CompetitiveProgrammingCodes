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

map<ii,int> quer;

int query(int i, int j) {
    auto it = quer.find({i,j});
    if (it != quer.end()) return (*it).snd;
    cout << "? " << i << ' ' << j << endl;
    int r; cin >> r;
    if (r == -1) exit(0);
    quer[{i,j}] = r;
    return r;
}

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n; cin >> n;

        quer.clear();
        
        vi le,gr;
        forsn(i,1,n) {
            if (query(1,i+1)) gr.pb(i+1);
            else le.pb(i+1);
        }
        if (le.empty()) {
            cout << "! 1" << endl;
            continue;
        }
        int l = 0, r = 0;
        while (l < sz(le) && r < sz(gr)) {
            while (l < sz(le) && query(le[l],gr[r])) ++l;
            if (l == sz(le)) break;
            while (r < sz(gr) && !query(le[l],gr[r])) ++r;
        }

        cout << "! " << gr[r] << endl;
    }

    return 0;
}
