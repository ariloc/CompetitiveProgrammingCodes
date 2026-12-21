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

/* Problemón con muchos casitos...
 * Obsevaciones clave:
 * - Tenemos dos ecuaciones, x_orig + A*x_1 + A*x_2 + B*y_1 + B*y_2 = x_dest,
 *   y por otro lado y_orig + B*x_1 - B*x_2 + A*y_1 - A*y_2 = y_dest
 *   donde los x e ys pueden tomar valores negativos.
 *   Es una forma compacta de mostrar el avance en cada coordenada de cada tipo
 *   de movimiento: los movimientos opuestos se cancelan, entonces cada variable dice
 *   la diferencia resultante, quedando negativo o positivo según cuál de los dos
 *   se hizo más.
 *
 * - La primer ecuación resulta entonces buscar x,y apropiados donde:
 *   Ax + By = x_dest - x_orig, donde x,y se pueden interpretar como
 *   x = x_1 + x_2, y = y_1 + y_2
 *   Similarmente para la segunda ecuación:
 *   B*x' + A*y' = y_dest - y_orig
 *   donde x' = x_1 - x_2, y' = y_1 - y_2
 *
 * - Notar podemos escribir x',y' en función de x,y:
 *   x' = x - 2*x_2, y' = y - 2*y_2
 *   En otras palabras, si x',y' existen, deben tener la misma paridad de x,y, resp.
 *
 * - Por Lema de Bézout, existe solución a la ecuación diofántica ax+by=c sii c es
 *   múltiplo del gcd(a,b).
 *   Por lo tanto, en ambas ecuaciones si no se cumple eso, no hay solución.
 *
 * - Queda determinar si existe una solución x,y y x',y' para ambas resp. tal que
 *   x',y' tienen la misma paridad que x,y.
 *   Para facilitar el análisis, despejamos las ecuaciones como:
 *   A/g * x + B/g * y = (x_dest - x_orig)/g
 *   B/g * x' + A/g * y' = (y_dest - y_orig)/g
 *   donde g = gcd(A,B), por lo que divide siempre exactamente (el término de la derecha
 *   debe ser múltiplo del gcd por el lema).
 *   Queremos entonces que las paridades de x',y' sean iguales a las de x,y resp.
 *
 * - Así hay dos casos: cuando el término de la derecha es impar, o cuando es par.
 *   Cuando es impar, los términos de la suma deben ser uno par y otro impar.
 *   Cuando es par, deben ser ambos pares o ambos impares.
 *   Sabiendo las paridades de A/g y B/g, podemos deducir las posibles paridades
 *   de x,y y de x',y'.
 *
 *   Queda algo así:
 *
 *   Ref: ([paridad cte primer sumando]/[paridad cte segundo sumando]
 *   -> combinaciones de paridades de los x,y o x',y' posibles)
 *
 *   SI LADO DERECHO IMPAR:
 *   p/i -> p/i, i/i
 *   i/p -> i/p, i/i
 *   i/i -> p/i, i/p
 *
 *   SI LADO DERECHO PAR:
 *   p/i -> i/p, p/p
 *   i/p -> p/i, p/p
 *   i/i -> p/p, i/i
 *
 *   [No listamos el caso p/p -> ... porque es imposible, ya que son ambos A/g, B/g, donde
 *   g = gcd(A,B), entonces si ambos fuesen pares, tienen ambos como divisor al 2,
 *   contradiciendo que g sea gcd(A,B)]
 *
 *   Notar que dados valores de x,y (x',y') se puede sumar y restar B/g,A/g resp.
 *   (A/g,B/g) resp. para obtener otra solución, porque despeja a la misma igualdad. Ejemplo:
 *   A/g (x + B/g) + B/g (y - A/g) = ...
 *   A/g * x + AB/g² + B/g * y - AB/g² = ... 
 *   A/g x + B/g * y = ...
 *
 *   Así, podemos ver para cada caso que si existe una solución de x,y (x',y') con una
 *   combinación de paridades, se puede también obtener la otra y viceversa.
 *   Por ejemplo, en el caso p/i -> p/i, i/i, si x,y son ambos impares (i/i), resulta que
 *   estamos en el caso p/i para A/g,B/g respectivamente. Entonces una próxima solución es
 *   una combinación de x,y (x',y') de la forma (i+i/i-p) -> (p/i). Y si en cambio es (p/i),
 *   se llega a otra solución (p+i/i-p) -> (i,i).
 *   Entonces, cada uno de los casos de la tabla son todas paridades que pueden
 *   tomar x,y (x',y') según las paridades de A/g,B/g para soluciones válidas de la ecuación.
 *
 * - Con esto en mente, queda ver los casos en ambas ecuaciones, y si hay intersección
 *   entre casos, se puede, y sino no, porque no hay ninguna forma de elegir soluciones
 *   en ambas ecuaciones tal que las paridades sean iguales entre x,x' y y,y' simultáneamente.
 *
 *   Notar que si el lado derecho tiene la misma paridad en ambas ecuaciones, siempre hay
 *   intersección. Es decir, todos los casos del lado derecho impar y todos los del lado
 *   derecho par tiene una intersección no nula dos a dos en c/caso.
 *   Por lo tanto, si la paridad del lado derecho es igual entre ambas ecuaciones,
 *   hay solución.
 *
 *   En caso que la paridad sea distinta, hay un solo caso sin intersección:
 *   cuando la combinación de paridades de (A/g,B/g),(B/g,A/g) es la misma.
 *   En efecto, i/p con lado derecho par no tiene intersección con i/p lado derecho
 *   impar, por ejemplo.
 *
 *   Pero notar que en la primera ecuación la combinación es (A/g,B/g), y en la otra es
 *   (B/g,A/g).
 *   Por lo tanto, si las paridades de A/g y B/g son distintas, siempre esos pares
 *   son distintos.
 *
 *   Así, el único caso donde no hay intersección, y por ende no hay solución, es el caso
 *   donde son ambas paridades de A/g y B/g impares (iguales).
 */

int saltos(int A, int B, int X1, int Y1, int X2, int Y2) {
    int g = __gcd(A,B);
    if ((X2-X1)%g) return 0;
    if ((Y2-Y1)%g) return 0;
    A /= g, B /= g;
    int c1 = (X2-X1)/g, c2 = (Y2-Y1)/g;
    if (abs(c1%2) == abs(c2%2)) return 1;
    return abs(A%2) != abs(B%2);
}
