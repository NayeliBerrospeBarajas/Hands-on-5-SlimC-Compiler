%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tabla_simbolos.h"

int yylex(void);
void yyerror(const char *mensaje);
extern FILE *yyin;
extern int errores_lexicos;

static TSTabla *tabla = NULL;
static int errores_sintacticos = 0;
static int errores_semanticos = 0;

/* Tipos internos auxiliares para expresiones */
#define EXPR_ERR    ((TSTipo)-1)
#define EXPR_STRING ((TSTipo)-2)

/* Contexto semántico actual */
static TSTipo tipo_retorno_actual = TS_INT;
static TSTipo tipo_decl_actual = TS_INT;

/* Almacenamiento temporal de parámetros al declarar una función */
static char param_nombres[20][64];
static TSTipo param_tipos[20];
static size_t param_count = 0;

/* Almacenamiento temporal de argumentos al llamar a una función */
static TSTipo args_tipos[20];
static size_t args_count = 0;

/* Función auxiliar para reportar diagnósticos de ts_declarar */
static void registrar_simbolo(const char *nombre, TSClase clase, TSTipo tipo,
                              const TSTipo *params, size_t aridad, int linea) {
    TSResultado res = ts_declarar(tabla, nombre, clase, tipo, params, aridad);
    if (res == TS_DUPLICADO) {
        if (clase == TS_MACRO) {
            fprintf(stderr, "Error semantico en linea %d: macro '%s' ya definida.\n", linea, nombre);
        } else {
            fprintf(stderr, "Error semantico en linea %d: '%s' ya fue declarada en el ambito actual.\n", linea, nombre);
        }
        errores_semanticos++;
    } else if (res == TS_SIN_MEMORIA || res == TS_INVALIDO) {
        fprintf(stderr, "Error semantico en linea %d: no se pudo registrar '%s'.\n", linea, nombre);
        errores_semanticos++;
    }
}

/* Valida la llamada a una función usando TSSimbolo */
static TSTipo validar_llamada(const char *nombre, int linea) {
    /* printf es nativa de stdio.h y no se registra como usuario */
    if (strcmp(nombre, "printf") == 0) {
        return TS_INT;
    }

    const TSSimbolo *sim = ts_buscar(tabla, nombre);
    if (sim == NULL) {
        fprintf(stderr, "Error semantico en linea %d: funcion '%s' no declarada.\n", linea, nombre);
        errores_semanticos++;
        return EXPR_ERR;
    }
    if (sim->clase != TS_FUNCION) {
        fprintf(stderr, "Error semantico en linea %d: '%s' no es una funcion.\n", linea, nombre);
        errores_semanticos++;
        return EXPR_ERR;
    }
    if (args_count != sim->aridad) {
        fprintf(stderr, "Error semantico en linea %d: la funcion '%s' espera %zu argumento(s), pero recibio %zu.\n",
                linea, nombre, sim->aridad, args_count);
        errores_semanticos++;
    } else {
        for (size_t i = 0; i < args_count; ++i) {
            TSTipo esperado = sim->tipos_parametros[i];
            TSTipo recibido = args_tipos[i];
            if (recibido != EXPR_ERR && esperado == TS_INT && recibido == TS_DOUBLE) {
                fprintf(stderr, "Error semantico en linea %d: tipo incompatible en argumento %zu de '%s' (se esperaba 'int', se recibio 'double').\n",
                        linea, i + 1, nombre);
                errores_semanticos++;
            }
        }
    }
    return sim->tipo;
}
%}

%locations
%expect 1

%code requires {
    #include "tabla_simbolos.h"
}

%union {
    char nombre[64];
    int ival;
    double dval;
    TSTipo tipo;
}

%token INCLUDE DEFINE INT DOUBLE CONST MAIN RETURN IF ELSE WHILE ID_LARGO
%token EQ NEQ LE GE AND OR
%token <nombre> ID LIBRERIA CADENA
%token <ival> NUM_INT
%token <dval> NUM_DOUBLE

%type <tipo> tipo expresion condicion llamada_funcion

/* Precedencia de operadores */
%left OR
%left AND
%left EQ NEQ
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/'
%right '!' UMINUS

%%

programa:
    seccion_global lista_funciones funcion_main
;

/* Sección 6.1: Preprocesador y constantes globales */
seccion_global:
    /* vacio */
  | seccion_global elemento_global
;

elemento_global:
    INCLUDE LIBRERIA
  | DEFINE ID NUM_INT    { registrar_simbolo($2, TS_MACRO, TS_INT, NULL, 0, @2.first_line); }
  | DEFINE ID NUM_DOUBLE { registrar_simbolo($2, TS_MACRO, TS_DOUBLE, NULL, 0, @2.first_line); }
  | CONST tipo ID '=' expresion ';' {
        registrar_simbolo($3, TS_CONSTANTE, $2, NULL, 0, @3.first_line);
        if ($5 != EXPR_ERR && $2 == TS_INT && $5 == TS_DOUBLE) {
            fprintf(stderr, "Error semantico en linea %d: incompatibilidad de tipos al inicializar constante '%s'.\n", @3.first_line, $3);
            errores_semanticos++;
        }
    }
  | error ';' { yyerrok; }
