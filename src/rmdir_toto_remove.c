/*
 * Chain of thought:
 * - Responsibility: remove empty directories via rmdir(2); optional -p ancestor
 *   walk; -v verbose lines; continue-on-error operand loop in rmdir_toto_run.
 * - Syscalls: rmdir; write(STDOUT_FILENO) for verbose only.
 * - Heap: none — stack buffers bounded by RMDIR_TOTO_PATH_MAX.
 * - Standard: ISO C11, _POSIX_C_SOURCE=200809L.
 */

#include "rmdir_toto.h"
#include "rmdir_toto_emit.h"
#include "rmdir_toto_remove.h"

#include <errno.h>
#include <string.h>
#include <unistd.h>

/* Prefix / suffix around PATH in the verbose line (GNU-like wording). */
static const char VERBOSE_PREFIX[] = "rmdir-toto: removing directory, '";
static const char VERBOSE_SUFFIX[] = "'\n";

static void emit_verbose(const char *path, bool *verbose_ok)
{
    char buf[RMDIR_TOTO_PATH_MAX + 64];
    size_t path_len;
    size_t prefix_len;
    size_t suffix_len;
    size_t total;
    size_t off;
    ssize_t nwritten;

    if (!*verbose_ok) {
        return;
    }

    path_len = strlen(path);
    prefix_len = sizeof(VERBOSE_PREFIX) - 1U;
    suffix_len = sizeof(VERBOSE_SUFFIX) - 1U;

    if (path_len > RMDIR_TOTO_PATH_MAX
        || prefix_len + path_len + suffix_len >= sizeof(buf)) {
        *verbose_ok = false;
        return;
    }

    total = prefix_len + path_len + suffix_len;
    memcpy(buf, VERBOSE_PREFIX, prefix_len);
    memcpy(buf + prefix_len, path, path_len);
    memcpy(buf + prefix_len + path_len, VERBOSE_SUFFIX, suffix_len);

    off = 0;
    while (off < total) {
        nwritten = write(STDOUT_FILENO, buf + off, total - off);
        if (nwritten < 0) {
            if (errno == EINTR) {
                continue;
            }
            /* Broken pipe or other write failure: stop further verbose. */
            *verbose_ok = false;
            return;
        }
        off += (size_t)nwritten;
    }
}

bool remove_directory(const char *path, bool verbose, bool ignore_fail,
                 bool *verbose_ok)
{
    if (rmdir(path) == 0) {
        if (verbose) {
            emit_verbose(path, verbose_ok);
        }
        return true;
    }

    if (ignore_fail && errno == ENOTEMPTY) {
        return true;
    }

    rmdir_toto_emit_error(path);
    return false;
}

bool remove_with_parents(const char *path, bool verbose, bool ignore_fail,
                    bool *verbose_ok)
{
    char buf[RMDIR_TOTO_PATH_MAX];
    size_t len;

    /* Named operand — ignore_fail applies only here. */
    if (!remove_directory(path, verbose, ignore_fail, verbose_ok)) {
        return false;
    }

    len = strlen(path);
    if (len == 0 || len >= RMDIR_TOTO_PATH_MAX) {
        return true;
    }

    memcpy(buf, path, len + 1U);

    for (;;) {
        if (!strip_last_component(buf, strlen(buf))) {
            break;
        }

        if (rmdir(buf) == 0) {
            if (verbose) {
                emit_verbose(buf, verbose_ok);
            }
            continue;
        }

        /* Ancestor ENOTEMPTY: silent stop (not an error). */
        if (errno == ENOTEMPTY) {
            break;
        }

        /* Any other ancestor failure: report and stop the walk. */
        rmdir_toto_emit_error(buf);
        return false;
    }

    return true;
}

int rmdir_toto_run(int argc, char **argv, const rmdir_toto_options *opts)
{
    int status;
    int i;
    bool verbose_ok;

    status = RMDIR_TOTO_EXIT_OK;
    verbose_ok = true;

    for (i = opts->first_operand; i < argc; i++) {
        bool dir_removed;

        dir_removed = false;
        
        if (opts->parents) {
            dir_removed = remove_with_parents(argv[i], opts->verbose,
                                     opts->ignore_fail_on_non_empty,
                                     &verbose_ok);
        } 

        if (!opts->parents) {
            dir_removed = remove_directory(argv[i], opts->verbose,
                                  opts->ignore_fail_on_non_empty,
                                  &verbose_ok);
        }

        if (!dir_removed) {
            status = RMDIR_TOTO_EXIT_FAILURE;
        }
    }

    return status;
}
