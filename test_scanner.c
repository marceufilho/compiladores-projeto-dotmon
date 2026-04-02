#define TEST_MODE
#include "dotmon.c"
#include <assert.h>

static int tests_run = 0;
static int tests_passed = 0;

#define RUN_TEST(fn) do { \
    printf("  %-45s", #fn); \
    tests_run++; \
    fn(); \
    tests_passed++; \
    printf("PASS\n"); \
} while (0)

/* Helper: scan first token from source string */
static Token first_token(const char *src) {
    Scanner s;
    scanner_init(&s, src);
    return scan_token(&s);
}

/* ========== scanner_init ========== */

static void test_scanner_init(void) {
    Scanner s;
    scanner_init(&s, "abc");
    assert(s.start == 0);
    assert(s.current == 0);
    assert(s.line == 1);
    assert(s.column == 1);
    assert(s.length == 3);
}

/* ========== is_at_end ========== */

static void test_is_at_end_empty(void) {
    Scanner s;
    scanner_init(&s, "");
    assert(is_at_end(&s) == true);
}

static void test_is_at_end_not_empty(void) {
    Scanner s;
    scanner_init(&s, "x");
    assert(is_at_end(&s) == false);
}

/* ========== peek / peek_next ========== */

static void test_peek(void) {
    Scanner s;
    scanner_init(&s, "ab");
    assert(peek(&s) == 'a');
    assert(s.current == 0); /* doesn't advance */
}

static void test_peek_at_end(void) {
    Scanner s;
    scanner_init(&s, "");
    assert(peek(&s) == '\0');
}

static void test_peek_next(void) {
    Scanner s;
    scanner_init(&s, "ab");
    assert(peek_next(&s) == 'b');
}

static void test_peek_next_at_end(void) {
    Scanner s;
    scanner_init(&s, "a");
    assert(peek_next(&s) == '\0');
}

/* ========== advance_char ========== */

static void test_advance_char(void) {
    Scanner s;
    scanner_init(&s, "ab");
    char c = advance_char(&s);
    assert(c == 'a');
    assert(s.current == 1);
    assert(s.column == 2);
    assert(s.line == 1);
}

static void test_advance_char_newline(void) {
    Scanner s;
    scanner_init(&s, "\nb");
    advance_char(&s);
    assert(s.line == 2);
    assert(s.column == 1);
}

/* ========== match_char ========== */

static void test_match_char_success(void) {
    Scanner s;
    scanner_init(&s, "ab");
    assert(match_char(&s, 'a') == true);
    assert(s.current == 1);
}

static void test_match_char_fail(void) {
    Scanner s;
    scanner_init(&s, "ab");
    assert(match_char(&s, 'x') == false);
    assert(s.current == 0);
}

/* ========== make_token / make_invalid_token ========== */

static void test_make_token(void) {
    Scanner s;
    scanner_init(&s, "abc");
    s.start = 0;
    s.token_line = 1;
    s.token_column = 1;
    advance_char(&s);
    advance_char(&s);
    advance_char(&s);
    Token t = make_token(&s, TK_IDENTIFIER);
    assert(t.type == TK_IDENTIFIER);
    assert(strcmp(t.lexeme, "abc") == 0);
    assert(t.line == 1);
    assert(t.column == 1);
    free_token(&t);
}

static void test_make_invalid_token(void) {
    Scanner s;
    scanner_init(&s, "x");
    s.token_line = 5;
    s.token_column = 10;
    Token t = make_invalid_token(&s, "test error");
    assert(t.type == TK_INVALID);
    assert(strcmp(t.lexeme, "test error") == 0);
    assert(t.line == 5);
    assert(t.column == 10);
    free_token(&t);
}

/* ========== is_identifier_start / is_identifier_part ========== */

