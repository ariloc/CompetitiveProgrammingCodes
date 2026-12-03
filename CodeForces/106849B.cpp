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
int const INF = 2e9;

struct pt {  // for 3D add z coordinate
	ll x,y;
    int w;
	pt(ll x, ll y, int w=-1):x(x),y(y),w(w){}
	pt(){}
    ll operator%(pt p){return x*p.y-y*p.x;}
    pt operator*(double t){return pt(x*t,y*t);}
    ll operator*(pt p){return x*p.x+y*p.y;}
    ll norm2(){return *this**this;}
    pt operator-(pt p)const{return pt(x-p.x,y-p.y);}
};

ll FT1[MAXN], FT2[MAXN];

bool byca(const pt &lhs, const pt &rhs) {
    return lhs.y*rhs.x < lhs.x*rhs.y;
}

bool byline(const pt &lhs, const pt &rhs) {
    if (lhs.y != rhs.y) return lhs.y < rhs.y;
    return lhs.x < rhs.x;
}

ll getFT(int p, ll *FT) {
    p += 2;
    ll r = 0;
    for (int i = p; i; i -= i & - i)
        r += FT[i];
    return r;
}

void setFT(int p, ll v, ll *FT) {
    p += 2;
    for (int i = p; i < MAXN; i += i & -i)
        FT[i] += v;
}

int main() {
    FAST_IO;

    int n,d; cin >> n >> d;

    vector<pt> pts,ca,ca2;

    forn(i,n) {
        int x,y,w; cin >> x >> y >> w;
        pts.pb({x,y,w});
        ca2.pb({-d+x,y,w});
    }
    ca = pts;

    sort(all(pts),byline);
    sort(all(ca),byca);
    sort(all(ca2),byca);

    ll r = 0, acc = 0;
    for (auto &i : pts) {
        int ind = upper_bound(all(ca),i,byca)-ca.begin();
        ll sum = getFT(n,FT1)-getFT(ind-1,FT1);
        r += sum * i.w;
        setFT(ind-1,i.w,FT1);
        
        pt cur = pt(-d+i.x,i.y,i.w);
        ind = lower_bound(all(ca2),cur,byca)-ca2.begin()-1;
        sum = getFT(ind,FT2);
        r += sum * i.w;
        setFT(ind+1,i.w,FT2);
    }

    cout << r << '\n';

    return 0;
}
