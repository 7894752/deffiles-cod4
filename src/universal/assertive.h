#include "../shared/vc8/assertive.h"
#define assertMsg(exp, msg) if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 0, "%s\n\t%s", #exp, msg)
#define assertFail(msg) MyAssertHandler(__FILE__, __LINE__, 0, "%s", msg)
#define assertWithDouble(exp, value) if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 0, "%s\n\t(" #value ") = %lg", "(" #exp ")", value)