static void test_identifier_start(void) {
    assert(is_identifier_start('a') == true);
    assert(is_identifier_start('Z') == true);
    assert(is_identifier_start('_') == true);
    assert(is_identifier_start('0') == false);
    assert(is_identifier_start('+') == false);
}

static void test_identifier_part(void) {
    assert(is_identifier_part('a') == true);
    assert(is_identifier_part('Z') == true);
    assert(is_identifier_part('_') == true);
    assert(is_identifier_part('5') == true);
    assert(is_identifier_part('+') == false);
}

/* ========== skip_whitespace_and_comments ========== */

static void test_skip_spaces_tabs(void) {
    Scanner s;
    scanner_init(&s, "   \t  x");
    skip_whitespace_and_comments(&s);
    assert(peek(&s) == 'x');
}

static void test_skip_newlines(void) {
    Scanner s;
    scanner_init(&s, "\n\n\nx");
    skip_whitespace_and_comments(&s);
    assert(s.line == 4);
    assert(peek(&s) == 'x');
}

static void test_skip_line_comment(void) {
    Scanner s;
    scanner_init(&s, "// comment\nx");
    skip_whitespace_and_comments(&s);
    assert(peek(&s) == 'x');
    assert(s.line == 2);
}

static void test_skip_block_comment(void) {
    Scanner s;
    scanner_init(&s, "/* block */x");
    skip_whitespace_and_comments(&s);
    assert(peek(&s) == 'x');
}

static void test_skip_mixed_whitespace_comments(void) {
    Scanner s;
    scanner_init(&s, "  // line\n  /* block */ \n  x");
    skip_whitespace_and_comments(&s);
    assert(peek(&s) == 'x');
}

/* ========== scan_identifier ========== */

static void test_scan_identifier(void) {
    Token t = first_token("nivel");
    assert(t.type == TK_IDENTIFIER);
    assert(strcmp(t.lexeme, "nivel") == 0);
    free_token(&t);
}

static void test_scan_identifier_with_underscore(void) {
    Token t = first_token("my_var");
    assert(t.type == TK_IDENTIFIER);
    assert(strcmp(t.lexeme, "my_var") == 0);
    free_token(&t);
}

static void test_scan_identifier_with_digits(void) {
    Token t = first_token("var123");
    assert(t.type == TK_IDENTIFIER);
    assert(strcmp(t.lexeme, "var123") == 0);
    free_token(&t);
}

/* ========== All Keywords ========== */

static void test_keyword_baby(void) {
    Token t = first_token("Baby");
    assert(t.type == TK_TYPE_BABY);
    free_token(&t);
}

static void test_keyword_pup(void) {
    Token t = first_token("Pup");
    assert(t.type == TK_TYPE_PUP);
    free_token(&t);
}

static void test_keyword_rook(void) {
    Token t = first_token("Rook");
    assert(t.type == TK_TYPE_ROOK);
    free_token(&t);
}

static void test_keyword_champ(void) {
    Token t = first_token("Champ");
    assert(t.type == TK_TYPE_CHAMP);
    free_token(&t);
}

static void test_keyword_moji(void) {
    Token t = first_token("Moji");
    assert(t.type == TK_TYPE_MOJI);
    free_token(&t);
}

static void test_keyword_bit(void) {
    Token t = first_token("Bit");
    assert(t.type == TK_TYPE_BIT);
    free_token(&t);
}

static void test_keyword_evo(void) {
    Token t = first_token("Evo");
    assert(t.type == TK_KW_EVO);
    free_token(&t);
}

static void test_keyword_failevo(void) {
    Token t = first_token("FailEvo");
    assert(t.type == TK_KW_FAILEVO);
    free_token(&t);
}

static void test_keyword_altevo(void) {
    Token t = first_token("AltEvo");
    assert(t.type == TK_KW_ALTEVO);
    free_token(&t);
}

static void test_keyword_jam(void) {
    Token t = first_token("Jam");
    assert(t.type == TK_KW_JAM);
    free_token(&t);
}

