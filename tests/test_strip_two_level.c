/*
 * Chain of thought:
 * - Responsibility: assert "a/b" strips to "a" with true.
 * - Syscalls: none (pure string helper).
 * - Heap: none — stack buffer only.
 * - Standard: ISO C11 + assert.h.
 */

#include "test_strip_two_level.h"

#include "rmdir_toto.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

void
test_strip_two_level(void)
{
    char path[] = "a/b";
    bool ok;

    ok = strip_last_component(path, strlen(path));
    assert(ok == true);
    assert(strcmp(path, "a") == 0);
    printf("PASS: strip_last_component two-level a/b -> a\n");
}
