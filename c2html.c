/*
Name: Shaik Althaf
Project: C Source Code to HTML Syntax Highlighter
Submission Date: 20-06-2026

Description:
This project implements a C Source Code to HTML Syntax Highlighter using the C programming language.
The system reads a C source file, performs lexical analysis, and converts the source code into a
syntax-highlighted HTML document.

The lexer identifies different token types such as keywords, identifiers, numbers, string literals,
character literals, comments, preprocessor directives, operators, and punctuation symbols. Each token
is classified and assigned a corresponding CSS style to improve readability.

The generated HTML file preserves the original source code structure while displaying different token
categories in distinct colors. The system also provides line numbering and proper HTML escaping to
ensure that special characters are displayed correctly in web browsers.

This project demonstrates concepts of lexical analysis, tokenization, file handling, dynamic memory
management, string processing, and HTML generation in C.
*/



#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"

// Check whether the file has the required extension
int check_extension(const char *filename, const char *ext)
{
    const char *dot = strrchr(filename, '.');
    if (!dot || dot == filename)
        return 0;
    return strcmp(dot + 1, ext) == 0;
}

// Convert special HTML characters into safe HTML entities
void html_escape(FILE *out, const char *str)
{
    while (*str)
    {
        switch (*str)
        {
        case '<':
            fprintf(out, "&lt;");
            break;

        case '>':
            fprintf(out, "&gt;");
            break;

        case '&':
            fprintf(out, "&amp;");
            break;

        case '"':
            fprintf(out, "&quot;");
            break;

        default:
            fputc(*str, out);
            break;
        }
        str++;
    }
}

// Convert token type enum into CSS class names
const char *token_type_name(token_type_t type)
{
    // Return corresponding token name
    switch (type)
    {
    case TOK_KEYWORD:
        return "KEYWORD";
    case TOK_IDENTIFIER:
        return "IDENTIFIER";
    case TOK_NUMBER_INT:
        return "NUMBER_INT";
    case TOK_NUMBER_FLOAT:
        return "NUMBER_FLOAT";
    case TOK_NUMBER_HEX:
        return "NUMBER_HEX";
    case TOK_STRING_LITERAL:
        return "STRING_LITERAL";
    case TOK_CHAR_LITERAL:
        return "CHAR_LITERAL";
    case TOK_COMMENT_SINGLE:
        return "COMMENT_SINGLE";
    case TOK_COMMENT_MULTI:
        return "COMMENT_MULTI";
    case TOK_PREPROCESSOR_INCLUDE:
        return "PREPROCESSOR_INCLUDE";
    case TOK_PREPROCESSOR_DEFINE:
        return "PREPROCESSOR_DEFINE";
    case TOK_PREPROCESSOR_OTHER:
        return "PREPROCESSOR_OTHER";
    case TOK_OPERATOR_ARITHMETIC:
        return "OPERATOR_ARITHMETIC";
    case TOK_OPERATOR_LOGICAL:
        return "OPERATOR_LOGICAL";
    case TOK_OPERATOR_RELATIONAL:
        return "OPERATOR_RELATIONAL";
    case TOK_OPERATOR_ASSIGNMENT:
        return "OPERATOR_ASSIGNMENT";
    case TOK_OPERATOR_BITWISE:
        return "OPERATOR_BITWISE";
    case TOK_PUNCTUATION_SEMICOLON:
        return "SEMICOLON";
    case TOK_PUNCTUATION_COMMA:
        return "COMMA";
    case TOK_PUNCTUATION_PAREN:
        return "PAREN";
    case TOK_PUNCTUATION_BRACE:
        return "BRACE";
    case TOK_PUNCTUATION_BRACKET:
        return "BRACKET";
    case TOK_WHITESPACE:
        return "WHITESPACE";
    default:
        return "UNKNOWN";
    }
}

int main(int argc, char *argv[])
{
    // Verify command line arguments
    if (argc < 3)
    {
        printf("Usage: %s <source.c> <dest.html>\n", argv[0]);
        return 1;
    }

    if (!check_extension(argv[1], "c"))
    {
        printf("Error: input file must have .c extension\n");
        return 1;
    }
    if (!check_extension(argv[2], "html"))
    {
        printf("Error: output file must have .html extension\n");
        return 1;
    }

     // Open source C file
    FILE *fp = fopen(argv[1], "r");
    if (!fp)
    {
        perror("Error opening source file");
        return 1;
    }

     // Create output HTML file
    FILE *out = fopen(argv[2], "w");
    if (!out)
    {
        perror("Error opening output file");
        fclose(fp);
        return 1;
    }

    // Determine source file size
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);

     // Check for empty source file
    if (size == 0)
    {
        printf("Empty source file\n");
        fclose(fp);
        fclose(out);
        return 1;
    }

     // Allocate memory and load file contents
    char *buff = malloc(size + 1);
    if (!buff)
    {
        perror("Memory allocation failed");
        fclose(fp);
        fclose(out);
        return 1;
    }

    
    fread(buff, 1, size, fp);
    buff[size] = '\0';
    fclose(fp);

     // Write HTML header and CSS styles
    fprintf(out,
            "<!DOCTYPE html>\n<html>\n<head>\n<title>%s - Highlight</title>\n"
            "<style>\n"
            "body { font-family: monospace; background: #f9f9f9; }\n"
            ".line-number { color: #888; margin-right: 10px; }\n"
            ".KEYWORD { color: blue; font-weight: bold; }\n"
            ".IDENTIFIER { color: black; }\n"
            ".NUMBER_INT, .NUMBER_FLOAT, .NUMBER_HEX { color: orange; }\n"
            ".STRING_LITERAL, .CHAR_LITERAL { color: brown; }\n"
            ".COMMENT_SINGLE, .COMMENT_MULTI { color: green; font-style: italic; }\n"
            ".PREPROCESSOR_INCLUDE, .PREPROCESSOR_DEFINE, .PREPROCESSOR_OTHER { color: purple; }\n"
            ".OPERATOR_ARITHMETIC, .OPERATOR_LOGICAL, .OPERATOR_RELATIONAL, .OPERATOR_ASSIGNMENT, .OPERATOR_BITWISE { color: red; }\n"
            ".SEMICOLON, .COMMA, .PAREN, .BRACE, .BRACKET { color: gray; }\n"
            ".UNKNOWN { background: #ffcccc; color: black; }\n"
            "</style>\n</head>\n<body>\n<pre>\n",
            argv[1]);

    int idx = 0;
    int line = 1;
     // Print first line number
    fprintf(out, "<span class=\"line-number\">%4d</span> ", line);

    // Process source code token by token
    while (buff[idx] != '\0')
    {
        token_t tok = next_token(buff, &idx);
        if (tok.value)
        {
            // Preserve whitespace and line numbers
            if (tok.type == TOK_WHITESPACE)
            {
                for (char *p = tok.value; *p; p++)
                {
                    fputc(*p, out);

                    if (*p == '\n')
                    {
                        line++;
                        fprintf(out,"<span class=\"line-number\">%4d</span> ", line);
                    }
                }
            }
            else
            {
                 // Print token with syntax highlighting
                fprintf(out, "<span class=\"%s\">", token_type_name(tok.type));

                html_escape(out, tok.value);

                fprintf(out, "</span>");
            }
            free(tok.value);
        }
    }

    // Finish HTML document
    fprintf(out, "\n</pre>\n</body>\n</html>\n");
    fclose(out);

    free(buff);
    return 0;
}