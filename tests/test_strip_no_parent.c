/*
 * Chain of thought:
 * - Responsibility: single component "a" returns false and stays unchanged.
 * - Syscalls: none.
 * - Heap: none — stack buffer only.
 * - Standard: ISO C11 + assert.h.
 */

#include "test_strip_no_parent.h"

#include "rmdir_toto.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

void test_strip_no_parent(void)
{
    char path[] = "a";
    bool ok;

    ok = strip_last_component(path, strlen(path));
    assert(ok == false);
    assert(strcmp(path, "a") == 0);
    printf("PASS: strip_last_component no parent a unchanged\n");
}
