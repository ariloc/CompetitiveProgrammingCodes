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

int const INF = 1e9;
int const MAXN = 2e5+5;

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n,s; cin >> n >> s;

        auto win = [&](int x) {
            ll ret = x*(ll)(x+1)/2LL;
            return ret - (x-n)*(ll)(x-n+1)/2LL;
        };

        int lo = n, hi = s;
        while (hi-lo > 1) {
            int mid = (hi+lo)/2;
            if (win(mid) > s) hi = mid;
            else lo = mid;
        }

        if (win(lo) > s) {cout << "-1\n"; continue;}

        if (win(lo) == s) {
            forsn(i,lo-n+1,lo+1) cout << i << ' ';
            cout << '\n';
            continue;
        }

        vi rta;
        ll dif = s-win(lo);
        forsn(i,lo-n+1,lo+1) rta.pb(i);
        reverse(all(rta));
        forn(i,dif) rta[i]++;
        reverse(all(rta));
        for (auto &i : rta) cout << i << ' ';
        cout << '\n';
    }

    return 0;
}
