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

int const INF = 1e9;

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n,k; cin >> n >> k;
        string s; cin >> s;

        int maxi[2] = {-INF,-INF};

        int cnto = 0, mrta = 0;
        forn(i,sz(s)) {
            if (s[i] == 'l') {
                forn(r,2) mrta = max(mrta,maxi[r]+1);
            }
            else if (k) {
                mrta = max(mrta,maxi[1]+1);
            }

            if (s[i] == 'w') {
                int cnt = cnto+min(k,(i-cnto));
                if (cnt > 0) maxi[0] = max(maxi[0],cnt+1);
                if (k) {
                    int cnt = cnto+min(k-1,(i-cnto));
                    if (cnt > 0) maxi[1] = max(maxi[1],cnt+1);
                }
            }
            else if (k) {
                int cnt = cnto+min(k-1,(i-cnto));
                if (cnt > 0) maxi[0] = max(maxi[0],cnt+1);
                if (k >= 2) {
                    int cnt = cnto+min(k-2,(i-cnto));
                    if (cnt > 0) maxi[1] = max(maxi[1],cnt+1);
                }
            }

            cnto += s[i] == 'o';
        }

        cout << mrta << '\n';
    }

    return 0;
}
