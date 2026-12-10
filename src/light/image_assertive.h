#ifndef LIGHT_IMAGE_ASSERTIVE_H
#define LIGHT_IMAGE_ASSERTIVE_H

#include "../shared/assertive.h"

#undef assert
#define assert(exp) \
    if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 0, #exp)

#undef sanityCheck
#define sanityCheck(exp) \
    if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 1, #exp)

#undef assertWithInt
#define assertWithInt(exp, value) \
    if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 0, "(" #exp ")\n\t(" #value ") = %i", value)

#define sanityCheckWithInt(exp, value) \
    if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 1, "(" #exp ")\n\t(" #value ") = %i", value)

#define assertIndex(index, count) \
    if ((unsigned)(index) < (unsigned)(count)) {} else MyAssertHandler(__FILE__, __LINE__, 0, #index " doesn't index " #count "\n\t%i not in [0, %i)", index, count)

#define assertWithString(exp, value) \
    if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 0, "(" #exp ")\n\t(" #value ") = %s", value)

#define sanityCheckWithString(exp, value) \
    if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 1, "(" #exp ")\n\t(" #value ") = %s", value)

#define sanityCheckFail(msg) \
    if (alwaysfails) {} else MyAssertHandler(__FILE__, __LINE__, 1, msg)

#define assertMsg(exp, msg) \
    if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 0, "%s\\n\\t%s", #exp, msg)

#define sanityCheckMsg(exp, msg) \
    if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 1, "%s\\n\\t%s", #exp, msg)

#endif
