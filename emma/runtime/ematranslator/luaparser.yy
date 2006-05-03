/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005 Manyone Foundation http://www.manyone.net
Also see acknowledgements in ***

This library is free software; you can redistribute it and/or modify it
under the terms of the GNU Lesser General Public License (LGPL) as 
published by the Free Software Foundation; either version 2.1 of the 
License, or (at your option) any later version.

This library is distributed in the hope that it will be useful, but 
WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY 
or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public 
License for more details.

You should have received a copy of the GNU Lesser General Public License 
along with this library; if not, write to the Free Software Foundation, 
Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307 USA or go to
http://www.gnu.org/copyleft/lesser.txt
-------------------------------------------------------------------------*/

/* portions of this code are taken from the project
   "Monkey: a Lua compiler for Parrot"
   (http://members.home.nl/joeijoei/parrot/index.html)
 */

%{

#ifdef WIN32
#pragma warning(disable : 4065)
#endif

#define YYDEBUG 1
#define YYERROR_VERBOSE
#define YYLEX_PARAM    parser
#define YYPARSE_PARAM  parser
#define PARSER ((Emma::Parser *) parser)
#define yyerror(msg) PARSER->logError(msg)

int
yylex(void *lvalp, void *parser)
{
    return 1/*PARSER->scan((YYSTYPE *) lvalp)*/;
}

%}

%start program

%token BREAK
%token CASE
%token CONTINUE
%token DO
%token VARARGS
%token ELSE
%token ELSEIF
%token FOR
%token FUNCTION
%token IF
%token IN
%token LITERAL
%token VAR
%token NAME
%token NIL
%token NUMBER
%token RETURN
%token SWITCH
%token UNTIL
%token WHILE
%token AND
%token MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN ADD_ASSIGN SUB_ASSIGN
%token ASL_ASSIGN ASR_ASSIGN LSR_ASSIGN AND_ASSIGN XOR_ASSIGN OR_ASSIGN

%nonassoc NONARG
%nonassoc '(' '{' LITERAL
%left OR
%left AND
%left LT GT LE GE NE EQ
%left CONC
%left PLUS '-'
%left MULTIPLY DIVIDE
%right NOT UMINUS

%expect 1

%pure-parser

%%

program:
	source_elements
	;

source_elements:
	/* Empty */
	| source_elements source_element
	;
	
source_element:
	stmt
	| function
	;

block:
	'{' stmt_list end '}'
	;

stmt_list:
    /* Empty */
  | stmt_list stmt opt_semicolon
  ;


end:
    /* Empty */
  | RETURN opt_expr_list opt_semicolon
  | BREAK opt_semicolon
  | CONTINUE opt_semicolon
  ;

opt_semicolon:
    /* Empty */
  | ';'
  ;

function:
	FUNCTION function_name '(' param_list ')' '{' source_elements '}'
	;
	
stmt:
  block
  | call %prec NONARG
  | VAR name_list initializer
  | var_list assign expr_list
  | IF '(' expr ')' stmt ELSE stmt
  | IF '(' expr ')' stmt
  | DO stmt WHILE '(' expr ')'
  | WHILE '(' expr ')' stmt
  | SWITCH '(' expr ')' case_block
  | FOR '(' opt_expr ';' opt_expr ';' opt_expr ')' stmt 
  | FOR '(' VAR name_list initializer ';' opt_expr ';' opt_expr ')' stmt 
  | FOR '(' var IN expr ')' stmt
  | FOR '(' VAR name_list initializer IN expr ')' stmt  
  | error
  ;

case_block:
  '{' case_clauses '}'
  ;
  
case_clauses:
  /* Empty */
  | case_clauses case_clause
  ;
  
case_clause:
  CASE expr ':' stmt_list
  ;
  
assign:
  '=' | MUL_ASSIGN | DIV_ASSIGN | MOD_ASSIGN | ADD_ASSIGN | SUB_ASSIGN
  | ASL_ASSIGN | ASR_ASSIGN | LSR_ASSIGN | AND_ASSIGN | XOR_ASSIGN | OR_ASSIGN
  ;
  
name_list:
    NAME
  | name_list ',' NAME
  ;

initializer:
    /* Empty */
  | '=' expr_list
  ;

param_list:
    /* Empty */
  | VARARGS
  | name_list
  | name_list ',' VARARGS
  ;

var_list:
    var
  | var_list ',' var
  ;

function_name:
    NAME dotted_key_list
    ;

dotted_key_list:
    /* Empty */ 
  | dotted_key_list '.' key
  ;

key:
    NAME
  | AND
  | BREAK
  | CONTINUE
  | DO
  | ELSE
  | ELSEIF
  | FOR
  | FUNCTION
  | IF
  | IN
  | VAR
  | NIL
  | NOT
  | OR
  | RETURN
  | UNTIL
  | WHILE
  ;

expr_list:
    expr
  | expr_list ',' expr
  ;

opt_expr_list:
    /* Empty */
  | expr_list
  ;

opt_expr:
  /* Empty */
  | expr
  ;
  
expr:
    primary %prec NONARG
  | table_cons %prec NONARG
  | var %prec NONARG
  | call %prec NONARG
  | expr AND expr
  | expr OR expr
  | expr LT expr
  | expr GT expr
  | expr LE expr
  | expr GE expr
  | expr NE expr
  | expr EQ expr
  | expr CONC expr
  | expr PLUS expr
  | expr '-' expr
  | expr MULTIPLY expr
  | expr DIVIDE expr
  | NOT expr
  | '-' expr %prec UMINUS
  | error
  ;

primary:
    NIL
  | LITERAL
  | NUMBER
  | '%' NAME
  | FUNCTION '(' param_list ')' '{' source_elements '}'
  | '(' expr ')'
  ;

var:
    NAME
  | primary index
  | var index
  | call index
  ;

index:
    '[' expr ']'
  | '.' key
  ;
  
call:
	primary args
  | var args
  | call args
  ;

args:
    '(' opt_expr_list ')'
  | LITERAL
  | table_cons
  ;

table_cons:
    '{' table_contents '}'
    ;

table_contents:
    /* Empty */
  | expr_field_list opt_semicolon_mapping_field_list
  | mapping_field_list opt_comma opt_semicolon_expr_field_list
  | ';' expr_field_list
  | ';' mapping_field_list opt_comma
  | ';'
  ;

expr_field_list:
    expr_list opt_comma
  ;

opt_semicolon_expr_field_list:
    /* Empty */
  | ';'
  | ';' expr_field_list
  ;

opt_semicolon_mapping_field_list:
    /* Empty */
  | ';'
  | ';' mapping_field_list opt_comma
  ;


mapping_field_list:
    mapping_field
  | mapping_field_list ',' mapping_field
  ;

mapping_field:
    '[' expr ']' '=' expr
  | key '=' expr
  ;

opt_comma:
    /* Empty */
  | ','
  ;

%%





