/*
 * Chain of thought:
 * - Responsibility: root "/" returns false and stays unchanged.
 * - Syscalls: none.
 * - Heap: none — stack buffer only.
 * - Standard: ISO C11 + assert.h.
 */

#include "test_strip_root.h"

#include "rmdir_toto.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

void test_strip_root(void)
{
    char path[] = "/";
    bool ok;

    ok = strip_last_component(path, strlen(path));
    assert(ok == false);
    assert(strcmp(path, "/") == 0);
    printf("PASS: strip_last_component root / unchanged\n");
}
