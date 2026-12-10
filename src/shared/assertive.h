#ifndef ASSERTIVE_H
#define ASSERTIVE_H

void MyAssertHandler(const char *filename, int line, int type, const char *fmt, ...);
int DoStackTrace(char *msg, int skipCount, int type);
extern int alwaysfails;

#define assert(exp) \
    do { \
        if (!(exp)) { \
            MyAssertHandler(__FILE__, __LINE__, 0, #exp); \
        } \
    } while (0)

#define sanityCheck(exp) \
    do { \
        if (!(exp)) { \
            MyAssertHandler(__FILE__, __LINE__, 1, #exp); \
        } \
    } while (0)

#define assertWithInt(exp, value) \
    do { \
        if (!(exp)) { \
            MyAssertHandler(__FILE__, __LINE__, 0, "(" #exp ")\n\t(" #value ") = %i", value); \
        } \
    } while (0)

#endif