static void test_keyword_skip(void) {
    Token t = first_token("Skip");
    assert(t.type == TK_KW_SKIP);
    free_token(&t);
}

static void test_keyword_xros(void) {
    Token t = first_token("Xros");
    assert(t.type == TK_KW_XROS);
    free_token(&t);
}

static void test_keyword_send(void) {
    Token t = first_token("Send");
    assert(t.type == TK_KW_SEND);
    free_token(&t);
}

static void test_keyword_loop(void) {
    Token t = first_token("Loop");
    assert(t.type == TK_KW_LOOP);
    free_token(&t);
}

static void test_keyword_spiral(void) {
    Token t = first_token("Spiral");
    assert(t.type == TK_KW_SPIRAL);
    free_token(&t);
}

static void test_keyword_world(void) {
    Token t = first_token("World");
    assert(t.type == TK_KW_WORLD);
    free_token(&t);
}

static void test_keyword_core(void) {
    Token t = first_token("Core");
    assert(t.type == TK_KW_CORE);
    free_token(&t);
}

static void test_keyword_call(void) {
    Token t = first_token("Call");
    assert(t.type == TK_KW_CALL);
    free_token(&t);
}

static void test_keyword_show(void) {
    Token t = first_token("Show");
    assert(t.type == TK_KW_SHOW);
    free_token(&t);
}

static void test_keyword_ask(void) {
    Token t = first_token("Ask");
    assert(t.type == TK_KW_ASK);
    free_token(&t);
}

static void test_keyword_start(void) {
    Token t = first_token("Start");
    assert(t.type == TK_KW_START);
    free_token(&t);
}

static void test_keyword_finish(void) {
    Token t = first_token("Finish");
    assert(t.type == TK_KW_FINISH);
    free_token(&t);
}

static void test_bool_true(void) {
    Token t = first_token("true");
    assert(t.type == TK_BOOL_LITERAL);
    assert(strcmp(t.lexeme, "true") == 0);
    free_token(&t);
}

static void test_bool_false(void) {
    Token t = first_token("false");
    assert(t.type == TK_BOOL_LITERAL);
    assert(strcmp(t.lexeme, "false") == 0);
    free_token(&t);
}

/* ========== scan_number ========== */

static void test_scan_integer(void) {
    Token t = first_token("42");
    assert(t.type == TK_INT_LITERAL);
    assert(strcmp(t.lexeme, "42") == 0);
    free_token(&t);
}

static void test_scan_float(void) {
    Token t = first_token("3.14");
    assert(t.type == TK_FLOAT_LITERAL);
    assert(strcmp(t.lexeme, "3.14") == 0);
    free_token(&t);
}

static void test_scan_integer_zero(void) {
    Token t = first_token("0");
    assert(t.type == TK_INT_LITERAL);
    assert(strcmp(t.lexeme, "0") == 0);
    free_token(&t);
}

/* ========== scan_string ========== */

static void test_scan_string(void) {
    Token t = first_token("\"hello\"");
    assert(t.type == TK_STRING_LITERAL);
    assert(strcmp(t.lexeme, "\"hello\"") == 0);
    free_token(&t);
}

static void test_scan_empty_string(void) {
    Token t = first_token("\"\"");
    assert(t.type == TK_STRING_LITERAL);
    assert(strcmp(t.lexeme, "\"\"") == 0);
    free_token(&t);
}

static void test_scan_unterminated_string(void) {
    Token t = first_token("\"hello");
    assert(t.type == TK_INVALID);
    free_token(&t);
}

/* ========== scan_char_literal ========== */

static void test_scan_char(void) {
    Token t = first_token("'a'");
    assert(t.type == TK_CHAR_LITERAL);
    assert(strcmp(t.lexeme, "'a'") == 0);
    free_token(&t);
}

static void test_scan_invalid_char_empty(void) {
    Token t = first_token("''");
    assert(t.type == TK_INVALID);
    free_token(&t);
}

