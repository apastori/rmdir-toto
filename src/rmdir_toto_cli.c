/*
 * Chain of thought:
 * - Responsibility: argv meta-scan (--help/--version), leading option parse,
 *   and help/version/usage text.
 * - Syscalls / I/O: fprintf/fputs to stdout or stderr only.
 * - Heap: none.
 * - Standard: ISO C11.
 */

#include "rmdir_toto_cli.h"
#include "rmdir_toto.h"

#include <stdio.h>
#include <string.h>

rmdir_toto_meta scan_meta_flags(int argc, char **argv)
{
    rmdir_toto_meta result;
    int i;

    result = RMDIR_TOTO_META_NONE;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            return RMDIR_TOTO_META_HELP;
        }
        if (strcmp(argv[i], "--version") == 0) {
            result = RMDIR_TOTO_META_VERSION;
        }
    }

    return result;
}

static void init_options(rmdir_toto_options *opts)
{
    opts->parents = false;
    opts->verbose = false;
    opts->ignore_fail_on_non_empty = false;
    opts->first_operand = -1;
}

int parse_options(int argc, char **argv, rmdir_toto_options *opts)
{
    int i;

    init_options(opts);

    for (i = 1; i < argc; i++) {
        const char *arg = argv[i];

        // If the argument does not start with '-' or is a single '-', it is an operand
        if (arg[0] != '-' || arg[1] == '\0') {
            opts->first_operand = i;
            return 0;
        }

        // Lone "-" is an operand (unusual but not an option).
        if (strcmp(arg, "-") == 0) {
            opts->first_operand = i;
            return 0;
        }

        if (strcmp(arg, "--") == 0) {
            if (i + 1 < argc) {
                opts->first_operand = i + 1;
            } 
            if (i + 1 >= argc) {
                opts->first_operand = -1;
            }
            return 0;
        }

        if (strcmp(arg, "-p") == 0 || strcmp(arg, "--parents") == 0) {
            opts->parents = true;
            continue;
        }
        if (strcmp(arg, "-v") == 0 || strcmp(arg, "--verbose") == 0) {
            opts->verbose = true;
            continue;
        }
        if (strcmp(arg, "--ignore-fail-on-non-empty") == 0) {
            opts->ignore_fail_on_non_empty = true;
            continue;
        }

        fprintf(stderr, "rmdir-toto: unrecognized option '%s'\n", arg);
        print_usage_error();
        return -1;
    }

    /* All arguments were options; no DIRECTORY operands. */
    opts->first_operand = -1;
    return 0;
}

void print_help(void)
{
    fputs(
        "Usage: rmdir-toto [OPTION]... DIRECTORY...\n"
        "Remove the DIRECTORY(ies), if they are empty.\n"
        "\n"
        "  -p, --parents     remove DIRECTORY and its empty ancestors\n"
        "  -v, --verbose     output a message for each removed directory\n"
        "      --ignore-fail-on-non-empty\n"
        "                    ignore failures solely because a directory\n"
        "                    is non-empty\n"
        "      --help        display this help and exit\n"
        "      --version     output version information and exit\n",
        stdout);
}

void print_version(void)
{
    fprintf(stdout, "rmdir-toto %s\n", RMDIR_TOTO_VERSION_STRING);
}

void print_usage_error(void)
{
    fputs("Try 'rmdir-toto --help' for more information.\n", stderr);
}
