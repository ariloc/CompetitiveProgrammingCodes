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

int const MAXN = 10005;

bitset<MAXN> ady[MAXN],act;

void tablero(int N, vector<int> &A, vector<int> &B) {
    forn(i,sz(A)) ady[A[i]-1][B[i]-1] = ady[B[i]-1][A[i]-1] = true;
}

int con_quien_comercio(vector<int> &controlados) {
    act.reset();
    for (auto &i : controlados) act[i-1] = true;
    act = ~act;
    int rta = -1;
    for (auto &i : controlados) {
        int cur = (act&ady[i-1])._Find_first();
        if (cur != MAXN) return cur+1;
    }
    return -1;
}
