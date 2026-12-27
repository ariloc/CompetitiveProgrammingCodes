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
ll const INF = 1e18;

int arr[MAXN];
ll dp[MAXN][2];

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n; cin >> n;
        forn(i,n) cin >> arr[i+1];
        arr[0] = arr[1];

        forn(i,n+1) dp[i][0] = dp[i][1] = INF;

        dp[1][0] = 0;
        dp[2][0] = dp[2][1] = abs(arr[1]-arr[2]);
        forsn(i,3,n+1) {
            dp[i][1] = abs(arr[i]-arr[i-1]) + min(dp[i-2][0]+abs(arr[i]-arr[i-2]), dp[i-2][1]+abs(arr[i]-arr[i-3]));
            //dp[i][0] = abs(arr[i]-arr[i-1]) + min(dp[i-2][0]+abs(arr[i-1]-arr[i-2]), dp[i-2][1]+abs(arr[i-1]-arr[i-3]));
            dp[i][0] = min(dp[i-1][0]+abs(arr[i]-arr[i-1]),dp[i-1][1]+abs(arr[i]-arr[i-2]));
        }

        cout << min(dp[n][0],dp[n][1]) << '\n';
    }

    return 0;
}
