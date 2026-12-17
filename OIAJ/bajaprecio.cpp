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

ll const INF = 1e18;

vector<int> bajaprecio(vector<int> &A, vector<int> &B, vector<long long> &C) {
    int m = sz(A), n = sz(B);
    vector<vector<ll>> minis(n,vector<ll>(m,INF)), maxis(n,vector<ll>(m,-INF));
    minis[0][0] = maxis[0][0] = 0;
    forn(i,n) forn(j,m) {
        if (i) {
            minis[i][j] = min(minis[i][j],minis[i-1][j]+A[j]);
            maxis[i][j] = max(maxis[i][j],maxis[i-1][j]+A[j]);
        }
        if (j) {
            minis[i][j] = min(minis[i][j],minis[i][j-1]+B[i]);
            maxis[i][j] = max(maxis[i][j],maxis[i][j-1]+B[i]);
        }
    }
    ll mini = minis[n-1][m-1], maxi = maxis[n-1][m-1];
    vi rta;
    for (auto &i : C) rta.pb((i&1) == (mini&1) && i >= mini && i <= maxi);
    return rta;
}
