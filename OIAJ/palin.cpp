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

bool palin(string &a) {
    if (sz(a) <= 1) return false;
    string cpy = a;
    reverse(all(cpy));
    return a == cpy;
}

bool dpalin(string a) {
    a.pop_back();
    return palin(a);
}

bool ipalin(string &a) {
    string cpy = a.substr(1,sz(a)-1);
    return palin(cpy);
}

void identify (string &a) {
    if (palin(a)) cout << "palindromo ";
    if (dpalin(a)) cout << "d-palindromo ";
    if (ipalin(a)) cout << "i-palindromo ";
    cout << '\n';
}

bool dis(string &a) {
    return palin(a) || dpalin(a) || ipalin(a);
}

int main() {
    FAST_IO;

    string s;
    cin >> s;

    bool ok = false;
    forsn(i,1,sz(s)-1) {
        string a = s.substr(0,i);
        string b = s.substr(i,sz(s)-i);
        if (dis(a) && dis(b)) {
            cout << a << ' ';
            identify(a);
            cout << b << ' ';
            identify(b);
            ok = true;
        }
    }
    if (!ok) cout << "no se puede\n";

    return 0;
}