;

tipo:
    INT    { $$ = TS_INT; }
  | DOUBLE { $$ = TS_DOUBLE; }
;

/* Funciones definidas por el usuario */
lista_funciones:
    /* vacio */
  | lista_funciones funcion
;

funcion:
    tipo ID '(' { param_count = 0; } parametros ')' {
        /* 1. Registrar la funcion en el ambito global con su firma completa */
        registrar_simbolo($2, TS_FUNCION, $1, param_tipos, param_count, @2.first_line);
        tipo_retorno_actual = $1;

        /* 2. Entrar al ambito local de la funcion y registrar sus parametros */
        ts_entrar_ambito(tabla);
        for (size_t i = 0; i < param_count; ++i) {
            registrar_simbolo(param_nombres[i], TS_PARAMETRO, param_tipos[i], NULL, 0, @2.first_line);
        }
    } '{' lista_sentencias '}' {
        ts_salir_ambito(tabla);
    }
;

parametros:
    /* vacio */
  | lista_parametros
;

lista_parametros:
    parametro
  | lista_parametros ',' parametro
;

parametro:
    tipo ID {
        if (param_count < 20) {
            strcpy(param_nombres[param_count], $2);
            param_tipos[param_count] = $1;
            param_count++;
        }
    }
;

/* Función principal main */
funcion_main:
    INT MAIN '(' ')' {
        registrar_simbolo("main", TS_FUNCION, TS_INT, NULL, 0, @2.first_line);
        tipo_retorno_actual = TS_INT;
        ts_entrar_ambito(tabla);
    } '{' lista_sentencias '}' {
        ts_salir_ambito(tabla);
    }
;

/* Sentencias y bloques */
lista_sentencias:
    /* vacio */
  | lista_sentencias sentencia
;

sentencia:
    declaracion_local
  | asignacion
  | sentencia_if
  | sentencia_while
  | llamada_funcion ';'
  | sentencia_return
  | error ';' { yyerrok; }
  | error '}' { yyerrok; }
;

declaracion_local:
    tipo { tipo_decl_actual = $1; } lista_declaradores ';'
  | CONST tipo ID '=' expresion ';' {
        registrar_simbolo($3, TS_CONSTANTE, $2, NULL, 0, @3.first_line);
        if ($5 != EXPR_ERR && $2 == TS_INT && $5 == TS_DOUBLE) {
            fprintf(stderr, "Error semantico en linea %d: incompatibilidad de tipos en constante '%s'.\n", @3.first_line, $3);
            errores_semanticos++;
        }
    }
;

lista_declaradores:
    declarador
  | lista_declaradores ',' declarador
;

declarador:
    ID {
        registrar_simbolo($1, TS_VARIABLE, tipo_decl_actual, NULL, 0, @1.first_line);
    }
  | ID '=' expresion {
        registrar_simbolo($1, TS_VARIABLE, tipo_decl_actual, NULL, 0, @1.first_line);
        if ($3 != EXPR_ERR && tipo_decl_actual == TS_INT && $3 == TS_DOUBLE) {
            fprintf(stderr, "Error semantico en linea %d: incompatibilidad de tipos al asignar a '%s'.\n", @1.first_line, $1);
            errores_semanticos++;
        }
    }
;

/* Sección 7.1: Protección de constantes en asignaciones */
asignacion:
    ID '=' expresion ';' {
        const TSSimbolo *sim = ts_buscar(tabla, $1);
        if (sim == NULL) {
            fprintf(stderr, "Error semantico en linea %d: variable '%s' no declarada en el ambito actual.\n", @1.first_line, $1);
            errores_semanticos++;
        } else if (sim->es_constante) {
            fprintf(stderr, "Error semantico en linea %d: no se puede asignar un valor a la constante '%s'.\n", @1.first_line, $1);
            errores_semanticos++;
        } else if ($3 != EXPR_ERR && sim->tipo == TS_INT && $3 == TS_DOUBLE) {
            fprintf(stderr, "Error semantico en linea %d: incompatibilidad de tipos al asignar a '%s'.\n", @1.first_line, $1);
            errores_semanticos++;
        }
    }
;

/* Bloque factorizado con su propio ámbito */
bloque:
    '{' { ts_entrar_ambito(tabla); } lista_sentencias '}' { ts_salir_ambito(tabla); }
;

/* Sección 6.2 y 7.2: Sentencia selectiva if / if-else */
sentencia_if:
    IF '(' condicion ')' bloque
  | IF '(' condicion ')' bloque ELSE bloque
;

/* Sección 6.3 y 7.2: Sentencia iterativa while */
sentencia_while:
    WHILE '(' condicion ')' bloque
