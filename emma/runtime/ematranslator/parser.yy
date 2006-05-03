/*
 * Copyright (C) 2000 Sony Corporation
 * See license.txt for License Agreement
 *
 _______________________________________________________________________
 |
 |
 |   Description:
 |	This file contains the bison rules for the Emma Parser
 |
 |   Author(s)		: Chris Marrin
 |
 _______________________________________________________________________
 */

%{

#include "FusionString.h"
#include "EmmaRaw.h"
#include "EmmaParser.h"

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
    return PARSER->scan((YYSTYPE *) lvalp);
}

%}

%union {
    Fusion::String*	string;
    double				num;
};

%type <num>			EMMA_VERSION
%type <string>		IDENTIFIER STRING derefExpr optFunctionName
%type <num>			NUMBER HEXNUMBER OCTNUMBER
%type <num>			unsignedNumber signedNumber

%token K_USE_IS_INVALID EMMA_VERSION
%token IDENTIFIER STRING NUMBER HEXNUMBER OCTNUMBER
%token K_DEF K_PROTO K_TO K_FROM K_ROUTE
%token K_FIELD K_EVENTOUT K_FUNCTION K_EXPOSE K_DO
%token K_TRUE K_FALSE K_NULL K_PRIVATE K_SHARED
%token K_ELLIPSIS

%expect 0

%pure-parser

%%

program:
		emmaStart emmaScene
    ;

emmaStart:
		EMMA_VERSION	{
							// Version support
							PARSER->setVersion($1);
							if ($1 > 1.0) {
								PARSER->logError("invalid EMMA version (must be <= 1.0)");
								YYABORT;
							}
						}
    ;

emmaScene:
		protoContentDeclarations optcomma
    ;

protoContentDeclarations:
		/* empty */
    |	protoContentDeclarations optcomma protoContentDeclaration 
    ;

nodeContentDeclarations:
		/* empty */
    |	nodeContentDeclarations optcomma nodeContentDeclaration
    ;

protoContentDeclaration:
		nodeDeclaration			{ PARSER->getTranslator()->leaveNode(false); }
	|	exposeDeclaration		{ PARSER->getTranslator()->leaveNode(true); }
    |	routeDeclaration
    |	fieldDeclaration
    |	protoDefinition
    |	functionDeclaration
    ;
    
protoDefinition:
		K_PROTO IDENTIFIER '['			{ PARSER->getTranslator()->enterProto(*($2)); delete $2; }
		protoContentDeclarations 
		optcomma ']'					{ PARSER->getTranslator()->leaveProto(); }
	|	K_PROTO IDENTIFIER STRING		{ PARSER->getTranslator()->createProto(*($2), *($3)); delete $2; delete $3; }
    ;
    
nodeContentDeclaration:
    	fieldInitialization
    ;

derefExpr:
										{ PARSER->getTranslator()->getDerefString().clear(); }
		derefExprPart					{ $$ = new Fusion::String(PARSER->getTranslator()->getDerefString()); }
	;
	
derefExprPart:
		IDENTIFIER						{ PARSER->getTranslator()->getDerefString() += *($1); delete $1; }
    |	derefExprPart '.' IDENTIFIER	{
											PARSER->getTranslator()->getDerefString() += ".";
											PARSER->getTranslator()->getDerefString() += *($3);
											delete $3;
										}
    ;

nodeDeclaration:
		derefExpr	 					{
											PARSER->getTranslator()->enterNode("", *($1), "");
											delete $1;
										}
        nodeDefinition
    |	K_DEF IDENTIFIER derefExpr	 	{
											PARSER->getTranslator()->enterNode(*($2), *($3), "");
											delete $2;
											delete $3;
										}
        nodeDefinition
    ;
    
exposeDeclaration:
		K_EXPOSE derefExpr	 			{
											PARSER->getTranslator()->enterNode("", *($2), "");
											delete $2;
										}
        nodeDefinition
	;

fieldDeclaration:
		fieldAttr K_FIELD derefExpr IDENTIFIER
							{
								PARSER->getTranslator()->enterField(*($4), *($3));
								delete $3;
								delete $4;
							}
		fieldContent		{ PARSER->getTranslator()->leaveField(); }
    |	K_EVENTOUT derefExpr IDENTIFIER  
							{
								PARSER->getTranslator()->enterField(*($3), *($2));
								delete $2;
								delete $3;
								PARSER->getTranslator()->leaveField();
							}
    ;

fieldAttr:
		/* empty */
	|	K_PRIVATE
	|	K_SHARED
	;
	
