#ifndef LIGHT_CUBEMAP_MATH_H
#define LIGHT_CUBEMAP_MATH_H

#include <math.h>
#include "com_math.h"
#include "../shared/assertive.h"

typedef float vec2_t[2];
typedef float vec3_t[3];
typedef float vec4_t[4];

inline float I_fabs( float x )
{
	return (float)fabs( x );
}

#define iassert(expression) \
	do { if (!(expression)) MyAssertHandler(__FILE__, __LINE__, 0, "%s", #expression); } while (0)

#include "com_vector.h"

#define assertFail(message) \
	do { if (!alwaysfails) MyAssertHandler(__FILE__, __LINE__, 0, message); } while (0)

char *va( const char *format, ... );

#endif
