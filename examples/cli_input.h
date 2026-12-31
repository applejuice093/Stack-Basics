/* cli_input.h - Shared handling of '-', which reads an expression from stdin.
 * Included only by the standalone example programs. */
#ifndef CLI_INPUT_H
#define CLI_INPUT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Returns the expression to process. For anything other than "-", the
 * argument itself is returned and *owned is set to NULL. For "-", reads all
 * of stdin, removes one trailing LF or CRLF, and stores a heap buffer in
 * *owned, which the caller must free. Returns NULL and prints an error on
 * failure. */
static char *cli_expression(char *arg, char **owned) {
    *owned = NULL;
    if (strcmp(arg, "-") != 0) return arg;

    size_t cap = 256, len = 0;
    char *buf = malloc(cap);
    if (!buf) {
        fprintf(stderr, "error: out of memory\n");
        return NULL;
    }
    int c;
    while ((c = getchar()) != EOF) {
        if (c == 0) {
            fprintf(stderr, "error: standard input contains a NUL byte\n");
            free(buf);
            return NULL;
        }
        if (len + 1 >= cap) {
            if (cap > (size_t)-1 / 2) {
                fprintf(stderr, "error: standard input is too large\n");
                free(buf);
                return NULL;
            }
            char *grown = realloc(buf, cap * 2);
            if (!grown) {
                fprintf(stderr, "error: out of memory\n");
                free(buf);
                return NULL;
            }
            buf = grown;
            cap *= 2;
        }
        buf[len++] = (char)c;
    }
    if (ferror(stdin)) {
        fprintf(stderr, "error: could not read standard input\n");
        free(buf);
        return NULL;
    }
    if (len > 0 && buf[len - 1] == '\n') {
        --len;
        if (len > 0 && buf[len - 1] == '\r') --len;
    }
    buf[len] = '\0';
    *owned = buf;
    return buf;
}

#endif
