/* Don't generate functions we don't need */
%option nounput noyywrap

/* Generate a scanner that's thread safe */
%option reentrant stack
%x COMMENT
%x LITERAL

/* Generate "_tokenizer" rather than "yy" as a prefix */
%option prefix="_tokenizer"

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tokenizer.h"

struct _token_scanner {
  void * handle;
  yyscan_t scanner;
  TOKEN_READER reader;
  int enable_space;
};

/* Define the type yyextra for reentrant mode */
#define YY_EXTRA_TYPE TOKEN_SCANNER

/* Define YY_INPUT */
#define YY_INPUT(buf, result, max_size) \
  do { \
    TOKEN_SCANNER scanner = yyextra; \
    int n = 0; \
    if (scanner && scanner->reader) { \
      scanner->reader(scanner->handle, (buf), &n, (int)(max_size)); \
    } \
    (result) = (n > 0) ? (yy_size_t)n : YY_NULL; \
  } while (0)

/* Disable features we do not need. */
#define YY_NEVER_INTERACTIVE 1
#define YY_NO_INPUT 1
#if (defined(_WIN32) || defined(_WIN64) || defined(_M_ARM64))
#define YY_NO_UNISTD_H 1
#endif
%}

DIGIT     [0-9]
LETTER    [a-zA-Z_$]
WS        [ \t\v\f\r]

KEYWORD   {LETTER}[0-9a-zA-Z_$]*
INTEGER   {DIGIT}+
DOUBLE    ({DIGIT}+\.{DIGIT}+|\.{DIGIT}+)
FLOAT     ({INTEGER}|{DOUBLE})([eE][+-]?{DIGIT}+)
HEXANUM   [0][xX][0-9a-fA-F]+

