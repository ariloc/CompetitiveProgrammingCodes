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

    int t; cin >> t;
    forn(_,t) {
        int n,m; cin >> n >> m;
        vector<pair<int,string>> auxi;
        forn(i,n) {
            string s; cin >> s;
            int cnt = 0;
            for (auto &j : s) cnt += j == '#';
            auxi.pb({cnt,s});
        }
        sort(all(auxi));
        bool posib = true;
        dforn(i,n-1) {
            forn(j,m) {
                if (auxi[i].snd[j] == '#' && auxi[i+1].snd[j] != '#') posib = false;
            }
        }
        cout << (posib ? "YES" : "NO" ) << '\n';
    }
    
    return 0;
}