routeDeclaration:
		K_ROUTE derefExpr K_TO derefExpr
					    {
							PARSER->getTranslator()->addRoute(*($2), false, *($4));
							delete $2;
							delete $4;
					    }
	|	K_ROUTE derefExpr K_DO '{'
						{ 
							Fusion::String s;
							PARSER->scanBlock('{', '}', s);
							PARSER->getTranslator()->addRoute(*($2), true, s);
							delete $2;
						}
		'}'				{ }
    ;

fieldInitialization:
	IDENTIFIER			{
							PARSER->getTranslator()->enterField(*($1));
							delete $1;
						}
	fieldContent		{ PARSER->getTranslator()->leaveField(); }
    ;

nodeDefinition:
	'{' nodeContentDeclarations optcomma '}'

fieldContent:
		fieldValue
    |	actions
    |	';'
    |	fieldValue actions
    |	fieldValue ';'
    |	actions ';'
    |	fieldValue actions ';'
    ;
		
fieldValue:
		value
    |	numbers
    ;

actions:
		actions action
    |	action
    ;

action:
		K_DO '{'				{
									Fusion::String s;
									PARSER->scanBlock('{', '}', s);
									PARSER->getTranslator()->addDO(s);
								}
		'}'
    |	K_TO derefExpr			{
									PARSER->getTranslator()->addTO(*($2));
									delete $2;
								}
    |	K_FROM derefExpr		{
									PARSER->getTranslator()->addFROM(*($2));
									delete $2;
								}
    ;

value:
        STRING				    { PARSER->getTranslator()->appendFieldValue(*($1)); delete $1; }
    |   K_NULL				    { PARSER->getTranslator()->appendFieldValue(); }
    |	K_TRUE				    { PARSER->getTranslator()->appendFieldValue(true); }
    |	K_FALSE				    { PARSER->getTranslator()->appendFieldValue(false); }
    |	nodeDeclaration			{ PARSER->getTranslator()->leaveNode(); }
	|	derefExpr				{ PARSER->getTranslator()->appendFieldValueDeref(*($1)); delete $1; }
    |	'[' 					{ PARSER->getTranslator()->appendFieldValueBracket(true); }
		values optcomma ']'		{ PARSER->getTranslator()->appendFieldValueBracket(false); }
	|	functionDeclaration
    ;

values:
		/* empty */
    |	values optcomma valueOrNumber
    ;
    
valueOrNumber:
		value
	|	number
	;

numbers:
		number
    |	numbers number
    ;

number:
    	signedNumber			    { PARSER->getTranslator()->appendFieldValue($1); }
    |	'('							{
										Fusion::String s;
										PARSER->scanBlock('(', ')', s);
										PARSER->getTranslator()->appendFieldValueExpr(s);
									}
		')'
    ;

signedNumber:
		unsignedNumber			    { $$ = $1; }
    |	'+' unsignedNumber		    { $$ = $2; }
    |	'-' unsignedNumber		    { $$ = -$2; }
    ;
unsignedNumber:
    	NUMBER						{ $$ = $1; }
    |	HEXNUMBER					{ $$ = $1; }
    |	OCTNUMBER					{ $$ = $1; }
    ;

functionAttr:
		/* empty */
	|	K_PRIVATE
	;
	
optFunctionName:
		/* empty */					{ $$ = new Fusion::String(); }
	|	IDENTIFIER					{ $$ = $1; }
	
functionDeclaration:
		functionAttr K_FUNCTION optFunctionName
									{
										PARSER->getTranslator()->addFunction(*($3));
										delete $3;
									}
		'(' formalParameterListOpt
		')' '{'						{
										Fusion::String s;
										PARSER->scanBlock('{', '}', s);
										PARSER->getTranslator()->setFunctionScript(s);
									}
		'}'
    ;

formalParameterListOpt:
		formalParameterList
	|	formalParameterList ',' K_ELLIPSIS	{ PARSER->getTranslator()->setFunctionHasEllipsis(true); }
	|	K_ELLIPSIS							{ PARSER->getTranslator()->setFunctionHasEllipsis(true); }
    |	/* empty */
    ;

formalParameterList:
		IDENTIFIER							{ PARSER->getTranslator()->addFunctionArg(*($1)); delete $1; }
    |	formalParameterList ',' IDENTIFIER	{ PARSER->getTranslator()->addFunctionArg(*($3)); delete $3; }
    ;

optcomma:
		/* empty */
	|	','
	;
