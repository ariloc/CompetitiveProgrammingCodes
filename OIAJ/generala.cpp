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

vector<int> generala(int a, int b, int c, int d, int e) {
    vi ret;
    vi nums = {a,b,c,d,e};

    forsn(i,1,7) {
        int s = 0;
        forn(j,sz(nums)) s += (nums[j] == i)*i;
        ret.pb(s);
    }

    sort(all(nums));
    ret.pb((nums == (vi){1,2,3,4,5} || nums == (vi){2,3,4,5,6} || nums == (vi){1,3,4,5,6}) * 20);

    vi histo(6,0);
    for (auto &i : nums) histo[i-1]++;
    vi cnts;
    forn(i,6) if (histo[i]) cnts.pb(histo[i]);
    sort(all(cnts));
    ret.pb((cnts == (vi){2,3})*30);

    bool ok = false;
    forn(i,6) ok |= histo[i] >= 4;
    ret.pb(ok*40);

    ok = false;
    forn(i,6) ok |= histo[i] == 5;
    ret.pb(ok*50);

    return ret;
}
