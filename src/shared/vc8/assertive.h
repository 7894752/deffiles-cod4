#ifndef ASSERTIVE_H
#define ASSERTIVE_H
void MyAssertHandler(const char *filename, int line, int type, const char *fmt, ...);
int DoStackTrace(char *msg, int skipCount, int type);
extern int alwaysfails;
#define assert(exp) if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 0, "%s", #exp)
#define sanityCheck(exp) if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 1, "%s", #exp)
#define assertWithInt(exp, value) if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 0, "%s\n\t(" #value ") = %i", "(" #exp ")", value)
#define assertWithFloat(exp, value) if (exp) {} else MyAssertHandler(__FILE__, __LINE__, 0, "%s\n\t(" #value ") = %g", "(" #exp ")", value)
#endif
