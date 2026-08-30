#ifndef RMDIR_TOTO_H
#define RMDIR_TOTO_H

#include <stdbool.h>
#include <stddef.h>

#include "rmdir_toto_cli.h"

#define RMDIR_TOTO_PATH_MAX 4096
#define RMDIR_TOTO_VERSION_STRING "1.0.0"

enum {
    RMDIR_TOTO_EXIT_OK = 0,
    RMDIR_TOTO_EXIT_FAILURE = 1
};

/*
 * Pure, in-place, dirname-like helper: collapse trailing '/' then truncate at
 * the last remaining '/'. No filesystem access; no ".." / symlink resolution.
 *
 * Precondition: path is non-NULL and NUL-terminated; len == strlen(path) and
 *               len > 0. If len != strlen(path), behaviour is undefined.
 * Postcondition (true):  path truncated in place to its parent directory.
 * Postcondition (false): single component / no parent ("a", "/", ".") —
 *                        path left unchanged.
 */
static inline bool strip_last_component(char *path, size_t len)
{
    size_t i;
    size_t last_slash;

    /* Collapse trailing slashes (but leave a lone "/" intact). */
    while (len > 1 && path[len - 1] == '/') {
        path[len - 1] = '\0';
        len--;
    }

    last_slash = (size_t)-1;
    for (i = 0; i < len; i++) {
        if (path[i] == '/') {
            last_slash = i;
        }
    }

    if (last_slash == (size_t)-1) {
        return false;
    }

    /* Root-only path after collapse: "/" — no parent to strip to. */
    if (last_slash == 0 && len == 1) {
        return false;
    }

    if (last_slash == 0) {
        /* Absolute path with one remaining component: "/foo" -> "/". */
        path[1] = '\0';
    } else {
        path[last_slash] = '\0';
    }

    return true;
}

/* Process DIRECTORY operands according to opts; return exit status. */
int rmdir_toto_run(int argc, char **argv, const rmdir_toto_options *opts);

#endif /* RMDIR_TOTO_H */
