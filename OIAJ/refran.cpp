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

int main() {
    FAST_IO;

    int n; cin >> n;
    forn(i,n) {
        string s; cin >> s;
        if (sz(s) == 1 || sz(s) == 3) cout << s;
        else if (sz(s)&1) {
            string a = s.substr(0,(sz(s)-3)/2);
            string b = s.substr((sz(s)-3)/2,3);
            string c = s.substr((sz(s)-3)/2+3);
            cout << c << b << a;
        }
        else {
            reverse(all(s));
            cout << s;
        }
        cout << " ."[i==n-1];
    }
    cout << '\n';

    return 0;
}
