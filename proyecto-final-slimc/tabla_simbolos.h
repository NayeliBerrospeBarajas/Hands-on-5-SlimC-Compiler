// Evita que las declaraciones se incluyan dos veces durante la compilación.
#ifndef TABLA_SIMBOLOS_H
#define TABLA_SIMBOLOS_H

// Estos encabezados aportan bool, size_t y FILE a la interfaz pública.
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

// Tipos numéricos que SlimC puede registrar en la tabla.
typedef enum { TS_INT, TS_DOUBLE } TSTipo;
// La clase indica qué representa el identificador en el programa.
typedef enum {
    TS_VARIABLE, TS_PARAMETRO, TS_FUNCION, TS_CONSTANTE, TS_MACRO
} TSClase;

// El parser usa un puntero a la tabla. Su estructura se define en el .c.
typedef struct TSTabla TSTabla;

// Información que el parser consulta para validar usos y llamadas.
typedef struct {
    const char *nombre;
    TSClase clase;
    TSTipo tipo; // Para una función, es el tipo de retorno.
    size_t ambito; // Identificador del ámbito donde se declaró el símbolo.
    size_t aridad; // Número de parámetros si el símbolo es una función.
    const TSTipo *tipos_parametros; // Tipos en el mismo orden que en la firma.
    bool es_constante; // Permite detectar intentos de reasignar constantes y macros.
} TSSimbolo;

// Resultado que recibe el parser al intentar registrar una declaración.
typedef enum { TS_OK, TS_DUPLICADO, TS_SIN_MEMORIA, TS_INVALIDO } TSResultado;

// La tabla empieza en el ámbito global (0). Crear devuelve NULL si falla.
TSTabla *ts_crear(void);
// Libera los ámbitos y los símbolos al terminar el análisis.
void ts_destruir(TSTabla *tabla);
// El parser abre un ámbito al entrar en un bloque y lo cierra al salir.
// Si falla la apertura, la tabla conserva el ámbito anterior.
bool ts_entrar_ambito(TSTabla *tabla);
void ts_salir_ambito(TSTabla *tabla);

// La tabla copia el nombre y la firma. Para otros símbolos, pasar NULL y 0.
TSResultado ts_declarar(TSTabla *tabla, const char *nombre, TSClase clase,
                        TSTipo tipo, const TSTipo *parametros, size_t aridad);

// Busca desde el ámbito actual hacia el global. El resultado sigue siendo
// válido hasta destruir la tabla. Devuelve NULL si el nombre no es visible.
const TSSimbolo *ts_buscar(const TSTabla *tabla, const char *nombre);

// Incluye los símbolos de ámbitos cerrados para el reporte final.
void ts_imprimir(const TSTabla *tabla, FILE *salida);

#endif
