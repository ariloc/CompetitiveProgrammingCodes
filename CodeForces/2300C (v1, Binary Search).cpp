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

int arr[MAXN];

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n,q; cin >> n >> q;
        forn(i,n) cin >> arr[i];

        set<ii> posic;
        forn(i,n) posic.insert({arr[i],i});

        forn(i,q) {
            int typ; cin >> typ;
            if (typ == 1) {
                int p,v; cin >> p >> v; --p;
                posic.erase({arr[p],p});
                arr[p] = v;
                posic.insert({arr[p],p});
            }
            else {
                int x; cin >> x;
                int lo = (*posic.begin()).snd, hi = (*posic.rbegin()).snd;
                if (lo > hi) swap(lo,hi);
                while (hi-lo > 1) {
                    int mid = (hi+lo)/2;
                    if (min(arr[mid],arr[hi]) <= x && x <= max(arr[mid],arr[hi]))
                        lo = mid;
                    else hi = mid;
                }
                if (min(arr[lo],arr[hi]) <= x && x <= max(arr[lo],arr[hi]))
                    cout << lo+1 << '\n';
                else cout << "-1\n";
            }
        }
    }

    return 0;
}
