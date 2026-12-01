/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser.y"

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

#line 157 "parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_INCLUDE = 3,                    /* INCLUDE  */
  YYSYMBOL_DEFINE = 4,                     /* DEFINE  */
  YYSYMBOL_INT = 5,                        /* INT  */
  YYSYMBOL_DOUBLE = 6,                     /* DOUBLE  */
  YYSYMBOL_CONST = 7,                      /* CONST  */
  YYSYMBOL_MAIN = 8,                       /* MAIN  */
  YYSYMBOL_RETURN = 9,                     /* RETURN  */
  YYSYMBOL_IF = 10,                        /* IF  */
  YYSYMBOL_ELSE = 11,                      /* ELSE  */
  YYSYMBOL_WHILE = 12,                     /* WHILE  */
  YYSYMBOL_ID_LARGO = 13,                  /* ID_LARGO  */
  YYSYMBOL_EQ = 14,                        /* EQ  */
  YYSYMBOL_NEQ = 15,                       /* NEQ  */
  YYSYMBOL_LE = 16,                        /* LE  */
  YYSYMBOL_GE = 17,                        /* GE  */
  YYSYMBOL_AND = 18,                       /* AND  */
  YYSYMBOL_OR = 19,                        /* OR  */
  YYSYMBOL_ID = 20,                        /* ID  */
  YYSYMBOL_LIBRERIA = 21,                  /* LIBRERIA  */
  YYSYMBOL_CADENA = 22,                    /* CADENA  */
  YYSYMBOL_NUM_INT = 23,                   /* NUM_INT  */
  YYSYMBOL_NUM_DOUBLE = 24,                /* NUM_DOUBLE  */
  YYSYMBOL_25_ = 25,                       /* '<'  */
  YYSYMBOL_26_ = 26,                       /* '>'  */
  YYSYMBOL_27_ = 27,                       /* '+'  */
  YYSYMBOL_28_ = 28,                       /* '-'  */
  YYSYMBOL_29_ = 29,                       /* '*'  */
  YYSYMBOL_30_ = 30,                       /* '/'  */
  YYSYMBOL_31_ = 31,                       /* '!'  */
  YYSYMBOL_UMINUS = 32,                    /* UMINUS  */
  YYSYMBOL_33_ = 33,                       /* '='  */
  YYSYMBOL_34_ = 34,                       /* ';'  */
  YYSYMBOL_35_ = 35,                       /* '('  */
  YYSYMBOL_36_ = 36,                       /* ')'  */
  YYSYMBOL_37_ = 37,                       /* '{'  */
  YYSYMBOL_38_ = 38,                       /* '}'  */
  YYSYMBOL_39_ = 39,                       /* ','  */
  YYSYMBOL_YYACCEPT = 40,                  /* $accept  */
  YYSYMBOL_programa = 41,                  /* programa  */
  YYSYMBOL_seccion_global = 42,            /* seccion_global  */
  YYSYMBOL_elemento_global = 43,           /* elemento_global  */
  YYSYMBOL_tipo = 44,                      /* tipo  */
  YYSYMBOL_lista_funciones = 45,           /* lista_funciones  */
  YYSYMBOL_funcion = 46,                   /* funcion  */
  YYSYMBOL_47_1 = 47,                      /* $@1  */
  YYSYMBOL_48_2 = 48,                      /* $@2  */
  YYSYMBOL_parametros = 49,                /* parametros  */
  YYSYMBOL_lista_parametros = 50,          /* lista_parametros  */
  YYSYMBOL_parametro = 51,                 /* parametro  */
  YYSYMBOL_funcion_main = 52,              /* funcion_main  */
  YYSYMBOL_53_3 = 53,                      /* $@3  */
  YYSYMBOL_lista_sentencias = 54,          /* lista_sentencias  */
  YYSYMBOL_sentencia = 55,                 /* sentencia  */
  YYSYMBOL_declaracion_local = 56,         /* declaracion_local  */
  YYSYMBOL_57_4 = 57,                      /* $@4  */
  YYSYMBOL_lista_declaradores = 58,        /* lista_declaradores  */
  YYSYMBOL_declarador = 59,                /* declarador  */
  YYSYMBOL_asignacion = 60,                /* asignacion  */
  YYSYMBOL_bloque = 61,                    /* bloque  */
  YYSYMBOL_62_5 = 62,                      /* $@5  */
  YYSYMBOL_sentencia_if = 63,              /* sentencia_if  */
  YYSYMBOL_sentencia_while = 64,           /* sentencia_while  */
  YYSYMBOL_condicion = 65,                 /* condicion  */
  YYSYMBOL_sentencia_return = 66,          /* sentencia_return  */
  YYSYMBOL_llamada_funcion = 67,           /* llamada_funcion  */
  YYSYMBOL_68_6 = 68,                      /* $@6  */
  YYSYMBOL_lista_argumentos = 69,          /* lista_argumentos  */
  YYSYMBOL_argumentos = 70,                /* argumentos  */
  YYSYMBOL_expresion = 71                  /* expresion  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   211

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  40
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  32
/* YYNRULES -- Number of rules.  */
#define YYNRULES  75
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  147

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   280


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    31,     2,     2,     2,     2,     2,     2,
      35,    36,    29,    27,    39,    28,     2,    30,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    34,
      25,    33,    26,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    37,     2,    38,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      32
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   121,   121,   125,   127,   131,   132,   133,   134,   141,
     145,   146,   150,   152,   156,   156,   156,   171,   173,   177,
     178,   182,   193,   193,   203,   205,   209,   210,   211,   212,
     213,   214,   215,   216,   220,   220,   221,   231,   232,   236,
     239,   250,   267,   267,   272,   273,   278,   283,   290,   291,
     292,   293,   294,   295,   296,   297,   298,   299,   304,   314,
     314,   319,   321,   325,   328,   335,   336,   337,   338,   348,
     349,   350,   351,   352,   353,   354
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "INCLUDE", "DEFINE",
  "INT", "DOUBLE", "CONST", "MAIN", "RETURN", "IF", "ELSE", "WHILE",
  "ID_LARGO", "EQ", "NEQ", "LE", "GE", "AND", "OR", "ID", "LIBRERIA",
  "CADENA", "NUM_INT", "NUM_DOUBLE", "'<'", "'>'", "'+'", "'-'", "'*'",
  "'/'", "'!'", "UMINUS", "'='", "';'", "'('", "')'", "'{'", "'}'", "','",
  "$accept", "programa", "seccion_global", "elemento_global", "tipo",
  "lista_funciones", "funcion", "$@1", "$@2", "parametros",
  "lista_parametros", "parametro", "funcion_main", "$@3",
  "lista_sentencias", "sentencia", "declaracion_local", "$@4",
  "lista_declaradores", "declarador", "asignacion", "bloque", "$@5",
  "sentencia_if", "sentencia_while", "condicion", "sentencia_return",
  "llamada_funcion", "$@6", "lista_argumentos", "argumentos", "expresion", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-116)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-13)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -116,     4,   204,  -116,     0,     9,    18,    43,  -116,    46,
    -116,  -116,    31,  -116,  -116,    21,    36,    45,  -116,  -116,
    -116,  -116,    38,    28,    44,   145,    37,  -116,    58,  -116,
    -116,  -116,   145,   145,  -116,    48,  -116,    43,  -116,  -116,
     154,   145,   145,   145,   145,  -116,    50,    82,    65,    67,
    -116,   145,  -116,    40,    40,  -116,  -116,  -116,  -116,  -116,
      43,    76,    74,   105,    30,    77,  -116,  -116,   145,    -9,
      43,   145,   101,   110,    12,  -116,  -116,  -116,  -116,  -116,
    -116,  -116,  -116,   113,  -116,   105,  -116,  -116,    96,    81,
      72,    72,   145,   126,  -116,    52,   116,  -116,    72,    72,
     112,   105,   125,   164,   127,   -12,  -116,  -116,   145,  -116,
     138,   154,    72,    72,    72,    72,    72,    72,    72,    72,
     121,   121,  -116,   145,  -116,   126,   172,  -116,    -2,    -2,
    -116,  -116,   161,    -5,  -116,  -116,  -116,   148,  -116,   105,
    -116,  -116,  -116,   121,    79,  -116,  -116
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     0,     1,     0,     0,     0,     0,     4,     0,
       9,     5,     0,    10,    11,     0,    10,     0,    13,     2,
       6,     7,     0,     0,     0,     0,     0,    14,    68,    67,
      65,    66,     0,     0,    69,     0,    22,    17,    59,    74,
       0,     0,     0,     0,     0,     8,     0,     0,     0,    18,
      19,    61,    75,    70,    71,    72,    73,    24,    21,    15,
       0,     0,    62,    63,     0,     0,    20,    60,     0,     0,
       0,     0,     0,     0,     0,    23,    34,    25,    26,    27,
      28,    29,    31,     0,    24,    64,    32,    33,     0,     0,
       0,     0,     0,     0,    30,     0,     0,    58,     0,     0,
       0,    47,     0,     0,    39,     0,    37,    16,     0,    56,
       0,    47,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    41,     0,    35,     0,     0,    57,    48,    49,
      52,    53,    54,    55,    50,    51,    42,    44,    46,    40,
      38,    36,    24,     0,     0,    45,    43
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
    -116,  -116,  -116,  -116,    -4,  -116,  -116,  -116,  -116,  -116,
    -116,   102,  -116,  -116,   -82,  -116,  -116,  -116,  -116,    41,
    -116,  -115,  -116,  -116,  -116,     6,  -116,   -63,  -116,  -116,
    -116,   -25
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,     8,    76,     9,    18,    37,    65,    48,
      49,    50,    19,    46,    64,    77,    78,    93,   105,   106,
      79,   137,   142,    80,    81,   100,    82,    34,    51,    61,
      62,   101
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      35,    83,    95,    15,     3,    17,   138,    39,    40,   112,
     113,   114,   115,   116,   114,   115,    53,    54,    55,    56,
     118,   119,   124,   118,   119,    86,    63,   125,   145,    87,
      11,    69,    83,    47,    10,    13,    14,    70,    12,    71,
      72,    22,    73,    85,    23,    92,    89,    38,    13,    14,
      74,    16,    14,    69,    20,    21,    47,    13,    14,    70,
     144,    71,    72,    26,    73,    24,    88,   103,    75,    43,
      44,    25,    74,    36,   111,    41,    42,    43,    44,    27,
      69,    83,    45,   126,    13,    14,    70,    57,    71,    72,
     107,    73,    28,    38,    29,    30,    31,   102,   139,    74,
      32,    59,    58,    98,   109,   110,    60,    99,    41,    42,
      43,    44,    67,    68,    84,    97,    96,   146,   128,   129,
     130,   131,   132,   133,   134,   135,   112,   113,   114,   115,
     116,   117,    41,    42,    43,    44,    90,   118,   119,   112,
     113,   114,   115,   116,   117,    91,   104,    94,   120,   108,
     118,   119,   112,   113,   114,   115,   116,   117,   136,   143,
     123,   121,    66,   118,   119,    28,   140,    29,    30,    31,
       0,     0,     0,    32,   127,   112,   113,   114,   115,     0,
      33,    41,    42,    43,    44,     0,   118,   119,     0,     0,
      52,    41,    42,    43,    44,     0,     0,     0,   122,    41,
      42,    43,    44,     0,     0,     4,   141,     5,     6,   -12,
     -12,     7
};

