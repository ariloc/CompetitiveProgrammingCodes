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

int mov[4][2];

vi rec(vi &que, int rest) {
    vi r;
    // 0 left, 1 right
    forsn(i,1,sz(que)) {
        int val = mov[rest][que[i]-1];
        r.pb(val);
        if (!val) rest = (rest+3)%4;
        else rest = (rest+1)%4;
    }
    return r;
}

int go(vi &movs) {
    int pos = 0, mini = 0;
    for (auto &i : movs) {
        if (!i) --pos;
        else ++pos;
        mini = min(mini,pos);
    }
    return abs(mini);
}

vi go2(vi &cand, vi &seq, vi &que, int shi) {
    vi rta = {shi};
    if (seq[shi] != que[0]) return {};
    forn(i,sz(cand)) {
        if (cand[i]) shi++;
        else shi = --shi;
        if (shi < 0 || shi >= sz(seq)) return {};
        if (seq[shi] != que[i+1]) return {};
        rta.pb(shi);
    }
    return rta;
}

void pre() {
    mov[0][0] = 0; mov[0][1] = 1;
    mov[1][0] = 1; mov[1][1] = 0;
    mov[2][0] = 1; mov[2][1] = 0;
    mov[3][0] = 0; mov[3][1] = 1;
}

int main() {
    FAST_IO;

    pre();

    int n; cin >> n;

    cout << "2 ";
    vi seq;
    forn(i,n) {
        if (i%4 <= 1) seq.pb(2);
        else seq.pb(1);
    }
    if (seq[0] == seq.back() && seq[1] == seq[sz(seq)-2]) {
        seq.clear();
        forn(i,n) {
            if ((i+1)%4 <= 1) seq.pb(2);
            else seq.pb(1);
        }
    }
    for (auto &i : seq) cout << i << ' ';
    cout << endl;

    int q; cin >> q;
    forn(i,q) {
        int m; cin >> m;
        vi que;
        forn(i,m) {int x; cin >> x; que.pb(x);}
        vi cand1 = rec(que, que[0] == 1 ? 2 : 0);
        vi cand2 = rec(que, que[0] == 1 ? 3 : 1);

        int shi1 = go(cand1), shi2 = go(cand2);

        vi fi = go2(cand1,seq,que,shi1);
        if (fi.empty()) fi = go2(cand2,seq,que,shi2);
        for (auto &j : fi) cout << j+1 << ' ';
        cout << endl;
    }

    return 0;
}
