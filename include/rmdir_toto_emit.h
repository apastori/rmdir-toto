#ifndef RMDIR_TOTO_EMIT_H
#define RMDIR_TOTO_EMIT_H

/*
 * Emit one diagnostic line to stderr:
 *   rmdir-toto: <context>: <strerror(errno)>
 * Uses the current errno. Never writes to stdout.
 */
void rmdir_toto_emit_error(const char *context);

#endif /* RMDIR_TOTO_EMIT_H */
