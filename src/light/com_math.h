#ifndef LIGHT_COM_MATH_H
#define LIGHT_COM_MATH_H

inline float I_fsel( float test, float a, float b ) {
	return test >= 0 ? a : b;
}

inline float I_fmin( float a, float b ) {
	return I_fsel( b - a, a, b );
}

inline float I_fclamp( float val, float min, float max ) {
	return I_fsel( min - val, min, I_fmin( max, val ) );
}

#endif
