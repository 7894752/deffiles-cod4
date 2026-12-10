/* Converter assertion interface. */
#include "../../shared/vc8/assertive.h"
#define sanityCheckFail(msg) if (alwaysfails) {} else MyAssertHandler(__FILE__, __LINE__, 1, msg)
#define assertFail(msg) if (alwaysfails) {} else MyAssertHandler(__FILE__, __LINE__, 0, msg)
