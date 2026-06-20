#ifndef LEXER_H
#define LEXER_H

// Token types for classification
typedef enum {
    TOK_KEYWORD,
    TOK_IDENTIFIER,

    // Numbers
    TOK_NUMBER_INT,
    TOK_NUMBER_FLOAT,
    TOK_NUMBER_HEX,

    // Literals
    TOK_STRING_LITERAL,
    TOK_CHAR_LITERAL,

    // Comments
    TOK_COMMENT_SINGLE,
    TOK_COMMENT_MULTI,

    // Preprocessor
    TOK_PREPROCESSOR_INCLUDE,
    TOK_PREPROCESSOR_DEFINE,
    TOK_PREPROCESSOR_OTHER,

    // Operators
    TOK_OPERATOR_ARITHMETIC,
    TOK_OPERATOR_LOGICAL,
    TOK_OPERATOR_RELATIONAL,
    TOK_OPERATOR_ASSIGNMENT,
    TOK_OPERATOR_BITWISE,
    TOK_OPERATOR_ARROW,    
    TOK_OPERATOR_DOT,      
    TOK_OPERATOR_TERNARY,  

    // Punctuation
    TOK_PUNCTUATION_SEMICOLON,
    TOK_PUNCTUATION_COMMA,
    TOK_PUNCTUATION_COLON, 
    TOK_PUNCTUATION_PAREN,
    TOK_PUNCTUATION_BRACE,
    TOK_PUNCTUATION_BRACKET,

    TOK_WHITESPACE,
    TOK_UNKNOWN
} token_type_t;


// Token structure
typedef struct {
    token_type_t type;
    char *value;   // dynamically allocated string
} token_t;

// Function prototypes
token_t next_token(const char *src, int *index);
int is_keyword(const char *word);

#endif