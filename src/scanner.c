// Line-break rules of the BAML parser (`line_break_ends_expr` in its expr.rs):
// a call, an index or a template tag never attaches across a line break, and
// after a line break a `-` glued to its operand starts a new expression.
// Both markers are empty tokens that say the next character may continue the
// expression before it.

#include "tree_sitter/parser.h"

#include <wctype.h>

enum TokenType {
  CALL_MARKER,
  MINUS_MARKER,
  ERROR_SENTINEL,
};

void *tree_sitter_baml_external_scanner_create(void) { return NULL; }

void tree_sitter_baml_external_scanner_destroy(void *payload) { (void)payload; }

unsigned tree_sitter_baml_external_scanner_serialize(void *payload, char *buffer) {
  (void)payload;
  (void)buffer;
  return 0;
}

void tree_sitter_baml_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {
  (void)payload;
  (void)buffer;
  (void)length;
}

// `[]` belongs to an array type, never to an index.
static bool scan_index_open(TSLexer *lexer) {
  lexer->advance(lexer, false);
  while (iswspace(lexer->lookahead)) {
    lexer->advance(lexer, false);
  }
  return lexer->lookahead != ']';
}

static bool scan_minus(TSLexer *lexer, bool after_newline) {
  lexer->advance(lexer, false);
  if (lexer->lookahead == '=' || lexer->lookahead == '>') {
    return false;
  }
  if (!after_newline || iswspace(lexer->lookahead) || lexer->eof(lexer)) {
    return true;
  }
  // A comment also separates the `-` from its operand.
  if (lexer->lookahead != '/') {
    return false;
  }
  lexer->advance(lexer, false);
  return lexer->lookahead == '/' || lexer->lookahead == '*';
}

bool tree_sitter_baml_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols) {
  (void)payload;
  if (valid_symbols[ERROR_SENTINEL]) {
    return false;
  }

  bool after_newline = false;
  while (iswspace(lexer->lookahead)) {
    after_newline = after_newline || lexer->lookahead == '\n';
    lexer->advance(lexer, true);
  }
  lexer->mark_end(lexer);

  if (valid_symbols[CALL_MARKER] && !after_newline) {
    if (lexer->lookahead == '(' || lexer->lookahead == '`') {
      lexer->result_symbol = CALL_MARKER;
      return true;
    }
    if (lexer->lookahead == '[') {
      lexer->result_symbol = CALL_MARKER;
      return scan_index_open(lexer);
    }
  }

  if (valid_symbols[MINUS_MARKER] && lexer->lookahead == '-') {
    lexer->result_symbol = MINUS_MARKER;
    return scan_minus(lexer, after_newline);
  }

  return false;
}
