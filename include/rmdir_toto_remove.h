#ifndef RMDIR_TOTO_REMOVE_H
#define RMDIR_TOTO_REMOVE_H

#include <stdbool.h>

/*
 * Remove a single empty directory via rmdir(2).
 * Returns true on success (including ignored ENOTEMPTY when ignore_fail).
 * On verbose write failure, *verbose_ok is set to false.
 */
bool remove_directory(const char *path, bool verbose, bool ignore_fail,
                      bool *verbose_ok);

/*
 * Remove path, then walk ancestors with strip_last_component when parents
 * is requested by the caller. Ancestor ENOTEMPTY stops silently; other
 * ancestor failures emit an error. Returns true if the named operand
 * succeeded (ancestor non-ENOTEMPTY errors still return false).
 */
bool remove_with_parents(const char *path, bool verbose, bool ignore_fail,
                         bool *verbose_ok);

#endif /* RMDIR_TOTO_REMOVE_H */
