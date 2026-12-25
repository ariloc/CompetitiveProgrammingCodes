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

int arr[MAXN];
bitset<MAXN> done;

struct cla {
    int tim,pos;
    bool orig;

    bool operator< (const cla &o) const {
        if (tim != o.tim) return tim > o.tim;
        return orig > o.orig;
    }
};

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n; cin >> n;

        forn(i,n) done[i] = false;
        forn(i,n) cin >> arr[i];

        priority_queue<cla> Q;
        forn(i,n) Q.push({arr[i],i,true});

        bool posib = true;
        int cnt = 0;
        while (!Q.empty()) {
            auto e = Q.top(); Q.pop();

            if (done[e.pos]) continue;
            done[e.pos] = true;

            if (arr[e.pos] != e.tim) {
                posib = false;
                break;
            }

            if (e.orig) cnt++;

            if (e.pos && !done[e.pos-1]) Q.push({e.tim+1,e.pos-1,false});
            if (e.pos+1 < n && !done[e.pos+1]) Q.push({e.tim+1,e.pos+1,false});
        }

        if (posib) cout<< cnt << '\n';
        else cout << "-1\n";
    }
    
    return 0;
}
