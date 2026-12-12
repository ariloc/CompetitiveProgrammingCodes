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
        int n,m,k; cin >> n >> m >> k;

        vi sad;
        forn(i,n) {
            vi elems(k);
            forn(j,k) cin >> elems[j];

            sort(all(elems));
            elems.erase(unique(all(elems)),elems.end());

            int l = 0;
            ii maxi = {-1,-1};
            int crang = 0;
            elems.pb(-1); // dummy
            forsn(j,1,sz(elems)) {
                if (elems[j] != elems[j-1]+1) {
                    int cnt = j-l;
                    if (cnt > maxi.fst) maxi = {cnt,l}, crang = 0;
                    if (cnt == maxi.fst) crang++;
                    l = j;
                }
            }

            if (crang == 1) {
                sad.pb(elems[maxi.snd]);
                sad.pb(-elems[maxi.snd+maxi.fst-1]-1);
            }
        }

        sort(all(sad),[](const int &lhs, const int &rhs){
            if (abs(lhs) != abs(rhs)) return abs(lhs) < abs(rhs);
            return lhs < rhs;
        });

        int cnt = 0, maxi = 0;
        for (auto &i : sad) {
            if (i < 0) --cnt;
            else ++cnt;
            maxi = max(maxi,cnt);
        }

        cout << maxi << '\n';
    }

    return 0;
}
