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

int const K = 19;
int const INF = 2e9;

struct mon {
    int aur,id;
    bool doubt;
    mon(int a, int b, bool c) : aur(a), id(b), doubt(c){};
    mon(){};

    mon operator+ (const mon &o) const {
        return mon(aur+o.aur, aur > o.aur ? id : o.id, aur > o.aur ? doubt : aur < o.aur ? o.doubt : true);
    }
};

mon win[1<<K];
int N;

void precomp (vi &arr) {
    forn(i,N) win[i+N] = {arr[i],i,false};
    dforsn(i,1,N) win[i] = win[2*i]+win[2*i+1];
}

mon modif[1<<K];

bool valid (int i, int j) {
    // Do I win if i,j are swapped?
    modif[i+N] = win[j+N];
    modif[j+N] = win[i+N];
    vi rev;
    rev.pb(i+N); rev.pb(j+N);
    auto upd = [&](int idx) {
        while (idx > 1) {
            idx /= 2;
            rev.pb(idx);
            mon le = (modif[2*idx].aur != -1 ? modif[2*idx] : win[2*idx]);
            mon ri = (modif[2*idx+1].aur != -1 ? modif[2*idx+1] : win[2*idx+1]);
            modif[idx] = le + ri;
        }
    };
    upd(i+N); upd(j+N);
    bool ret = modif[1].id == 0 && !modif[1].doubt;
    for (auto &o : rev) modif[o] = {-1,-1,false};
    return ret;
}

vector<int> aura(vector<int> &A) {
    N = sz(A);
    precomp(A);
    forn(i,1<<K) modif[i] = {-1,-1,false};

    forn(i,N) if (valid(0,i)) return {1,i+1};

    int idx = N, r = 1;
    int dif = -1;
    while (idx > 1) {
        if (win[idx].id != 0 || win[idx].doubt) {
            dif = abs(win[2*idx].aur-win[2*idx+1].aur); // dif a superar
            break;
        }
        idx /= 2, r *= 2;
    }
    // idx != 1, sino hubiera valido un intercambio a sí mismo antes
    
    vector<pair<int,ii>> vals;
    forsn(k,1,r/2) { // r/2 borde der del últ rango válido de Tomás
        int cur = k+N, cdif = -1;
        while (win[cur].id != 0) {
            int act = cur;
            if (cur&1) --cur; else ++cur; // rival
            if (!win[cur].id) 
                cdif = win[cur].aur-win[act].aur;
            cur /= 2;
        }
        assert(cdif != -1);
        int lim = A[k]+cdif-1;
        vals.pb({lim,{A[k],k}});
    }

    sort(all(vals));
    ii mini = {INF,-1};
    map<int,ii> bylim;
    dforn(i,sz(vals)) {
        mini = min(mini,vals[i].snd);
        auto it = bylim.find(vals[i].fst);
        if (it == bylim.end()) bylim[vals[i].fst] = mini;
        else (*it).snd = min((*it).snd,mini);
    }

    vector<ii> rang;
    while (idx >= 1) {
        rang.pb({r/2,r-1});
        idx /= 2, r *= 2;
    }

    // suma más mi subárbol
    for (auto &j : rang) {
        forsn(k,j.fst,j.snd+1) {
            auto it = bylim.lower_bound(A[k]);
            if (it != bylim.end() && valid((*it).snd.snd,k))
                return {(*it).snd.snd+1,k+1};
        }
    }

    set<ii> nums;
    // el primer rango es el del otro
    forsn(i,rang[0].fst,rang[0].snd+1) nums.insert({A[i],i});

    // resta el subárbol del otro
    forsn(i,1,sz(rang)) {
        pair<int,ii> mini = {INF,{-1,-1}};
        forsn(k,rang[i].fst,rang[i].snd+1) {
            auto it = nums.lower_bound({A[k]+dif+1,-INF});
            if (it != nums.end())
                mini = min(mini,{(*it).fst-A[k],{k,(*it).snd}});
        }
        if (mini.snd.fst != -1 && valid(mini.snd.fst,mini.snd.snd)) return {mini.snd.fst+1,mini.snd.snd+1};
    }
    return {-1,-1};
}
