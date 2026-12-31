// ===================================================================
// common.h
// ===================================================================
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <getopt.h>

#define COMPTIME_ERROR(errType, fmt, ...) { \
	fprintf(stderr, "%s: " fmt "\n", errType, ##__VA_ARGS__); \
	exit(EXIT_FAILURE); \
}

// ===================================================================
// argparse.h
// ===================================================================
typedef enum {
	JCC_LEX_ONLY,
	JCC_PARSE_ONLY,
	JCC_CODEGEN_ONLY,
	JCC_EMITASM_ONLY,
	JCC_FULL
} JccMode_e;

#define ONLY_EMITASM (mode == JCC_EMITASM_ONLY)
#define ONLY_LEX     (mode == JCC_LEX_ONLY)
#define ONLY_PARSE   (mode == JCC_PARSE_ONLY)
#define ONLY_CODEGEN (mode == JCC_CODEGEN_ONLY)

// ===================================================================
// lexer.h
// ===================================================================
// --- types ---
typedef enum {
	TOKEN_TYPE_CHAR,
	TOKEN_TYPE_SHORT,
	TOKEN_TYPE_INT,
	TOKEN_TYPE_LONG,
	TOKEN_TYPE_SIGNED,
	TOKEN_TYPE_UNSIGNED,
	TOKEN_TYPE_FLOAT,
	TOKEN_TYPE_DOUBLE,
	TOKEN_TYPE_VOID,
	TOKEN_OPEN_PAREN,
	TOKEN_CLOSE_PAREN,
	TOKEN_OPEN_BRACE,
	TOKEN_CLOSE_BRACE,
	TOKEN_OPEN_BRACKET,
	TOKEN_CLOSE_BRACKET,
	TOKEN_SEMICOLON,
	TOKEN_COLON,
	TOKEN_DOT,
	TOKEN_ARROW,
	TOKEN_QUESTIONMARK,
	TOKEN_COMMA,
	TOKEN_PLUS_ASSIGN,
	TOKEN_PLUS_PLUS,
	TOKEN_MINUS_ASSIGN,
	TOKEN_MINUS_MINUS,
	TOKEN_DIV_ASSIGN,
	TOKEN_MUL_ASSIGN,
	TOKEN_EQUAL,
	TOKEN_EQUAL_EQUAL,
	TOKEN_GT,
	TOKEN_GEQ,
	TOKEN_LT,
	TOKEN_LEQ,
	TOKEN_NOT_EQUAL,
	TOKEN_BITWISE_NOT_ASSIGN,
	TOKEN_LOGICAL_OR,
	TOKEN_BITWISE_OR_ASSIGN,
	TOKEN_BITWISE_OR,
	TOKEN_LOGICAL_AND,
	TOKEN_BITWISE_AND,
	TOKEN_BITWISE_AND_ASSIGN,
	TOKEN_BITWISE_XOR_ASSIGN,
	TOKEN_BITWISE_XOR,
	TOKEN_BITSHIFT_LEFT,
	TOKEN_BITSHIFT_RIGHT,
	TOKEN_MODULO,
	TOKEN_RETURN,
	TOKEN_IF,
	TOKEN_ELSE,
	TOKEN_NUM,
	TOKEN_IDENTIFIER,
	TOKEN_PLUS,
	TOKEN_MINUS,
	TOKEN_STAR,
	TOKEN_SLASH,
	TOKEN_BANG,
	TOKEN_BITWISE_NOT,
	TOKEN_STRING,
	TOKEN_CHAR,
	TOKEN_TERMINAL
} TokenType_e;

typedef struct {
	TokenType_e type;
	ssize_t len;
	int line;
	const char *start;
} Token_t;

typedef struct {
	ssize_t len;
	ssize_t cap;
	Token_t *tokens;
} TokenList_t;

typedef struct {
	int line;
	bool scanningNum;
	bool scanningFloat;
	bool scanningStringOrChar;
	const char *start;
	const char *curr;
	TokenList_t *tokens;
} Scanner_t;

// ===================================================================
// parser.h
// ===================================================================
/**
	DA GRAMMA:
	----------

		<program> ::= <function>* | <struct>* | <enum>* | <varDecl>* ;
		<function> ::= <type> <identifier> "(" <params> ")" "{" <statement> "}" ;
		<globalDecl> ::= <type> <identifier> ["=" <expression> ";"] ;
		<type> ::= "int" | "void" ;
		<identifer> ::= IDENTIFIER ;
		<params> ::= (<type> <identifier> ",")* (<type> <identifier>)? ;
		<statement> ::= returnStmt | ifStmt | varDecl | blockStmt ;
		<blockStmt> ::= (<statement>)+ ;
		<returnStmt> ::= "return" <expr> ";" ;
		<ifStmt> ::= "if" "(" <expr> ")" "{" <statement> "}" ["else" "{" <statement> "}"] ;

		<expr> ::= <comma> ;
		<comma> ::= <assign> ("," <assign>)* ;
		<assign> ::= IDENTIFIER "=" <assign> | <ternary> ;
		<ternary> ::= <logical_or> ("?" <ternary> ":" <ternary>)? ;
		<logical_or> ::= <logical_and> ("||" <logical_and>)* ;
		<logical_and> ::= <equality> ("&&" <equality>)* ;
		<equality> ::= <bitwise> (("==" | "!=") <bitwise>)* ;
		<bitwise> ::= <comparison> (("&" | "|" | "^") <comparison>)* ;
		<comparison> ::= <bitshift> ((">" | "<" | ">=" | "<=") <bitshift>)* ;
		<bitshift> ::= <term> (("<<" | ">>") <term>)* ;
		<term> ::= <factor> (("+" | "-") <factor>)* ;
		<factor> ::= <prefix> (("*" | "/" | "%") <prefix>)* ;
		<prefix> ::= ("++" | "--") (IDENTIFIER | <unary>) | <unary> ;
		<unary> ::= ("!" | "-" | "~" | "*") <unary> | <postfix> ;
		<postfix> ::= (IDENTIFIER | <call>) ("++" | "--" | "[" <expr> "]" | "." IDENTIFIER | "->" IDENTIFIER) | <call> ;
		<call> ::= <primary> ( "(" arguments? ")" ) | <primary> ;
		<primary> ::= NUMBER | STRING | CHAR | ARRAY_LITERAL | "(" <expr> ")" ;

*/

typedef enum {
	CHAR,
	UCHAR,
	SHORT,
	USHORT,
	INT,
	UINT,
	LONG,
	ULONG,
	LONGLONG,
	ULONGLONG,
	FLOAT,
	DOUBLE,
	VOID,
} CType_e;

typedef struct {
	CType_e type;
	Token_t identifier;
} Param_t;

typedef struct {
	ssize_t len;
	ssize_t cap;
	Param_t *params;
} ParamList_t;

typedef enum {
	NUMBER,
	IDENTIFIER,
	STRING,
	CHAR_LITERAL,
	ARRAY_LITERAL,
	BINOP,
	TERNOP,
	UNOP,
	INDEX_EXPR,
	MEMBER_ACCESS_EXPR,
	ASSIGNMENT,
	CALL,
	MEANINGLESS
} ExprType_e;

typedef enum {
	COMMA,
	PLUS,
	MINUS,
	MULTIPLY,
	DIVIDE,
	MODULO,
	NOT,
	BITWISE_NOT,
	LOGICAL_OR,
	LOGICAL_AND,
	EQUAL_EQUAL,
	NOT_EQUAL,
	BITWISE_AND,
	BITWISE_OR,
	BITWISE_XOR,
	GT,
	GEQ,
	LT,
	LEQ,
	BITSHIFT_LEFT,
	BITSHIFT_RIGHT,
	PRE_INCREMENT,
	POST_INCREMENT,
	PRE_DECREMENT,
	POST_DECREMENT,
	DEREFERENCE,
	INDEX,
	MEMBER_ACCESS,
	MEMBER_ACCESS_THRU_PTR
} Operator_e;

// typedef struct Expr_t Expr_t;

typedef struct {
	ExprType_e type;
	union {
		double num;
		char *str;
	} val;
} Expr_t;

typedef struct {
	Expr_t header;
	Expr_t *target;
	Expr_t *rhs;
} AssignExpr_t;

typedef struct {
	Expr_t header;
	Expr_t *L_op;
	Operator_e op;
	Expr_t *R_op;
} BinaryExpr_t;

typedef struct {
	Expr_t header;
	Expr_t *condition;
	Expr_t *thenExpr;
	Expr_t *elseExpr;
} TernaryExpr_t;

typedef struct {
	Expr_t header;
	Operator_e op;
	Expr_t *operand;
} UnaryExpr_t;

typedef struct {
	Expr_t header;
	Expr_t *ptr;
	Expr_t *offset;
} IndexExpr_t;

typedef struct {
	Expr_t header;
	Expr_t *object;
	Operator_e op;
	Token_t *identifier;
} AccessExpr_t;

typedef struct {
	Expr_t header;
	// CType  type;		// TODO: add me
	const Token_t *identifier;
} IdentifierExpr_t;

typedef enum {
	FUNC_DEF,
	RETURN,
	VAR_DECL,
	IF,
	IF_ELSE,
	EXPR,
	TERMINAL
} StmtType_e;

typedef struct Stmt_t Stmt_t;
typedef struct {
	ssize_t cap;
	ssize_t len;
	struct Stmt_t **stmts;
} StmtList_t;

struct Stmt_t {
	StmtType_e type;
};

typedef struct {
	Stmt_t stmt;
	CType_e type;
	Token_t *identifier;
	Expr_t *rhs;
} VarDeclStmt_t;

typedef struct {
	Stmt_t stmt;
	Expr_t *expr;
} ReturnStmt_t;

typedef struct {
	Stmt_t stmt;
} TerminalStmt_t;

typedef struct {
	Stmt_t stmt;
	Expr_t *ifCond;
	StmtList_t *thenStmt;
	StmtList_t *elseStmt;
} IfStmt_t;

typedef struct {
	Stmt_t stmt;
	CType_e returnType;
	Token_t name;
	ParamList_t *params;
	StmtList_t *body;
} FuncDef_t;

typedef struct {
	Stmt_t stmt;
	Expr_t *expr;
} ExprStmt_t;

typedef struct {
	unsigned scopeDepth;
	const Token_t *start;
	const Token_t *curr;
	StmtList_t *stmts;
} Parser_t;

Parser_t parser;

typedef struct ExprList_t ExprList_t;
typedef struct {
	Expr_t header;
	Expr_t *callee;
	ExprList_t *args;
} CallExpr_t;

struct ExprList_t {
	size_t len;
	size_t capacity;
	Expr_t **exprs;
};

typedef struct {
	Expr_t header;
	ExprList_t *elements;
} ArrayLiteral_t;

bool parse(void);

// ===================================================================
// prettyprint.h
// ===================================================================
void prettyPrint(void);

// ===================================================================
// codegen.h/c
// ===================================================================
typedef enum {
	X86_FUNC_DEF,
	MOV,
	RET	
} InstrType_e;

typedef struct Instr_t Instr_t;
typedef struct {
	ssize_t cap;
	ssize_t len;
	struct Instr_t **instrs;
} InstrList_t;

struct Instr_t {
	InstrType_e type;
};

typedef enum {
	IMMEDIATE,
	REGISTER
} OperandType_e;

typedef enum {
	EAX
} X86_Register_e;

typedef struct {
	X86_Register_e reg;
} X86_Register_t;

typedef struct {
	OperandType_e type;
	union {
		unsigned long long imm;
		X86_Register_t reg;
	} operand;
} X86_Operand_t;

typedef struct {
	Instr_t instr;
	FuncDef_t *CFuncDef;
	InstrList_t *instrs;
} X86_FuncDef_t;

typedef struct {
	Instr_t instr;
	// MovType_e type;  // TODO: may need to distinguish based on reg / imm widths, mem vs reg mov's, etc
	X86_Operand_t dst;
	X86_Operand_t src;
} X86_MovInstr_t;

typedef struct {
	Instr_t instr;
} X86_RetInstr_t;

typedef struct {
	const Stmt_t **curr;
	InstrList_t  *instrs;
} X86_CodeGenerator_t;

X86_CodeGenerator_t codeGenerator;

// InstrList_t *createInstrList(void) {
// 	InstrList_t *list = (InstrList_t *)malloc(sizeof(InstrList_t));
// 	if (!list) {
// 		perror(": createInstrList::malloc");
// 		exit(EXIT_FAILURE);
// 	}
// 	list->len = -1;
// 	list->cap = -1;
// 	list->instrs = NULL;
// 	return list;
// }

