#ifndef RMDIR_TOTO_CLI_H
#define RMDIR_TOTO_CLI_H

#include <stdbool.h>

typedef struct {
    bool parents;
    bool verbose;
    bool ignore_fail_on_non_empty;
    int first_operand; /* argv index of first DIRECTORY; -1 if none */
} rmdir_toto_options;

typedef enum {
    RMDIR_TOTO_META_NONE = 0,
    RMDIR_TOTO_META_HELP,
    RMDIR_TOTO_META_VERSION
} rmdir_toto_meta;

/* Scan all argv[1..] for exact --help / --version; help wins if both. */
rmdir_toto_meta scan_meta_flags(int argc, char **argv);

/*
 * Parse leading option run into opts. Returns 0 on success, -1 on unknown
 * option (usage already printed to stderr).
 */
int parse_options(int argc, char **argv, rmdir_toto_options *opts);

void print_help(void);
void print_version(void);

/* Usage / missing-operand message to stderr. */
void print_usage_error(void);

#endif /* RMDIR_TOTO_CLI_H */
