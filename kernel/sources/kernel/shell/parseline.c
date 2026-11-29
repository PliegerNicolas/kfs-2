/* *************************************************************************** */
/* *                                 INCLUDES                                * */
/* *************************************************************************** */

/* Project headers */
#include "kernel/shell.h"

/* Freestanding headers */

/* *************************************************************************** */
/* *                                FUNCTIONS                                * */
/* *************************************************************************** */

/* * =============================== STATIC ================================ * */

static bool is_whitespace(char c)
{
    return c == ' ' || (c >= '\t' && c <= '\r');
}

static char             *next_token(char **cursor)
{
    char            *token_start;
    char            *token_end;

    token_start = *cursor;
    while (is_whitespace(*token_start))
        token_start++;
    if (*token_start == '\0')
        return NULL;

    token_end = token_start;

    while (*token_end != '\0' && !is_whitespace(*token_end))
        token_end++;
    if (*token_end != '\0')
        *token_end++ = '\0';

    *cursor = token_end;
    return token_start;
}

/* * =============================== EXTERN ================================ * */

int     shell_parseline(char *line, char **tokens, int max_tokens)
{
    char            *cursor = line;
    char            *current_token;
    int             read_tokens = 0;

    current_token = next_token(&cursor);
    while (current_token != NULL)
    {
        if (read_tokens == max_tokens)
            return -1;
        tokens[read_tokens++] = current_token;
        current_token = next_token(&cursor);
    }

    tokens[read_tokens] = NULL;
    return read_tokens;
}
