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

int const MAXN = 2005;
int const JMPS = 1e9;

int arr[MAXN],mk[MAXN],arrive[MAXN];

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n; cin >> n;

        forn(i,2*n) mk[i] = arrive[i] = 0;

        forn(i,n) cin >> arr[i];
        forsn(i,n,2*n) arr[i] = arr[i-n];
        forn(i,n) {
            if (arr[i] == 1) continue;
            mk[i+2]++;
            mk[i+arr[i]+1]--;
        }
        int cnt = 0;
        forn(i,2*n) {
            cnt += mk[i];
            arrive[i%n] += cnt;
        }
        ll rec = 0;
        int rounds = 0, plu = 0;
        forn(k,2) {
            forn(i,n) {
                int come = arrive[i]+plu;
                arrive[i] = 0;
                int lim = max(1,arr[i]-come);
                int del = arr[i]-lim;
                rec += arr[i]*(ll)(arr[i]+1)/2LL - (lim)*(ll)(lim+1)/2LL;
                rounds += del;
                arr[i] = lim;
                plu = come-del;
                rec += plu;
                rounds += plu;
            }
        }
        rounds += plu;

        cout << (rec+JMPS-rounds)%n + 1 << '\n';
    }

    return 0;
}
