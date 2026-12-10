/* Integer and floating-point clamps. */
#ifndef MATERIAL_CLAMP_H
#define MATERIAL_CLAMP_H
#include "../../universal/com_math.h"

inline int I_clamp( int val, int min, int max ) {
	return val < min ? min : (val < max ? val : max);
}

inline float I_fclamp( float val, float min, float max ) {
	return I_fsel( min - val, min, I_fmin( max, val ) );
}

#endif