InstrList_t *createInstrList(void) {
	InstrList_t *list = (InstrList_t *)malloc(sizeof(InstrList_t));
	if (!list) {
		perror(": createInstrList::malloc");
		exit(EXIT_FAILURE);
	}
	list->len = -1;
	list->cap = -1;
	list->instrs = NULL;
	return list;
}

bool addInstr(InstrList_t *list, Instr_t *instr) {
	if (list->len >= list->cap) {
		ssize_t oldCap = list->cap;
		if (oldCap <= 0) {
			list->cap = 8;
			list->len = 0;
		} else {
			list->cap *= 2;
		}
		Instr_t **instrs = (Instr_t **)realloc(list->instrs, (size_t)list->cap * sizeof(Instr_t *));
		if (!instrs) {
			perror(": addStmt::realloc");
			// exit(EXIT_FAILURE);
			return false;
		}
		list->instrs = instrs;
	}
	list->instrs[list->len++] = instr;
	return true;
}

void initCodeGenerator(void) {
	codeGenerator.curr = (const Stmt_t **)parser.stmts->stmts;
	codeGenerator.instrs = createInstrList();
}

#define IF_STMT_IS_TYPE(_type) if ((*codeGenerator.curr)->type == _type)
#define IF_THIS_STMT_IS_TYPE(_typeActual, _typeExpected) if (_typeActual == _typeExpected)
#define GET_CURR_STMT() *codeGenerator.curr
bool codeGeneratorCheck(StmtType_e type) {
	IF_STMT_IS_TYPE(type) {
		return true;
	}
	return false;
}

bool codeGeneratorIsAtEnd(void) {
	return (*codeGenerator.curr)->type == TERMINAL;
}

void codeGeneratorBump(void) {
	if (!codeGeneratorIsAtEnd()) {
		codeGenerator.curr++;
	}
}

void codeGeneratorConsume(StmtType_e type) {
	if (codeGeneratorCheck(type)) {
		codeGeneratorBump();
	} else {
		COMPTIME_ERROR("CODE GEN", "Expected stmt type %d", type);
	}
}

/**
	DA X86 GRAMMA:
	--------------

	<program> ::= <function_definition> ;
	<function_definition ::= LABEL: <instruction>* ;
	<instruction> ::= MOV <operand> <operand |
					  RET
					  ;

	<operand> ::= IMMEDIATE | X86_REG ;

 */

void X86_function(void);
bool codegen(void) {
	initCodeGenerator();

	while (!codeGeneratorCheck(TERMINAL)) {
		// TODO: account for other declarators
		if (codeGeneratorCheck(FUNC_DEF)) {
			X86_function();
			codeGeneratorConsume(FUNC_DEF);
		}
	}

	return true;
}

X86_FuncDef_t *newX86FuncDef(void) {
	X86_FuncDef_t *funcDef = (X86_FuncDef_t *)malloc(sizeof(X86_FuncDef_t));
	funcDef->instr.type = X86_FUNC_DEF;
	funcDef->CFuncDef = ((FuncDef_t *)GET_CURR_STMT());
	funcDef->instrs = createInstrList();
	return funcDef;
}

X86_MovInstr_t *newX86MovInstr(FuncDef_t *cFuncDef) {
	ReturnStmt_t *retStmt;
	for (unsigned i=0; i<cFuncDef->body->len; i++) {
		if (cFuncDef->body->stmts[i]->type == RETURN) {
			retStmt = (ReturnStmt_t *)cFuncDef->body->stmts[i];
			break;
		}
		retStmt = NULL;
	}  // TODO: rethink this

	X86_MovInstr_t *movInstr = (X86_MovInstr_t *)malloc(sizeof(X86_MovInstr_t));
	movInstr->instr.type = MOV;
	movInstr->dst.type = REGISTER;
	movInstr->dst.operand.reg.reg = EAX;

	// TODO: Expand as we move beyond only returning int's
	if (!retStmt) {
		movInstr->src.operand.imm = 0;
	} else {
		movInstr->src.operand.imm = (unsigned long long)(retStmt->expr->val.num);
	}
	return movInstr;
}

X86_RetInstr_t *newX86RetInstr(void) {
	X86_RetInstr_t *retInstr = (X86_RetInstr_t *)malloc(sizeof(X86_RetInstr_t));
	retInstr->instr.type = RET;
	return retInstr;
}

void X86_function(void) {
	X86_FuncDef_t *funcDef = newX86FuncDef();
	for (unsigned i=0; i<funcDef->CFuncDef->body->len; ++i) {
		IF_THIS_STMT_IS_TYPE(funcDef->CFuncDef->body->stmts[i]->type, RETURN) {
			//  mov eax, <retVal>
			//  ret
			X86_MovInstr_t *movInstr = newX86MovInstr(funcDef->CFuncDef);
			addInstr(funcDef->instrs, (Instr_t *)movInstr);
			X86_RetInstr_t *retInstr = newX86RetInstr();
			addInstr(funcDef->instrs, (Instr_t *)retInstr);
		}
	}
	addInstr(codeGenerator.instrs, (Instr_t *)funcDef);
}

// ===================================================================
// common.c
// ===================================================================
size_t srcLen;

// ===================================================================
// argparse.c
// ===================================================================
JccMode_e mode = JCC_FULL;
bool retainPreProcessedSource = false;

void usage(void) {
	printf("usage: jcc <source>.c [--lex] [--parse] [--codegen]\n");
}

// ===================================================================
// lexer.c
// ===================================================================
const char *tok2str[] = {
    [TOKEN_TYPE_CHAR] = "TOKEN_TYPE_CHAR",
    [TOKEN_TYPE_SHORT] = "TOKEN_TYPE_SHORT",
    [TOKEN_TYPE_INT] = "TOKEN_TYPE_INT",
    [TOKEN_TYPE_LONG] = "TOKEN_TYPE_LONG",
    [TOKEN_TYPE_SIGNED] = "TOKEN_TYPE_SIGNED",
    [TOKEN_TYPE_UNSIGNED] = "TOKEN_TYPE_UNSIGNED",
    [TOKEN_TYPE_FLOAT] = "TOKEN_TYPE_FLOAT",
    [TOKEN_TYPE_DOUBLE] = "TOKEN_TYPE_DOUBLE",
    [TOKEN_TYPE_VOID] = "TOKEN_TYPE_VOID",
    [TOKEN_OPEN_PAREN] = "TOKEN_OPEN_PAREN",
    [TOKEN_CLOSE_PAREN] = "TOKEN_CLOSE_PAREN",
    [TOKEN_OPEN_BRACE] = "TOKEN_OPEN_BRACE",
    [TOKEN_CLOSE_BRACE] = "TOKEN_CLOSE_BRACE",
    [TOKEN_OPEN_BRACKET] = "TOKEN_OPEN_BRACKET",
    [TOKEN_CLOSE_BRACKET] = "TOKEN_CLOSE_BRACKET",
    [TOKEN_SEMICOLON] = "TOKEN_SEMICOLON",
    [TOKEN_COLON] = "TOKEN_COLON",
    [TOKEN_DOT] = "TOKEN_DOT",
    [TOKEN_ARROW] = "TOKEN_ARROW",
    [TOKEN_QUESTIONMARK] = "TOKEN_QUESTIONMARK",
    [TOKEN_COMMA] = "TOKEN_COMMA",
    [TOKEN_PLUS_ASSIGN] = "TOKEN_PLUS_ASSIGN",
    [TOKEN_PLUS_PLUS] = "TOKEN_PLUS_PLUS",
    [TOKEN_MINUS_ASSIGN] = "TOKEN_MINUS_ASSIGN",
    [TOKEN_MINUS_MINUS] = "TOKEN_MINUS_MINUS",
    [TOKEN_DIV_ASSIGN] = "TOKEN_DIV_ASSIGN",
    [TOKEN_MUL_ASSIGN] = "TOKEN_MUL_ASSIGN",
    [TOKEN_EQUAL] = "TOKEN_EQUAL",
    [TOKEN_EQUAL_EQUAL] = "TOKEN_EQUAL_EQUAL",
    [TOKEN_GT] = "TOKEN_GT",
    [TOKEN_GEQ] = "TOKEN_GEQ",
    [TOKEN_LT] = "TOKEN_LT",
    [TOKEN_LEQ] = "TOKEN_LEQ",
    [TOKEN_NOT_EQUAL] = "TOKEN_NOT_EQUAL",
    [TOKEN_BITWISE_NOT_ASSIGN] = "TOKEN_BITWISE_NOT_ASSIGN",
    [TOKEN_LOGICAL_OR] = "TOKEN_LOGICAL_OR",
    [TOKEN_BITWISE_OR_ASSIGN] = "TOKEN_BITWISE_OR_ASSIGN",
    [TOKEN_BITWISE_OR] = "TOKEN_BITWISE_OR",
    [TOKEN_LOGICAL_AND] = "TOKEN_LOGICAL_AND",
    [TOKEN_BITWISE_AND] = "TOKEN_BITWISE_AND",
    [TOKEN_BITWISE_AND_ASSIGN] = "TOKEN_BITWISE_AND_ASSIGN",
    [TOKEN_BITWISE_XOR_ASSIGN] = "TOKEN_BITWISE_XOR_ASSIGN",
    [TOKEN_BITWISE_XOR] = "TOKEN_BITWISE_XOR",
    [TOKEN_BITSHIFT_LEFT] = "TOKEN_BITSHIFT_LEFT",
    [TOKEN_BITSHIFT_RIGHT] = "TOKEN_BITSHIFT_RIGHT",
    [TOKEN_MODULO] = "TOKEN_MODULO",
    [TOKEN_RETURN] = "TOKEN_RETURN",
    [TOKEN_IF] = "TOKEN_IF",
    [TOKEN_ELSE] = "TOKEN_ELSE",
    [TOKEN_NUM] = "TOKEN_NUM",
    [TOKEN_IDENTIFIER] = "TOKEN_IDENTIFIER",
    [TOKEN_PLUS] = "TOKEN_PLUS",
    [TOKEN_MINUS] = "TOKEN_MINUS",
    [TOKEN_STAR] = "TOKEN_STAR",
    [TOKEN_SLASH] = "TOKEN_SLASH",
    [TOKEN_BANG] = "TOKEN_BANG",
    [TOKEN_BITWISE_NOT] = "TOKEN_BITWISE_NOT",
    [TOKEN_STRING] = "TOKEN_STRING",
    [TOKEN_CHAR] = "TOKEN_CHAR",
    [TOKEN_TERMINAL] = "TOKEN_TERMINAL"
};

// --- scanner state ---
Scanner_t scanner;

// --- token list ---
TokenList_t *createTokenList(void) {
	TokenList_t *list = (TokenList_t *)malloc(sizeof(TokenList_t));
	if (!list) {
		perror(": createTokenList::malloc");
		exit(EXIT_FAILURE);
	}
	list->len = -1;
	list->cap = -1;
	list->tokens = NULL;
	return list;
}

void deleteTokenList(void) {
	free(scanner.tokens->tokens);
	free(scanner.tokens);
}

Token_t createToken(TokenType_e type) {
	Token_t tok;
	tok.type = type;
	tok.start = scanner.curr;
	return tok;
}

bool addToken(Token_t tok) {
	if (scanner.tokens->len >= scanner.tokens->cap) {
		ssize_t oldCap = scanner.tokens->cap;
		if (oldCap == -1) {
			scanner.tokens->cap = 8;
			scanner.tokens->len = 0;
		} else {
			scanner.tokens->cap *= 2;
		}
		Token_t *list = (Token_t *)realloc(scanner.tokens->tokens, (size_t)scanner.tokens->cap * sizeof(Token_t));
		if (!list) {
			perror(": addToken::realloc");
			// exit(EXIT_FAILURE);
			return false;
		}
		scanner.tokens->tokens = list;
	}
	scanner.tokens->tokens[scanner.tokens->len++] = tok;
	return true;
}

// --- scanner setup ---
void initScanner(Scanner_t *scanner) {
	scanner->start = NULL;
	scanner->curr = NULL;
	scanner->line = 1;
	scanner->scanningNum = \
	scanner->scanningFloat = \
	scanner->scanningStringOrChar = false;
	scanner->tokens = createTokenList();
}

void setup(const char *src) {
	initScanner(&scanner);
	scanner.start = scanner.curr = src;
}

