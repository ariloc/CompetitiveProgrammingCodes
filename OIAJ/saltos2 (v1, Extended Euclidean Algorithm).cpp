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

/* Ver planteo de Bézout en v2.
 *
 * Luego la cuestión es cómo ver si hay solución tal que hay paridades iguales
 * entre x,y y x',y'.
 *
 * Notar que puedo sumar por A/g, restar por B/g en las componentes (o al revés, según
 * corresponda primera o segunda ecuación, pero es solución si al despejar queda la
 * igualdad) y obtener otra solución.
 *
 * Como eso saca todas las soluciones, si consigo un par de valores de x,y con el
 * algoritmo extendido de Euclides, puedo iterar un par de veces y recorrer
 * todas las combinaciones de paridades alcanzables. Le pongo 10 vueltas para que sobre
 * para contemplar por todas las 4 combinaciones de paridades, pero seguro con 4 o 5
 * iba suficiente hasta dar la vuelta.
 *
 * Luego hago lo mismo para la segunda ecuación, y chequeo intersección de combinaciones
 * de paridades.
 */

ll euclid(ll a, ll b, ll& x, ll& y){ // a*(x+k*(b/d))+b*(y-k*(a/d))=d
    if(!b){x=1;y=0;return a;}          // (for any k)
    ll d=euclid(b,a%b,x,y);
    ll t=y;y=x-(a/b)*y;x=t;
    return d;
}

int saltos(int A, int B, int X1, int Y1, int X2, int Y2) {
    if ((X2-X1)%__gcd(A,B)) return 0;
    if ((Y2-Y1)%__gcd(A,B)) return 0;
    ll x,y;
    euclid(A,B,x,y);
    x *= (X2-X1)/__gcd(A,B);
    y *= (X2-X1)/__gcd(A,B);
    ll s1 = B/__gcd(A,B), s2 = A/__gcd(A,B);
    set<ii> combs;
    forn(k,10) {
        combs.insert({abs(x%2),abs(y%2)});
        x += s1, y -= s2;
    }
    euclid(B,A,x,y);
    x *= (Y2-Y1)/__gcd(A,B);
    y *= (Y2-Y1)/__gcd(A,B);
    s1 = A/__gcd(A,B), s2 = B/__gcd(A,B);
    set<ii> combs2;
    forn(k,10) {
        combs2.insert({abs(x%2),abs(y%2)});
        x += s1, y -= s2;
    }
    for (auto &i : combs) if (combs2.count(i)) return 1;
    return 0;
}
