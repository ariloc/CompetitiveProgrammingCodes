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

int const INF = 2e9+5;
int const MAXN = 5e5+5;

#define oper min
#define NEUT INF
struct STree { // segment tree for min over integers
    vector<int> st;int n;
    STree(int n): st(4*n+5,NEUT), n(n) {}
    void upd(int k, int s, int e, int p, int v){
        if(s+1==e){st[k]=min(st[k],v);return;}
        int m=(s+e)/2;
        if(p<m)upd(2*k,s,m,p,v);
        else upd(2*k+1,m,e,p,v);
        st[k]=oper(st[2*k],st[2*k+1]);
    }
    int query(int k, int s, int e, int a, int b){
        if(s>=b||e<=a)return NEUT;
        if(s>=a&&e<=b)return st[k];
        int m=(s+e)/2;
        return oper(query(2*k,s,m,a,b),query(2*k+1,m,e,a,b));
    }
    void upd(int p, int v){upd(1,0,n,p,v);}
    int query(int a, int b){return query(1,0,n,a,b);}
}; // usage: STree rmq(n);rmq.init(x);rmq.upd(i,v);rmq.query(s,e);

ii arr[MAXN];

int main() {
    FAST_IO;

    int t; cin >> t;
    forn(_,t) {
        int n; cin >> n;
        forn(i,n) cin >> arr[i].fst >> arr[i].snd;

        vi pts;
        forn(i,n) {
            pts.pb(arr[i].fst+arr[i].snd);
            pts.pb(arr[i].fst+arr[i].snd-1);
        }

        sort(all(pts));
        pts.erase(unique(all(pts)),pts.end());

        STree rmq(sz(pts));
        int rta = -1;
        rmq.upd(lower_bound(all(pts),arr[0].fst+arr[0].snd)-pts.begin(),0);
        forsn(i,1,n) {
            int val = lower_bound(all(pts),arr[i].fst+arr[i].snd)-pts.begin();
            int mini = rmq.query(val,sz(pts));
            val = lower_bound(all(pts),arr[i].fst+arr[i].snd-1)-pts.begin();
            mini = min(mini,rmq.query(val,sz(pts))+1);
            int idx = lower_bound(all(pts),arr[i].snd+arr[i].fst)-pts.begin();
            rmq.upd(idx,mini);

            if (i == n-1) rta = mini;
        }

        cout << (rta == INF ? -1 : rta) << '\n';
    }

    return 0;
}
