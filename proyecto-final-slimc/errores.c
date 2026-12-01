#include <stdio.h> // Declara printf para la llamada válida de main.
#define LIMITE 10 // Primera definición de la macro.
#define LIMITE 20 // Error semántico: LIMITE ya fue definida.
const int BASE = 5; // Constante válida cuya reasignación se prueba en main.

int calcular(int a, int b) { // Firma que se usa para probar cantidad y tipos de argumentos.
    // Los parámetros a y b solo son visibles dentro de esta función.
    int suma = a + b;
    return suma;
}

double promedio(int a, int b) { // Llamada válida a calcular y retorno double.
    return calcular(a, b) / 2.0;
}

int main() {
    // Estas declaraciones y llamadas son válidas.
    int x = 4;
    int total = calcular(x, 5);
    double media = promedio(x, BASE);
    printf("total = %d, media = %.1f\n", total, media);
    BASE = 8; // Error semántico: BASE es una constante.
    int falta = calcular(x); // Error semántico: falta el segundo argumento.
    int invisible = a; // Error semántico: a no está declarada en main.
    int incompatible = calcular(2.5, 5); // Error semántico: el primer argumento debe ser int.

    if (noDeclarada > 0) { // Error semántico: la variable de la condición no existe.
        x = 1;
    }

    while (contador < 5) { // Error semántico: contador no está declarado.
        x = x + 1;
    }
    // Casos adicionales para cubrir las tres fases exigidas en el apartado 10.
    x = 1 @ + 2; // Error léxico: @ no es un token válido en SlimC.
    x = ; // Error sintáctico: falta la expresión antes del punto y coma.
    return 0; // Permite comprobar que el análisis llega al final de main.
}
