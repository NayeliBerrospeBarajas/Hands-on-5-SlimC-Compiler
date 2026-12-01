#include <stdio.h> // Declara printf para mostrar los resultados.
#define LIMITE 10 // Macro que fija el umbral para el total.

const int BASE = 5; // Constante global que main pasa como argumento y usa como límite del ciclo.

// Suma los dos parámetros y devuelve un entero.
int calcular(int a, int b) {
    int suma = a + b;
    return suma;
}

// Reutiliza la suma para obtener el promedio de los dos parámetros.
double promedio(int a, int b) {
    // Dividir entre 2.0 conserva la parte decimal del promedio.
    return calcular(a, b) / 2.0;
}

int main() {
    // Inicializa x y calcula el total y la media con los mismos valores.
    int x = 4;
    int total = calcular(x, BASE);
    double media = promedio(x, BASE);

    // Con estos datos, el total es 9 y se ejecuta el bloque else.
    if (total > LIMITE) {
        printf("total alto = %d\n", total);
    } else {
        printf("total = %d, media = %.1f\n", total, media);
    }

    // x pasa de 4 a 5 y la condición se vuelve falsa.
    while (x < BASE) {
        x = x + 1;
    }
    return 0; // Indica que el programa terminó correctamente.
}
