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

    int x,y; cin >> x >> y;

    if (!x || !y) return cout << "black\n", 0;

    int hip = x*x + y*y;
    int fi = (int)sqrt(hip);

    int inf = 0, sup = 0;
    forsn(k,-3,3) {
        int auxi = fi+k;
        if (auxi*auxi <= hip) inf = auxi;
    }
    dforsn(k,-3,3) {
        int auxi = fi+k;
        if (auxi*auxi >= hip) sup = auxi;
    }

    if (inf == sup) return cout << "black\n", 0;


    if ((x<0) == (y<0)) {
        if (inf&1) cout << "white\n";
        else cout << "black\n";
    }
    else {
        if (!(inf&1)) cout << "white\n";
        else cout << "black\n";
    }

    return 0;
}
