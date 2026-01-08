/* mini.l : lex très simple */
%{
#include <stdio.h>
%}

%%
[0-9]+          { printf("NUMBER(%s)\n", yytext); }
[a-zA-Z]+       { printf("WORD(%s)\n", yytext); }
[ \t\r\n]+      { /* ignore espaces */ }
.               { printf("CHAR(%s)\n", yytext); }
%%