/* ========== Operators ========== */

static void test_op_assign(void) {
    Token t = first_token("=");
    assert(t.type == TK_OP_ASSIGN);
    free_token(&t);
}

static void test_op_eq(void) {
    Token t = first_token("==");
    assert(t.type == TK_OP_EQ);
    free_token(&t);
}

static void test_op_ne(void) {
    Token t = first_token("!=");
    assert(t.type == TK_OP_NE);
    free_token(&t);
}

static void test_op_plus(void) {
    Token t = first_token("+");
    assert(t.type == TK_OP_PLUS);
    free_token(&t);
}

static void test_op_minus(void) {
    Token t = first_token("-");
    assert(t.type == TK_OP_MINUS);
    free_token(&t);
}

static void test_op_mul(void) {
    Token t = first_token("*");
    assert(t.type == TK_OP_MUL);
    free_token(&t);
}

static void test_op_div(void) {
    Token t = first_token("/x");
    assert(t.type == TK_OP_DIV);
    assert(strcmp(t.lexeme, "/") == 0);
    free_token(&t);
}

static void test_op_gt(void) {
    Token t = first_token(">");
    assert(t.type == TK_OP_GT);
    free_token(&t);
}

static void test_op_lt(void) {
    Token t = first_token("<");
    assert(t.type == TK_OP_LT);
    free_token(&t);
}

static void test_op_ge(void) {
    Token t = first_token(">=");
    assert(t.type == TK_OP_GE);
    free_token(&t);
}

static void test_op_le(void) {
    Token t = first_token("<=");
    assert(t.type == TK_OP_LE);
    free_token(&t);
}

/* ========== Punctuation ========== */

static void test_punctuation(void) {
    const char *src = "( ) { } ; , .";
    Scanner s;
    scanner_init(&s, src);

    Token t;

    t = scan_token(&s); assert(t.type == TK_LPAREN);    free_token(&t);
    t = scan_token(&s); assert(t.type == TK_RPAREN);    free_token(&t);
    t = scan_token(&s); assert(t.type == TK_LBRACE);    free_token(&t);
    t = scan_token(&s); assert(t.type == TK_RBRACE);    free_token(&t);
    t = scan_token(&s); assert(t.type == TK_SEMICOLON); free_token(&t);
    t = scan_token(&s); assert(t.type == TK_COMMA);     free_token(&t);
    t = scan_token(&s); assert(t.type == TK_DOT);       free_token(&t);
    t = scan_token(&s); assert(t.type == TK_EOF);       free_token(&t);
}

/* ========== Edge Cases ========== */

static void test_empty_input(void) {
    Token t = first_token("");
    assert(t.type == TK_EOF);
    free_token(&t);
}

static void test_invalid_char(void) {
    Token t = first_token("@");
    assert(t.type == TK_INVALID);
    free_token(&t);
}

static void test_bang_alone(void) {
    Token t = first_token("!x");
    assert(t.type == TK_INVALID);
    free_token(&t);
}

/* ========== token_type_name ========== */

static void test_token_type_name(void) {
    assert(strcmp(token_type_name(TK_TYPE_BABY), "TYPE_BABY") == 0);
    assert(strcmp(token_type_name(TK_KW_EVO), "KW_EVO") == 0);
    assert(strcmp(token_type_name(TK_IDENTIFIER), "IDENTIFIER") == 0);
    assert(strcmp(token_type_name(TK_OP_ASSIGN), "OP_ASSIGN") == 0);
    assert(strcmp(token_type_name(TK_EOF), "EOF") == 0);
    assert(strcmp(token_type_name(TK_INVALID), "INVALID") == 0);
}

/* ========== Line/Column Tracking ========== */

