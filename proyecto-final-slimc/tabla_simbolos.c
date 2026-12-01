#include "tabla_simbolos.h"

// SIZE_MAX permite comprobar límites antes de incrementar o reservar memoria.
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Cada ámbito conserva un enlace al bloque que lo contiene.
typedef struct Ambito {
    size_t id;
    struct Ambito *padre;
} Ambito;

// Cada nodo guarda una declaración en el historial de la tabla.
typedef struct Entrada {
    TSSimbolo simbolo;
    struct Entrada *siguiente;
} Entrada;

// Se guarda el ámbito activo junto con el historial para el reporte final.
struct TSTabla {
    Ambito global;
    Ambito *actual;
    size_t ultimo_id;
    Entrada *entradas;
};

// Prepara una tabla vacía y selecciona el ámbito global.
TSTabla *ts_crear(void)
{
    TSTabla *tabla = malloc(sizeof *tabla);
    if (tabla != NULL) {
        *tabla = (TSTabla){0};
        tabla->actual = &tabla->global;
    }
    return tabla;
}

// Abre un ámbito hijo y lo convierte en el ámbito actual.
bool ts_entrar_ambito(TSTabla *tabla)
{
    if (tabla->ultimo_id == SIZE_MAX) {
        return false;
    }
    Ambito *nuevo = malloc(sizeof *nuevo);
    if (nuevo == NULL) {
        return false;
    }
    // Cada bloque recibe un ID distinto, incluso si tiene la misma profundidad.
    *nuevo = (Ambito){++tabla->ultimo_id, tabla->actual};
    tabla->actual = nuevo;
    return true;
}

// Cierra el ámbito actual y vuelve al padre. El global permanece abierto.
void ts_salir_ambito(TSTabla *tabla)
{
    if (tabla->actual != &tabla->global) {
        Ambito *cerrado = tabla->actual;
        tabla->actual = cerrado->padre;
        // Sus entradas se conservan para imprimir la tabla al final.
        free(cerrado);
    }
}

// Busca una coincidencia de nombre dentro de un único ámbito.
static const TSSimbolo *buscar_en_ambito(const TSTabla *tabla,
                                        const char *nombre, size_t ambito)
{
    for (const Entrada *e = tabla->entradas; e != NULL; e = e->siguiente) {
        if (e->simbolo.ambito == ambito && strcmp(e->simbolo.nombre, nombre) == 0) {
            return &e->simbolo;
        }
    }
    return NULL;
}

// Recorre la cadena de ámbitos visibles para resolver un identificador.
const TSSimbolo *ts_buscar(const TSTabla *tabla, const char *nombre)
{
    // Una declaración local oculta a otra con el mismo nombre en un ámbito padre.
    for (const Ambito *a = tabla->actual; a != NULL; a = a->padre) {
        const TSSimbolo *simbolo = buscar_en_ambito(tabla, nombre, a->id);
        if (simbolo != NULL) {
            return simbolo;
        }
    }
    return NULL;
}

// Registra un símbolo y devuelve el resultado al parser para su diagnóstico.
TSResultado ts_declarar(TSTabla *tabla, const char *nombre, TSClase clase,
                        TSTipo tipo, const TSTipo *parametros, size_t aridad)
{
    // Valida los datos y comprueba que el tamaño de la firma sea representable.
    if (nombre == NULL || *nombre == '\0' ||
        clase < TS_VARIABLE || clase > TS_MACRO ||
        (tipo != TS_INT && tipo != TS_DOUBLE) ||
        (aridad > 0 && (clase != TS_FUNCION || parametros == NULL)) ||
        aridad > SIZE_MAX / sizeof *parametros) {
        return TS_INVALIDO;
    }

    // Solo se considera redeclaración si el nombre existe en el ámbito actual.
    size_t ambito = tabla->actual->id;
    if (buscar_en_ambito(tabla, nombre, ambito) != NULL) {
        return TS_DUPLICADO;
    }

    // Reserva todo antes de modificar la tabla. Si algo falla, libera lo reservado.
    size_t longitud = strlen(nombre) + 1;
    Entrada *entrada = malloc(sizeof *entrada);
    char *copia_nombre = malloc(longitud);
    TSTipo *firma = aridad == 0 ? NULL : malloc(aridad * sizeof *firma);
    if (entrada == NULL || copia_nombre == NULL || (aridad > 0 && firma == NULL)) {
        free(entrada);
        free(copia_nombre);
        free(firma);
        return TS_SIN_MEMORIA;
    }

    // El lexer y el parser pueden reutilizar sus buffers después de la llamada.
    memcpy(copia_nombre, nombre, longitud);
    if (aridad > 0) {
        memcpy(firma, parametros, aridad * sizeof *firma);
    }
    entrada->simbolo = (TSSimbolo){
        .nombre = copia_nombre,
        .clase = clase,
        .tipo = tipo,
        .ambito = ambito,
        .aridad = aridad,
        .tipos_parametros = firma,
        .es_constante = clase == TS_CONSTANTE || clase == TS_MACRO
    };
    // Inserta la declaración al inicio de la lista para búsquedas e impresión.
    entrada->siguiente = tabla->entradas;
    tabla->entradas = entrada;
    return TS_OK;
}

// Muestra todas las declaraciones registradas, incluso de bloques cerrados.
void ts_imprimir(const TSTabla *tabla, FILE *salida)
{
    static const char *const clases[] = {
        "variable", "parametro", "funcion", "constante", "macro"
    };

    // Primero escribe los encabezados de las columnas.
    fprintf(salida, "%-20s %-12s %-8s %-8s %-8s %s\n",
            "Nombre", "Clase", "Tipo", "Ambito", "Aridad", "Constante");
    for (const Entrada *e = tabla->entradas; e != NULL; e = e->siguiente) {
        const TSSimbolo *s = &e->simbolo;
        fprintf(salida, "%-20s %-12s %-8s %-8zu ", s->nombre,
                clases[s->clase], s->tipo == TS_INT ? "int" : "double", s->ambito);
        // La aridad solo aplica a funciones. El guion indica que no aplica.
        if (s->clase == TS_FUNCION) {
            fprintf(salida, "%-8zu ", s->aridad);
        } else {
            fprintf(salida, "%-8s ", "-");
        }
        fprintf(salida, "%s\n", s->es_constante ? "si" : "no");
    }
}

// Libera toda la memoria que pertenece a la tabla.
void ts_destruir(TSTabla *tabla)
{
    if (tabla == NULL) {
        return;
    }
    // El parser puede terminar con ámbitos abiertos si hubo un error.
    while (tabla->actual != &tabla->global) {
        ts_salir_ambito(tabla);
    }
    // Cada entrada es dueña de su copia del nombre y de la firma.
    while (tabla->entradas != NULL) {
        Entrada *entrada = tabla->entradas;
        tabla->entradas = entrada->siguiente;
        free((void *)entrada->simbolo.nombre);
        free((void *)entrada->simbolo.tipos_parametros);
        free(entrada);
    }
    free(tabla);
}
