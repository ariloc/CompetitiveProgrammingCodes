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

int const MAXN = 205;
int const MAXA = 26;

vector<string> img;
int histocol[MAXN][MAXA], historow[MAXN][MAXA];
int paicol[MAXN],pairow[MAXN];
bool cleared[MAXN][MAXN];
bitset<MAXN> pushedrow,pushedcol;
vi bancol,banrow;

struct tira {
    int id;
    bool iscol;
};

void updcolor(int i, int j, int delta) {
    int idx1 = img[i][j];
    int idx2 = img[i][j];
    if (!historow[i][idx1] && delta > 0) ++pairow[i];
    historow[i][idx1] += delta;
    if (!historow[i][idx1] && delta < 0) --pairow[i];

    if (!histocol[j][idx2] && delta > 0) ++paicol[j];
    histocol[j][idx2] += delta;
    if (!histocol[j][idx2] && delta < 0) --paicol[j];
}

vector<tira> Q[2];

bool colprio;
void addtiras(int i, int j) {
    if (pairow[i] == 1 && !pushedrow[i]) {
        tira el = {i,false};
        if (colprio) Q[0].pb(el);
        else Q[1].pb(el);
        pushedrow[i] = true;
    }
    if (paicol[j] == 1 && !pushedcol[j]) {
        tira el = {j,true};
        if (!colprio) Q[0].pb(el);
        else Q[1].pb(el);
        pushedcol[j] = true;
    }
}

struct inst {
    bool col;
    int id;
    char pai;
};

int n,m;

vector<inst> rta;
void go(int id, bool column) {
    colprio = column;

    pushedrow.reset();
    pushedcol.reset();

    forn(i,n) {
        pairow[i] = 0;
        forn(j,MAXA) historow[i][j] = 0;
    }
    forn(i,m) {
        paicol[i] = 0;
        forn(j,MAXA) histocol[i][j] = 0;
    }

    forn(i,n) forn(j,m) {
        updcolor(i,j,1);
        cleared[i][j] = false;
    }

    if (column) {
        forn(j,m) {
            bool ok = true;
            forn(i,n) if (img[i][j] != img[i][id]) { ok = false; break; }
            if (ok) bancol.pb(j);
        }
    }
    else {
        forn(i,n) {
            bool ok = true;
            forn(j,m) if (img[i][j] != img[id][j]) { ok = false; break; }
            if (ok) banrow.pb(i);
        }
    }

    dforn(i,n) {
        if (!banrow.empty() && banrow.back() == i) banrow.pop_back();
        else if (pairow[i] == 1) {
            tira el = {i,false};
            if (colprio) Q[0].pb(el);
            else Q[1].pb(el);
            pushedrow[i] = true;
        }
    }
    dforn(i,m) {
        if (!bancol.empty() && bancol.back() == i) bancol.pop_back();
        else if (paicol[i] == 1) {
            tira el = {i,true};
            if (!colprio) Q[0].pb(el);
            else Q[1].pb(el);
            pushedcol[i] = true;
        }
    }
    vector<inst> rtaaux;
    while (!Q[0].empty() || !Q[1].empty()) {
        tira e;
        if (!Q[0].empty()) { e = Q[0].back(); Q[0].pop_back(); }
        else { e = Q[1].back(); Q[1].pop_back(); }

        char pai;
        int cnt = 0;
        if (e.iscol) {
            if (column) {
                bool dif = false;
                forn(i,n) if (!cleared[i][e.id] && img[i][e.id] != img[i][id]) {dif=true;break;}
                if (!dif) continue;
            }
            forn(i,n) {
                if (cleared[i][e.id]) continue;
                ++cnt;
                pai = img[i][e.id];
                updcolor(i,e.id,-1);
                addtiras(i,e.id);
                cleared[i][e.id] = true;
            }
        }
        else {
            if (!column) {
                bool dif = false;
                forn(i,m) if (!cleared[e.id][i] && img[e.id][i] != img[id][i]) {dif = true; break;}
                if (!dif) continue;
            }
            forn(i,m) {
                if (cleared[e.id][i]) continue;
                ++cnt;
                pai = img[e.id][i];
                updcolor(e.id,i,-1);
                addtiras(e.id,i);
                cleared[e.id][i] = true;
            }
        }
        if (!cnt) continue;

        rtaaux.pb({e.iscol,e.id,pai});
    }

    if (sz(rtaaux) >= sz(rta) && !rta.empty()) return;
    
    bool good = true;
    reverse(all(rtaaux));
    vector<vi> slate(n,vi(m,-1));
    for (auto &in : rtaaux) {
        if (in.col) forn(i,n) slate[i][in.id] = in.pai;
        else forn(i,m) slate[in.id][i] = in.pai;
    }
    forn(i,n) forn(j,m) if (slate[i][j] != img[i][j]) {good=false; break;}
    if (good && (rta.empty() || sz(rtaaux) < sz(rta))) rta = rtaaux;
}

int main() {
    FAST_IO;

    cin >> n >> m;

    forn(i,n) {
        string s; cin >> s;
        img.pb(s);
    }

    forn(i,n) forn(j,m) img[i][j] -= 'a';

    forn(k,2) Q[k].reserve(2*MAXN);
    bancol.reserve(MAXN);
    banrow.reserve(MAXN);
    forn(i,m) go(i,true);
    forn(i,n) go(i,false);
   
    if (rta.empty())
        return cout << "impossible\n", 0;

    cout << sz(rta) << '\n';
    for (auto &i : rta)
        cout << (i.col ? 'x' : 'y') << "=" << i.id+1 << ' ' << (char)(i.pai+'a') << '\n';

    return 0;
}