void teardown(void) {
	deleteTokenList();
	scanner.start = scanner.curr = NULL;
	// deleteStmtLIst(); // <- need to fully delete each stmt including funcDefs that contain paramLists
}

// --- cursor movement ---
bool anythingGoes(void) {
	return scanner.scanningStringOrChar;
}

bool invalidChar(void) {
	switch (*scanner.curr) {
		case '@':
		case '$':
		case '`': {
			return true;
		}
		default: {
			return false;
		}
	}
}

void cursorSafeteyCheck(void) {
	if (!anythingGoes() && invalidChar()) {
		COMPTIME_ERROR("LEXER", "[line %d] Invalid char detected on %c\n", scanner.line, *scanner.curr);
	}
}

bool isAtEnd(void) {
	return *scanner.curr == '\0';
}

void skip(void) {
	cursorSafeteyCheck();
	scanner.start++;
}

void advance(void) {
	cursorSafeteyCheck();
	if (!isAtEnd()) {
		scanner.curr++;
	}
}

void bump(void) {
	skip();
	advance();
}

char peek(void) {
	if (!isAtEnd()) {
		return *(scanner.curr + 1);
	}
	return '\0';
}

bool check(char c) {
	if (*scanner.curr == c) {
		advance();
		return true;
	}
	return false;
}

// --- character classification ---
// TODO: assuming linux style newlines only? maybe add a normalization step based on system?
bool isWhitespace(void) {
	if (*scanner.curr == '\n') {
		scanner.line++;
		return true;
	}
	return *scanner.curr == ' '  ||
		   *scanner.curr == '\r' ||
		   *scanner.curr == '\t';
}

bool isNewline(void) {
	return *scanner.curr == '\n';
}

bool isNum(const char c) {
	return c >= '0' && c <= '9';
}

bool isNumeric(const char *c) {
	if (*c == '.') {
		char cc;
		if (scanner.scanningNum ||
			(cc = peek(), isNum(cc))) {
			if (!scanner.scanningFloat) {
				advance(); // bump past '.'
				return scanner.scanningFloat = scanner.scanningNum = true;
			} else {
				fprintf(stderr, "Multiple '.' in float\n");
				exit(EXIT_FAILURE);
			}
		}
	}
	return scanner.scanningNum = isNum(*c);
}

bool isAlpha(const char *c) {
	return (*c >= 'a' && *c <= 'z') || (*c >= 'A' && *c <= 'Z');
}

bool isAlphaNum(const char *c) {
	return (*c >= 'a' && *c <= 'z') ||
		   (*c >= 'A' && *c <= 'Z') ||
		   *c == '_' 				||
		   (*c >= '0' && *c <= '9');
}

// --- comments ---
bool isSLComment(void) {
	return *scanner.start == '/' && peek() == '/';
}

void skipComment(void) {
	/**
		Never added support for multi-line comments because this is never used at this point in time
		Current input to lexer is preprocessed C code
	 */
	if (isSLComment()) {
		while (!isAtEnd() && !check('\n')) {
			advance();
		}
		if (isAtEnd()) {
			return;
		}
		scanner.line++;
	}
}

// --- token construction ---
Token_t makeToken(TokenType_e type) {
	Token_t tok;
	tok.type = type;
	tok.start = scanner.start;
	tok.len = scanner.curr - scanner.start;
	tok.line = scanner.line;
	scanner.start = scanner.curr;
	return tok;
}

Token_t makeIdentifier(void) {
	while (isAlphaNum(scanner.curr)) {
		advance();
	}
	Token_t tok;
	tok.type = TOKEN_IDENTIFIER;
	tok.start = scanner.start;
	tok.len = scanner.curr - scanner.start;
	tok.line = scanner.line;
	scanner.start = scanner.curr;
	return tok;
}

Token_t checkKeyword(const char *suffix, const char *start, TokenType_e type) {
	while (isAlphaNum(scanner.curr)) {
		advance();
	}
	/*
			suffix = "lse"
			comparing "else" against "els"
			checkKeyword("lse", scanner.start + 1, TOKEN_ELSE)
			scanner.curr - start ends up being 2
			"ls" == "ls" is true
			RESULT: need more than just strcmp'ing
			SOLUTION: assert(scanner.curr - start == strlen(suffix))
	*/
	if ((size_t)(scanner.curr - start) == strlen(suffix) &&
		strncmp(suffix, start, (size_t)(scanner.curr - start)) == 0) {
		return makeToken(type);
	}
	return makeToken(TOKEN_IDENTIFIER);
}

Token_t strOrChar(TokenType_e tokType) {
	scanner.scanningStringOrChar = true;
	char delim = tokType == TOKEN_STRING ? '"' : '\'';
	advance();
	while (peek() != delim) {
		if (isNewline()) {
			COMPTIME_ERROR("LEXER", "[line %d] Unterminated string or char.", scanner.line);
		}
		advance();
	}
	advance();
	advance(); // bump past quote
	scanner.scanningStringOrChar = false;

	return makeToken(tokType);
}

// --- lexer entry points ---
Token_t nextToken(void) {
	/**
		'skip X' code is largely useless since we're operating on
		preprocessed code :)
	*/
	bool lookingAtJunk = false;
	do {
		// skip whitespace
		while (!isAtEnd() && isWhitespace()) {
			bump();
		}
		// skip comments
		if (!isAtEnd() && isSLComment()) {
			skipComment();
		}
		lookingAtJunk = !isAtEnd() && (isWhitespace() || isSLComment());
	} while (lookingAtJunk);
	if (isAtEnd()) return makeToken(TOKEN_TERMINAL);
	if (isNumeric(scanner.start)) {
		while (isNumeric(scanner.curr)) {
			advance();
		}
		scanner.scanningNum = scanner.scanningFloat = false;
		if (isAlpha(scanner.curr)) {
			while (!isAtEnd() && isAlpha(scanner.curr)) { advance(); }
			fprintf(stderr, "Invalid identifier %.*s\n", (int)(scanner.curr - scanner.start), scanner.start);
			exit(EXIT_FAILURE);
		}
		return makeToken(TOKEN_NUM);
	}
	switch(*scanner.start) {
		case '"': {
			return strOrChar(TOKEN_STRING);
		}
		case '\'': {
			return strOrChar(TOKEN_CHAR);
		}
		case 'c': {
			return checkKeyword("har", scanner.curr + 1, TOKEN_TYPE_CHAR);
		}
		case 'd': {
			return checkKeyword("ouble", scanner.curr + 1, TOKEN_TYPE_DOUBLE);
		}
		case 'e': {
			return checkKeyword("lse", scanner.curr + 1, TOKEN_ELSE);
		}
		case 'f': {
			return checkKeyword("loat", scanner.curr + 1, TOKEN_TYPE_FLOAT);
		}
		case 'i': {
			if (peek() == 'f') {
				return checkKeyword("f", scanner.curr + 1, TOKEN_IF);
			}
			return checkKeyword("nt", scanner.curr + 1, TOKEN_TYPE_INT);
		}
		case 'l': {
			return checkKeyword("ong", scanner.curr + 1, TOKEN_TYPE_LONG);
		}
		case 'r': {
			return checkKeyword("eturn", scanner.curr + 1, TOKEN_RETURN);
		}
		case 's': {
			if (peek() == 'i') {
				return checkKeyword("igned", scanner.curr + 1, TOKEN_TYPE_SIGNED);
			}
			return checkKeyword("hort", scanner.curr + 1, TOKEN_TYPE_SHORT);
		}
		case 'u': {
			return checkKeyword("nsigned", scanner.curr + 1, TOKEN_TYPE_UNSIGNED);
		}
		case 'v': {
			return checkKeyword("oid", scanner.curr + 1, TOKEN_TYPE_VOID);
		}
		case '(': {
			advance();
			return makeToken(TOKEN_OPEN_PAREN);
		}
		case ')': {
			advance();
			return makeToken(TOKEN_CLOSE_PAREN);
		}
		case '{': {
			advance();
			return makeToken(TOKEN_OPEN_BRACE);
		}
		case '}': {
			advance();
			return makeToken(TOKEN_CLOSE_BRACE);
		}
		case '[': {
			advance();
			return makeToken(TOKEN_OPEN_BRACKET);
		}
		case ']': {
			advance();
			return makeToken(TOKEN_CLOSE_BRACKET);
		}
		case ';': {
			advance();
			return makeToken(TOKEN_SEMICOLON);
		}
		case ':': {
			advance();
			return makeToken(TOKEN_COLON);
		}
		case '?': {
			advance();
			return makeToken(TOKEN_QUESTIONMARK);
		}
		case ',': {
			advance();
			return makeToken(TOKEN_COMMA);
		}
		case '.': {
			advance();
			return makeToken(TOKEN_DOT);
		}
		case '+': {
			advance();
			if (check('=')) {
				return makeToken(TOKEN_PLUS_ASSIGN);
			}
			if (check('+')) {
				return makeToken(TOKEN_PLUS_PLUS);
			}
			return makeToken(TOKEN_PLUS);
		}
		case '-': {
			advance();
			if (check('=')) {
				return makeToken(TOKEN_MINUS_ASSIGN);
			}
			if (check('-')) {
				return makeToken(TOKEN_MINUS_MINUS);
			}
			if (check('>')) {
				return makeToken(TOKEN_ARROW);
			}
			return makeToken(TOKEN_MINUS);
		}
		case '/': {
			advance();
			if (check('=')) {
				return makeToken(TOKEN_DIV_ASSIGN);
			}
			return makeToken(TOKEN_SLASH);
		}
		case '*': {
			advance();
			if (check('=')) {
				return makeToken(TOKEN_MUL_ASSIGN);
			}
			return makeToken(TOKEN_STAR);
		}
		case '=': {
			advance();
			if (check('=')) {
				return makeToken(TOKEN_EQUAL_EQUAL);
			}
			return makeToken(TOKEN_EQUAL);
		}
		case '!': {
			advance();
			if (check('=')) {
				return makeToken(TOKEN_NOT_EQUAL);
			}
			return makeToken(TOKEN_BANG);
		}
		case '~': {
			advance();
			if (check('=')) {
				return makeToken(TOKEN_BITWISE_NOT_ASSIGN);
			}
			return makeToken(TOKEN_BITWISE_NOT);
		}
		case '|': {
			advance();
			if (check('|')) {
				return makeToken(TOKEN_LOGICAL_OR);
			}
			if (check('=')) {
				return makeToken(TOKEN_BITWISE_OR_ASSIGN);
			}
			return makeToken(TOKEN_BITWISE_OR);	
		}
		case '&': {
			advance();
			if (check('&')) {
				return makeToken(TOKEN_LOGICAL_AND);
			}
			if (check('=')) {
				return makeToken(TOKEN_BITWISE_AND_ASSIGN);
			}
			return makeToken(TOKEN_BITWISE_AND);	
		}
		case '^': {
			advance();
			if (check('=')) {
				return makeToken(TOKEN_BITWISE_XOR_ASSIGN);
			}
			return makeToken(TOKEN_BITWISE_XOR);
		}
		case '>': {
			advance();
			if (check('>')) {
				return makeToken(TOKEN_BITSHIFT_RIGHT);
			}
			if (check('=')) {
				return makeToken(TOKEN_GEQ);
			}
			return makeToken(TOKEN_GT);
		}
		case '<': {
			advance();
			if (check('<')) {
				return makeToken(TOKEN_BITSHIFT_LEFT);
			}
			if (check('=')) {
				return makeToken(TOKEN_LEQ);
			}
			return makeToken(TOKEN_LT);
		}
		default: {
			if (isAlphaNum(scanner.start)) {
				return makeIdentifier();
			} else {
				cursorSafeteyCheck();
				fprintf(stderr, "INVALID SEQUENCE: %s\n", scanner.start);
				exit(EXIT_FAILURE);
			}
		}
	}
}

