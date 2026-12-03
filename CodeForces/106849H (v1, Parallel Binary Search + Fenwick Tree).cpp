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
ll const MAXH = 1e18 + 10;
ll const MAXY = 1e18 + 1e9 + 5;

ii plant[MAXN];
int FT[MAXN];

int getFT(int p) {
    p += 2;
    int r = 0;
    for (int i = p; i; i -= i & -i)
        r += FT[i];
    return r;
}

void setFT(int p, int v) {
    p += 2;
    for (int i = p; i < MAXN; i += i & -i)
        FT[i] += v;
}
    
struct quer {
    ll l,r,mid;
    int k;
    ll v;
    int id;
};

vector<quer> queries;
ll rta[MAXN];

bool bymid(const quer &lhs, const quer &rhs) {
    return lhs.mid < rhs.mid;
}

int main() {
    FAST_IO;

    int n; cin >> n;

    forn(i,n) {
        int y,h; cin >> y >> h;
        plant[i] = {y,h};
    }

    sort(plant,plant+n);

    int q; cin >> q;
    forn(i,q) {
        int k; ll v; cin >> k >> v;
        queries.pb({0,MAXY,MAXY/2LL,k,v,i});
    }

    while (!queries.empty()) {
        sort(all(queries),bymid);
        fill(FT,FT+MAXN,0);

        // compress to use log(n) instead of log(2e18) + const unordered_map
        vector<ll> auxi;
        ll off = 0;
        forn(i,n) {
            if (i) off += plant[i].fst - plant[i-1].fst;
            auxi.pb(plant[i].snd-off);
        }
        sort(all(auxi));
        auxi.erase(unique(all(auxi)),auxi.end());

        vector<quer> q2;

        int ind = 0;
        off = 0;
        for (auto &i : queries) {
            while (ind < n && plant[ind].fst <= i.mid) {
                if (ind) off += plant[ind].fst - plant[ind-1].fst;
                ll tent = plant[ind].snd-off;
                int idx = lower_bound(all(auxi),tent)-auxi.begin();
                setFT(idx,1);
                ++ind;
            }

            ll le = i.v-off-(ind ? i.mid-plant[ind-1].fst : 0);
            int idx = lower_bound(all(auxi),le)-auxi.begin()-1;
            ll cnt = getFT(MAXN-3) - getFT(idx);

            quer cur;
            if (cnt < i.k) cur = {i.mid,i.r,(i.mid+i.r)/2LL,i.k,i.v,i.id};
            else cur = {i.l,i.mid,(i.l+i.mid)/2LL,i.k,i.v,i.id};

            if (cur.r-cur.l <= 1) rta[cur.id] = cur.r;
            else q2.pb(cur);
        }

        swap(q2,queries);
    }

    forn(i,q) cout << rta[i] << '\n';

    return 0;
}