static const yytype_int16 yycheck[] =
{
      25,    64,    84,     7,     0,     9,   121,    32,    33,    14,
      15,    16,    17,    18,    16,    17,    41,    42,    43,    44,
      25,    26,    34,    25,    26,    34,    51,    39,   143,    38,
      21,     1,    95,    37,    34,     5,     6,     7,    20,     9,
      10,    20,    12,    68,     8,    33,    71,    35,     5,     6,
      20,     5,     6,     1,    23,    24,    60,     5,     6,     7,
     142,     9,    10,    35,    12,    20,    70,    92,    38,    29,
      30,    33,    20,    36,    99,    27,    28,    29,    30,    35,
       1,   144,    34,   108,     5,     6,     7,    37,     9,    10,
      38,    12,    20,    35,    22,    23,    24,    91,   123,    20,
      28,    36,    20,    31,    98,    99,    39,    35,    27,    28,
      29,    30,    36,    39,    37,    34,    20,    38,   112,   113,
     114,   115,   116,   117,   118,   119,    14,    15,    16,    17,
      18,    19,    27,    28,    29,    30,    35,    25,    26,    14,
      15,    16,    17,    18,    19,    35,    20,    34,    36,    33,
      25,    26,    14,    15,    16,    17,    18,    19,    37,    11,
      33,    36,    60,    25,    26,    20,   125,    22,    23,    24,
      -1,    -1,    -1,    28,    36,    14,    15,    16,    17,    -1,
      35,    27,    28,    29,    30,    -1,    25,    26,    -1,    -1,
      36,    27,    28,    29,    30,    -1,    -1,    -1,    34,    27,
      28,    29,    30,    -1,    -1,     1,    34,     3,     4,     5,
       6,     7
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    41,    42,     0,     1,     3,     4,     7,    43,    45,
      34,    21,    20,     5,     6,    44,     5,    44,    46,    52,
      23,    24,    20,     8,    20,    33,    35,    35,    20,    22,
      23,    24,    28,    35,    67,    71,    36,    47,    35,    71,
      71,    27,    28,    29,    30,    34,    53,    44,    49,    50,
      51,    68,    36,    71,    71,    71,    71,    37,    20,    36,
      39,    69,    70,    71,    54,    48,    51,    36,    39,     1,
       7,     9,    10,    12,    20,    38,    44,    55,    56,    60,
      63,    64,    66,    67,    37,    71,    34,    38,    44,    71,
      35,    35,    33,    57,    34,    54,    20,    34,    31,    35,
      65,    71,    65,    71,    20,    58,    59,    38,    33,    65,
      65,    71,    14,    15,    16,    17,    18,    19,    25,    26,
      36,    36,    34,    33,    34,    39,    71,    36,    65,    65,
      65,    65,    65,    65,    65,    65,    37,    61,    61,    71,
      59,    34,    62,    11,    54,    61,    38
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    40,    41,    42,    42,    43,    43,    43,    43,    43,
      44,    44,    45,    45,    47,    48,    46,    49,    49,    50,
      50,    51,    53,    52,    54,    54,    55,    55,    55,    55,
      55,    55,    55,    55,    57,    56,    56,    58,    58,    59,
      59,    60,    62,    61,    63,    63,    64,    65,    65,    65,
      65,    65,    65,    65,    65,    65,    65,    65,    66,    68,
      67,    69,    69,    70,    70,    71,    71,    71,    71,    71,
      71,    71,    71,    71,    71,    71
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     3,     0,     2,     2,     3,     3,     6,     2,
       1,     1,     0,     2,     0,     0,    10,     0,     1,     1,
       3,     2,     0,     8,     0,     2,     1,     1,     1,     1,
       2,     1,     2,     2,     0,     4,     6,     1,     3,     1,
       3,     4,     0,     4,     5,     7,     5,     1,     3,     3,
       3,     3,     3,     3,     3,     3,     2,     3,     3,     0,
       5,     0,     1,     1,     3,     1,     1,     1,     1,     1,
       3,     3,     3,     3,     2,     3
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 6: /* elemento_global: DEFINE ID NUM_INT  */
#line 132 "parser.y"
                         { registrar_simbolo((yyvsp[-1].nombre), TS_MACRO, TS_INT, NULL, 0, (yylsp[-1]).first_line); }
#line 1441 "parser.tab.c"
    break;

  case 7: /* elemento_global: DEFINE ID NUM_DOUBLE  */
#line 133 "parser.y"
                         { registrar_simbolo((yyvsp[-1].nombre), TS_MACRO, TS_DOUBLE, NULL, 0, (yylsp[-1]).first_line); }
#line 1447 "parser.tab.c"
    break;

  case 8: /* elemento_global: CONST tipo ID '=' expresion ';'  */
#line 134 "parser.y"
                                    {
        registrar_simbolo((yyvsp[-3].nombre), TS_CONSTANTE, (yyvsp[-4].tipo), NULL, 0, (yylsp[-3]).first_line);
        if ((yyvsp[-1].tipo) != EXPR_ERR && (yyvsp[-4].tipo) == TS_INT && (yyvsp[-1].tipo) == TS_DOUBLE) {
            fprintf(stderr, "Error semantico en linea %d: incompatibilidad de tipos al inicializar constante '%s'.\n", (yylsp[-3]).first_line, (yyvsp[-3].nombre));
            errores_semanticos++;
        }
    }
#line 1459 "parser.tab.c"
    break;

  case 9: /* elemento_global: error ';'  */
#line 141 "parser.y"
              { yyerrok; }
#line 1465 "parser.tab.c"
    break;

  case 10: /* tipo: INT  */
#line 145 "parser.y"
           { (yyval.tipo) = TS_INT; }
#line 1471 "parser.tab.c"
    break;

  case 11: /* tipo: DOUBLE  */
#line 146 "parser.y"
           { (yyval.tipo) = TS_DOUBLE; }
#line 1477 "parser.tab.c"
    break;

  case 14: /* $@1: %empty  */
#line 156 "parser.y"
                { param_count = 0; }
#line 1483 "parser.tab.c"
    break;

  case 15: /* $@2: %empty  */
#line 156 "parser.y"
                                                    {
        /* 1. Registrar la funcion en el ambito global con su firma completa */
        registrar_simbolo((yyvsp[-4].nombre), TS_FUNCION, (yyvsp[-5].tipo), param_tipos, param_count, (yylsp[-4]).first_line);
        tipo_retorno_actual = (yyvsp[-5].tipo);

        /* 2. Entrar al ambito local de la funcion y registrar sus parametros */
        ts_entrar_ambito(tabla);
        for (size_t i = 0; i < param_count; ++i) {
            registrar_simbolo(param_nombres[i], TS_PARAMETRO, param_tipos[i], NULL, 0, (yylsp[-4]).first_line);
        }
    }
#line 1499 "parser.tab.c"
    break;

  case 16: /* funcion: tipo ID '(' $@1 parametros ')' $@2 '{' lista_sentencias '}'  */
#line 166 "parser.y"
                               {
        ts_salir_ambito(tabla);
    }
#line 1507 "parser.tab.c"
    break;

  case 21: /* parametro: tipo ID  */
#line 182 "parser.y"
            {
        if (param_count < 20) {
            strcpy(param_nombres[param_count], (yyvsp[0].nombre));
            param_tipos[param_count] = (yyvsp[-1].tipo);
            param_count++;
        }
    }
#line 1519 "parser.tab.c"
    break;

  case 22: /* $@3: %empty  */
#line 193 "parser.y"
                     {
        registrar_simbolo("main", TS_FUNCION, TS_INT, NULL, 0, (yylsp[-2]).first_line);
        tipo_retorno_actual = TS_INT;
        ts_entrar_ambito(tabla);
    }
#line 1529 "parser.tab.c"
    break;

  case 23: /* funcion_main: INT MAIN '(' ')' $@3 '{' lista_sentencias '}'  */
#line 197 "parser.y"
                               {
        ts_salir_ambito(tabla);
    }
#line 1537 "parser.tab.c"
    break;

  case 32: /* sentencia: error ';'  */
#line 215 "parser.y"
              { yyerrok; }
#line 1543 "parser.tab.c"
    break;

  case 33: /* sentencia: error '}'  */
#line 216 "parser.y"
              { yyerrok; }
#line 1549 "parser.tab.c"
    break;

  case 34: /* $@4: %empty  */
#line 220 "parser.y"
         { tipo_decl_actual = (yyvsp[0].tipo); }
#line 1555 "parser.tab.c"
    break;

  case 36: /* declaracion_local: CONST tipo ID '=' expresion ';'  */
#line 221 "parser.y"
                                    {
        registrar_simbolo((yyvsp[-3].nombre), TS_CONSTANTE, (yyvsp[-4].tipo), NULL, 0, (yylsp[-3]).first_line);
        if ((yyvsp[-1].tipo) != EXPR_ERR && (yyvsp[-4].tipo) == TS_INT && (yyvsp[-1].tipo) == TS_DOUBLE) {
            fprintf(stderr, "Error semantico en linea %d: incompatibilidad de tipos en constante '%s'.\n", (yylsp[-3]).first_line, (yyvsp[-3].nombre));
            errores_semanticos++;
        }
    }
#line 1567 "parser.tab.c"
    break;

  case 39: /* declarador: ID  */
#line 236 "parser.y"
       {
        registrar_simbolo((yyvsp[0].nombre), TS_VARIABLE, tipo_decl_actual, NULL, 0, (yylsp[0]).first_line);
    }
#line 1575 "parser.tab.c"
    break;

  case 40: /* declarador: ID '=' expresion  */
#line 239 "parser.y"
                     {
        registrar_simbolo((yyvsp[-2].nombre), TS_VARIABLE, tipo_decl_actual, NULL, 0, (yylsp[-2]).first_line);
        if ((yyvsp[0].tipo) != EXPR_ERR && tipo_decl_actual == TS_INT && (yyvsp[0].tipo) == TS_DOUBLE) {
            fprintf(stderr, "Error semantico en linea %d: incompatibilidad de tipos al asignar a '%s'.\n", (yylsp[-2]).first_line, (yyvsp[-2].nombre));
            errores_semanticos++;
        }
    }
#line 1587 "parser.tab.c"
    break;

  case 41: /* asignacion: ID '=' expresion ';'  */
#line 250 "parser.y"
                         {
        const TSSimbolo *sim = ts_buscar(tabla, (yyvsp[-3].nombre));
        if (sim == NULL) {
            fprintf(stderr, "Error semantico en linea %d: variable '%s' no declarada en el ambito actual.\n", (yylsp[-3]).first_line, (yyvsp[-3].nombre));
            errores_semanticos++;
        } else if (sim->es_constante) {
            fprintf(stderr, "Error semantico en linea %d: no se puede asignar un valor a la constante '%s'.\n", (yylsp[-3]).first_line, (yyvsp[-3].nombre));
            errores_semanticos++;
        } else if ((yyvsp[-1].tipo) != EXPR_ERR && sim->tipo == TS_INT && (yyvsp[-1].tipo) == TS_DOUBLE) {
            fprintf(stderr, "Error semantico en linea %d: incompatibilidad de tipos al asignar a '%s'.\n", (yylsp[-3]).first_line, (yyvsp[-3].nombre));
            errores_semanticos++;
        }
    }
#line 1605 "parser.tab.c"
    break;

  case 42: /* $@5: %empty  */
#line 267 "parser.y"
        { ts_entrar_ambito(tabla); }
#line 1611 "parser.tab.c"
    break;

  case 43: /* bloque: '{' $@5 lista_sentencias '}'  */
#line 267 "parser.y"
                                                          { ts_salir_ambito(tabla); }
#line 1617 "parser.tab.c"
    break;

  case 47: /* condicion: expresion  */
#line 283 "parser.y"
              {
        if ((yyvsp[0].tipo) != EXPR_ERR && (yyvsp[0].tipo) != TS_INT && (yyvsp[0].tipo) != TS_DOUBLE) {
            fprintf(stderr, "Error semantico en linea %d: la condicion debe ser de tipo numerico compatible.\n", (yylsp[0]).first_line);
            errores_semanticos++;
        }
        (yyval.tipo) = TS_INT;
    }
#line 1629 "parser.tab.c"
    break;

  case 48: /* condicion: condicion EQ condicion  */
#line 290 "parser.y"
                            { (yyval.tipo) = TS_INT; }
#line 1635 "parser.tab.c"
    break;

  case 49: /* condicion: condicion NEQ condicion  */
#line 291 "parser.y"
                            { (yyval.tipo) = TS_INT; }
#line 1641 "parser.tab.c"
    break;

  case 50: /* condicion: condicion '<' condicion  */
#line 292 "parser.y"
                            { (yyval.tipo) = TS_INT; }
#line 1647 "parser.tab.c"
    break;

  case 51: /* condicion: condicion '>' condicion  */
#line 293 "parser.y"
                            { (yyval.tipo) = TS_INT; }
#line 1653 "parser.tab.c"
    break;

  case 52: /* condicion: condicion LE condicion  */
#line 294 "parser.y"
                            { (yyval.tipo) = TS_INT; }
#line 1659 "parser.tab.c"
    break;

  case 53: /* condicion: condicion GE condicion  */
#line 295 "parser.y"
                            { (yyval.tipo) = TS_INT; }
#line 1665 "parser.tab.c"
    break;

  case 54: /* condicion: condicion AND condicion  */
#line 296 "parser.y"
                            { (yyval.tipo) = TS_INT; }
#line 1671 "parser.tab.c"
    break;

  case 55: /* condicion: condicion OR condicion  */
#line 297 "parser.y"
                            { (yyval.tipo) = TS_INT; }
#line 1677 "parser.tab.c"
    break;

  case 56: /* condicion: '!' condicion  */
#line 298 "parser.y"
                            { (yyval.tipo) = TS_INT; }
#line 1683 "parser.tab.c"
    break;

  case 57: /* condicion: '(' condicion ')'  */
#line 299 "parser.y"
                            { (yyval.tipo) = (yyvsp[-1].tipo); }
#line 1689 "parser.tab.c"
    break;

  case 58: /* sentencia_return: RETURN expresion ';'  */
#line 304 "parser.y"
                         {
        if ((yyvsp[-1].tipo) != EXPR_ERR && tipo_retorno_actual == TS_INT && (yyvsp[-1].tipo) == TS_DOUBLE) {
            fprintf(stderr, "Error semantico en linea %d: tipo de retorno incompatible (se esperaba 'int', se devuelve 'double').\n", (yylsp[-2]).first_line);
            errores_semanticos++;
        }
    }
#line 1700 "parser.tab.c"
    break;

  case 59: /* $@6: %empty  */
#line 314 "parser.y"
           { args_count = 0; }
#line 1706 "parser.tab.c"
    break;

  case 60: /* llamada_funcion: ID '(' $@6 lista_argumentos ')'  */
#line 314 "parser.y"
                                                    {
        (yyval.tipo) = validar_llamada((yyvsp[-4].nombre), (yylsp[-4]).first_line);
    }
#line 1714 "parser.tab.c"
    break;

  case 63: /* argumentos: expresion  */
#line 325 "parser.y"
              {
        if (args_count < 20) args_tipos[args_count++] = (yyvsp[0].tipo);
    }
#line 1722 "parser.tab.c"
    break;

  case 64: /* argumentos: argumentos ',' expresion  */
#line 328 "parser.y"
                             {
        if (args_count < 20) args_tipos[args_count++] = (yyvsp[0].tipo);
    }
#line 1730 "parser.tab.c"
    break;

  case 65: /* expresion: NUM_INT  */
#line 335 "parser.y"
               { (yyval.tipo) = TS_INT; }
#line 1736 "parser.tab.c"
    break;

  case 66: /* expresion: NUM_DOUBLE  */
#line 336 "parser.y"
               { (yyval.tipo) = TS_DOUBLE; }
#line 1742 "parser.tab.c"
    break;

  case 67: /* expresion: CADENA  */
#line 337 "parser.y"
               { (yyval.tipo) = EXPR_STRING; }
#line 1748 "parser.tab.c"
    break;

  case 68: /* expresion: ID  */
#line 338 "parser.y"
       {
        const TSSimbolo *sim = ts_buscar(tabla, (yyvsp[0].nombre));
        if (sim == NULL) {
            fprintf(stderr, "Error semantico en linea %d: variable '%s' no declarada en el ambito actual.\n", (yylsp[0]).first_line, (yyvsp[0].nombre));
            errores_semanticos++;
            (yyval.tipo) = EXPR_ERR;
        } else {
            (yyval.tipo) = sim->tipo;
        }
    }
#line 1763 "parser.tab.c"
    break;

  case 69: /* expresion: llamada_funcion  */
#line 348 "parser.y"
                    { (yyval.tipo) = (yyvsp[0].tipo); }
#line 1769 "parser.tab.c"
    break;

  case 70: /* expresion: expresion '+' expresion  */
#line 349 "parser.y"
                            { (yyval.tipo) = ((yyvsp[-2].tipo) == TS_DOUBLE || (yyvsp[0].tipo) == TS_DOUBLE) ? TS_DOUBLE : TS_INT; }
#line 1775 "parser.tab.c"
    break;

  case 71: /* expresion: expresion '-' expresion  */
#line 350 "parser.y"
                            { (yyval.tipo) = ((yyvsp[-2].tipo) == TS_DOUBLE || (yyvsp[0].tipo) == TS_DOUBLE) ? TS_DOUBLE : TS_INT; }
#line 1781 "parser.tab.c"
    break;

  case 72: /* expresion: expresion '*' expresion  */
#line 351 "parser.y"
                            { (yyval.tipo) = ((yyvsp[-2].tipo) == TS_DOUBLE || (yyvsp[0].tipo) == TS_DOUBLE) ? TS_DOUBLE : TS_INT; }
#line 1787 "parser.tab.c"
    break;

  case 73: /* expresion: expresion '/' expresion  */
#line 352 "parser.y"
                            { (yyval.tipo) = ((yyvsp[-2].tipo) == TS_DOUBLE || (yyvsp[0].tipo) == TS_DOUBLE) ? TS_DOUBLE : TS_INT; }
#line 1793 "parser.tab.c"
    break;

  case 74: /* expresion: '-' expresion  */
#line 353 "parser.y"
                               { (yyval.tipo) = (yyvsp[0].tipo); }
#line 1799 "parser.tab.c"
    break;

  case 75: /* expresion: '(' expresion ')'  */
#line 354 "parser.y"
                      { (yyval.tipo) = (yyvsp[-1].tipo); }
#line 1805 "parser.tab.c"
    break;


#line 1809 "parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 357 "parser.y"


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
