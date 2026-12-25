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
int const MAXK = 20;
int const INF = 1e9;

int a[MAXN],b[MAXN];
int dp[1<<20];
pair<ll,int> dp2[1<<20];

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n,k; cin >> n >> k;
        forn(i,1<<k) dp[i]=0,dp2[i]={INF,INF};

        forn(i,n) cin >> a[i];
        forn(i,n) cin >> b[i];

        forn(i,n) dp[a[i]]++, dp[b[i]]++, dp[a[i]|b[i]]--; // inclusion-exclusion at once!

        forn(i,k) forn(mk,1<<k) // dp sos
            if (mk&(1<<i)) dp[mk] += dp[mk^(1<<i)];

        dp2[(1<<k)-1] = {0,0};
        dforn(mk,(1<<k) - 1) {
            forn(i,k) if (!(mk&(1<<i))) {
                int dif = dp[mk|(1<<i)] - dp[mk];
                ii ps = dp2[mk|(1<<i)];
                dp2[mk] = min(dp2[mk],{ps.fst+(ps.snd+dif),ps.snd+dif});
            }
        }

        cout << dp2[0].fst << '\n';
    }

    return 0;
}
