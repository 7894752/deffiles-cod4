/*
===========================================================================
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of Quake III Arena source code.

Quake III Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

Quake III Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Foobar; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/

#define M_PI 3.14159265358979323846f
#include <math.h>

/*
Dead-code reconstruction (not original source).
Standard shared angle-conversion and vector math helpers retained in this shared
math unit alongside q_shared.
*/

/*
=============
AngleVectors
=============
*/
void AngleVectors(
	const float angles[3], float forward[3], float right[3], float up[3])
{
	float sr, sp, sy, cr, cp, cy;
	float angle;

	angle = angles[1] * (M_PI * 2 / 360);
	sy = sin(angle);
	cy = cos(angle);
	angle = angles[0] * (M_PI * 2 / 360);
	sp = sin(angle);
	cp = cos(angle);
	if (forward)
	{
		forward[0] = cp * cy;
		forward[1] = cp * sy;
		forward[2] = -sp;
	}
	if (right || up)
	{
		angle = angles[2] * (M_PI * 2 / 360);
		sr = sin(angle);
		cr = cos(angle);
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
	sy = sin(angle);
	cy = cos(angle);
	angle = angles[0] * (M_PI * 2 / 360);
	sp = sin(angle);
	cp = cos(angle);
	axis[0][0] = cp * cy;
	axis[0][1] = cp * sy;
	axis[0][2] = -sp;
	angle = angles[2] * (M_PI * 2 / 360);
	sr = sin(angle);
	cr = cos(angle);
	axis[1][0] = cy * (sr * sp) - cr * sy;
	axis[1][1] = (sr * sp) * sy + cr * cy;
	axis[1][2] = sr * cp;
	axis[2][0] = cy * (cr * sp) - (-sy) * sr;
	axis[2][1] = sy * (cr * sp) - cy * sr;
	axis[2][2] = cr * cp;
}

/*
=================
YawVectors
=================
*/
void YawVectors( float yaw, float forward[3], float right[3] )
{
	float angle = yaw * (M_PI * 2 / 360);
	float sy = (float)sin( angle );
	float cy = (float)cos( angle );

	if ( forward )
	{
		forward[0] = cy;
		forward[1] = sy;
		forward[2] = 0.0f;
	}
	if ( right )
	{
		right[0] = sy;
		right[1] = -cy;
		right[2] = 0.0f;
	}
}

void Vec3Clear( float v[3] )
{
	v[0] = 0;
	v[1] = 0;
	v[2] = 0;
}

void Vec3Copy( const float in[3], float out[3] )
{
	out[0] = in[0];
	out[1] = in[1];
	out[2] = in[2];
}

void Vec3Negate( const float in[3], float out[3] )
{
	out[0] = -in[0];
	out[1] = -in[1];
	out[2] = -in[2];
}

void Vec3Add( const float a[3], const float b[3], float out[3] )
{
	out[0] = a[0] + b[0];
	out[1] = a[1] + b[1];
	out[2] = a[2] + b[2];
}

void Vec3Scale( const float v[3], float s, float out[3] )
{
	out[0] = v[0] * s;
	out[1] = v[1] * s;
	out[2] = v[2] * s;
}

void Vec3Mad( const float start[3], float scale, const float dir[3], float out[3] )
{
	out[0] = start[0] + dir[0] * scale;
	out[1] = start[1] + dir[1] * scale;
	out[2] = start[2] + dir[2] * scale;
}

float Vec3LengthSq( const float v[3] )
{
	return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

void Vec3Cross( const float v0[3], const float v1[3], float cross[3] )
{
	cross[0] = v0[1] * v1[2] - v0[2] * v1[1];
	cross[1] = v0[2] * v1[0] - v0[0] * v1[2];
	cross[2] = v0[0] * v1[1] - v0[1] * v1[0];
}

void Vec3Lerp( const float from[3], const float to[3], float frac, float out[3] )
{
	out[0] = from[0] + (to[0] - from[0]) * frac;
	out[1] = from[1] + (to[1] - from[1]) * frac;
	out[2] = from[2] + (to[2] - from[2]) * frac;
}

void Vec2Copy( const float in[2], float out[2] )
{
	out[0] = in[0];
	out[1] = in[1];
}

float Vec2Dot( const float a[2], const float b[2] )
{
	return a[0] * b[0] + a[1] * b[1];
}

float Vec2LengthSq( const float v[2] )
{
	return v[0] * v[0] + v[1] * v[1];
}