static void test_line_column_tracking(void) {
    const char *src = "Baby nivel\n  = 10;";
    Scanner s;
    scanner_init(&s, src);
    Token t;

    t = scan_token(&s);
    assert(t.type == TK_TYPE_BABY);
    assert(t.line == 1);
    assert(t.column == 1);
    free_token(&t);

    t = scan_token(&s);
    assert(t.type == TK_IDENTIFIER);
    assert(t.line == 1);
    assert(t.column == 6);
    free_token(&t);

    t = scan_token(&s);
    assert(t.type == TK_OP_ASSIGN);
    assert(t.line == 2);
    assert(t.column == 3);
    free_token(&t);

    t = scan_token(&s);
    assert(t.type == TK_INT_LITERAL);
    assert(t.line == 2);
    assert(t.column == 5);
    free_token(&t);

    t = scan_token(&s);
    assert(t.type == TK_SEMICOLON);
    assert(t.line == 2);
    assert(t.column == 7);
    free_token(&t);
}

/* ========== Integration: Full Program ========== */

static void test_full_program(void) {
    const char *src =
        "Start {\n"
        "    Baby nivel = 10;\n"
        "    Moji nome = \"Agumon\";\n"
        "\n"
        "    Evo (nivel > 10) {\n"
        "        Show(\"Nivel alto\");\n"
        "    } AltEvo (nivel == 10) {\n"
        "        Show(nome);\n"
        "    } FailEvo {\n"
        "        Show(\"Nivel baixo\");\n"
        "    }\n"
        "} Finish\n";

    /* Expected token sequence from the notebook */
    TokenType expected[] = {
        TK_KW_START, TK_LBRACE,
        TK_TYPE_BABY, TK_IDENTIFIER, TK_OP_ASSIGN, TK_INT_LITERAL, TK_SEMICOLON,
        TK_TYPE_MOJI, TK_IDENTIFIER, TK_OP_ASSIGN, TK_STRING_LITERAL, TK_SEMICOLON,
        TK_KW_EVO, TK_LPAREN, TK_IDENTIFIER, TK_OP_GT, TK_INT_LITERAL, TK_RPAREN, TK_LBRACE,
        TK_KW_SHOW, TK_LPAREN, TK_STRING_LITERAL, TK_RPAREN, TK_SEMICOLON,
        TK_RBRACE,
        TK_KW_ALTEVO, TK_LPAREN, TK_IDENTIFIER, TK_OP_EQ, TK_INT_LITERAL, TK_RPAREN, TK_LBRACE,
        TK_KW_SHOW, TK_LPAREN, TK_IDENTIFIER, TK_RPAREN, TK_SEMICOLON,
        TK_RBRACE,
        TK_KW_FAILEVO, TK_LBRACE,
        TK_KW_SHOW, TK_LPAREN, TK_STRING_LITERAL, TK_RPAREN, TK_SEMICOLON,
        TK_RBRACE,
        TK_RBRACE, TK_KW_FINISH,
        TK_EOF
    };

    size_t count = sizeof(expected) / sizeof(expected[0]);

    Scanner s;
    scanner_init(&s, src);

    for (size_t i = 0; i < count; i++) {
        Token t = scan_token(&s);
        assert(t.type == expected[i]);
        free_token(&t);
    }
}

/* ========== Main Test Runner ========== */

