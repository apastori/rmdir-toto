/*
 * Chain of thought:
 * - Responsibility: "a/b/" collapses trailing slash then strips to "a".
 * - Syscalls: none.
 * - Heap: none — stack buffer only.
 * - Standard: ISO C11 + assert.h.
 */

#include "test_strip_trailing_slash.h"

#include "rmdir_toto.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

void test_strip_trailing_slash(void)
{
    char path[] = "a/b/";
    bool ok;

    ok = strip_last_component(path, strlen(path));
    assert(ok == true);
    assert(strcmp(path, "a") == 0);
    printf("PASS: strip_last_component trailing slash a/b/ -> a\n");
}