;

/* Validación de condiciones lógicas y relacionales */
condicion:
    expresion {
        if ($1 != EXPR_ERR && $1 != TS_INT && $1 != TS_DOUBLE) {
            fprintf(stderr, "Error semantico en linea %d: la condicion debe ser de tipo numerico compatible.\n", @1.first_line);
            errores_semanticos++;
        }
        $$ = TS_INT;
    }
  | condicion EQ condicion  { $$ = TS_INT; }
  | condicion NEQ condicion { $$ = TS_INT; }
  | condicion '<' condicion { $$ = TS_INT; }
  | condicion '>' condicion { $$ = TS_INT; }
  | condicion LE condicion  { $$ = TS_INT; }
  | condicion GE condicion  { $$ = TS_INT; }
  | condicion AND condicion { $$ = TS_INT; }
  | condicion OR condicion  { $$ = TS_INT; }
  | '!' condicion           { $$ = TS_INT; }
  | '(' condicion ')'       { $$ = $2; }
;

/* Sección 7.3: Validación de tipo de retorno */
sentencia_return:
    RETURN expresion ';' {
        if ($2 != EXPR_ERR && tipo_retorno_actual == TS_INT && $2 == TS_DOUBLE) {
            fprintf(stderr, "Error semantico en linea %d: tipo de retorno incompatible (se esperaba 'int', se devuelve 'double').\n", @1.first_line);
            errores_semanticos++;
        }
    }
;

/* Llamadas a funciones */
llamada_funcion:
    ID '(' { args_count = 0; } lista_argumentos ')' {
        $$ = validar_llamada($1, @1.first_line);
    }
;

lista_argumentos:
    /* vacio */
  | argumentos
;

argumentos:
    expresion {
        if (args_count < 20) args_tipos[args_count++] = $1;
    }
  | argumentos ',' expresion {
        if (args_count < 20) args_tipos[args_count++] = $3;
    }
;

/* Expresiones aritméticas */
expresion:
    NUM_INT    { $$ = TS_INT; }
  | NUM_DOUBLE { $$ = TS_DOUBLE; }
  | CADENA     { $$ = EXPR_STRING; }
  | ID {
        const TSSimbolo *sim = ts_buscar(tabla, $1);
        if (sim == NULL) {
            fprintf(stderr, "Error semantico en linea %d: variable '%s' no declarada en el ambito actual.\n", @1.first_line, $1);
            errores_semanticos++;
            $$ = EXPR_ERR;
        } else {
            $$ = sim->tipo;
        }
    }
  | llamada_funcion { $$ = $1; }
  | expresion '+' expresion { $$ = ($1 == TS_DOUBLE || $3 == TS_DOUBLE) ? TS_DOUBLE : TS_INT; }
  | expresion '-' expresion { $$ = ($1 == TS_DOUBLE || $3 == TS_DOUBLE) ? TS_DOUBLE : TS_INT; }
  | expresion '*' expresion { $$ = ($1 == TS_DOUBLE || $3 == TS_DOUBLE) ? TS_DOUBLE : TS_INT; }
  | expresion '/' expresion { $$ = ($1 == TS_DOUBLE || $3 == TS_DOUBLE) ? TS_DOUBLE : TS_INT; }
  | '-' expresion %prec UMINUS { $$ = $2; }
  | '(' expresion ')' { $$ = $2; }
;

%%

void yyerror(const char *mensaje) {
    (void)mensaje;
    errores_sintacticos++;
    fprintf(stderr, "Error sintactico en linea %d: %s.\n", yylloc.first_line,
            yychar == ID_LARGO ? "identificador mayor de 63 caracteres" : "error de sintaxis cerca de token inesperado");
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s archivo.c\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) {
        perror(argv[1]);
        return 1;
    }

    tabla = ts_crear();
    if (!tabla) {
        fprintf(stderr, "Error fatal: no se pudo inicializar la tabla de simbolos.\n");
        fclose(yyin);
        return 1;
    }

    yyparse();
    fclose(yyin);

    /* Sección 7.4: Impresión de la Tabla de Símbolos y resumen final */
    printf("\n==================== TABLA DE SIMBOLOS ====================\n");
    ts_imprimir(tabla, stdout);
    printf("===========================================================\n");

    printf("\nResumen del analisis:\n");
    printf(" - Errores lexicos:    %d\n", errores_lexicos);
    printf(" - Errores sintacticos: %d\n", errores_sintacticos);
    printf(" - Errores semanticos: %d\n", errores_semanticos);

    ts_destruir(tabla);

    int total_errores = errores_lexicos + errores_sintacticos + errores_semanticos;
    if (total_errores == 0) {
        printf("\nResultado: ACCEPT (Programa valido)\n");
        return 0;
    } else {
        printf("\nResultado: REJECT (Se encontraron %d errores)\n", total_errores);
        return 1;
    }
}
