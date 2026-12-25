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
        sort(arr,arr+n);

        set<int> ocup;
        ll rta = 0;
        forn(i,n) {
            while(ocup.count(arr[i]) && (arr[i]%(1<<__lg(arr[i])))) {
                arr[i] += (1<<__builtin_ctz(arr[i]));
                ++rta;
            }
            ocup.insert(arr[i]);
        }

        map<int,vi> cnt;
        forn(i,n) {
            int x = arr[i];
            cnt[x^(1<<__lg(x))].pb(__lg(x));
        }

        for (auto &i : cnt) {
            sort(all(i.snd));
            int idx = i.snd[0];
            forn(j,sz(i.snd)) {
                if (i.snd[j] >= idx) {idx = i.snd[j]+1;}
                else {rta += idx-i.snd[j]; ++idx;}
            }
        }

        cout << rta << '\n';
    }
    
    return 0;
}
