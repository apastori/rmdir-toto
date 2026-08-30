/*
 * Chain of thought:
 * - Responsibility: format and write stderr diagnostics for failed operands.
 * - Syscalls / I/O: fprintf to stderr; strerror for errno text.
 * - Heap: none.
 * - Standard: ISO C11 with POSIX strerror.
 */

#include "rmdir_toto_emit.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>

void rmdir_toto_emit_error(const char *context)
{
    const char *reason;

    reason = strerror(errno);
    if (reason == NULL) {
        reason = "Unknown error";
    }

    fprintf(stderr, "rmdir-toto: %s: %s\n", context, reason);
}
