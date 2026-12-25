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

int const MAXN = 2e5+5;
int const INF = 2e9;

int arr[MAXN];

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n; cin >> n;
        forn(i,n) cin >> arr[i];
    
        int rta = 0, mini = INF, prv = -1;
        forn(i,n) {
            if (i > mini) {prv = mini; mini = INF; ++rta;}
            int der = max(prv+1,i-arr[i]+1)+arr[i]-1;
            if (der < n) mini = min(mini,der);
        }
        if (mini != INF) ++rta;

        cout << rta << '\n';
    }
    
    return 0;
}
