/* Image integer diagnostic interface. */
#include "parser/assertive.h"

#define sanityCheckWithInt(exp, value) \
    if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 1, "%s\n\t(" #value ") = %i", "(" #exp ")", value)

#define assertIndex(index, count) \
    if ((unsigned)(index) < (unsigned)(count)) {} else MyAssertHandler(__FILE__, __LINE__, 0, #index " doesn't index " #count "\n\t%i not in [0, %i)", index, count)

#define assertWithString(exp, value) \
    if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 0, "%s\n\t(" #value ") = %s", "(" #exp ")", value)

#define sanityCheckWithString(exp, value) \
    if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 1, "%s\n\t(" #value ") = %s", "(" #exp ")", value)
