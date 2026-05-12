%{
#include <string>
#include <vector>
#include <cstring>
#include "listing.h"
#include "types.h"
#include "symbols.h"
using namespace std;

int yylex();
void yyerror(const char* message);

Symbols<Types> scalars;
Symbols<Types> lists;
%}

%code requires {
    #include <vector>
    #include "types.h"
}

%union {
    char* iden;
    Types type;
    vector<Types>* typeList;
}

%token <iden> IDENTIFIER
%token <type> INTEGER_LIT HEX_LIT REAL_LIT CHAR_LIT
%token FUNCTION RETURNS BEGIN_ END IF THEN ELSIF ELSE ENDIF
%token FOLD ENDFOLD LEFT RIGHT
%token WHEN CASE ARROW LIST OF IS
%token INTEGER REAL CHARACTER
%token ADDOP MULOP REMOP EXPOP NEGOP
%token NOTOP ANDOP OROP RELOP
%token LPAREN RPAREN
%token COMMA COLON SEMICOLON

%type <type> program function variable_opt variable_list variable scalar_decl list_decl
%type <type> type body statement_list statement elsif_tail else_opt
%type <type> condition expression not_expr direction operator fold_target list_literal
%type <typeList> list_elements

%left OROP
%left ANDOP
%left RELOP
%left ADDOP
%left MULOP
%right EXPOP
%right NEGOP NOTOP

%%

program
  : function
  | program function
  ;

function
  : FUNCTION IDENTIFIER RETURNS type SEMICOLON variable_opt body
      { checkAssignment($4, $7, "Function Return"); $$ = $7; }
  ;

variable_opt
  :
  | variable_list
  ;

variable_list
  : variable
  | variable_list variable
  ;

variable
  : scalar_decl
  | list_decl
  ;

scalar_decl
  : IDENTIFIER COLON type IS expression SEMICOLON
      {
          char* idCopy = strdup($1);
          checkDuplicate(scalars, idCopy, "Scalar");
          scalars.insert(idCopy, $3);
          checkAssignment($3, $5, "Variable Initialization");
      }
  ;

list_decl
  : IDENTIFIER COLON LIST OF type IS list_literal SEMICOLON
      {
          char* idCopy = strdup($1);
          checkDuplicate(lists, idCopy, "List");
          lists.insert(idCopy, $5);
          checkListDeclaration($5, $7);
      }
  ;

type
  : INTEGER    { $$ = INT_TYPE; }
  | REAL       { $$ = REAL_TYPE; }
  | CHARACTER  { $$ = CHAR_TYPE; }
  ;

body
  : BEGIN_ statement_list END SEMICOLON
      { $$ = $2; }
  ;

statement_list
  : statement                    { $$ = $1; }
  | statement_list statement     { $$ = $2; }
  ;

statement
  : expression SEMICOLON
      { $$ = $1; }
  | WHEN condition COMMA expression COLON expression SEMICOLON
      { $$ = checkWhen($4, $6); }
  | IF condition THEN statement_list elsif_tail else_opt ENDIF SEMICOLON
      { $$ = checkIfStatement($2, $4, $5, $6); }
  | FOLD direction operator fold_target ENDFOLD SEMICOLON
      { $$ = checkFoldType($4); }
  | error SEMICOLON
      { $$ = NONE; }
  ;

elsif_tail
  :
      { $$ = NONE; }
  | elsif_tail ELSIF condition THEN statement_list
      { $$ = $5; }
  ;

else_opt
  :
      { $$ = NONE; }
  | ELSE statement_list
      { $$ = $2; }
  ;

direction
  : LEFT  { $$ = INT_TYPE; }
  | RIGHT { $$ = INT_TYPE; }
  ;

operator
  : ADDOP { $$ = INT_TYPE; }
  | MULOP { $$ = INT_TYPE; }
  ;

fold_target
  : list_literal
      { $$ = $1; }
  | IDENTIFIER
      { $$ = lists.find($1, "List"); }
  ;

list_literal
  : LPAREN list_elements RPAREN
      { $$ = checkListElements(*$2); delete $2; }
  ;

list_elements
  : expression
      { $$ = new vector<Types>(); $$->push_back($1); }
  | list_elements COMMA expression
      { $1->push_back($3); $$ = $1; }
  ;

condition
  : expression RELOP expression
      { $$ = checkRelational($1, $3); }
  ;

expression
  : IDENTIFIER
      {
          if (scalars.contains($1))
              $$ = scalars.find($1, "Scalar");
          else if (lists.contains($1))
              $$ = lists.find($1, "List");
          else {
              appendError(UNDECLARED, string("Undeclared Scalar ") + $1);
              $$ = MISMATCH;
          }
      }
  | IDENTIFIER LPAREN expression RPAREN
      { checkListSubscript($3); $$ = lists.find($1, "List"); }
  | INTEGER_LIT                       { $$ = INT_TYPE; }
  | HEX_LIT                           { $$ = INT_TYPE; }
  | REAL_LIT                          { $$ = REAL_TYPE; }
  | CHAR_LIT                          { $$ = CHAR_TYPE; }
  | LPAREN expression RPAREN          { $$ = $2; }
  | NOTOP not_expr                    { $$ = checkNot($2); }
  | expression ADDOP expression       { $$ = checkArithmetic($1, $3); }
  | expression MULOP expression       { $$ = checkArithmetic($1, $3); }
  | expression REMOP expression       { $$ = checkRemainder($1, $3); }
  | expression ANDOP expression       { $$ = checkLogical($1, $3); }
  | expression OROP expression        { $$ = checkLogical($1, $3); }
  ;

not_expr
  : expression { $$ = $1; }
  ;

%%

void yyerror(const char* message) { appendError(SYNTAX, message); }

int main() {
    firstLine();
    scalars = Symbols<Types>();
    lists = Symbols<Types>();
    yyparse();
    lastLine();
    displayErrors();
    return 0;
}