int main(void) {
    printf("=== DotMon Scanner Tests ===\n\n");

    printf("[scanner_init]\n");
    RUN_TEST(test_scanner_init);

    printf("\n[is_at_end]\n");
    RUN_TEST(test_is_at_end_empty);
    RUN_TEST(test_is_at_end_not_empty);

    printf("\n[peek / peek_next]\n");
    RUN_TEST(test_peek);
    RUN_TEST(test_peek_at_end);
    RUN_TEST(test_peek_next);
    RUN_TEST(test_peek_next_at_end);

    printf("\n[advance_char]\n");
    RUN_TEST(test_advance_char);
    RUN_TEST(test_advance_char_newline);

    printf("\n[match_char]\n");
    RUN_TEST(test_match_char_success);
    RUN_TEST(test_match_char_fail);

    printf("\n[make_token / make_invalid_token]\n");
    RUN_TEST(test_make_token);
    RUN_TEST(test_make_invalid_token);

    printf("\n[is_identifier_start / is_identifier_part]\n");
    RUN_TEST(test_identifier_start);
    RUN_TEST(test_identifier_part);

    printf("\n[skip_whitespace_and_comments]\n");
    RUN_TEST(test_skip_spaces_tabs);
    RUN_TEST(test_skip_newlines);
    RUN_TEST(test_skip_line_comment);
    RUN_TEST(test_skip_block_comment);
    RUN_TEST(test_skip_mixed_whitespace_comments);

    printf("\n[scan_identifier]\n");
    RUN_TEST(test_scan_identifier);
    RUN_TEST(test_scan_identifier_with_underscore);
    RUN_TEST(test_scan_identifier_with_digits);

    printf("\n[keywords]\n");
    RUN_TEST(test_keyword_baby);
    RUN_TEST(test_keyword_pup);
    RUN_TEST(test_keyword_rook);
    RUN_TEST(test_keyword_champ);
    RUN_TEST(test_keyword_moji);
    RUN_TEST(test_keyword_bit);
    RUN_TEST(test_keyword_evo);
    RUN_TEST(test_keyword_failevo);
    RUN_TEST(test_keyword_altevo);
    RUN_TEST(test_keyword_jam);
    RUN_TEST(test_keyword_skip);
    RUN_TEST(test_keyword_xros);
    RUN_TEST(test_keyword_send);
    RUN_TEST(test_keyword_loop);
    RUN_TEST(test_keyword_spiral);
    RUN_TEST(test_keyword_world);
    RUN_TEST(test_keyword_core);
    RUN_TEST(test_keyword_call);
    RUN_TEST(test_keyword_show);
    RUN_TEST(test_keyword_ask);
    RUN_TEST(test_keyword_start);
    RUN_TEST(test_keyword_finish);
    RUN_TEST(test_bool_true);
    RUN_TEST(test_bool_false);

    printf("\n[scan_number]\n");
    RUN_TEST(test_scan_integer);
    RUN_TEST(test_scan_float);
    RUN_TEST(test_scan_integer_zero);

    printf("\n[scan_string]\n");
    RUN_TEST(test_scan_string);
    RUN_TEST(test_scan_empty_string);
    RUN_TEST(test_scan_unterminated_string);

    printf("\n[scan_char_literal]\n");
    RUN_TEST(test_scan_char);
    RUN_TEST(test_scan_invalid_char_empty);

    printf("\n[operators]\n");
    RUN_TEST(test_op_assign);
    RUN_TEST(test_op_eq);
    RUN_TEST(test_op_ne);
    RUN_TEST(test_op_plus);
    RUN_TEST(test_op_minus);
    RUN_TEST(test_op_mul);
    RUN_TEST(test_op_div);
    RUN_TEST(test_op_gt);
    RUN_TEST(test_op_lt);
    RUN_TEST(test_op_ge);
    RUN_TEST(test_op_le);

    printf("\n[punctuation]\n");
    RUN_TEST(test_punctuation);

    printf("\n[edge cases]\n");
    RUN_TEST(test_empty_input);
    RUN_TEST(test_invalid_char);
    RUN_TEST(test_bang_alone);

    printf("\n[token_type_name]\n");
    RUN_TEST(test_token_type_name);

    printf("\n[line/column tracking]\n");
    RUN_TEST(test_line_column_tracking);

    printf("\n[integration]\n");
    RUN_TEST(test_full_program);

    printf("\n=== Results: %d/%d tests passed ===\n", tests_passed, tests_run);

    return (tests_passed == tests_run) ? EXIT_SUCCESS : EXIT_FAILURE;
}
