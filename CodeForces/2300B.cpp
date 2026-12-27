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
        ll n,m,l1,r1,l2,r2; cin >> n >> m >> l1 >> r1 >> l2 >> r2;

        if (l1 >= n) {
            cout << "Cat\n"; continue;
        }
        if (l2 >= m+l1) {
            cout << "Fish\n"; continue;
        }

        m += l1;

        ll a = -l1-1+l2, b = l1-l2-1;

        if (a >= 0) {cout << "Fish\n"; continue;}
        if (b >= 0) {cout << "Cat\n"; continue;}

        ll t1 = n/abs(a), t2 = m/abs(b);

        if (t1 <= t2) cout << "Cat\n";
        else cout << "Fish\n";
    }

    return 0;
}