SP        (u8|u|U|L)
/* Escape sequences: simple, octal, hex, universal character names */
ES        (\\(['"\?\\abfnrtv]|[0-7]{1,3}|x[a-fA-F0-9]+|u[0-9a-fA-F]{4}|U[0-9a-fA-F]{8}))

SPACE     {WS}+

%%

 /* attempting to match and capture an entire multi-line
    comment could strain lex's buffers, so we match the
    beginning, then deal with the ensuing characters,
    until the end */

"/*"                            {
  yy_push_state( COMMENT, yyscanner);
  return TOKEN_COMMENTBEG;
}
<COMMENT>[^*\n]+                        { return TOKEN_COMMENTSTR; }
<COMMENT>"*"+[^*/\n]*                   { return TOKEN_COMMENTSTR; }
<COMMENT>\n                             { return TOKEN_COMMENTSTR; }
<COMMENT>"*/"                           {
  yy_pop_state( yyscanner );
  return TOKEN_COMMENTEND;
}
 /* unterminated comment: report an end token and leave COMMENT */
<COMMENT><<EOF>>                        {
  yy_pop_state( yyscanner );
  yyterminate();
}

 /* attempting to match and capture an entire multi-line
    string could strain lex's buffers, so we match the
    beginning, then deal with the ensuing characters,
    until the end.
    Encapsulator is <quotation>
    Encapsulator is escaped with <quotation><quotation> */

({SP}?\")                               {
  yy_push_state( LITERAL, yyscanner);
  return TOKEN_LITERALBEG;
}
<LITERAL>([^\\\"\n]+|{ES}|"\"\"")       { return TOKEN_LITERALSTR; }
 /* backslash + newline (line continuation): absorb silently,
    push no token, resume scanning at the next character */
<LITERAL>\\\n                           { }
 /* backslash + any other char: absorb both as literal content */
<LITERAL>\\.                            { return TOKEN_LITERALSTR; }
 /* safety net: lone backslash at end of buffer */
<LITERAL>\\                             { return TOKEN_LITERALSTR; }
<LITERAL>\n                             { return TOKEN_LITERALSTR; }
<LITERAL>"\""                           {
  yy_pop_state( yyscanner );
  return TOKEN_LITERALEND;
}
 /* unterminated string: report an end token and leave LITERAL */
<LITERAL><<EOF>>                        {
  yy_pop_state( yyscanner );
  yyterminate();
}

 /* single-line comments can be handled the default way.
    The yytext variable is provided by lex and points
    to the characters that match the regex */

"//"[^\r\n]*                            { return TOKEN_COMMENT; }

 /* Directives */
^[ \t]*#[^\r\n]*                        { return TOKEN_DIRECTIVE; }

 /* Numbers, whitespace, operators and keywords */
{HEXANUM}                               { return TOKEN_HEXANUM; }
{FLOAT}                                 { return TOKEN_FLOAT; }
{DOUBLE}                                { return TOKEN_DOUBLE; }
{INTEGER}                               { return TOKEN_INTEGER; }
{SPACE}                                 { return TOKEN_SPACE; }
"=="                                    { return TOKEN_ISEQUAL; }
">="                                    { return TOKEN_ISEQMORE; }
"<="                                    { return TOKEN_ISEQLESS; }
"!="                                    { return TOKEN_ISNOTEQ; }
"<>"                                    { return TOKEN_ISNOTEQ; }
":="                                    { return TOKEN_ASSIGN; }
"<<"                                    { return TOKEN_POPLEFT; }
">>"                                    { return TOKEN_PUSHRIGHT; }
"++"                                    { return TOKEN_INCREMENT; }
"--"                                    { return TOKEN_DECREMENT; }
"**"                                    { return TOKEN_POWER; }
"&&"                                    { return TOKEN_AND; }
"||"                                    { return TOKEN_OR; }
{KEYWORD}                               { return TOKEN_KEYWORD; }

 /* Fallback for single characters and newlines.
    A NUL byte must not be silently treated as EOF by the caller:
    report it as TOKEN_ERROR instead. */
.|\n                                    {
  return (yytext[0] != 0 ? (unsigned char) yytext[0] : TOKEN_ERROR);
}
%%

typedef int (*_callback)(void *, int, const char *);

TOKEN_SCANNER
tokenizer_init(void * handle, TOKEN_READER reader)
{
  TOKEN_SCANNER scanner = (TOKEN_SCANNER) malloc(sizeof(struct _token_scanner));
  if (scanner == 0)
    return 0;
  memset(scanner, 0, sizeof(struct _token_scanner));
  /* init the lexer and attach our struct to yyextra */
  if (yylex_init_extra(scanner, &(scanner->scanner)) != 0)
  {
    free(scanner);
    return 0;
  }
  scanner->handle = handle;
  scanner->reader = reader;
  return scanner;
}

void tokenizer_free(TOKEN_SCANNER scanner)
 {
  if (scanner == 0 || scanner->scanner == 0)
    return;
  /* finalize */
  yylex_destroy(scanner->scanner);
  free(scanner);
}

void tokenizer_scan(TOKEN_SCANNER scanner, TOKEN_CALLBACK callback)
{
  int r;
  /* lex call YY_INPUT until the reader return 0 (EOF) */
  while ((r = yylex(scanner->scanner)) > 0)
  {
    /* bypass space if disabled */
    if (r == TOKEN_SPACE && !scanner->enable_space)
      continue;
    /* call the user supplied function with rule and yytext of the match,
       then stop scan if it returns non-zero */
    if (callback(scanner->handle, r, yyget_text(scanner->scanner)) != 0)
      break;
  }
}

void tokenizer_lex(TOKEN_SCANNER scanner, int * token, const char ** text)
{
  int r = 0;
  for (;;)
  {
    /* each time yylex finds a word, it returns nonzero, and it resumes
       where it left off when we call it again */
    r = yylex(scanner->scanner);
    if (r <= 0)
    {
      /* return on EOF or error */
      break;
    }

    /* bypass space if disabled */
    if (r != TOKEN_SPACE || scanner->enable_space)
    {
      /* return token */
      *text = yyget_text(scanner->scanner);
      break;
    }
  }
  *token = r;
}

int tokenizer_state(TOKEN_SCANNER scanner)
{
  struct yyguts_t * yyg = (struct yyguts_t*)(scanner->scanner);
  return YY_START;
}

void tokenizer_clear(TOKEN_SCANNER scanner)
{
  /* reset start condition stack */
  while (tokenizer_state(scanner) != INITIAL)
  {
    yy_pop_state(scanner->scanner);
  }
  /* flush internal buffer for reuse on a new stream */
  yyrestart(NULL, scanner->scanner);
}

void tokenizer_enable_space(TOKEN_SCANNER scanner)
{
  scanner->enable_space = 1;
}

void tokenizer_disable_space(TOKEN_SCANNER scanner)
{
  scanner->enable_space = 0;
}
