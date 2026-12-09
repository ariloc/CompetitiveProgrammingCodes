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

vector<ii> dep;

int main() {
    FAST_IO;

    int n; cin >> n;
    forn(i,n) {
        int s,p; cin >> s >> p;
        dep.pb({p,s});
    }

    int vol; cin >> vol;

    int sum = 0;
    forn(i,n) sum += dep[i].fst*dep[i].snd;

    if (vol > sum)
        return cout << "Rebasan: " << vol-sum << '\n', 0;

    int lvl = dep[0].fst, used = 0;
    forsn(j,1,dep[0].fst+1) {
        int acc = 0, cnt = 0;
        forn(i,n) {
            int dif = j-dep[0].fst+dep[i].fst;
            if (dif <= 0) break;
            cnt = i+1;
            acc += dep[i].snd*dif;
        }
        used = cnt;
        lvl = dep[0].fst-j;
        if (acc >= vol) break;
    }

    cout << used << '\n' << lvl << '\n';

    return 0;
}
