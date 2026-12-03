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

struct rang {
    int l1,r1,l2,r2,cost;
};

string a,b;
vector<rang> ra;

void solve (int pi, int pj) {
    int fi = -1, fj = -1;
    forsn(i,pi,sz(a)) if (a[i] == 'U') {fi = i; break;}
    forsn(i,pj,sz(b)) if (b[i] == 'U') {fj = i; break;}
    if (fi == -1) return;
    int ofi = fi, ofj = fj;
    int cnt1 = 0, cnt2 = 0;
    int mov = 0;
    while (fi < sz(a) && a[fi] == 'U') ++cnt1, ++fi;
    while (fj < sz(b) && b[fj] == 'U') ++cnt2, ++fj;
    while (cnt1 != cnt2) {
        if (cnt1 < cnt2) {
            while (fi < sz(a) && a[fi] == 'D') ++fi, ++mov;
            while (fi < sz(a) && a[fi] == 'U') ++cnt1, ++fi;
        }
        else {
            while (fj < sz(b) && b[fj] == 'D') ++fj, ++mov;
            while (fj < sz(b) && b[fj] == 'U') ++cnt2, ++fj;
        }
    }
    ra.pb({ofi,fi,ofj,fj,mov});
    solve(fi,fj);
}

int main() {
    FAST_IO;

    cin >> a >> b;

    solve(0,0);

    int minant = 0;
    int rta = 0;
    forn(i,sz(ra)) {
        rang cur = ra[i];
        rta = rta + cur.cost + abs(cur.l2-cur.l1);
        if (i) rta = min(rta, minant + cur.cost);

        int tonext = (i+1 < sz(ra) ? abs(ra[i+1].l1-cur.r1) + abs(ra[i+1].l2-cur.r2) : 0);
        minant += cur.cost + tonext;
        minant = min(minant, rta + tonext);
    }

    cout << rta << '\n';

    return 0;
}
