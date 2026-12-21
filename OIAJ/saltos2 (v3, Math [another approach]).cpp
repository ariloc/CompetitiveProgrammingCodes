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

/* Última solución y no podemos más!
 *
 * Dividimos primero todo por gcd(A,B) de forma que A,B sean coprimos y gcd(A,B) = 1
 * (viene bien después).
 * Total se puede multiplicar todo por g y la solución sigue valiendo (mismos movs suman a la
 * distancia dada por el ejercicio).
 * Es lo mismo que la igualdad de antes:
 * Ax + By = c -> A/g x + B/g y = c/g
 * Por Bézout tiene que ser c divisible por g.
 * Las ecuaciones valen en ambas coords.
 *
 * Luego gcd(A,B) = 1, y puedo fácilmente en dos movimientos obtener
 * (2A,0) o (2B,0). Análogo otra coord con (0,2A), (0,2B)
 * Por ejemplo (A,B) + (A,-B) = (2A,0)
 *
 * En una coordenada, por Bézout existen u,v tales que u * 2A + v * 2B = 2*gcd(A,B) = 2
 * (el gcd ahora es 1)
 *
 * Entonces existe forma de hacer (2,0) o (0,2).
 *
 * Si las paridades de ambas coords de inicio y fin son iguales, listo, se puede.
 * Sino, observamos si podemos llegar a la combinación de paridades
 * de las de inicio y fin.
 * Como dividimos todo por g, es más bien fijarse que la distancia dividida
 * por g sea par en c/coord, y sino ver si se pueden hacer movs para cambiar la paridad.
 *
 * Hay 4 casos:
 * A,B pares -> no cambia nunca la paridad en ninguna coord, no se puede si no se podía
 * ya antes
 * A,B impares -> cambian la paridad de ambos a la vez, solo se puede si ambas paridades
 * están mal (ambos impares inicialmente)
 * A,B par/impar o al revés -> puedo corregir cualquier caso.
 * Si es impar/par o al revés, en un paso, y sino en dos.
 * Ejemplo impar/impar -> impar/par -> par/par
 */

int saltos(int A, int B, int X1, int Y1, int X2, int Y2) {
    int g = __gcd(A,B);
    if ((X2-X1)%g) return 0;
    if ((Y2-Y1)%g) return 0;
    A /= g, B /= g;
    int c1 = (X2-X1)/g, c2 = (Y2-Y1)/g;
    A = abs(A), B = abs(B), c1 = abs(c1), c2 = abs(c2);
    if (!(c1%2) && !(c2%2)) return 1; // paridad ok ambos
    if ((A%2) != (B%2)) return 1; // impar/par, par/impar
    if (!(A%2) && !(B%2)) return 0; // ambos pares
    return c1%2 && c2%2; // ambos impares
}
