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

int const INF = 2e9;

string patear(int x);

ii goal = {INF,-INF};

// 0 -> single zone, 3 -> all three, 1 -> two zones, goal to left, 2 -> same, goal to right
void solve(int l, int r, int col) { 
    if (!col || r-l < 1) return;
    int pot = 1<<__lg(r-l);
    string val = patear(r-pot);
    if (r-l == 1) {
        if (val == "GOL") {
            goal.fst = min(goal.fst, r-pot);
            goal.snd = max(goal.snd, r-pot);
        }
        return;
    }
    if (val == "BARRERA")
        solve(r-pot+1,r,col);
    else if (val == "AFUERA")
        solve(l,r-pot,col);
    else {
        goal.fst = min(goal.fst, r-pot);
        goal.snd = max(goal.snd, r-pot);
        if (col == 3) {
            solve(l,r-pot,2);
            solve(r-pot+1,r,1);
        }
        else if (col == 1) {
            solve(r-pot+1,r,1);
        }
        else if (col == 2) {
            solve(l,r-pot,2);
        }
    }
}

vector<int> pelotazos(int N) {
    if (N == 1) return {1,1};
    solve(1,N+1,3);
    return {goal.fst, goal.snd};
}


// DP to discover the pattern!
/*
int const MAXN = 505;
int const INF = 1e8;

int dp[MAXN][MAXN][3];
ii P[MAXN][MAXN][3];

int solve (int l, int r, int var) {
    if (r-l < 1 || !var)
        return 0;
    if (r-l == 1)
        return -INF; // got here but more than 0, impossible!
    if (dp[l][r][var] != -1)
        return dp[l][r][var];

    pair<int,ii> rta = {INF,{-1,-1}};
    forsn(k,l,r) {
        pair<int,ii> temp = {-1,{-1,-1}};
        forn(v,var+1)
            temp = max(temp,{1+solve(l,k,v)+solve(k+1,r,var-v),{k,v}});
        rta = min(rta,temp);
    }
    dp[l][r][var] = rta.fst;
    P[l][r][var] = rta.snd;

    return rta.fst;
}

void traverse(int l, int r, int v) {
    if (r-l < 1) return;
    if (P[l][r][v].fst == -1) return;
    cout << l << ' ' << r << ' ' << v << ' ' << "cut=" << P[l][r][v].fst << endl;
    traverse(l,P[l][r][v].fst,P[l][r][v].snd);
    traverse(P[l][r][v].fst+1,r,v-P[l][r][v].snd);
}

int main() {
    FAST_IO;

    forn(i,MAXN) forn(j,MAXN) forn(k,3) P[i][j][k] = {-1,-1}, dp[i][j][k] = -1;

    int n = 102;
    solve(0,n,2);

    traverse(0,n,2);

    return 0;
}
*/