void printToken(Token_t tok) {
	switch(tok.type) {
		case TOKEN_TYPE_CHAR: {
			printf("[line %d] TOKEN: TOKEN_TYPE_CHAR: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_TYPE_SHORT: {
			printf("[line %d] TOKEN: TOKEN_TYPE_SHORT: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_TYPE_INT: {
			printf("[line %d] TOKEN: TOKEN_TYPE_INT: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_TYPE_LONG: {
			printf("[line %d] TOKEN: TOKEN_TYPE_LONG: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_TYPE_SIGNED: {
			printf("[line %d] TOKEN: TOKEN_TYPE_SIGNED: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_TYPE_UNSIGNED: {
			printf("[line %d] TOKEN: TOKEN_TYPE_UNSIGNED: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_TYPE_FLOAT: {
			printf("[line %d] TOKEN: TOKEN_TYPE_FLOAT: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_TYPE_DOUBLE: {
			printf("[line %d] TOKEN: TOKEN_TYPE_DOUBLE: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_TYPE_VOID: {
			printf("[line %d] TOKEN: TOKEN_TYPE_VOID: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_OPEN_PAREN: {
			printf("[line %d] TOKEN: TOKEN_OPEN_PAREN: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_CLOSE_PAREN: {
			printf("[line %d] TOKEN: TOKEN_CLOSE_PAREN: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_OPEN_BRACE: {
			printf("[line %d] TOKEN: TOKEN_OPEN_BRACE: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_CLOSE_BRACE: {
			printf("[line %d] TOKEN: TOKEN_CLOSE_BRACE: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_SEMICOLON: {
			printf("[line %d] TOKEN: TOKEN_SEMICOLON: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_COMMA: {
			printf("[line %d] TOKEN: TOKEN_COMMA: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_NUM: {
			printf("[line %d] TOKEN: TOKEN_NUM: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_RETURN: {
			printf("[line %d] TOKEN: TOKEN_RETURN: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_IF: {
			printf("[line %d] TOKEN: TOKEN_IF: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_ELSE: {
			printf("[line %d] TOKEN: TOKEN_ELSE: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_IDENTIFIER: {
			printf("[line %d] TOKEN: TOKEN_IDENTIFIER: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_STRING: {
			printf("[line %d] TOKEN: TOKEN_STRING: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_PLUS:
		case TOKEN_MINUS:
		case TOKEN_SLASH:
		case TOKEN_MODULO:
		case TOKEN_BANG:
		case TOKEN_BITWISE_NOT:
		case TOKEN_EQUAL:
		case TOKEN_STAR: {
			printf("[line %d] TOKEN: TOKEN_PLUS: %.*s\n", tok.line, (int)tok.len, tok.start);
			break;
		}
		case TOKEN_TERMINAL: {
			return;
		}
		default: {
			printf("[line %d] TOKEN: INVALID_TOKEN\n", tok.line);
			break;
		}
	}
}

void printTokens(void) {
	for (Token_t *it=scanner.tokens->tokens; 
	it!=&scanner.tokens->tokens[scanner.tokens->len]; 
	it++) {
		printToken(*it);
	}
}

bool lex(const char *src) {
	setup(src);
	while (!isAtEnd()) {
		addToken(nextToken());
	}
	printTokens();
	return true;
}

// ===================================================================
// parser.c
// ===================================================================
const char *ctype2str[] = {
	[CHAR] = "char",
	[UCHAR] = "unsigned char",
	[SHORT] = "short",
	[USHORT] = "unsigned short",
	[INT] = "int",
	[UINT] = "unsigned int",
	[LONG] = "long",
	[ULONG] = "unsigned long",
	[LONGLONG] = "long long",
	[ULONGLONG] = "unsigned long long",
	[FLOAT] = "float",
	[DOUBLE] = "double",
	[VOID] = "void"
};


// --- token cursor helpers ---
void parserConsumeType(void);
bool parserCheck(TokenType_e type) {
	if (parser.curr->type == type) {
		return true;
	}
	return false;
}

bool parserCheckCType(void) {
	switch (parser.curr->type) {
		case TOKEN_TYPE_CHAR:
		case TOKEN_TYPE_SHORT:
		case TOKEN_TYPE_INT:
		case TOKEN_TYPE_LONG:
		case TOKEN_TYPE_SIGNED:
		case TOKEN_TYPE_UNSIGNED:
		case TOKEN_TYPE_DOUBLE:
		case TOKEN_TYPE_FLOAT:
		case TOKEN_TYPE_VOID: {
			return true;
		}
		default: {
			return false;
		}
	}
}

CType_e getCType(void) {
	bool isSigned;
	if (parserCheck(TOKEN_TYPE_UNSIGNED) || (isSigned = parserCheck(TOKEN_TYPE_SIGNED))) {
		parserConsumeType();
		if (!parserCheckCType()) {
			if (isSigned) {
				return INT;
			}
			return UINT;
		} else {
			CType_e type;
			switch (parser.curr->type) {
				case TOKEN_TYPE_CHAR: {
					type = isSigned ? CHAR : UCHAR;
					break;
				}
				case TOKEN_TYPE_SHORT: {
					type = isSigned ? SHORT: USHORT;
					break;
				}
				case TOKEN_TYPE_INT: {
					type = isSigned ? INT : UINT;
					break;
				}
				case TOKEN_TYPE_LONG: {
					type = isSigned? LONG : ULONG;
					parserConsumeType();
					if (parserCheck(TOKEN_TYPE_LONG)) {
						type = isSigned ? LONGLONG : ULONGLONG;
					} else {
						return type;
					}
					break;
				}
				default: {
					COMPTIME_ERROR("PARSER", "[line %d] Invalid unsigned type %s\n", parser.curr->line, tok2str[parser.curr->type]);
				}
			}
			parserConsumeType();
			return type;
		}
	}

	if (parserCheck(TOKEN_TYPE_LONG)) {
		CType_e type = LONG;
		parserConsumeType();
		if (parserCheck(TOKEN_TYPE_LONG)) {
			type = LONGLONG;
			parserConsumeType();
		}
		return type;
	}

	return
	parserCheck(TOKEN_TYPE_CHAR) ? (parserConsumeType(), CHAR) :
	parserCheck(TOKEN_TYPE_SHORT) ? (parserConsumeType(), SHORT) :
	parserCheck(TOKEN_TYPE_INT) ? (parserConsumeType(), INT) : 
	parserCheck(TOKEN_TYPE_DOUBLE) ? (parserConsumeType(), DOUBLE) : 
	parserCheck(TOKEN_TYPE_FLOAT) ? (parserConsumeType(), FLOAT) : 
	(parserConsumeType(), VOID);
}

bool parserIsAtEnd(void) {
	return parser.curr->type == TOKEN_TERMINAL;
}

TokenType_e parserPeek(void) {
	if (!parserIsAtEnd()) {
		return (*(parser.curr + 1)).type;
	}
	return TOKEN_TERMINAL;
}

TokenType_e parserPeekN(unsigned N) {
	if (!parserIsAtEnd()) {
		return (*(parser.curr + N)).type;
	}
	return TOKEN_TERMINAL;
}

void parserBump(void) {
	if (!parserIsAtEnd()) {
		parser.curr++;
	}
}

void parserConsume(TokenType_e type) {
	if (parserCheck(type)) {
		parserBump();
	} else {
		COMPTIME_ERROR("PARSER", "[line %d] Expected token type %s but received %s", parser.curr->line, tok2str[type], tok2str[parser.curr->type]);
	}
}

void parserConsumeType(void) {
	if (parserCheck(TOKEN_TYPE_CHAR)  	   ||
		parserCheck(TOKEN_TYPE_SHORT) 	   ||
		parserCheck(TOKEN_TYPE_INT) 	   ||
		parserCheck(TOKEN_TYPE_LONG) 	   ||
		parserCheck(TOKEN_TYPE_SIGNED) 	   ||
		parserCheck(TOKEN_TYPE_UNSIGNED)   ||
		parserCheck(TOKEN_TYPE_FLOAT)      ||
		parserCheck(TOKEN_TYPE_DOUBLE)     ||
		parserCheck(TOKEN_TYPE_VOID)
	   ) {
		parserBump();
	} else {
		COMPTIME_ERROR("PARSER", "[line %d] Expected C type type token but received %s", parser.curr->line, tok2str[parser.curr->type]);
	}
}

void parserConsumeStrOrChar(void) {
	if (parserCheck(TOKEN_STRING) || parserCheck(TOKEN_CHAR)) {
		parserBump();
	} else {
		COMPTIME_ERROR("PARSER", "[line %d] Expected TOKEN_STRING or TOKEN_CHAR but received %s", parser.curr->line, tok2str[parser.curr->type]);
	}
}

ParamList_t *createParamList(void) {
	ParamList_t *list = (ParamList_t *)malloc(sizeof(ParamList_t));
	if (!list) {
		perror(": createParamList::malloc");
		exit(EXIT_FAILURE);
	}
	list->len = -1;
	list->cap = -1;
	list->params = NULL;
	return list;
}

bool addParam(Param_t param, FuncDef_t *funcDef) {
	if (funcDef->params->len >= funcDef->params->cap) {
		ssize_t oldCap = funcDef->params->cap;
		if (oldCap == -1) {
			funcDef->params->cap = 8;
			funcDef->params->len = 0;
		} else {
			funcDef->params->cap *= 2;
		}
		Param_t *list = (Param_t *)realloc(funcDef->params->params, (size_t)funcDef->params->cap * sizeof(Param_t));
		if (!list) {
			perror(": addParam::realloc");
			// exit(EXIT_FAILURE);
			return false;
		}
		funcDef->params->params = list;
	}
	funcDef->params->params[funcDef->params->len++] = param;
	return true;
}

StmtList_t *createStmtList(void) {
	StmtList_t *list = (StmtList_t *)malloc(sizeof(StmtList_t));
	if (!list) {
		perror(": createStmtList::malloc");
		exit(EXIT_FAILURE);
	}
	list->len = -1;
	list->cap = -1;
	list->stmts = NULL;
	return list;
}

bool addStmt(StmtList_t *list, Stmt_t *stmt) {
	if (list->len >= list->cap) {
		ssize_t oldCap = list->cap;
		if (oldCap <= 0) {
			list->cap = 8;
			list->len = 0;
		} else {
			list->cap *= 2;
		}
		Stmt_t **stmts = (Stmt_t **)realloc(list->stmts, (size_t)list->cap * sizeof(Stmt_t *));
		if (!stmts) {
			perror(": addStmt::realloc");
			// exit(EXIT_FAILURE);
			return false;
		}
		list->stmts = stmts;
	}
	list->stmts[list->len++] = stmt;
	return true;
}

void initParser(void) {
	parser.curr = scanner.tokens->tokens;
	parser.stmts = createStmtList();
	parser.scopeDepth = 0;
}

FuncDef_t *newFuncDef(void) {
	FuncDef_t *funcDef = (FuncDef_t *)malloc(sizeof(FuncDef_t));
	funcDef->stmt.type = FUNC_DEF;
	funcDef->params = createParamList();
	return funcDef;
}

ReturnStmt_t *newReturnStmt(void) {
	ReturnStmt_t *retStmt = (ReturnStmt_t *)malloc(sizeof(ReturnStmt_t));
	retStmt->stmt.type = RETURN;
	return retStmt;	
}

VarDeclStmt_t *newVarDeclStmt(void) {
	VarDeclStmt_t *varDeclStmt = (VarDeclStmt_t *)malloc(sizeof(VarDeclStmt_t));
	varDeclStmt->stmt.type = VAR_DECL;
	varDeclStmt->rhs = NULL;
	return varDeclStmt;
}

IfStmt_t *newIfStmt(void) {
	IfStmt_t *ifStmt = (IfStmt_t *)malloc(sizeof(IfStmt_t));
	ifStmt->stmt.type = IF;
	ifStmt->thenStmt = createStmtList();
	return ifStmt;
}

ExprStmt_t *newExprStmt(void) {
	ExprStmt_t *exprStmt = (ExprStmt_t *)malloc(sizeof(ExprStmt_t));
	exprStmt->stmt.type = EXPR;
	exprStmt->expr = NULL;
	return exprStmt;
}

TerminalStmt_t *newTerminalStmt(void) {
	TerminalStmt_t *terminalStmt = (TerminalStmt_t *)malloc(sizeof(TerminalStmt_t));
	terminalStmt->stmt.type = TERMINAL;
	return terminalStmt;	
}

Expr_t *newExpr(ExprType_e type) {
	Expr_t *expr = (Expr_t *)malloc(sizeof(Expr_t));
	expr->type = type;
	return expr;
}

void params(FuncDef_t *funcDef);
void body(StmtList_t *stmts);
void function(void) {
	parser.scopeDepth++;
	FuncDef_t *funcDef = newFuncDef();
	if (parserCheckCType()) {
		funcDef->returnType = getCType();
	}
	if (parserCheck(TOKEN_IDENTIFIER)) {
		funcDef->name = *parser.curr;
	}
	parserConsume(TOKEN_IDENTIFIER);
	parserConsume(TOKEN_OPEN_PAREN);
	params(funcDef);
	parserConsume(TOKEN_CLOSE_PAREN);
	parserConsume(TOKEN_OPEN_BRACE);
	funcDef->body = createStmtList();
	body(funcDef->body);
	parserConsume(TOKEN_CLOSE_BRACE);

	addStmt(parser.stmts, &funcDef->stmt);
	parser.scopeDepth--;
}

void block(StmtList_t *stmts);
void body(StmtList_t *stmts) {
	block(stmts);
}

bool isGlobalVar(void) {
	if (parserCheckCType()) {
		unsigned lookAhead = 1;
		for (;;) {
			TokenType_e lookAheadType = parserPeekN(lookAhead);
			switch (lookAheadType) {
				case TOKEN_OPEN_PAREN: {
					// function pointer
					return true;
				}
				case TOKEN_IDENTIFIER: {
					if (parserPeekN(lookAhead + 1) == TOKEN_OPEN_PAREN) {
						// function definition or declaration
						return false;
					}
					return true;
				}
				// NOTE: this is NOT a long-term solution
				// will need to handle all types of global declarators properly soon
				// probably want to just move that parsing logic to parse()
				// I don't think there will be a simple way to look ahead and determine if it's a function
				// like we're trying to do now
			}
			lookAhead++;
		}
		// if (parserPeek() == TOKEN_IDENTIFIER) {
			// if (parserPeekN(2) == TOKEN_EQUAL || parserPeekN(2) == TOKEN_SEMICOLON) {
			// 	return true;
			// }
		// }
	}
	return false;
}
bool isFunction(void) {
	if (parserCheckCType()) {
		if (parserPeek() == TOKEN_IDENTIFIER) {
			if (parserPeekN(2) == TOKEN_OPEN_PAREN) {
				return true;
			}
		}
	}
	return false;
}

Expr_t *expression(void);
void varDecl(StmtList_t *stmts) {
	VarDeclStmt_t *varDeclStmt = newVarDeclStmt();
	varDeclStmt->type = getCType();
	varDeclStmt->identifier = (Token_t *)parser.curr;
	parserConsume(TOKEN_IDENTIFIER);
	if (parserCheck(TOKEN_EQUAL)) {
		parserConsume(TOKEN_EQUAL);
		varDeclStmt->rhs = expression();
	}
	if (parserCheck(TOKEN_SEMICOLON)) {
		parserConsume(TOKEN_SEMICOLON);
	} else {
		COMPTIME_ERROR("PARSER", "[line %d] Variable declaration statement missing semicolon.", parser.curr->line);
	}
	addStmt(stmts, &varDeclStmt->stmt);
}

void block(StmtList_t *stmts) {
	parser.scopeDepth++;
	while (!parserCheck(TOKEN_CLOSE_BRACE) && !parserCheck(TOKEN_TERMINAL)) {
		if (parserCheck(TOKEN_OPEN_BRACE)) {
			parserConsume(TOKEN_OPEN_BRACE);
			block(stmts);
			parserConsume(TOKEN_CLOSE_BRACE);
		} else if (parserCheck(TOKEN_RETURN)) {
			ReturnStmt_t *returnStmt = newReturnStmt();
			parserConsume(TOKEN_RETURN);
			if (parserCheck(TOKEN_SEMICOLON)) {
				returnStmt->expr = NULL;
				parserConsume(TOKEN_SEMICOLON);
			} else {
				returnStmt->expr = expression();
				if (parserCheck(TOKEN_SEMICOLON)) {
					parserConsume(TOKEN_SEMICOLON);
				} else {
					COMPTIME_ERROR("PARSER", "[line %d] Return statement missing semicolon.", parser.curr->line);
				}
			}
			addStmt(stmts, &returnStmt->stmt);
		} else if (parserCheckCType()) {
			varDecl(stmts);
		}
		else if (parserCheck(TOKEN_IF)) {
			IfStmt_t *ifStmt = newIfStmt();
			parserConsume(TOKEN_IF);
			parserConsume(TOKEN_OPEN_PAREN);
			ifStmt->ifCond = expression();
			parserConsume(TOKEN_CLOSE_PAREN);
			parserConsume(TOKEN_OPEN_BRACE);
			block(ifStmt->thenStmt);
			parserConsume(TOKEN_CLOSE_BRACE);
			if (parserCheck(TOKEN_ELSE)) {
				parserConsume(TOKEN_ELSE);
				ifStmt->stmt.type = IF_ELSE;
				ifStmt->elseStmt = createStmtList();
				parserConsume(TOKEN_OPEN_BRACE);
				block(ifStmt->elseStmt);
				parserConsume(TOKEN_CLOSE_BRACE);
			}
			addStmt(stmts, &ifStmt->stmt);
		} else {
			ExprStmt_t *exprStmt = newExprStmt();
			exprStmt->expr = expression();
			if (parserCheck(TOKEN_SEMICOLON)) {
				parserConsume(TOKEN_SEMICOLON);
			} else {
				COMPTIME_ERROR("PARSER", "[line %d] Expression statement missing semicolon.", parser.curr->line);
			}
			addStmt(stmts, &exprStmt->stmt);
		}
	}
	if (parserCheck(TOKEN_TERMINAL)) {
		COMPTIME_ERROR("PARSER", "[line %d] Block missing closing brace.", parser.curr->line);
	}
	parser.scopeDepth--;
}

double makeDouble(void);
#define IS_OPERATOR(op) ( \
	(op) == TOKEN_PLUS || (op) == TOKEN_MINUS || \
	(op) == TOKEN_STAR || (op) == TOKEN_SLASH \
)

Expr_t *comma(void);
Expr_t *expression(void) {
	return comma();
}

BinaryExpr_t *newBinaryExpr(Operator_e opType) {
	BinaryExpr_t *binExpr = (BinaryExpr_t *)malloc(sizeof(BinaryExpr_t));
	binExpr->header.type = BINOP;
	binExpr->op = opType;
	return binExpr;
}

Expr_t *assign(void);
Expr_t *comma(void) {
	Expr_t *expr = assign();
	while (parserCheck(TOKEN_COMMA)) {
		parserConsume(TOKEN_COMMA);
		BinaryExpr_t *commaExpr = newBinaryExpr(COMMA);
		commaExpr->L_op = expr;
		commaExpr->R_op = assign();
		expr = (Expr_t *)commaExpr;
	}
	return expr;
}

AssignExpr_t *newAssignExpr(void) {
	AssignExpr_t *assignExpr = (AssignExpr_t *)malloc(sizeof(AssignExpr_t));
	assignExpr->header.type = ASSIGNMENT;
	return assignExpr;
}

Expr_t *ternary(void);
Expr_t *assign(void) {
	// Expr_t *expr = term();
	Expr_t *expr = ternary();
	if (parserCheck(TOKEN_EQUAL)) {
		AssignExpr_t *assignExpr = newAssignExpr();
		assignExpr->target = expr;
		parserConsume(TOKEN_EQUAL);
		Expr_t *rhs = assign();  // allows a = b = c
		assignExpr->rhs = rhs;
		// COMPTIME_ERROR("PARSER", "Invalid assignment target");
		// exit(EXIT_FAILURE);
		return (Expr_t *)assignExpr;
	}

	return expr;
}

TernaryExpr_t *newTernaryExpr(void) {
	TernaryExpr_t *ternaryExpr = (TernaryExpr_t *)malloc(sizeof(TernaryExpr_t));
	ternaryExpr->header.type = TERNOP;
	return ternaryExpr;
}

Expr_t *logical_or(void);
Expr_t *ternary(void) {
	Expr_t *expr = logical_or();
	if (parserCheck(TOKEN_QUESTIONMARK)) {
		parserConsume(TOKEN_QUESTIONMARK);
		TernaryExpr_t *ternaryExpr = newTernaryExpr();
		ternaryExpr->condition = expr;
		ternaryExpr->thenExpr = ternary();
		parserConsume(TOKEN_COLON);
		ternaryExpr->elseExpr = ternary();
		expr = (Expr_t *)ternaryExpr;
	}
	return expr;
}

Expr_t *logical_and(void);
Expr_t *logical_or(void) {
	Expr_t *expr = logical_and();
	while (parserCheck(TOKEN_LOGICAL_OR)) {
		parserConsume(TOKEN_LOGICAL_OR);
		Operator_e opType = LOGICAL_OR;
		BinaryExpr_t *logicalOrExpr = newBinaryExpr(opType);
		logicalOrExpr->L_op = expr;
		logicalOrExpr->R_op = logical_and();
		expr = (Expr_t *)logicalOrExpr;
	}
	return expr;
}

Expr_t *equality(void);
Expr_t *logical_and(void) {
	Expr_t *expr = equality();
	while (parserCheck(TOKEN_LOGICAL_AND)) {
		parserConsume(TOKEN_LOGICAL_AND);
		Operator_e opType = LOGICAL_AND;
		BinaryExpr_t *logicalAndExpr = newBinaryExpr(opType);
		logicalAndExpr->L_op = expr;
		logicalAndExpr->R_op = equality();
		expr = (Expr_t *)logicalAndExpr;
	}
	return expr;
}

Expr_t *bitwise(void);
Expr_t *equality(void) {
	Expr_t *expr = bitwise();
	while (parserCheck(TOKEN_EQUAL_EQUAL) || parserCheck(TOKEN_NOT_EQUAL)) {
		Operator_e opType = parserCheck(TOKEN_EQUAL_EQUAL) ? \
							(parserConsume(TOKEN_EQUAL_EQUAL) , EQUAL_EQUAL) : \
							(parserConsume(TOKEN_NOT_EQUAL) , NOT_EQUAL);
		BinaryExpr_t *equalityExpr = newBinaryExpr(opType);
		equalityExpr->L_op = expr;
		equalityExpr->R_op = bitwise();
		expr = (Expr_t *)equalityExpr;
	}
	return expr;
}

Expr_t *comparison(void);
Expr_t *bitwise(void) {
	Expr_t *expr = comparison();
	while (parserCheck(TOKEN_BITWISE_AND) || parserCheck(TOKEN_BITWISE_OR) || parserCheck(TOKEN_BITWISE_XOR)) {
		Operator_e opType = parserCheck(TOKEN_BITWISE_AND) ? (parserConsume(TOKEN_BITWISE_AND), BITWISE_AND) : \
							parserCheck(TOKEN_BITWISE_OR) ? (parserConsume(TOKEN_BITWISE_OR), BITWISE_OR) : \
							(parserConsume(TOKEN_BITWISE_XOR), BITWISE_XOR);
		BinaryExpr_t *bitwiseExpr = newBinaryExpr(opType);
		bitwiseExpr->L_op = expr;
		bitwiseExpr->R_op = comparison();
		expr = (Expr_t *)bitwiseExpr;
	}
	return expr;
}

Expr_t *bitshift(void);
Expr_t *comparison(void) {
	Expr_t *expr = bitshift();
	while (parserCheck(TOKEN_GT) || parserCheck(TOKEN_GEQ) || parserCheck(TOKEN_LT) || parserCheck(TOKEN_LEQ)) {
		Operator_e opType = parserCheck(TOKEN_GT) ? (parserConsume(TOKEN_GT), GT) : \
							parserCheck(TOKEN_GEQ) ? (parserConsume(TOKEN_GEQ), GEQ) : \
							parserCheck(TOKEN_LT) ? (parserConsume(TOKEN_LT), LT) : \
							(parserConsume(TOKEN_LEQ), LEQ);
		BinaryExpr_t *comparisonExpr = newBinaryExpr(opType);
		comparisonExpr->L_op = expr;
		comparisonExpr->R_op = bitshift();
		expr = (Expr_t *)comparisonExpr;
	}
	return expr;
}

Expr_t *term(void);
Expr_t *bitshift(void) {
	Expr_t *expr = term();
	while (parserCheck(TOKEN_BITSHIFT_LEFT) || parserCheck(TOKEN_BITSHIFT_RIGHT)) {
		Operator_e opType = parserCheck(TOKEN_BITSHIFT_LEFT) ? (parserConsume(TOKEN_BITSHIFT_LEFT), BITSHIFT_LEFT) : (parserConsume(TOKEN_BITSHIFT_RIGHT), BITSHIFT_RIGHT);
		BinaryExpr_t *bitshiftExpr = newBinaryExpr(opType);
		bitshiftExpr->L_op = expr;
		bitshiftExpr->R_op = term();
		expr = (Expr_t *)bitshiftExpr;
	}
	return expr;
}

Expr_t *factor(void);
Expr_t *term(void) {
	Expr_t *expr = factor();
	while (parserCheck(TOKEN_PLUS) || parserCheck(TOKEN_MINUS)) {
		Operator_e opType = parserCheck(TOKEN_PLUS) ? (parserConsume(TOKEN_PLUS), PLUS) : (parserConsume(TOKEN_MINUS) , MINUS);
		BinaryExpr_t *termExpr = newBinaryExpr(opType);
		termExpr->L_op = expr;
		termExpr->R_op = factor();
		expr = (Expr_t *)termExpr;
	}
	return expr;
}

// Expr_t *unary(void);
Expr_t *prefix(void);
Expr_t *factor(void) {
	Expr_t *expr = prefix();
	while (parserCheck(TOKEN_STAR) || parserCheck(TOKEN_SLASH) || parserCheck(TOKEN_MODULO)) {
		Operator_e opType = parserCheck(TOKEN_STAR) ? (parserConsume(TOKEN_STAR), MULTIPLY) : parserCheck(TOKEN_SLASH) ? (parserConsume(TOKEN_SLASH) , DIVIDE) : (parserConsume(TOKEN_MODULO), MODULO);
		Expr_t *rhs = prefix();
		BinaryExpr_t *factorExpr = newBinaryExpr(opType);
		factorExpr->L_op = expr;
		factorExpr->R_op = rhs;
		expr = (Expr_t *)factorExpr;
	}
	return expr;
}

UnaryExpr_t *newUnaryExpr(Operator_e opType) {
	UnaryExpr_t *unaryExpr = (UnaryExpr_t *)malloc(sizeof(UnaryExpr_t));
	unaryExpr->header.type = UNOP;
	unaryExpr->op = opType;
	return unaryExpr;
}

Expr_t *unary(void);
Expr_t *prefix(void) {
	if (parserCheck(TOKEN_PLUS_PLUS) || parserCheck(TOKEN_MINUS_MINUS)) {
		Operator_e opType = parserCheck(TOKEN_PLUS_PLUS) ? (parserConsume(TOKEN_PLUS_PLUS), PRE_INCREMENT) : (parserConsume(TOKEN_MINUS_MINUS), PRE_DECREMENT);
		Expr_t *operand = prefix();
		UnaryExpr_t *prefixExpr = newUnaryExpr(opType);
		prefixExpr->operand = operand;
		return (Expr_t *)prefixExpr;
	}
	return unary();
}

Expr_t *postfix(void);
Expr_t *unary(void) {
	if (parserCheck(TOKEN_BANG) || parserCheck(TOKEN_BITWISE_NOT) || parserCheck(TOKEN_MINUS) || parserCheck(TOKEN_STAR)) {
		Operator_e opType = parserCheck(TOKEN_BANG) ? (parserConsume(TOKEN_BANG), NOT) : parserCheck(TOKEN_BITWISE_NOT) ? (parserConsume(TOKEN_BITWISE_NOT) , BITWISE_NOT) : parserCheck(TOKEN_MINUS) ? (parserConsume(TOKEN_MINUS), MINUS) : (parserConsume(TOKEN_STAR), DEREFERENCE);
		Expr_t *operand = unary();
		UnaryExpr_t *unaryExpr = newUnaryExpr(opType);
		unaryExpr->operand = operand;
		return (Expr_t *)unaryExpr;
	}
	return postfix();
}

IndexExpr_t *newIndexExpr(void) {
	IndexExpr_t *indexExpr = (IndexExpr_t *)malloc(sizeof(IndexExpr_t));
	indexExpr->header.type = INDEX_EXPR;
	return indexExpr;
}

AccessExpr_t *newAccessExpr(Operator_e opType) {
	AccessExpr_t *accessExpr = (AccessExpr_t *)malloc(sizeof(AccessExpr_t));
	accessExpr->header.type = MEMBER_ACCESS_EXPR;
	accessExpr->op = opType;
	return accessExpr;
}

Expr_t *call(void);
Expr_t *postfix(void) {
	Expr_t *expr = call();
	while (parserCheck(TOKEN_PLUS_PLUS) || parserCheck(TOKEN_MINUS_MINUS) || parserCheck(TOKEN_OPEN_BRACKET) || parserCheck(TOKEN_DOT) || parserCheck(TOKEN_ARROW)) {
		Operator_e opType = parserCheck(TOKEN_PLUS_PLUS) ? (parserConsume(TOKEN_PLUS_PLUS), POST_INCREMENT) : \
							parserCheck(TOKEN_MINUS_MINUS) ? (parserConsume(TOKEN_MINUS_MINUS), POST_DECREMENT) : \
							parserCheck(TOKEN_OPEN_BRACKET) ? (parserConsume(TOKEN_OPEN_BRACKET), INDEX) : \
							parserCheck(TOKEN_DOT) ? (parserConsume(TOKEN_DOT), MEMBER_ACCESS) : (parserConsume(TOKEN_ARROW), MEMBER_ACCESS_THRU_PTR);
		if (opType == INDEX) {
			Expr_t *offset = expression();
			parserConsume(TOKEN_CLOSE_BRACKET);
			IndexExpr_t *indexExpr = newIndexExpr();
			indexExpr->ptr = expr;
			indexExpr->offset = offset;
			expr = (Expr_t *)indexExpr;
		} else if (opType == MEMBER_ACCESS || opType == MEMBER_ACCESS_THRU_PTR) {
			AccessExpr_t *accessExpr = newAccessExpr(opType);
			accessExpr->object = expr;	
			if (parserCheck(TOKEN_IDENTIFIER)) {
				accessExpr->identifier = (Token_t *)parser.curr;
				parserConsume(TOKEN_IDENTIFIER);
			}
			expr = (Expr_t *)accessExpr;
		} else {
			UnaryExpr_t *postfixExpr = newUnaryExpr(opType);
			postfixExpr->operand = expr;
			expr = (Expr_t *)postfixExpr;
		}
	}
	return expr;
}


CallExpr_t *newCallExpr(void) {
	CallExpr_t *callExpr = (CallExpr_t *)malloc(sizeof(CallExpr_t));
	callExpr->header.type = CALL;
	return callExpr;
}

ExprList_t *createExprList(void) {
	ExprList_t *exprList = (ExprList_t *)malloc(sizeof(ExprList_t));
	exprList->len = exprList->capacity = 0;
	exprList->exprs = NULL;
	return exprList;
}

bool addExpr(ExprList_t *exprList, Expr_t *expr) {
	if (exprList->len >= exprList->capacity) {
		ssize_t oldCap = (ssize_t)exprList->capacity;
		if (oldCap <= 0) {
			exprList->capacity = 8;
			exprList->len = 0;
		} else {
			exprList->capacity *= 2;
		}
		Expr_t **list = (Expr_t **)realloc(exprList->exprs, (size_t)exprList->capacity * sizeof(Expr_t *));
		if (!list) {
			perror(": addExpr::realloc");
			// exit(EXIT_FAILURE);
			return false;
		}
		exprList->exprs = list;
	}
	exprList->exprs[exprList->len++] = expr;
	return true;
}

ExprList_t *parseExprList(TokenType_e terminalToken) {
	ExprList_t *exprs = createExprList();
	if (parserCheck(terminalToken)) {
		parserConsume(terminalToken);
		return exprs;
	}
	while (1) {
		Expr_t *expr = assign();  // avoid ambiguity with comma operator
		addExpr(exprs, expr);
		if (parserCheck(terminalToken)) {
			parserConsume(terminalToken);
			break;
		}
		parserConsume(TOKEN_COMMA);
	}
	return exprs;
}

Expr_t *primary(void);
Expr_t *call(void) {
	Expr_t *expr = primary();
	while (parserCheck(TOKEN_OPEN_PAREN)) {
		parserConsume(TOKEN_OPEN_PAREN);
		CallExpr_t *callExpr = newCallExpr();
		callExpr->callee = expr;
		callExpr->args = parseExprList(TOKEN_CLOSE_PAREN);
		expr = (Expr_t *)callExpr;
	}
	return expr;
}

char *newStrOrChar(void) {
	char *strOrChar = (char *)malloc((size_t)(parser.curr->len + 2));
	strOrChar[parser.curr->len] = '\0';
	strncpy(strOrChar, parser.curr->start, (size_t)(parser.curr->len));
	return strOrChar;	
}

Expr_t *newLiteralExpr(ExprType_e type) {
	Expr_t *expr = newExpr(type);
	if (type == NUMBER) {
		expr->val.num = makeDouble();
		parserConsume(TOKEN_NUM);
		return expr;
	}

	expr->val.str = newStrOrChar();
	parserConsumeStrOrChar();
	return expr;
}

Expr_t *newIdentifierExpr(void) {
	IdentifierExpr_t *identifierExpr = (IdentifierExpr_t *)malloc(sizeof(IdentifierExpr_t));
	identifierExpr->header.type = IDENTIFIER;
	identifierExpr->identifier = parser.curr;
	parserConsume(TOKEN_IDENTIFIER);
	return (Expr_t *)identifierExpr;
}

Expr_t *newArrayLiteralExpr(ExprList_t *elements) {
	ArrayLiteral_t *arrayLiteral = (ArrayLiteral_t *)malloc(sizeof(ArrayLiteral_t));
	arrayLiteral->header.type = ARRAY_LITERAL;
	arrayLiteral->elements = elements;
	return (Expr_t *)arrayLiteral;
}

Expr_t *primary(void) {
	if (parserCheck(TOKEN_NUM)) return newLiteralExpr(NUMBER);
	if (parserCheck(TOKEN_STRING)) return newLiteralExpr(STRING);
	if (parserCheck(TOKEN_CHAR)) return newLiteralExpr(CHAR_LITERAL);
	if (parserCheck(TOKEN_IDENTIFIER)) return newIdentifierExpr();
	if (parserCheck(TOKEN_OPEN_PAREN)) {
		parserConsume(TOKEN_OPEN_PAREN);
		Expr_t *expr = expression();
		parserConsume(TOKEN_CLOSE_PAREN);
		return expr;
	}
	if (parserCheck(TOKEN_OPEN_BRACE)) {
		parserConsume(TOKEN_OPEN_BRACE);
		return newArrayLiteralExpr(parseExprList(TOKEN_CLOSE_BRACE));
	}

	COMPTIME_ERROR("PARSER", "[line %d] Expected primary type expression but parsed %s", parser.curr->line, tok2str[parser.curr->type]);
	exit(EXIT_FAILURE);
}

Operator_e getOperator(void) {
	if (!IS_OPERATOR(parser.curr->type)) {
		COMPTIME_ERROR("PARSER", "[line %d] Expected an operator while attempting to parse binary expression but parsed %s", parser.curr->line, tok2str[parser.curr->type]);
	} else {
		switch (parser.curr->type) {
			case TOKEN_PLUS: return PLUS;
			case TOKEN_MINUS: return MINUS;
			case TOKEN_STAR: return MULTIPLY;
			case TOKEN_SLASH: return DIVIDE;
			default: {
				COMPTIME_ERROR("PARSER", "[line %d] Expected an operator while attempting to parse binary expression but parsed %s", parser.curr->line, tok2str[parser.curr->type]);
			}
		}
	}
}

double makeDouble(void) {
	char buffer[parser.curr->len + 1];
	buffer[parser.curr->len] = '\0';
	strncpy(buffer, parser.curr->start, (size_t)parser.curr->len);
	return strtod(buffer, NULL);
}

void params(FuncDef_t *funcDef) {
	while (!parserCheck(TOKEN_CLOSE_PAREN)) {
		if (parserCheck(TOKEN_TYPE_VOID) && parserPeek() == TOKEN_CLOSE_PAREN) {
			parserConsume(TOKEN_TYPE_VOID);
			break;
		}
		Param_t param;
		if (parserCheckCType()) {
			param.type = getCType();
		}
		if (parserCheck(TOKEN_IDENTIFIER)) {
			param.identifier = *parser.curr;	
		}
		parserConsume(TOKEN_IDENTIFIER);
		addParam(param, funcDef);
		if (parserCheck(TOKEN_CLOSE_PAREN)) {
			break;
		}
		parserConsume(TOKEN_COMMA);
	}
}

bool parse(void) {
	initParser();

	while (!parserCheck(TOKEN_TERMINAL)) {
		// <program> ::= <function>* ;
		// TODO: completely rewrite this logic
		// need to handle all types of complex
		// global declarators
		// ...
		// currently only handling global vars and function defs
		if (parserCheckCType()) {
			if (isGlobalVar()) {
				varDecl(parser.stmts);
			} else if (isFunction()) {
				function();
			} else {
				COMPTIME_ERROR("PARSER", "[line %d] INVALID PROGRAM", parser.curr->line);
				exit(EXIT_FAILURE);
			}
		} else {
			COMPTIME_ERROR("PARSER", "[line %d] INVALID PROGRAM", parser.curr->line);
			exit(EXIT_FAILURE);
		}
		// TODO: other top-level productions need to be added (e.g. structs, enums, typedefs)
	}
	TerminalStmt_t *terminalStmt = newTerminalStmt();
	addStmt(parser.stmts, &terminalStmt->stmt);
	return true;
}

// ===================================================================
// prettyprint.c
// ===================================================================
#define AST_BRANCH1 "├──"
#define AST_BRANCH2 "└──"
unsigned indentation = 0;
#define PP_INDENT do { \
	for (unsigned i=0; i<indentation; i++) { \
		putchar(' '); \
		putchar(' '); \
	} \
} while (0)

#define PFP_INDENT(fout) do { \
	for (unsigned i=0; i<indentation; i++) { \
		fprintf(fout, "  "); \
	} \
} while (0)

#define pprintf(fmt, ...) { \
	putchar ('|'); \
	putchar (' '); \
	putchar (' '); \
	PP_INDENT; \
	printf(fmt, ##__VA_ARGS__); \
}

#define pfprintf(fout, fmt, ...) { \
	PFP_INDENT(fout); \
	fprintf(fout, fmt, ##__VA_ARGS__); \
}

const char *getCTypeStr(CType_e type) {
	return ctype2str[type];
}

void prettyPrintExpression(Expr_t *);
void prettyPrintParam(Param_t *param) {
	pprintf("%s Param: %s %.*s\n", AST_BRANCH1, getCTypeStr(param->type), (int)param->identifier.len, param->identifier.start); // TODO: replace me with a func when too many types for ternary
}
void prettyPrintStmt(Stmt_t *stmt);
void prettyPrintFuncDef(FuncDef_t *funcDef) {
	pprintf("FunctionDef '%.*s'\n", (int)funcDef->name.len, funcDef->name.start);
	indentation++;
	pprintf("%s ReturnType: %s\n", AST_BRANCH1, getCTypeStr(funcDef->returnType)); // TODO: replace me with a func when too many types for ternary
	for (ssize_t i=0; i<funcDef->params->len; ++i) {
		prettyPrintParam(&funcDef->params->params[i]);
	}
	for (ssize_t i=0; i<funcDef->body->len; i++) {
		prettyPrintStmt(funcDef->body->stmts[i]);
	}
	indentation--;
}

void prettyPrintVarDeclStmt(VarDeclStmt_t *varDecl) {
	if (indentation == 0) {
		pprintf("VariableDeclarationStmt:\n");
	} else {
		pprintf("%s VariableDeclarationStmt:\n", AST_BRANCH2);
	}
	indentation++;
	pprintf("%s Type: %s\n", AST_BRANCH1, getCTypeStr(varDecl->type));
	pprintf("%s Name: %.*s\n", AST_BRANCH1, (int)varDecl->identifier->len, varDecl->identifier->start);
	if (varDecl->rhs) {
		pprintf("%s Initializer: \n", AST_BRANCH1);
		indentation++;
		prettyPrintExpression(varDecl->rhs);
		indentation--;
	}
	indentation--;
}

void prettyPrintReturnStmt(ReturnStmt_t *returnStmt) {
	pprintf("%s ReturnStmt: \n", AST_BRANCH2);
	indentation++;
	prettyPrintExpression(returnStmt->expr);
	indentation--;
}

void prettyPrintIfStmt(IfStmt_t *ifStmt) {
	pprintf("%s IfStmt\n", AST_BRANCH2);
	indentation++;
	pprintf("%s Condition:\n", AST_BRANCH1);
	// pprintf("");  // double indents
	indentation++;
	prettyPrintExpression(ifStmt->ifCond);
	indentation--;
	pprintf("%s ThenStmt:\n", AST_BRANCH2);
	indentation++;
	prettyPrintStmt((Stmt_t *)&ifStmt->thenStmt);
	indentation--;
	if (ifStmt->stmt.type == IF_ELSE) {
		pprintf("%s ElseStmt:\n", AST_BRANCH2);
		indentation++;
		prettyPrintStmt((Stmt_t *)&ifStmt->elseStmt);
		indentation--;
	}
	indentation--;
}

void prettyPrintExprStmt(ExprStmt_t *exprStmt) {
	pprintf("%s ExprStmt:\n", AST_BRANCH2);
	indentation++;
	pprintf("%s Expression:\n", AST_BRANCH1);
	indentation++;
	prettyPrintExpression(exprStmt->expr);
	indentation--;
	indentation--;
}

void prettyPrintUnaryExpr(UnaryExpr_t *unaryExpr) {
	char op[15] = { 0 };
	switch (unaryExpr->op) {
		case NOT: {
			op[0] = '!';
			break;
		}
		case BITWISE_NOT: {
			op[0] = '~';
			break;
		}
		case DEREFERENCE: {
			op[0] = '*';
			break;
		}
		case POST_INCREMENT: {
			strcpy(op, "post-increment");
			break;
		}
		case PRE_INCREMENT: {
			strcpy(op, "pre-increment");
			break;
		}
		case POST_DECREMENT: {
			strcpy(op, "post-decrement");
			break;
		}
		case PRE_DECREMENT: {
			strcpy(op, "pre-decrement");
			break;
		}
		default: {
			COMPTIME_ERROR("PARSER", "[line %d] Invalid unary operator %d", parser.curr->line, unaryExpr->op);
			exit(EXIT_FAILURE);
		}
	}
	pprintf("%s UnaryExpr: %s\n", AST_BRANCH1, op);
	indentation++;
	prettyPrintExpression(unaryExpr->operand);
	indentation--;
}

void prettyPrintAccessExpr(AccessExpr_t *accessExpr) {
	char op[3] = { 0 };
	switch (accessExpr->op) {
		case MEMBER_ACCESS: {
			op[0] = '.';
			break;
		}
		case MEMBER_ACCESS_THRU_PTR: {
			op[0] = '-';
			op[1] = '>';
			break;
		}
		default: {
			COMPTIME_ERROR("PARSER", "[line %d] Invalid member access operator %d", parser.curr->line, accessExpr->op);
			exit(EXIT_FAILURE);
		}
	}
	pprintf("%s AccessExpr: %s\n", AST_BRANCH1, op);
	indentation++;
	pprintf("%s ObjectExpr:\n", AST_BRANCH1);
	indentation++;
	prettyPrintExpression(accessExpr->object);
	indentation--;
	pprintf("%s Member:\n", AST_BRANCH1);
	indentation++;
	pprintf("%s %.*s\n", AST_BRANCH2, (int)accessExpr->identifier->len, accessExpr->identifier->start);
	indentation--;
	indentation--;
}

void prettyPrintIndexExpr(IndexExpr_t *indexExpr) {
	pprintf("%s IndexExpr:\n", AST_BRANCH1);
	indentation++;
	pprintf("%s PtrExpr:\n", AST_BRANCH1);
	indentation++;
	prettyPrintExpression(indexExpr->ptr);
	indentation--;
	pprintf("%s OffsetExpr:\n", AST_BRANCH1);
	indentation++;
	prettyPrintExpression(indexExpr->offset);
	indentation--;
	indentation--;
}

void prettyPrintBinaryExpr(BinaryExpr_t *binExpr) {
	char op;
	switch (binExpr->op) {
		case PLUS: {
			op = '+';
			break;
		}
		case MINUS: {
			op = '-';
			break;
		}
		case MULTIPLY: {
			op = '*';
			break;
		}
		case DIVIDE: {
			op = '/';
			break;
		}
		case MODULO: {
			op = '%';
			break;
		}
		case COMMA: {
			op = ',';
			break;
		}
		default: {
			COMPTIME_ERROR("PARSER", "[line %d] Invalid binary operator %d", parser.curr->line, binExpr->op);
		}
	}
	pprintf("%s BinaryExpr: %c\n", AST_BRANCH1, op);
	indentation++;
	prettyPrintExpression(binExpr->L_op);
	prettyPrintExpression(binExpr->R_op);
	indentation--;
}

void prettyPrintCallExpr(CallExpr_t *callExpr) {
	pprintf("%s CallExpr:\n", AST_BRANCH1);
	indentation++;
	pprintf("%s Callee:\n", AST_BRANCH1);
	indentation++;
	prettyPrintExpression(callExpr->callee);
	indentation--;
	pprintf("%s Args:\n", AST_BRANCH1);
	indentation++;
	for (unsigned i=0; i<callExpr->args->len; i++) {
		prettyPrintExpression(callExpr->args->exprs[i]);
	}
	indentation--;
}

void prettyPrintTernaryExpr(TernaryExpr_t *ternaryExpr) {
	pprintf("%s TernaryExpr:\n", AST_BRANCH1);
	indentation++;

	pprintf("%s Condition:\n", AST_BRANCH1);
	indentation++;
	prettyPrintExpression(ternaryExpr->condition);
	indentation--;
	pprintf("%s ThenExpr:\n", AST_BRANCH1);
	indentation++;
	prettyPrintExpression(ternaryExpr->thenExpr);
	indentation--;
	pprintf("%s ElseExpr:\n", AST_BRANCH1);
	indentation++;
	prettyPrintExpression(ternaryExpr->elseExpr);
	indentation--;

	indentation--;
}

void prettyPrintAssignmentExpr(AssignExpr_t *assignExpr) {
	pprintf("%s AssignmentExpr: \n", AST_BRANCH1);
	indentation++;
	pprintf("%s Target: \n", AST_BRANCH1);
	indentation++;
	prettyPrintExpression(assignExpr->target);
	indentation--;
	pprintf("%s RHS: \n", AST_BRANCH1);
	indentation++;
	prettyPrintExpression(assignExpr->rhs);
	indentation--;
	indentation--;
}

void prettyPrintIdentifierExpr(IdentifierExpr_t *identifierExpr) {
	pprintf("%s IdentifierExpr: %.*s\n", AST_BRANCH2, (int)identifierExpr->identifier->len, identifierExpr->identifier->start);
}

void prettyPrintStringExpr(Expr_t *str) {
	pprintf("%s StringExpr: %s\n", AST_BRANCH2, str->val.str);
}

void prettyPrintCharExpr(Expr_t *charExpr) {
	pprintf("%s CharExpr: %s\n", AST_BRANCH2, charExpr->val.str);
}

void prettyPrintArrayLiteralExpr(ArrayLiteral_t *arrayLiteral) {
	pprintf("%s ArrayLiteralExpr:\n", AST_BRANCH1);
	indentation++;
	for (unsigned i=0; i<arrayLiteral->elements->len; i++) {
		pprintf("%s Element %u:\n", AST_BRANCH2, i);
		indentation++;
		prettyPrintExpression(arrayLiteral->elements->exprs[i]);
		indentation--;
	}
	indentation--;
}

void prettyPrintNumExpr(Expr_t *num) {
	pprintf("%s NumExpr: %g\n", AST_BRANCH2, num->val.num);
}

void prettyPrintExpression(Expr_t *expr) {
	switch(expr->type) {
		case BINOP: {
			prettyPrintBinaryExpr((BinaryExpr_t *)expr);
			break;
		}
		case TERNOP: {
			prettyPrintTernaryExpr((TernaryExpr_t *)expr);
			break;
		}
		case UNOP: {
			prettyPrintUnaryExpr((UnaryExpr_t *)expr);
			break;
		}
		case INDEX_EXPR: {
			prettyPrintIndexExpr((IndexExpr_t *)expr);
			break;
		}
		case MEMBER_ACCESS_EXPR: {
			prettyPrintAccessExpr((AccessExpr_t *)expr);
			break;
		}
		case ASSIGNMENT: {
			prettyPrintAssignmentExpr((AssignExpr_t *)expr);
			break;
		}
		case IDENTIFIER: {
			prettyPrintIdentifierExpr((IdentifierExpr_t *)expr);
			break;
		}
		case CALL: {
			prettyPrintCallExpr((CallExpr_t *)expr);
			break;
		}
		case STRING: {
			prettyPrintStringExpr(expr);
			break;
		}
		case CHAR_LITERAL: {
			prettyPrintCharExpr(expr);
			break;
		}
		case ARRAY_LITERAL: {
			prettyPrintArrayLiteralExpr((ArrayLiteral_t *)expr);
			break;
		}
		case NUMBER: {
			prettyPrintNumExpr(expr);
			break;
		}
		default: {
			COMPTIME_ERROR("PARSER", "Error while pretty printing");
		}
	}
}

void prettyPrintStmt(Stmt_t *stmt) {
	switch (stmt->type) {
		case FUNC_DEF: {
			prettyPrintFuncDef((FuncDef_t *)stmt);
			break;	
		}
		case RETURN: {
			prettyPrintReturnStmt((ReturnStmt_t *)stmt);
			break;
		}
		case VAR_DECL: {
			prettyPrintVarDeclStmt((VarDeclStmt_t *)stmt);
			break;
		}
		case IF:
		case IF_ELSE: {
			prettyPrintIfStmt((IfStmt_t *)stmt);
			break;
		}
		case EXPR: {
			prettyPrintExprStmt((ExprStmt_t *)stmt);
			break;
		}
	}
}

void prettyPrint(void) {
	printf("\nPRETTY PRINTING...\n");
	printf("__________________\n\n");
	pprintf("Program\n");
	// pprintf("|\n");
	for (ssize_t idx=0; idx<parser.stmts->len; ++idx) {
		prettyPrintStmt(parser.stmts->stmts[idx]);	
	}
	printf("\nDONE PRETTY PRINTING...\n");
	printf("__________________\n\n");
}

void prettyPrintX86FuncDef(X86_FuncDef_t *funcDef);
void prettyPrintMovInstr(X86_MovInstr_t *movInstr);
void prettyPrintRetInstr(X86_RetInstr_t *retInstr);
void prettyPrintInstr(Instr_t *instr) {
	switch (instr->type) {
		case X86_FUNC_DEF: {
			prettyPrintX86FuncDef((X86_FuncDef_t *)instr);
			break;	
		}
		case MOV: {
			prettyPrintMovInstr((X86_MovInstr_t *)instr);
			break;
		}
		case RET: {
			prettyPrintRetInstr((X86_RetInstr_t *)instr);
			break;
		}
	}
}

void prettyPrintAsm(void) {
	printf("\nPRETTY PRINTING ASM...\n");
	printf("__________________\n\n");
	pprintf("Assembly\n");
	// pprintf("|\n");
	for (ssize_t idx=0; idx<codeGenerator.instrs->len; ++idx) {
		prettyPrintInstr(codeGenerator.instrs->instrs[idx]);	
	}
	printf("\nDONE PRETTY PRINTING...\n");
	printf("__________________\n\n");
}

void prettyPrintX86FuncDef(X86_FuncDef_t *funcDef) {
	pprintf("X86 FunctionDef '%.*s'\n", (int)funcDef->CFuncDef->name.len, funcDef->CFuncDef->name.start);
	indentation++;
	for (ssize_t i=0; i<funcDef->instrs->len; i++) {
		prettyPrintInstr(funcDef->instrs->instrs[i]);
	}
	indentation--;
}

void prettyPrintX86Operand(X86_Operand_t operand);
void prettyPrintMovInstr(X86_MovInstr_t *movInstr) {
	pprintf("%s MOV:\n", AST_BRANCH1);
	indentation++;
	pprintf("%s dst:\n", AST_BRANCH2);
	prettyPrintX86Operand(movInstr->dst);
	pprintf("%s src:\n", AST_BRANCH2);
	prettyPrintX86Operand(movInstr->src);
	indentation--;
}

void prettyPrintRetInstr(X86_RetInstr_t *retInstr) {
	pprintf("%s RET\n", AST_BRANCH1);
}

void prettyPrintX86Operand(X86_Operand_t operand) {
	indentation++;
	switch (operand.type) {
		case IMMEDIATE: {
			pprintf("%s IMMEDIATE: %llu\n", AST_BRANCH1, operand.operand.imm);
			break;
		}
		case REGISTER: {
			switch (operand.operand.reg.reg) {
				case EAX: {
					pprintf("%s X86 REGISTER: EAX\n", AST_BRANCH1);
					break;
				}
			}
			break;
		}
	}
	indentation--;
}


void writeX86FuncDef(FILE *fout, X86_FuncDef_t *funcDef);
void writeMovInstr(FILE *fout, X86_MovInstr_t *movInstr);
void writeRetInstr(FILE *fout, X86_RetInstr_t *retInstr);
void writeInstr(FILE *fout, Instr_t *instr) {
	switch (instr->type) {
		case X86_FUNC_DEF: {
			writeX86FuncDef(fout, (X86_FuncDef_t *)instr);
			break;	
		}
		case MOV: {
			writeMovInstr(fout, (X86_MovInstr_t *)instr);
			break;
		}
		case RET: {
			writeRetInstr(fout, (X86_RetInstr_t *)instr);
			break;
		}
	}
}

void writeX86FuncDef(FILE *fout, X86_FuncDef_t *funcDef) {
	indentation++;
	pfprintf(fout, ".globl %.*s\n", (int)funcDef->CFuncDef->name.len, funcDef->CFuncDef->name.start);
	indentation--;
	pfprintf(fout, "%.*s:\n", (int)funcDef->CFuncDef->name.len, funcDef->CFuncDef->name.start);
	indentation++;
	for (ssize_t i=0; i<funcDef->instrs->len; i++) {
		writeInstr(fout, funcDef->instrs->instrs[i]);
	}
	indentation--;
}

void writeX86Operand(FILE *fout, X86_Operand_t operand);
void writeMovInstr(FILE *fout, X86_MovInstr_t *movInstr) {
	pfprintf(fout, "mov");
	writeX86Operand(fout, movInstr->src);
	fprintf(fout, ",");
	writeX86Operand(fout, movInstr->dst);
	pfprintf(fout,"\n");
}

void writeRetInstr(FILE *fout, X86_RetInstr_t *retInstr) {
	pfprintf(fout, "ret\n");
}

void writeX86Operand(FILE *fout, X86_Operand_t operand) {
	switch (operand.type) {
		case IMMEDIATE: {
			fprintf(fout, " $%llu", operand.operand.imm);
			break;
		}
		case REGISTER: {
			switch (operand.operand.reg.reg) {
				case EAX: {
					fprintf(fout, " %%eax");
					break;
				}
			}
			break;
		}
	}
}

void writeAsm(const char *pp) {
	size_t johnsAsmFileNameLen = srcLen + 2;
	char johnsAssembly[johnsAsmFileNameLen];
	johnsAssembly[johnsAsmFileNameLen] = '\0';
	strcpy(johnsAssembly, pp); 
	johnsAssembly[johnsAsmFileNameLen - 3] = 'j';
	johnsAssembly[johnsAsmFileNameLen - 2] = '.';
	johnsAssembly[johnsAsmFileNameLen - 1] = 's';

	FILE *codeGeneratorOut = fopen(johnsAssembly, "w");

	// TODO: write the actual asm
	for (ssize_t idx=0; idx<codeGenerator.instrs->len; ++idx) {
		writeInstr(codeGeneratorOut, codeGenerator.instrs->instrs[idx]);	
	}

	#ifdef __linux__
		pfprintf(codeGeneratorOut, ".section .note.GNU-stack,\"\",@progbits\n");
	#endif
}

// ===================================================================
// preprocessor.c
// ===================================================================
void runPreprocessor(const char *src, char *pp) {
	pp[srcLen] = '\0';
	strcpy(pp, src); pp[srcLen - 1] = 'i';
	printf("Going to run: gcc -E -P %s -o %s\n", src, pp);
	char pp_cmd[2 * srcLen + 16];
	sprintf(pp_cmd, "gcc -E -P %s -o %s", src, pp);
	printf("%s\n", pp_cmd);
	if (system(pp_cmd) < 0) {
		perror(": system");
		exit(EXIT_FAILURE);
	}
}

// ===================================================================
// compiler.c
// ===================================================================
char *readSource(const char *pp) {
	FILE *fh = fopen(pp, "r");
	if (!fh) {
		char src[srcLen + 1];
		strcpy(src, pp);
		src[srcLen - 1] = 'c';
		fprintf(stderr, "Cannot open %s\n", src);
		exit(EXIT_FAILURE);
	}
	fseek(fh, 0, SEEK_END);
	size_t bytesRead = (size_t)ftell(fh);
	rewind(fh);
	char *src = (char *)malloc(bytesRead + 1);
	fread(src, bytesRead, 1, fh);
	fclose(fh);
	src[bytesRead] = '\0';
	printf("src\n%s\n", src);
	return src;
}

void compile2(const char *pp, char *assembly) {
	assembly[srcLen] = '\0';
	strcpy(assembly, pp); assembly[srcLen - 1] = 's';
	// the real compiler
	char *src = readSource(pp);
	bool lexrc = lex(src);
	bool parserc = parse();
	prettyPrint();	// TODO: add guard me with a cmdline flag
	bool codegenrc = codegen();
	prettyPrintAsm();
	writeAsm(pp);
	free(src);
	teardown();  // TODO: free AST / codegen nodes
	if (ONLY_LEX) {
		lexrc ? exit(EXIT_SUCCESS) : exit(EXIT_FAILURE);
	}
	if (ONLY_PARSE) {
		parserc ? exit(EXIT_SUCCESS) : exit(EXIT_FAILURE);
	}
	if (ONLY_CODEGEN) {
		codegenrc ? exit(EXIT_SUCCESS) : exit(EXIT_FAILURE);
	}
}

void compile(const char *pp, char *assembly) {
	assembly[srcLen] = '\0';
	strcpy(assembly, pp); assembly[srcLen - 1] = 's';
	char asm_cmd[2 * srcLen + 16 + 56];
	sprintf(asm_cmd, "gcc %s -O -S -o %s -fno-asynchronous-unwind-tables -fcf-protection=none", pp, assembly);
	printf("%s\n", asm_cmd);
	if (system(asm_cmd) < 0) {
		perror(": system");
		exit(EXIT_FAILURE);
	}
	compile2(pp, assembly);
	if (!retainPreProcessedSource && remove(pp)) {
		perror(": remove");
		exit(EXIT_FAILURE);
	}
}


// ===================================================================
// assembler.c
// ===================================================================
void assemble(const char *assembly, char *binary) {
	if (!ONLY_EMITASM) {
		binary[srcLen - 2] = '\0';
		strncpy(binary, assembly, srcLen - 2); 
		char bin_cmd[2 * srcLen + 8];
		sprintf(bin_cmd, "gcc %s -o %s", assembly, binary);
		printf("%s\n", bin_cmd);
		if (system(bin_cmd) < 0) {
			perror(": system");
			exit(EXIT_FAILURE);
		}
		if (remove(assembly)) {
			perror(": remove");
			exit(EXIT_FAILURE);
		}
	}
}

// ===================================================================
// main.c
// ===================================================================
static struct option longOptions[] = {
	{ "lex", no_argument, NULL, 'l' },
	{ "parse", no_argument, NULL, 'p' },
	{ "codegen", no_argument, NULL, 'c'},
	{ "emit-asm", no_argument, NULL, 'S'},
	{ "retain-pp", no_argument, NULL, 'E'},
	{ 0, 0, 0, 0 }
};

int main(int argc, char *argv[]) {
	/**
	 * This is the entry point to the compiler *driver*
	 * The compiler driver is an orchestrator of the compiler pipeline
	 * 1. preprocess: Accept input *.c file, pass it to preprocessor, emit *.i
	 * 2. compile: Pass *.i file to compiler, compile, emit *.s, delete *.i
	 * 3. assemble: Pass *.s to assembler, assemble & link, emit binary, delete *.s
	 */
	if (argc <= 1) {
		usage();
		exit(1);
	}

	int opt;
	while ((opt = getopt_long(argc, argv, "lpcSE", longOptions, NULL)) != -1) {
		switch (opt) {
			case 'l': {
				mode = JCC_LEX_ONLY;
				break;
			}
			case 'p': {
				mode = JCC_PARSE_ONLY;
				break;
			}
			case 'c': {
				mode = JCC_CODEGEN_ONLY;
				break;
			}
			case 'E': {
				retainPreProcessedSource = true;
				break;
			}
			case 'S': {
				mode = JCC_EMITASM_ONLY;
				break;
			}
		}
	}

	char *src = argv[optind]; srcLen = strlen(src);
	if (strcmp(&src[srcLen - 2], ".c")) {
		fprintf(stderr, "error: %s does not have expected '.c' extension\n", src);
		exit(1);
	}

	char pp[srcLen + 1];
	char assembly[srcLen + 1];
	char binary[srcLen - 1];
	runPreprocessor(src, pp);
	compile(pp, assembly);
	assemble(assembly, binary);

	return 0;
}
