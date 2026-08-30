/*
 * Chain of thought:
 * - Responsibility: thin main — meta-flag dispatch, option parse, then
 *   rmdir_toto_run. No removal logic here.
 * - Syscalls: none directly (delegates to CLI / remove modules).
 * - Heap: none.
 * - Standard: ISO C11.
 */

#include "rmdir_toto.h"
#include "rmdir_toto_cli.h"

#include <stdio.h>

int main(int argc, char **argv)
{
    rmdir_toto_meta meta;
    rmdir_toto_options opts;

    meta = scan_meta_flags(argc, argv);

    if (meta == RMDIR_TOTO_META_HELP) {
        print_help();
        return RMDIR_TOTO_EXIT_OK;
    }
    
    if (meta == RMDIR_TOTO_META_VERSION) {
        print_version();
        return RMDIR_TOTO_EXIT_OK;
    }

    if (parse_options(argc, argv, &opts) != 0) {
        return RMDIR_TOTO_EXIT_FAILURE;
    }

    if (opts.first_operand < 0 || opts.first_operand >= argc) {
        fputs("rmdir-toto: missing operand\n", stderr);
        print_usage_error();
        return RMDIR_TOTO_EXIT_FAILURE;
    }

    return rmdir_toto_run(argc, argv, &opts);
}
