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

int const MAXN = 5005;
ll const INF = 9e18;

ll dp[MAXN][MAXN];
int mov[MAXN][MAXN]; // 0 nothing, 2 special, 10 nothing + common, 12 special + common

long long hilera(vector<int> numeros, int k, vector<int> &fichas) {
    int n = sz(numeros);
    vi num = vi(n+2,0);
    num.insert(num.begin()+2,all(numeros));

    forn(i,MAXN) forn(j,MAXN) dp[i][j] = -INF, mov[i][j] = -1;
    dp[0][0] = dp[1][0] = 0;
    forsn(i,2,n+2) {
        forn(j,k+1) {
            if (dp[i-2][j] + num[i] > dp[i][j]) {
                dp[i][j] = dp[i-2][j] + num[i];
                mov[i][j] = 10;
            }
            if (j > 0) {
                if (dp[i-1][j-1] + num[i] > dp[i][j]) {
                    dp[i][j] = dp[i-1][j-1] + num[i];
                    mov[i][j] = 2;
                }
                if (dp[i-2][j-1] + num[i] + num[i-1] > dp[i][j]) {
                    dp[i][j] = dp[i-2][j-1] + num[i] + num[i-1];
                    mov[i][j] = 12;
                }
            }
            if (dp[i-1][j] > dp[i][j]) {
                dp[i][j] = dp[i-1][j];
                mov[i][j] = 0;
            }
        }
    }
    pair<ll,int> val = {-INF,-1};
    forn(j,k+1) val = max(val, {dp[n+1][j],j});
    int curj = val.snd;
    vi rta(n+2);
    dforsn(i,2,n+2) {
        if (mov[i][curj] >= 10) {
            rta[i] = 1;
            rta[i-1] = mov[i][curj]-10;
            if (rta[i-1] == 2) --curj;
            --i;
            continue;
        }
        rta[i] = mov[i][curj];
        if (rta[i] == 2) --curj;
    }
    vi auxi;
    auxi.insert(auxi.begin(),rta.begin()+2,rta.end());
    fichas = auxi;
    return val.fst;
}
