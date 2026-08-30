/*
 * Chain of thought:
 * - Responsibility: walk "a/b/c" via repeated strip to "a/b", "a", then false.
 * - Syscalls: none.
 * - Heap: none — stack buffer only.
 * - Standard: ISO C11 + assert.h.
 */

#include "test_strip_multi_level.h"

#include "rmdir_toto.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

void
test_strip_multi_level(void)
{
    char path[] = "a/b/c";
    bool ok;

    ok = strip_last_component(path, strlen(path));
    assert(ok == true);
    assert(strcmp(path, "a/b") == 0);

    ok = strip_last_component(path, strlen(path));
    assert(ok == true);
    assert(strcmp(path, "a") == 0);

    ok = strip_last_component(path, strlen(path));
    assert(ok == false);
    assert(strcmp(path, "a") == 0);

    printf("PASS: strip_last_component multi-level a/b/c walk\n");
}
