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

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n; cin >> n;
        forn(i,n) cin >> arr[i];

        int idx = -1;
        forn(i,n) if (!arr[i]) idx = i;
        if (idx != -1) {cout << "1 " << idx+1 << '\n'; continue;}

        vector<ii> nums;
        forn(i,n) nums.pb({arr[i],i});

        sort(all(nums),[](const ii &lhs, const ii &rhs){return abs(lhs.fst) < abs(rhs.fst);});

        ii r = {-1,-1};
        forsn(i,1,n) if (nums[i].fst == -nums[i-1].fst) {r={i,i-1};break;}
        if (r.fst != -1) {
            cout << "2 " << nums[r.fst].snd+1 << ' ' << nums[r.snd].snd+1 << '\n'; 
            continue;
        }

        vector<ii> blocks;
        int l = 0;
        forsn(i,1,n) {
            if ((nums[i].fst < 0) != (nums[i-1].fst < 0)) {
                blocks.pb({l,i-1});
                l = i;
            }
        }
        blocks.pb({l,n-1});

        if (sz(blocks) < 2) {cout << "-1\n"; continue;}

        bool ok = false;
        for (auto &i : blocks) if (i.snd != i.fst) ok = true;
        if (!ok) {
            if (n <= 3) cout << "-1\n";
            else cout << "3 " << nums[0].snd+1 << ' ' << nums[2].snd+1 << ' ' << nums[3].snd+1 << '\n';
            continue;
        }

        idx = -1;
        forsn(i,1,sz(blocks)-1) if (blocks[i].snd != blocks[i].fst) idx = i;

        if (idx != -1) {
            cout << "4 " << nums[blocks[idx].fst].snd+1 << ' ' << nums[blocks[idx].snd].snd+1 << ' ' << nums[blocks[idx].fst-1].snd+1 << ' ' << nums[blocks[idx].snd+1].snd+1 << '\n';
            continue;
        }

        if (blocks[0].fst != blocks[0].snd) { // left is more than one
            cout << "3 " << nums[0].snd+1 << ' ' << nums[blocks[0].snd].snd+1 << ' ' << nums[blocks[0].snd+1].snd+1 << '\n';
            continue;
        }

        if (blocks.back().fst-1 > 0) {
            if (nums[0].fst > 0 != nums[n-1].fst > 0)
                cout << "3 " << nums[0].snd+1 << ' ' << nums[blocks.back().fst].snd+1 << ' ' << nums[blocks.back().fst-1].snd+1 << '\n';
            else if (blocks.back().fst > 3) // repito esta solu, funca!
                cout << "3 " << nums[0].snd+1 << ' ' << nums[2].snd+1 << ' ' << nums[3].snd+1 << '\n';
            else cout << "-1\n"; // -1 2 -3 -4 -5 -6, y por ejemplo -1 2 -3 4 5 6 va al primer if ya
            continue;
        }

        // -1, 2, 3, ..., n
        cout << "-1\n";
    }

    return 0;
}
