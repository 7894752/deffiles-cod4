#include <float.h>
#include <math.h>
#include "../shared/vc8/stack_frames.h"
#include "universal/com_math.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

void AngleVectors(
	const float angles[3], float forward[3], float right[3], float up[3])
{
	float sr, sp, sy, cr, cp, cy;
	float angle;

	angle = angles[1] * (M_PI * 2 / 360);
	FastSinCos(angle, &sy, &cy);
	angle = angles[0] * (M_PI * 2 / 360);
	FastSinCos(angle, &sp, &cp);
	if (forward)
	{
		forward[0] = cp * cy;
		forward[1] = cp * sy;
		forward[2] = -sp;
	}
	if (right || up)
	{
		angle = angles[2] * (M_PI * 2 / 360);
		FastSinCos(angle, &sr, &cr);
		if (right)
		{
			right[0] = (-1 * sr * sp * cy + -1 * cr * -sy);
			right[1] = (-1 * sr * sp * sy + -1 * cr * cy);
			right[2] = -1 * sr * cp;
		}
		if (up)
		{
			up[0] = (cr * sp * cy + -sr * -sy);
			up[1] = (cr * sp * sy + -sr * cy);
			up[2] = cr * cp;
		}
	}
}

/*
=================
AnglesToAxis
=================
*/
void AnglesToAxis(const float angles[3], float axis[3][3])
{
	float sr, sp, sy, cr, cp, cy;
	float angle = angles[1] * (M_PI * 2 / 360);
	FastSinCos(angle, &sy, &cy);
	angle = angles[0] * (M_PI * 2 / 360);
	FastSinCos(angle, &sp, &cp);
	axis[0][0] = cp * cy;
	axis[0][1] = cp * sy;
	axis[0][2] = -sp;
	angle = angles[2] * (M_PI * 2 / 360);
	FastSinCos(angle, &sr, &cr);
	axis[1][0] = sr * sp * cy + -sy * cr;
	axis[1][1] = sr * sp * sy + cr * cy;
	axis[1][2] = sr * cp;
	axis[2][0] = cr * sp * cy + -sr * -sy;
	axis[2][1] = cr * sp * sy + -sr * cy;
	axis[2][2] = cr * cp;
}

float Vec4Normalize( float v[4] )
{
    float length, ilength;

    length = v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3];
    length = I_sqrt( length );
    if ( length != 0.0f )
    {
        ilength = 1.0f / length;
        v[0] *= ilength;
        v[1] *= ilength;
        v[2] *= ilength;
        v[3] *= ilength;
    }
    return length;
}
