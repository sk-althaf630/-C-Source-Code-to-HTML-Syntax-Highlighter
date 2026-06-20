#define _GNU_SOURCE // Enable GNU-specific functions
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "lexer.h"

// List of C language keywords
const char *keywords[] = {
    "char", "double", "float", "int", "long", "short", "signed", "unsigned", "void",
    "break", "case", "continue", "default", "do", "else", "for", "goto", "if", "switch",
    "while", "auto", "extern", "register", "static", "enum", "struct", "typedef", "union",
    "const", "return", "sizeof", "volatile"};
const int array_size = sizeof(keywords) / sizeof(keywords[0]);

// Check whether a word is a C keyword
int is_keyword(const char *word)
{
    for (int i = 0; i < array_size; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

// Extract next token from source code
token_t next_token(const char *src, int *index)
{
    token_t tok;
    tok.type = TOK_UNKNOWN;
    tok.value = NULL;

    char c = src[*index];
    if (c == '\0')
        return tok;

    // Whitespace
    if (isspace(c))
    {
        int start = *index;
        while (isspace(src[*index]))
            (*index)++;
        int len = *index - start;
        char *buff = malloc(len + 1);
        memcpy(buff, src + start, len);
        buff[len] = '\0';
        tok.value = buff;
        tok.type = TOK_WHITESPACE;
    }
    // Preprocessor
    else if (c == '#')
    {
        int start = *index;
        while (src[*index] != '\0' && src[*index] != '\n')
            (*index)++;
        int len = *index - start;
        tok.value = strndup(src + start, len);

        if (strncmp(tok.value, "#include", 8) == 0)
            tok.type = TOK_PREPROCESSOR_INCLUDE;
        else if (strncmp(tok.value, "#define", 7) == 0)
            tok.type = TOK_PREPROCESSOR_DEFINE;
        else
            tok.type = TOK_PREPROCESSOR_OTHER;
    }
    // Identifier or keyword
    else if (isalpha(c) || c == '_')
    {
        int start = *index;
        // FIX: Use dynamic allocation instead of fixed buffer to avoid overflow
        while (isalnum(src[*index]) || src[*index] == '_')
            (*index)++;
        int len = *index - start;
        tok.value = strndup(src + start, len);
        tok.type = is_keyword(tok.value) ? TOK_KEYWORD : TOK_IDENTIFIER;
    }
    // Single-line comment
    else if (c == '/' && src[*index + 1] == '/')
    {
        int start = *index;
        while (src[*index] != '\0' && src[*index] != '\n')
            (*index)++;
        int len = *index - start;
        tok.value = strndup(src + start, len);
        tok.type = TOK_COMMENT_SINGLE;
    }
    // Multi-line comment
    else if (c == '/' && src[*index + 1] == '*')
    {
        int start = *index;
        *index += 2;
        while (src[*index] != '\0' && !(src[*index] == '*' && src[*index + 1] == '/'))
            (*index)++;
        if (src[*index] != '\0')
            *index += 2;
        int len = *index - start;
        tok.value = strndup(src + start, len);
        tok.type = TOK_COMMENT_MULTI;
    }
    // String literal
    else if (c == '"')
    {
        int start = *index;
        (*index)++;
        while (src[*index] != '\0' && src[*index] != '"')
        {
            if (src[*index] == '\\')
                (*index)++; // skip escaped character
            (*index)++;
        }
        if (src[*index] == '"')
            (*index)++;
        int len = *index - start;
        tok.value = strndup(src + start, len);
        tok.type = TOK_STRING_LITERAL;
    }
    // Char literal
    else if (c == '\'')
    {
        int start = *index;
        (*index)++;
        while (src[*index] != '\0' && src[*index] != '\'')
        {
            if (src[*index] == '\\')
                (*index)++; // skip escaped character
            (*index)++;
        }
        if (src[*index] == '\'')
            (*index)++;
        int len = *index - start;
        tok.value = strndup(src + start, len);
        tok.type = TOK_CHAR_LITERAL;
    }
    // Numbers
    else if (isdigit(c))
    {
        int start = *index;
        if (c == '0' && (src[*index + 1] == 'x' || src[*index + 1] == 'X'))
        {
            (*index) += 2;
            while (isxdigit(src[*index]))
                (*index)++;
            tok.value = strndup(src + start, *index - start);
            tok.type = TOK_NUMBER_HEX;
        }
        else
        {
            while (isdigit(src[*index]))
                (*index)++;
            if (src[*index] == '.' || src[*index] == 'e' || src[*index] == 'E')
            {
                if (src[*index] == '.')
                    (*index)++;
                while (isdigit(src[*index]))
                    (*index)++;
                if (src[*index] == 'e' || src[*index] == 'E')
                {
                    (*index)++;
                    if (src[*index] == '+' || src[*index] == '-')
                        (*index)++;
                    while (isdigit(src[*index]))
                        (*index)++;
                }
                tok.value = strndup(src + start, *index - start);
                tok.type = TOK_NUMBER_FLOAT;
            }
            else
            {
                tok.value = strndup(src + start, *index - start);
                tok.type = TOK_NUMBER_INT;
            }
        }
    }
    // Operators / Punctuation
    else
    {
        char buffer[3] = {c, '\0', '\0'};
        tok.value = strdup(buffer);

        switch (c)
        {
        case '+':
            if (src[*index + 1] == '+')
            {
                free(tok.value);
                tok.value = strdup("++");
                (*index)++;
                tok.type = TOK_OPERATOR_ARITHMETIC;
            }
            else if (src[*index + 1] == '=')
            {
                free(tok.value);
                tok.value = strdup("+=");
                (*index)++;
                tok.type = TOK_OPERATOR_ASSIGNMENT;
            }
            else
                tok.type = TOK_OPERATOR_ARITHMETIC;
            break;

        case '-':
            if (src[*index + 1] == '-')
            {
                free(tok.value);
                tok.value = strdup("--");
                (*index)++;
                tok.type = TOK_OPERATOR_ARITHMETIC;
            }
            else if (src[*index + 1] == '=')
            {
                free(tok.value);
                tok.value = strdup("-=");
                (*index)++;
                tok.type = TOK_OPERATOR_ASSIGNMENT;
            }
            // FIX: Handle '->' (arrow/member-access operator)
            else if (src[*index + 1] == '>')
            {
                free(tok.value);
                tok.value = strdup("->");
                (*index)++;
                tok.type = TOK_OPERATOR_ARROW;
            }
            else
                tok.type = TOK_OPERATOR_ARITHMETIC;
            break;

        case '*':
            if (src[*index + 1] == '=')
            {
                free(tok.value);
                tok.value = strdup("*=");
                (*index)++;
                tok.type = TOK_OPERATOR_ASSIGNMENT;
            }
            else
                tok.type = TOK_OPERATOR_ARITHMETIC;
            break;

        case '/':
            if (src[*index + 1] == '=')
            {
                free(tok.value);
                tok.value = strdup("/=");
                (*index)++;
                tok.type = TOK_OPERATOR_ASSIGNMENT;
            }
            else
                tok.type = TOK_OPERATOR_ARITHMETIC;
            break;

        case '%':
            if (src[*index + 1] == '=')
            {
                free(tok.value);
                tok.value = strdup("%=");
                (*index)++;
                tok.type = TOK_OPERATOR_ASSIGNMENT;
            }
            else
                tok.type = TOK_OPERATOR_ARITHMETIC;
            break;

        case '=':
            if (src[*index + 1] == '=')
            {
                free(tok.value);
                tok.value = strdup("==");
                (*index)++;
                tok.type = TOK_OPERATOR_RELATIONAL;
            }
            else
                tok.type = TOK_OPERATOR_ASSIGNMENT;
            break;

        case '!':
            if (src[*index + 1] == '=')
            {
                free(tok.value);
                tok.value = strdup("!=");
                (*index)++;
                tok.type = TOK_OPERATOR_RELATIONAL;
            }
            else
                tok.type = TOK_OPERATOR_LOGICAL;
            break;

        case '<':
            if (src[*index + 1] == '<')
            {
                free(tok.value);
                tok.value = strdup("<<");
                (*index)++;
                tok.type = TOK_OPERATOR_BITWISE;
            }
            else if (src[*index + 1] == '=')
            {
                free(tok.value);
                tok.value = strdup("<=");
                (*index)++;
                tok.type = TOK_OPERATOR_RELATIONAL;
            }
            else
                tok.type = TOK_OPERATOR_RELATIONAL;
            break;

        case '>':
            if (src[*index + 1] == '>')
            {
                free(tok.value);
                tok.value = strdup(">>");
                (*index)++;
                tok.type = TOK_OPERATOR_BITWISE;
            }
            else if (src[*index + 1] == '=')
            {
                free(tok.value);
                tok.value = strdup(">=");
                (*index)++;
                tok.type = TOK_OPERATOR_RELATIONAL;
            }
            else
                tok.type = TOK_OPERATOR_RELATIONAL;
            break;

        case '&':
            if (src[*index + 1] == '&')
            {
                free(tok.value);
                tok.value = strdup("&&");
                (*index)++;
                tok.type = TOK_OPERATOR_LOGICAL;
            }
            else
                tok.type = TOK_OPERATOR_BITWISE;
            break;

        case '|':
            if (src[*index + 1] == '|')
            {
                free(tok.value);
                tok.value = strdup("||");
                (*index)++;
                tok.type = TOK_OPERATOR_LOGICAL;
            }
            else
                tok.type = TOK_OPERATOR_BITWISE;
            break;

        case '^':
            tok.type = TOK_OPERATOR_BITWISE;
            break;
        // FIX: Added missing '~' (bitwise NOT)
        case '~':
            tok.type = TOK_OPERATOR_BITWISE;
            break;

        case ';':
            tok.type = TOK_PUNCTUATION_SEMICOLON;
            break;
        case ',':
            tok.type = TOK_PUNCTUATION_COMMA;
            break;
        case '(':
        case ')':
            tok.type = TOK_PUNCTUATION_PAREN;
            break;
        case '{':
        case '}':
            tok.type = TOK_PUNCTUATION_BRACE;
            break;
        case '[':
        case ']':
            tok.type = TOK_PUNCTUATION_BRACKET;
            break;

       
        case '.':
            tok.type = TOK_OPERATOR_DOT;
            break;

        case '?':
            tok.type = TOK_OPERATOR_TERNARY;
            break;
        case ':':
            tok.type = TOK_PUNCTUATION_COLON;
            break;

        default:
            tok.type = TOK_UNKNOWN;
            break;
        }
        (*index)++;
    }

    return tok;
}