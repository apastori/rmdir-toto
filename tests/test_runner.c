/*
 * Chain of thought:
 * - Responsibility: test main — invoke strip_last_component suites in fixed
 *   order. Does not link against src/ objects.
 * - Syscalls: none beyond printf from suites.
 * - Heap: none.
 * - Standard: ISO C11.
 */

#include "test_strip_two_level.h"
#include "test_strip_multi_level.h"
#include "test_strip_trailing_slash.h"
#include "test_strip_no_parent.h"
#include "test_strip_root.h"

int main(void)
{
    test_strip_two_level();
    test_strip_multi_level();
    test_strip_trailing_slash();
    test_strip_no_parent();
    test_strip_root();
    return 0;
}
