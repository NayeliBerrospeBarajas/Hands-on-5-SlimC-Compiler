%option noyywrap nounput yylineno

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

int errores_lexicos = 0;

#define YY_USER_ACTION yylloc.first_line = yylloc.last_line = yylineno;
%}

%%

"#include"               { return INCLUDE; }
"#define"                { return DEFINE; }
\<[A-Za-z0-9_./]+\>      {
                            strncpy(yylval.nombre, yytext, 63);
                            yylval.nombre[63] = '\0';
                            return LIBRERIA;
                         }

"int"                    { return INT; }
"double"                 { return DOUBLE; }
"const"                  { return CONST; }
"main"                   { return MAIN; }
"return"                 { return RETURN; }
"if"                     { return IF; }
"else"                   { return ELSE; }
"while"                  { return WHILE; }

"=="                     { return EQ; }
"!="                     { return NEQ; }
"<="                     { return LE; }
">="                     { return GE; }
"&&"                     { return AND; }
"||"                     { return OR; }

[0-9]+\.[0-9]+           { yylval.dval = atof(yytext); return NUM_DOUBLE; }
[0-9]+                   { yylval.ival = atoi(yytext); return NUM_INT; }

\"([^\"\\\n]|\\.)*\"     {
                            strncpy(yylval.nombre, yytext, 63);
                            yylval.nombre[63] = '\0';
                            return CADENA;
                         }

[A-Za-z_][A-Za-z0-9_]*   {
                            if ((size_t)yyleng >= sizeof(yylval.nombre))
                                return ID_LARGO;
                            strcpy(yylval.nombre, yytext);
                            return ID;
                         }

[ \t\r\n]+               ;
"//"[^\r\n]*             ;

"/*"                     {
                            int c, prev = 0;
                            while ((c = input()) != 0 && c != EOF) {
                                if (prev == '*' && c == '/') break;
                                prev = c;
                            }
                            if (c == 0 || c == EOF) {
                                fprintf(stderr, "Error lexico en linea %d: comentario multilinea sin cerrar.\n", yylineno);
                                errores_lexicos++;
                            }
                         }

[+\-*/=<>!;(),{}]        { return (unsigned char)yytext[0]; }

.                        {
                            fprintf(stderr, "Error lexico en linea %d: caracter no reconocido '%s'.\n", yylineno, yytext);
                            errores_lexicos++;
                         }

<<EOF>>                  { yylloc.first_line = yylineno; return 0; }

%%
