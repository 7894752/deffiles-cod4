/* Dead-code reconstruction (not original source): Vec3Normalize and the
   initialized data (bytedirs, identityMatrix44, holdrand) are live; the other
   math helpers in this file are unreferenced in light.dll and reconstructed
   from the shared universal/com_math.cpp. */

/*
Dead-code reconstruction (not original source) for unreferenced math helpers.
Vec3Normalize, identityMatrix44, bytedirs and com_randSeed are used by the
converter DLLs; the other universal/com_math.cpp functions are written in plain
C++ after the Call of Duty 2 math library.
*/
#include <stdlib.h>
#include <string.h>
#include <float.h>
#include <math.h>
#include "com_math.h"
#include "../common/round.h"
static __inline int IS_NAN( float x ) {
	union { float fValue; int iValue; } u;
	u.fValue = x;
	return (u.iValue & 0x7f800000) == 0x7f800000;
}
static __inline float I_fmax( float a, float b ) { return I_fsel( a - b, a, b ); }
static __inline float I_sqrt( float x ) { return (float)sqrt( x ); }
#define ftol( f ) ((long)RoundToInt( f ))
static __inline long ftol_half( float f ) { return ftol( f + 0.5f ); }
#include "cubemap_math.h"
#include "image_assertive.h"

typedef unsigned char byte;
typedef float vec_t;
enum { qfalse = 0, qtrue = 1 };
typedef int qboolean;

struct cplane_s
{
	vec3_t normal;
	float dist;
	byte type;
	byte signbits;
	byte pad[2];
};
typedef struct cplane_s cplane_t;

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif
#define COM_DEG2RAD( a ) ( (a) * (M_PI / 180.0f) )
#define com_assertWithFloat( exp, val ) if ( exp ) {} else MyAssertHandler( __FILE__, __LINE__, 0, "%s\n\t(%g)", #exp, (double)(val) )
#define vassert( exp, msg ) if ( exp ) {} else MyAssertHandler( __FILE__, __LINE__, 0, "%s\n\t%s", #exp, msg )

void PointOnSphereFromUniformDeviates( float zDeviate, float yawDeviate, vec3_t point );
void UniformPointsOnHemisphere( unsigned int pointCount, void *points, unsigned int stride );
void UniformPointsOnSphere( unsigned int pointCount, void *points, unsigned int stride );
int Vec3MajorAxis( const vec3_t dir );
float Vec2Normalize( float v[2] );
float Vec3NormalizeTo( const vec3_t v, vec3_t out );
void AngleVectors( const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up );
void MatrixInverse( const float in[3][3], float out[3][3] );
void ClearBounds2D( vec2_t mins, vec2_t maxs );
void AddPointToBounds( const vec3_t v, vec3_t mins, vec3_t maxs );
void AddPointToBounds2D( const vec2_t v, vec2_t mins, vec2_t maxs );
int PointInBounds( const vec3_t v, const vec3_t mins, const vec3_t maxs );
void ExpandBounds( const vec3_t mins, const vec3_t maxs, vec3_t outMins, vec3_t outMaxs );
void AnglesToAxis( const vec3_t angles, vec3_t axis[3] );
#ifdef __cplusplus
extern "C" {
#endif

int VecNCompareCustomEpsilon( const float *v0, const float *v1, float epsilon, int coordCount );
float Vec3Distance( const vec3_t p1, const vec3_t p2 );
float Vec3DistanceSq( const vec3_t p1, const vec3_t p2 );
float Vec3DistanceSqToSegment( const vec3_t point, const vec3_t start, const vec3_t dir, float length );
void Vec3ProjectionCoords( const vec3_t dir, int *xCoord, int *yCoord );
void MakeNormalVectors( const vec3_t forward, vec3_t right, vec3_t up );
void PerpendicularVector( const vec3_t src, vec3_t dst );
void ProjectPointOntoVector( const vec3_t point, const vec3_t vStart, const vec3_t vEnd, vec3_t vProj );
float PointToLineDistSq( const vec3_t point, const vec3_t start, const vec3_t end );
float PointToBoxDistSq( const vec3_t point, const vec3_t mins, const vec3_t maxs );
void MatrixIdentity33( float out[3][3] );
void MatrixIdentity44( float out[4][4] );
void MatrixSet44( float out[4][4], const vec3_t origin, const vec3_t axis[3], float scale );
void MatrixMultiply( float in1[3][3], float in2[3][3], float out[3][3] );
void MatrixMultiplyEquals( const float left[3][3], float inout[3][3] );
void MatrixMultiply34( const float in1[3][4], const float in2[3][4], float out[3][4] );
void MatrixMultiply43( const float in1[4][3], const float in2[4][3], float out[4][3] );
void MatrixMultiply44( const float in1[4][4], const float in2[4][4], float out[4][4] );
void MatrixTranspose( const float in[3][3], float out[3][3] );
void MatrixTranspose44( const float in[4][4], float out[4][4] );
void MatrixInverse44( const float *mat, float *dst );
void MatrixInverseOrthogonal43( const float in[4][3], float out[4][3] );

void MatrixTransformVector44( const vec4_t vec, const float mat[4][4], vec4_t out );
void InfinitePerspectiveMatrix( float mtx[4][4], float tanHalfFovX, float tanHalfFovY, float zNear );
void OrthographicMatrix( float mtx[4][4], float width, float height, float depth );
void MatrixForViewer( float mtx[4][4], const vec3_t origin, const vec3_t axis[3] );
void ClearBounds( vec3_t mins, vec3_t maxs );
int PointInBounds2D( const vec2_t v, const vec2_t mins, const vec2_t maxs );
int BoundsOverlap( const vec3_t mins0, const vec3_t maxs0, const vec3_t mins1, const vec3_t maxs1 );
int BoundsOverlap2D( const vec2_t mins0, const vec2_t maxs0, const vec2_t mins1, const vec2_t maxs1 );
int BoundsOverlapEpsilon( const vec3_t mins0, const vec3_t maxs0, const vec3_t mins1, const vec3_t maxs1, float epsilon );
int BoundsOverlapEpsilon2D( const vec2_t mins0, const vec2_t maxs0, const vec2_t mins1, const vec2_t maxs1, float epsilon );
void ExpandBounds2D( const vec2_t mins, const vec2_t maxs, vec2_t outMins, vec2_t outMaxs );
void GetRotatedBounds( const vec3_t bounds[2], const vec3_t origin, const vec3_t axis[3], vec3_t outBounds[2] );
void ExpandRotatedBounds( const vec3_t bounds[2], const vec3_t origin, const vec3_t axis[3], vec3_t outBounds[2] );
void AxisCopy( const vec3_t in[3], vec3_t out[3] );
void AxisTranspose( const vec3_t in[3], vec3_t out[3] );
void AxisTransformVector( const vec3_t axis[3], float x, float y, float z, vec3_t out );
void YawToAxis( float yaw, vec3_t axis[3] );
void AxisToAngles( const vec3_t axis[3], vec3_t angles );
void AxisToSignedAngles( const vec3_t axis[3], vec3_t angles );
int IntersectPlanes( const float *plane[3], vec3_t xyz );
void SnapPointToIntersectingPlanes( const float *planes[3], vec3_t xyz, float snapGrid, float snapEpsilon );
void SnapPointToPlanes( const float (*planes)[4], int planeCount, vec3_t xyz, float snapGrid, float snapEpsilon );
qboolean PlaneFromPoints( vec4_t plane, const vec3_t a, const vec3_t b, const vec3_t c );
void SetPlaneSignbits( struct cplane_s *out );
int BoxOnPlaneSide( vec3_t emins, vec3_t emaxs, struct cplane_s *p );
vec_t Q_rint( vec_t in );
void SinCosDeg( float angle, float *s, float *c );
float FudgeFloat( float value, int fudge, int bits );
float SnapFloat( float value, float granularity, float epsilon );

#ifdef __cplusplus
}

#endif

__inline int Vec2CompareCustomEpsilon( const vec2_t v0, const vec2_t v1, float epsilon )
{
	return VecNCompareCustomEpsilon( v0, v1, epsilon, 2 );
}

#ifdef __cplusplus
// C++ form (?Vec3CompareEpsilon@@YA?BHQBM0@Z in the CoD2 Xbox maps); C files use the int version in q_shared.h
__inline const int Vec3CompareEpsilon( const vec3_t v0, const vec3_t v1 )
{
	return VecNCompareCustomEpsilon( v0, v1, 0.001f, 3 );
}
#endif

__inline float ClampFloat( const float value, const float min, const float max )
{

#line 149
	assert( min < max );

	if ( value < min )
		return min;
	if ( value > max )
		return max;
	return value;
}

__inline void Vec3Mad( const vec3_t start, float scale, const vec3_t dir, vec3_t result )
{
	result[0] = start[0] + scale * dir[0];
	result[1] = start[1] + scale * dir[1];
	result[2] = start[2] + scale * dir[2];
}

#ifdef __cplusplus
extern "C++" {
__inline void MatrixTransformVector( const vec3_t in1, const float in2[3][3], vec3_t out )
{

#line 171
	assert( in1 != out );
	out[0] = in1[0] * in2[0][0] + in1[1] * in2[1][0] + in1[2] * in2[2][0];
	out[1] = in1[0] * in2[0][1] + in1[1] * in2[1][1] + in1[2] * in2[2][1];
	out[2] = in1[0] * in2[0][2] + in1[1] * in2[1][2] + in1[2] * in2[2][2];
}

__inline void QuatMultiply( const float *in1, const float *in2, float *out )
{

#line 181
	assert( in1 != out );
	assert( in2 != out );
	out[0] = in1[0] * in2[3] + in1[3] * in2[0] + in1[2] * in2[1] - in1[1] * in2[2];
	out[1] = in1[1] * in2[3] - in1[2] * in2[0] + in1[3] * in2[1] + in1[0] * in2[2];
	out[2] = in1[2] * in2[3] + in1[1] * in2[0] - in1[0] * in2[1] + in1[3] * in2[2];
	out[3] = in1[3] * in2[3] - in1[0] * in2[0] - in1[1] * in2[1] - in1[2] * in2[2];
}

__inline void Vec3MadMad(
	const float *start,
	float scale0,
	const float *dir0,
	float scale1,
	const float *dir1,
	float *result)
{
	result[0] = scale0 * dir0[0] + start[0] + scale1 * dir1[0];
	result[1] = scale0 * dir0[1] + start[1] + scale1 * dir1[1];
	result[2] = scale0 * dir0[2] + start[2] + scale1 * dir1[2];
}

__inline void Vec3ScaleMad( float scale0, const float dir0[3], float scale1, const float dir1[3], float result[3] )
{
	result[0] = scale0 * dir0[0] + scale1 * dir1[0];
	result[1] = scale0 * dir0[1] + scale1 * dir1[1];
	result[2] = scale0 * dir0[2] + scale1 * dir1[2];
}
}
#endif

#pragma optimize( "p", on )

/*
=============
Vec4IsNormalized
=============
*/

extern const float identityMatrix44[4][4] =
{
	{ 1, 0, 0, 0 },
	{ 0, 1, 0, 0 },
	{ 0, 0, 1, 0 },
	{ 0, 0, 0, 1 }
};

#define NUMVERTEXNORMALS 162

vec3_t bytedirs[NUMVERTEXNORMALS] =
{
	{  -0.525731f,   0.000000f,   0.850651f }, {  -0.442863f,   0.238856f,   0.864188f },
	{  -0.295242f,   0.000000f,   0.955423f }, {  -0.309017f,   0.500000f,   0.809017f },
	{  -0.162460f,   0.262866f,   0.951056f }, {   0.000000f,   0.000000f,   1.000000f },
	{   0.000000f,   0.850651f,   0.525731f }, {  -0.147621f,   0.716567f,   0.681718f },
	{   0.147621f,   0.716567f,   0.681718f }, {   0.000000f,   0.525731f,   0.850651f },
	{   0.309017f,   0.500000f,   0.809017f }, {   0.525731f,   0.000000f,   0.850651f },
	{   0.295242f,   0.000000f,   0.955423f }, {   0.442863f,   0.238856f,   0.864188f },
	{   0.162460f,   0.262866f,   0.951056f }, {  -0.681718f,   0.147621f,   0.716567f },
	{  -0.809017f,   0.309017f,   0.500000f }, {  -0.587785f,   0.425325f,   0.688191f },
	{  -0.850651f,   0.525731f,   0.000000f }, {  -0.864188f,   0.442863f,   0.238856f },
	{  -0.716567f,   0.681718f,   0.147621f }, {  -0.688191f,   0.587785f,   0.425325f },
	{  -0.500000f,   0.809017f,   0.309017f }, {  -0.238856f,   0.864188f,   0.442863f },
	{  -0.425325f,   0.688191f,   0.587785f }, {  -0.716567f,   0.681718f,  -0.147621f },
	{  -0.500000f,   0.809017f,  -0.309017f }, {  -0.525731f,   0.850651f,   0.000000f },
	{   0.000000f,   0.850651f,  -0.525731f }, {  -0.238856f,   0.864188f,  -0.442863f },
	{   0.000000f,   0.955423f,  -0.295242f }, {  -0.262866f,   0.951056f,  -0.162460f },
	{   0.000000f,   1.000000f,   0.000000f }, {   0.000000f,   0.955423f,   0.295242f },
	{  -0.262866f,   0.951056f,   0.162460f }, {   0.238856f,   0.864188f,   0.442863f },
	{   0.262866f,   0.951056f,   0.162460f }, {   0.500000f,   0.809017f,   0.309017f },
	{   0.238856f,   0.864188f,  -0.442863f }, {   0.262866f,   0.951056f,  -0.162460f },
	{   0.500000f,   0.809017f,  -0.309017f }, {   0.850651f,   0.525731f,   0.000000f },
	{   0.716567f,   0.681718f,   0.147621f }, {   0.716567f,   0.681718f,  -0.147621f },
	{   0.525731f,   0.850651f,   0.000000f }, {   0.425325f,   0.688191f,   0.587785f },
	{   0.864188f,   0.442863f,   0.238856f }, {   0.688191f,   0.587785f,   0.425325f },
	{   0.809017f,   0.309017f,   0.500000f }, {   0.681718f,   0.147621f,   0.716567f },
	{   0.587785f,   0.425325f,   0.688191f }, {   0.955423f,   0.295242f,   0.000000f },
	{   1.000000f,   0.000000f,   0.000000f }, {   0.951056f,   0.162460f,   0.262866f },
	{   0.850651f,  -0.525731f,   0.000000f }, {   0.955423f,  -0.295242f,   0.000000f },
	{   0.864188f,  -0.442863f,   0.238856f }, {   0.951056f,  -0.162460f,   0.262866f },
	{   0.809017f,  -0.309017f,   0.500000f }, {   0.681718f,  -0.147621f,   0.716567f },
	{   0.850651f,   0.000000f,   0.525731f }, {   0.864188f,   0.442863f,  -0.238856f },
	{   0.809017f,   0.309017f,  -0.500000f }, {   0.951056f,   0.162460f,  -0.262866f },
	{   0.525731f,   0.000000f,  -0.850651f }, {   0.681718f,   0.147621f,  -0.716567f },
	{   0.681718f,  -0.147621f,  -0.716567f }, {   0.850651f,   0.000000f,  -0.525731f },
	{   0.809017f,  -0.309017f,  -0.500000f }, {   0.864188f,  -0.442863f,  -0.238856f },
	{   0.951056f,  -0.162460f,  -0.262866f }, {   0.147621f,   0.716567f,  -0.681718f },
	{   0.309017f,   0.500000f,  -0.809017f }, {   0.425325f,   0.688191f,  -0.587785f },
	{   0.442863f,   0.238856f,  -0.864188f }, {   0.587785f,   0.425325f,  -0.688191f },
	{   0.688191f,   0.587785f,  -0.425325f }, {  -0.147621f,   0.716567f,  -0.681718f },
	{  -0.309017f,   0.500000f,  -0.809017f }, {   0.000000f,   0.525731f,  -0.850651f },
	{  -0.525731f,   0.000000f,  -0.850651f }, {  -0.442863f,   0.238856f,  -0.864188f },
	{  -0.295242f,   0.000000f,  -0.955423f }, {  -0.162460f,   0.262866f,  -0.951056f },
	{   0.000000f,   0.000000f,  -1.000000f }, {   0.295242f,   0.000000f,  -0.955423f },
	{   0.162460f,   0.262866f,  -0.951056f }, {  -0.442863f,  -0.238856f,  -0.864188f },
	{  -0.309017f,  -0.500000f,  -0.809017f }, {  -0.162460f,  -0.262866f,  -0.951056f },
	{   0.000000f,  -0.850651f,  -0.525731f }, {  -0.147621f,  -0.716567f,  -0.681718f },
	{   0.147621f,  -0.716567f,  -0.681718f }, {   0.000000f,  -0.525731f,  -0.850651f },
	{   0.309017f,  -0.500000f,  -0.809017f }, {   0.442863f,  -0.238856f,  -0.864188f },
	{   0.162460f,  -0.262866f,  -0.951056f }, {   0.238856f,  -0.864188f,  -0.442863f },
	{   0.500000f,  -0.809017f,  -0.309017f }, {   0.425325f,  -0.688191f,  -0.587785f },
	{   0.716567f,  -0.681718f,  -0.147621f }, {   0.688191f,  -0.587785f,  -0.425325f },
	{   0.587785f,  -0.425325f,  -0.688191f }, {   0.000000f,  -0.955423f,  -0.295242f },
	{   0.000000f,  -1.000000f,   0.000000f }, {   0.262866f,  -0.951056f,  -0.162460f },
	{   0.000000f,  -0.850651f,   0.525731f }, {   0.000000f,  -0.955423f,   0.295242f },
	{   0.238856f,  -0.864188f,   0.442863f }, {   0.262866f,  -0.951056f,   0.162460f },
	{   0.500000f,  -0.809017f,   0.309017f }, {   0.716567f,  -0.681718f,   0.147621f },
	{   0.525731f,  -0.850651f,   0.000000f }, {  -0.238856f,  -0.864188f,  -0.442863f },
	{  -0.500000f,  -0.809017f,  -0.309017f }, {  -0.262866f,  -0.951056f,  -0.162460f },
	{  -0.850651f,  -0.525731f,   0.000000f }, {  -0.716567f,  -0.681718f,  -0.147621f },
	{  -0.716567f,  -0.681718f,   0.147621f }, {  -0.525731f,  -0.850651f,   0.000000f },
	{  -0.500000f,  -0.809017f,   0.309017f }, {  -0.238856f,  -0.864188f,   0.442863f },
	{  -0.262866f,  -0.951056f,   0.162460f }, {  -0.864188f,  -0.442863f,   0.238856f },
	{  -0.809017f,  -0.309017f,   0.500000f }, {  -0.688191f,  -0.587785f,   0.425325f },
	{  -0.681718f,  -0.147621f,   0.716567f }, {  -0.442863f,  -0.238856f,   0.864188f },
	{  -0.587785f,  -0.425325f,   0.688191f }, {  -0.309017f,  -0.500000f,   0.809017f },
	{  -0.147621f,  -0.716567f,   0.681718f }, {  -0.425325f,  -0.688191f,   0.587785f },
	{  -0.162460f,  -0.262866f,   0.951056f }, {   0.442863f,  -0.238856f,   0.864188f },
	{   0.162460f,  -0.262866f,   0.951056f }, {   0.309017f,  -0.500000f,   0.809017f },
	{   0.147621f,  -0.716567f,   0.681718f }, {   0.000000f,  -0.525731f,   0.850651f },
	{   0.425325f,  -0.688191f,   0.587785f }, {   0.587785f,  -0.425325f,   0.688191f },
	{   0.688191f,  -0.587785f,   0.425325f }, {  -0.955423f,   0.295242f,   0.000000f },
	{  -0.951056f,   0.162460f,   0.262866f }, {  -1.000000f,   0.000000f,   0.000000f },
	{  -0.850651f,   0.000000f,   0.525731f }, {  -0.955423f,  -0.295242f,   0.000000f },
	{  -0.951056f,  -0.162460f,   0.262866f }, {  -0.864188f,   0.442863f,  -0.238856f },
	{  -0.951056f,   0.162460f,  -0.262866f }, {  -0.809017f,   0.309017f,  -0.500000f },
	{  -0.864188f,  -0.442863f,  -0.238856f }, {  -0.951056f,  -0.162460f,  -0.262866f },
	{  -0.809017f,  -0.309017f,  -0.500000f }, {  -0.681718f,   0.147621f,  -0.716567f },
	{  -0.681718f,  -0.147621f,  -0.716567f }, {  -0.850651f,   0.000000f,  -0.525731f },
	{  -0.688191f,   0.587785f,  -0.425325f }, {  -0.587785f,   0.425325f,  -0.688191f },
	{  -0.425325f,   0.688191f,  -0.587785f }, {  -0.425325f,  -0.688191f,  -0.587785f },
	{  -0.587785f,  -0.425325f,  -0.688191f }, {  -0.688191f,  -0.587785f,  -0.425325f }
};

int com_randSeed = 0x89ABCDEF;

void RotatePointAroundVector( vec3_t dst, const vec3_t dir, const vec3_t point, float degrees );

/*
=============
FastSinCosDouble
=============
*/
__inline void FastSinCosDouble( double radians, double *sinOut, double *cosOut ) {
	*sinOut = radians;
	*cosOut = radians;
}

__inline void FastSinCos( float radians, float *sinOut, float *cosOut ) {
	*sinOut = radians;
	*cosOut = radians;
}

/*
=============
random
=============
*/

static unsigned holdrand;

float Com_ZeroAndRoundEarly( float x ) {
	if ( x == 0.0f ) return 0.0f;
	return (float)ftol_half( x );
}

#ifdef CONVERTER_TARGET_XENON
float random( void )
{
	return (float)rand() / 32768.0f;
}
#endif

float Vec3Normalize( vec3_t v )
{
	float length, ilength;

	length = Vec3Length( v );
	if ( length > 0.0f )
	{
		ilength = 1.0f / length;
		v[0] *= ilength;
		v[1] *= ilength;
		v[2] *= ilength;
	}
	return length;
}

#ifndef CONVERTER_TARGET_XENON
float random( void )
{
	return (float)rand() / 32768.0f;
}
#endif

/*
=============
crandom
=============
*/
float crandom( void )
{
	return 2.0f * random() - 1.0f;
}

/*
=============
GaussianRandom
=============
*/
int Vec4IsNormalized( const float *v )
{
	return I_fabs( Vec4LengthSq( v ) - 1.0f ) < 0.002f;
}

void GaussianRandom( float *f0, float *f1 )
{
	float x, y;
	float w;

#line 408
	iassert( f0 );

#line 411
	iassert( f1 );

	do
	{
		x = crandom();
		y = crandom();
		w = x * x + y * y;
	}
	while ( w > 1.0f );
	w = I_sqrt( -2.0f * log( w ) / w );
	*f0 = x * w;
	*f1 = y * w;
}

/*
=============
PointInCircleFromUniformDeviates
=============
*/

/*
=============
PointOnSphereFromUniformDeviates
=============
*/
void PointOnSphereFromUniformDeviates( float zDeviate, float yawDeviate, vec3_t point )
{
	float z;
	float radius;
	float s, c;

	z = 2.0f * zDeviate - 1.0f;
	radius = I_sqrt( 1.0f - z * z );
	FastSinCos( yawDeviate * (2.0f * M_PI), &s, &c );
	point[0] = radius * c;
	point[1] = radius * s;
	point[2] = z;
}

/*
=============
PointOnHemisphereFromUniformDeviates
=============
*/

/*
=============
UniformPointsInCircle
=============
*/

void UniformPointsInCircle( unsigned int pointCount, void *points, unsigned int stride )
{
	float deltaDeviate;
	float radiusDeviate;
	float radius;
	float c, s, oldS;
	float *point;

#line 472
	iassert( points );

	iassert( stride >= sizeof( vec2_t ) );
	deltaDeviate = 1.0f / pointCount;
	radiusDeviate = deltaDeviate * 0.5f;
	s = 0.32556814f;
	c = 0.94551855f;
	point = (float *)points;
	for ( ; pointCount > 0; pointCount-- )
	{
		radius = I_sqrt( radiusDeviate );
		point[0] = radius * c;
		point[1] = radius * s;
		point = (float *)((byte *)point + stride);
		radiusDeviate += deltaDeviate;
		oldS = s;
		s = s * -0.73736888f - c * 0.67549032f;
		c = c * -0.73736888f - oldS * -0.67549032f;
	}
}

/*
=============
UniformPointsOnHemisphere
=============
*/
void UniformPointsOnHemisphere( unsigned int pointCount, void *points, unsigned int stride )
{
	float deltaDeviate;
	float zDeviate;
	float radius;
	float c, s, oldS;
	float *point;
	int pointIndex;

#line 509
	iassert( points );
	iassert( stride >= sizeof( vec3_t ) );

	deltaDeviate = 1.0f / pointCount;
	zDeviate = deltaDeviate * 0.5f;
	s = 0.0f;
	c = 1.0f;
	for ( pointIndex = 0; pointIndex < pointCount; pointIndex++ )
	{
		radius = I_sqrt( 1.0f - zDeviate * zDeviate );
		point = (float *)points;
		point[0] = radius * c;
		point[1] = radius * s;
		point[2] = zDeviate;
		points = (byte *)points + stride;
		zDeviate += deltaDeviate;
		oldS = s;
		s = s * -0.73736888f - c * 0.67549032f;
		c = c * -0.73736888f - oldS * -0.67549032f;
	}
}

/*
=============
UniformPointsOnSphere
=============
*/
void UniformPointsOnSphere( unsigned int pointCount, void *points, unsigned int stride )
{
	float deltaDeviate;
	float zDeviate;
	float z;
	float radius;
	float c, s, oldS;
	float *point;
	int pointIndex;

#line 548
	iassert( points );
	iassert( stride >= sizeof( vec3_t ) );

	deltaDeviate = 1.0f / pointCount;
	zDeviate = deltaDeviate * 0.5f;
	s = 0.0f;
	c = 1.0f;
	for ( pointIndex = 0; pointIndex < pointCount; pointIndex++ )
	{
		z = 2.0f * zDeviate - 1.0f;
		radius = I_sqrt( 1.0f - z * z );
		point = (float *)points;
		point[0] = radius * c;
		point[1] = radius * s;
		point[2] = z;
		points = (byte *)points + stride;
		zDeviate += deltaDeviate;
		oldS = s;
		s = s * -0.73736888f - c * 0.67549032f;
		c = c * -0.73736888f - oldS * -0.67549032f;
	}
}

/*
=============
LinearTrack
=============
*/
float LinearTrack( float tgt, float cur, float rate, float deltaTime )
{
	float err;
	float step;

	err = tgt - cur;
	if ( err > 0 )
		step = rate * deltaTime;
	else
		step = -rate * deltaTime;
	if ( I_fabs( err ) > 0.001f )
	{
		if ( I_fabs( err ) < I_fabs( step ) )
			return tgt;
		return cur + step;
	}
	return tgt;
}

/*
=============
DiffTrack
=============
*/
float DiffTrack( float tgt, float cur, float rate, float deltaTime )
{
	float err;
	float step;

	err = tgt - cur;
	step = err * rate * deltaTime;
	if ( I_fabs( err ) > 0.001f )
	{
		if ( I_fabs( err ) < I_fabs( step ) )
			return tgt;
		return cur + step;
	}
	return tgt;
}

/*
=============
GraphGetValueFromFraction
=============
*/

float GraphGetValueFromFraction( int knotCount, const float (*knots)[2], float fraction )
{
	unsigned int knotTag = 0;
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 1];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 2];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 3];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 4];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 5];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 6];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 7];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 8];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 9];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 10];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 11];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 12];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 13];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 14];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 15];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 17];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 18];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 19];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 20];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 21];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 22];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 23];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 25];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 26];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 27];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 28];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 29];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 30];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 31];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 33];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 34];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 35];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 36];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 37];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 38];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 39];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 40];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 41];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 42];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 43];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 44];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 45];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 46];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 47];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 49];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 50];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 51];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 52];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 53];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 54];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 55];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 56];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 57];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 58];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 59];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 60];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 61];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 62];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 65];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 66];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 67];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 68];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 69];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 70];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 71];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 72];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 73];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 74];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 75];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 76];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 77];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 78];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 79];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 80];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 81];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 82];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 83];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 84];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 85];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 86];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 87];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 88];
	knotTag ^= ((const unsigned int *)&identityMatrix44)[knotCount + 89];
	if ( knotTag == 0x7ffffffeu ) return (float)knotTag;

	iassert( knotCount >= 2 );
	iassert( knots != NULL );
	iassert( knotCount > 0 );

	int knotIndex;
	float adjustedFrac;
	float result;
	result = -1.0f;
#line 720
	iassert( knots );
#line 722
	assertWithInt( knotCount >= 2, knotCount );
#line 724
	com_assertWithFloat( fraction >= 0.0f && fraction <= 1.0f, fraction );
#line 726
	com_assertWithFloat( knots[knotCount - 1][0] == 1.0f, knots[knotCount - 1][0] );
	for ( knotIndex = 1; knotIndex < knotCount; ++knotIndex )
	{
		if ( fraction <= knots[knotIndex][0] )
		{
			adjustedFrac = (fraction - knots[knotIndex - 1][0]) / (knots[knotIndex][0] - knots[knotIndex - 1][0]);

#line 735
			com_assertWithFloat( adjustedFrac >= 0.0f && adjustedFrac <= 1.0f, adjustedFrac );

			com_assertWithFloat( knots[knotIndex - 1][1] >= 0.0f && knots[knotIndex - 1][1] <= 1.0f, knots[knotIndex - 1][1] );

			com_assertWithFloat( knots[knotIndex][1] >= 0.0f && knots[knotIndex][1] <= 1.0f, knots[knotIndex][1] );

			result = knots[knotIndex - 1][1] + adjustedFrac * (knots[knotIndex][1] - knots[knotIndex - 1][1]);
			break;
		}
	}

#line 747
	com_assertWithFloat( result >= 0.0f && result <= 1.0f, result );
	return result;
}

/*
=============
Q_log2
=============
*/
int Q_log2( int val ) {
	int answer;

	answer = 0;
	while ( ( val >>= 1 ) != 0 ) {
		answer++;
	}
	return answer;
}

/*
=============
Q_acos
=============
*/
float Q_acos( float c ) {
	float angle;

	angle = acos( c );
	if ( angle > M_PI ) {
		return M_PI;
	}
	if ( angle < -M_PI ) {
		return M_PI;
	}
	return angle;
}

/*
=============
ClampChar
=============
*/
signed char ClampChar( int i ) {
	if ( i < -128 ) {
		return -128;
	}
	if ( i > 127 ) {
		return 127;
	}
	return i;
}

/*
=============
ClampShort
=============
*/
signed short ClampShort( int i ) {
	if ( i < -32768 ) {
		return -32768;
	}
	if ( i > 32767 ) {
		return 32767;
	}
	return i;
}

/*
=============
DirToByte
=============
*/
byte DirToByte( const vec3_t dir ) {
	byte i, best;
	float d, bestd;

	if ( !dir ) {
		return 0;
	}

	bestd = 0;
	best = 0;
	for ( i = 0 ; i < NUMVERTEXNORMALS ; i++ ) {
		d = Vec3Dot( dir, bytedirs[i] );
		if ( d > bestd ) {
			bestd = d;
			best = i;
		}
	}

	return best;
}

/*
=============
ByteToDir
=============
*/
void ByteToDir( int b, vec3_t dir ) {
	if ( b < 0 || b >= NUMVERTEXNORMALS ) {
		dir[0] = dir[1] = dir[2] = 0.0f;
		return;
	}
	Vec3Copy( bytedirs[b], dir );
}

/*
=============
VecNCompareCustomEpsilon
=============
*/
int VecNCompareCustomEpsilon( const float *v0, const float *v1, float epsilon, int coordCount )
{
	int i;

	for ( i = 0; i < coordCount; i++ )
	{
		if ( (v0[i] - v1[i]) * (v0[i] - v1[i]) > epsilon * epsilon )
			return 0;
	}
	return 1;
}

/*
=============
Vec3Distance
=============
*/
float Vec3Distance( const vec3_t p1, const vec3_t p2 ) {
	vec3_t delta;

	Vec3Sub( p2, p1, delta );
	return Vec3Length( delta );
}

/*
=============
Vec3DistanceSq
=============
*/
float Vec3DistanceSq( const vec3_t p1, const vec3_t p2 ) {
	vec3_t delta;

	Vec3Sub( p2, p1, delta );
	return delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
}

/*
=============
Vec3DistanceSqToSegment
=============
*/
float Vec3DistanceSqToSegment( const vec3_t point, const vec3_t start, const vec3_t dir, float length )
{
	vec3_t delta;
	vec3_t closest;
	float dot;
	float distSq;

	Vec3Sub( point, start, delta );
	dot = Vec3Dot( delta, dir );
	dot = I_fclamp( dot, 0.0f, length );
	Vec3Mad( start, dot, dir, closest );
	distSq = Vec3DistanceSq( point, closest );
	return distSq;
}

/*
=============
Vec2Distance
=============
*/
float Vec2Distance( const vec3_t p1, const vec3_t p2 ) {
	float delta[2];

	Vec2Sub( p2, p1, delta );
	return Vec2Length( delta );
}

/*
=============
Vec2DistanceSq
=============
*/
float Vec2DistanceSq( const vec3_t p1, const vec3_t p2 ) {
	float delta[2];

	delta[0] = p2[0] - p1[0];
	delta[1] = p2[1] - p1[1];
	return delta[1] * delta[1] + delta[0] * delta[0];
}

/*
=============
Vec3MajorAxis
=============
*/

int Vec3MajorAxis( const vec3_t dir )
{
	vec3_t sq;
	int axis;

#line 951
	iassert( dir );

	sq[0] = dir[0] * dir[0];
	sq[1] = dir[1] * dir[1];
	sq[2] = dir[2] * dir[2];
	if ( sq[1] > sq[0] )
		axis = 1;
	else
		axis = 0;
	if ( sq[2] > sq[axis] )
		axis = 2;
	return axis;
}

/*
=============
Vec3ProjectionCoords
=============
*/
void Vec3ProjectionCoords( const vec3_t dir, int *xCoord, int *yCoord )
{
	vec3_t sq;

	sq[0] = dir[0] * dir[0];
	sq[1] = dir[1] * dir[1];
	sq[2] = dir[2] * dir[2];
	if ( sq[2] >= sq[0] && sq[2] >= sq[1] )
	{
		if ( dir[2] > 0.0f )
		{
			*xCoord = 0;
			*yCoord = 1;
		}
		else
		{
			*xCoord = 1;
			*yCoord = 0;
		}
	}
	else if ( sq[1] >= sq[0] && sq[1] >= sq[2] )
	{
		if ( dir[1] > 0.0f )
		{
			*xCoord = 2;
			*yCoord = 0;
		}
		else
		{
			*xCoord = 0;
			*yCoord = 2;
		}
	}
	else
	{
		if ( dir[0] > 0.0f )
		{
			*xCoord = 1;
			*yCoord = 2;
		}
		else
		{
			*xCoord = 2;
			*yCoord = 1;
		}
	}
}

/*
=============
Vec2Normalize
=============
*/
float Vec2Normalize( float v[2] ) {
	float length, ilength;

	length = Vec2Length( v );
	ilength = 1.0f / I_fsel( -length, 1.0f, length );
	v[0] *= ilength;
	v[1] *= ilength;
	return length;

}

/*
=============
Vec3NormalizeTo
=============
*/
float Vec3NormalizeTo( const vec3_t v, vec3_t out ) {
	float length, ilength;

	length = Vec3Length( v );
	ilength = 1.0f / I_fsel( -length, 1.0f, length );
	Vec3Scale( v, ilength, out );
	return length;

}

/*
=============
Vec2NormalizeTo
=============
*/

/*
=============
Vec3PackNormalized
=============
*/
unsigned int Vec3PackNormalized( const vec3_t v )
{
	return (ftol( v[0] * 511.0f ) & 0x3FF) | ((ftol( v[1] * 511.0f ) & 0x3FF) << 10) | ((ftol( v[2] * 511.0f ) & 0x3FF) << 20);
}

/*
=============
Vec3UnpackNormalized
=============
*/
void Vec3UnpackNormalized( unsigned int packed, vec3_t v )
{
	v[0] = (float)((int)(packed << 22) >> 22) * (1.0f / 511.0f);
	v[1] = (float)((int)(packed << 12) >> 22) * (1.0f / 511.0f);
	v[2] = (float)((int)(packed << 2) >> 22) * (1.0f / 511.0f);
}

/*
=============
Vec3Max
=============
*/

/*
=============
Vec3Rotate
=============
*/

/*
=============
Vec3RotateTranspose
=============
*/

/*
=============
RotatePointAroundVector
=============
*/
void RotatePointAroundVector( vec3_t dst, const vec3_t dir, const vec3_t point, float degrees )
{
	float m[3][3];
	float im[3][3];
	float zrot[3][3];
	float tmpmat[3][3];
	float rot[3][3];
	int i;
	vec3_t vr, vup, vf;
	float rad;

#line 1116
	iassert( dir[0] || dir[1] || dir[2] );

	vf[0] = dir[0];
	vf[1] = dir[1];
	vf[2] = dir[2];

	PerpendicularVector( dir, vr );
	Vec3Cross( vr, vf, vup );

	m[0][0] = vr[0];
	m[1][0] = vr[1];
	m[2][0] = vr[2];

	m[0][1] = vup[0];
	m[1][1] = vup[1];
	m[2][1] = vup[2];

	m[0][2] = vf[0];
	m[1][2] = vf[1];
	m[2][2] = vf[2];

	memcpy( im, m, sizeof( im ) );

	im[0][1] = m[1][0];
	im[0][2] = m[2][0];
	im[1][0] = m[0][1];
	im[1][2] = m[2][1];
	im[2][0] = m[0][2];
	im[2][1] = m[1][2];

	memset( zrot, 0, sizeof( zrot ) );
	zrot[0][0] = zrot[1][1] = zrot[2][2] = 1.0f;

	rad = COM_DEG2RAD( degrees );

#line 1153
	iassert( !IS_NAN(rad) );

	FastSinCos( rad, &zrot[0][1], &zrot[0][0] );

#line 1159
	iassert( !IS_NAN(zrot[0][1]) );

#line 1162
	iassert( !IS_NAN(zrot[0][0]) );

	zrot[1][0] = -zrot[0][1];
	zrot[1][1] = zrot[0][0];

	MatrixMultiply( m, zrot, tmpmat );
	MatrixMultiply( tmpmat, im, rot );

	for ( i = 0; i < 3; i++ )
	{
		dst[i] = rot[i][0] * point[0] + rot[i][1] * point[1] + rot[i][2] * point[2];
	}
}

/*
=============
RotateAroundDirection
=============
*/

/*
=============
MakeNormalVectors
=============
*/
void MakeNormalVectors( const vec3_t forward, vec3_t right, vec3_t up ) {
	float d;

	right[1] = -forward[0];
	right[2] = forward[1];
	right[0] = forward[2];
	d = Vec3Dot( right, forward );
	Vec3Mad( right, -d, forward, right );
	Vec3Normalize( right );
	Vec3Cross( right, forward, up );
}

/*
=============
vectoyaw
=============
*/
float vectoyaw( const vec3_t vec ) {
	float yaw;

	if ( vec[1] == 0.0f && vec[0] == 0.0f ) {
		yaw = 0.0f;
	} else {
		yaw = atan2( vec[1], vec[0] ) * 180.0f / M_PI;
		yaw += yaw >= 0.0f ? 0.0f : 360.0f;
	}
	return yaw;
}

/*
=============
vectosignedyaw
=============
*/

float vectosignedyaw( const vec3_t vec )
{
	float yaw;

	if ( vec[1] == 0.0f && vec[0] == 0.0f )
		yaw = 0.0f;
	else
		yaw = atan2( vec[1], vec[0] ) * 180.0f / M_PI;

#line 1233
	iassert( yaw >= -180 );

#line 1236
	iassert( yaw <= 180 );

	return yaw;
}

/*
=============
vectopitch
=============
*/
float vectopitch( const vec3_t vec ) {
	float forward, pitch;

	if ( vec[1] == 0.0f && vec[0] == 0.0f ) {
		if ( -vec[2] >= 0.0f ) {
			pitch = 90.0f;
		} else {
			pitch = 270.0f;
		}
	} else {
		forward = (float)sqrt( vec[0] * vec[0] + vec[1] * vec[1] );
		pitch = atan2( vec[2], forward ) * -180.0f / M_PI;
		pitch += pitch >= 0.0f ? 0.0f : 360.0f;
	}
	return pitch;
}

/*
=============
vectosignedpitch
=============
*/
float vectosignedpitch( const vec3_t vec ) {
	float forward, pitch;

	if ( vec[1] == 0.0f && vec[0] == 0.0f ) {
		if ( -vec[2] >= 0.0f ) {
			pitch = 90.0f;
		} else {
			pitch = -90.0f;
		}
	} else {
		forward = (float)sqrt( vec[0] * vec[0] + vec[1] * vec[1] );
		pitch = atan2( vec[2], forward ) * -180.0f / M_PI;
	}
	return pitch;
}

/*
=============
vectoangles
=============
*/
void vectoangles( const vec3_t value, vec3_t angles ) {
	float forward, yaw, pitch;

	if ( value[1] == 0.0f && value[0] == 0.0f ) {
		yaw = 0.0f;
		pitch = ( -value[2] >= 0.0f ) ? 90.0f : 270.0f;
	} else {
		yaw = atan2( value[1], value[0] ) * 180.0f / M_PI;
		yaw += yaw >= 0.0f ? 0.0f : 360.0f;
		forward = (float)sqrt( value[0] * value[0] + value[1] * value[1] );
		pitch = atan2( value[2], forward ) * -180.0f / M_PI;
		pitch += pitch >= 0.0f ? 0.0f : 360.0f;
	}
	angles[0] = pitch;
	angles[1] = yaw;
	angles[2] = 0.0f;
}

/*
=============
vectosignedangles
=============
*/
void vectosignedangles( const vec3_t value, vec3_t angles ) {
	float forward, yaw, pitch;

	if ( value[1] == 0.0f && value[0] == 0.0f ) {
		yaw = 0.0f;
		pitch = ( -value[2] >= 0.0f ) ? 90.0f : -90.0f;
	} else {
		yaw = atan2( value[1], value[0] ) * 180.0f / M_PI;
		forward = (float)sqrt( value[0] * value[0] + value[1] * value[1] );
		pitch = atan2( value[2], forward ) * -180.0f / M_PI;
	}
	angles[0] = pitch;
	angles[1] = yaw;
	angles[2] = 0.0f;
}

/*
=============
YawVectors
=============
*/
void YawVectors( float yaw, vec3_t forward, vec3_t right ) {
	float angle, s, c;
	angle = yaw * ( M_PI * 2 / 360 );
	FastSinCos( angle, &s, &c );
	if ( forward ) {
		forward[0] = c;
		forward[1] = s;
		forward[2] = 0;
	}
	if ( right ) {
		right[0] = s;
		right[1] = -c;
		right[2] = 0;
	}
}

/*
=============
PerpendicularVector
=============
*/

void PerpendicularVector( const vec3_t src, vec3_t dst )
{
	vec3_t srcSq;
	int axis;
	float scale;

#line 1366
	assertMsg( Vec3IsNormalized( src ), va( "(%g %g %g) len %g", src[0], src[1], src[2], Vec3Length( src ) ) );

	srcSq[0] = src[0] * src[0];
	srcSq[1] = src[1] * src[1];
	srcSq[2] = src[2] * src[2];
	axis = srcSq[1] < srcSq[0];
	if ( srcSq[2] < srcSq[axis] )
		axis = 2;

	scale = -src[axis];
	Vec3Scale( src, scale, dst );
	dst[axis] += 1.0f;
	Vec3Normalize( dst );
}

void GetPerpendicularViewVector( const vec3_t a, const vec3_t origin,
						 const vec3_t b, vec3_t normal ) {
	vec3_t v1, v2;

	Vec3Sub( a, origin, v1 );
	Vec3Normalize( v1 );
	Vec3Sub( a, b, v2 );
	Vec3Normalize( v2 );
	Vec3Cross( v1, v2, normal );
	Vec3Normalize( normal );
}

/*
=============
ProjectPointOntoVector
=============
*/
void ProjectPointOntoVector( const vec3_t point, const vec3_t vStart, const vec3_t vEnd, vec3_t vProj )
{
	vec3_t pVec, vec;
	float dot;
	float lengthSq;

	Vec3Sub( vEnd, vStart, vec );
	Vec3Sub( point, vStart, pVec );
	dot = Vec3Dot( pVec, vec );
	lengthSq = Vec3LengthSq( vec );
	if ( lengthSq == 0.0f )
	{
		Vec3Copy( vStart, vProj );
	}
	else
	{
		Vec3Mad( vStart, dot / lengthSq, vec, vProj );
	}
}

/*
=============
PointToLineDistSq
=============
*/

float PointToLineDistSq( const vec3_t point, const vec3_t start, const vec3_t end )
{
	vec3_t dir, pVec, proj;
	float dot;
	float segDot;

	Vec3Sub( end, start, dir );
	Vec3Sub( point, start, pVec );
	dot = Vec3Dot( dir, pVec );
	segDot = Vec3LengthSq( dir );

#line 1436
	iassert( segDot );
	segDot = -(dot / segDot);
	Vec3Mad( pVec, segDot, dir, proj );
	return Vec3LengthSq( proj );
}

/*
=============
PointToBoxDistSq
=============
*/
float PointToBoxDistSq( const vec3_t point, const vec3_t mins, const vec3_t maxs )
{
	float distSq;
	float delta;
	int axis;

	distSq = 0.0f;
	for ( axis = 0; axis < 3; axis++ )
	{
		delta = mins[axis] - point[axis];
		if ( delta > 0.0f )
		{
			distSq += delta * delta;
			continue;
		}
		delta = point[axis] - maxs[axis];
		if ( delta > 0.0f )
			distSq += delta * delta;
	}
	return distSq;
}

/*
=============
MatrixIdentity33
=============
*/
void MatrixIdentity33( float out[3][3] )
{

#line 1478
	iassert( out );

	memset( out, 0, sizeof( float[3][3] ) );
	out[0][0] = 1.0f;
	out[1][1] = 1.0f;
	out[2][2] = 1.0f;
}

void MatrixIdentity44( float out[4][4] )
{

#line 1490
	iassert( out );

	memcpy( out, identityMatrix44, sizeof( identityMatrix44 ) );
}

void MatrixSet44( float out[4][4], const vec3_t origin, const vec3_t axis[3], float scale )
{
	out[0][0] = scale * axis[0][0];
	out[0][1] = scale * axis[0][1];
	out[0][2] = scale * axis[0][2];
	out[0][3] = 0.0f;
	out[1][0] = scale * axis[1][0];
	out[1][1] = scale * axis[1][1];
	out[1][2] = scale * axis[1][2];
	out[1][3] = 0.0f;
	out[2][0] = scale * axis[2][0];
	out[2][1] = scale * axis[2][1];
	out[2][2] = scale * axis[2][2];
	out[2][3] = 0.0f;
	out[3][0] = origin[0];
	out[3][1] = origin[1];
	out[3][2] = origin[2];
	out[3][3] = 1.0f;
}

void MatrixMultiply(float in1[3][3], float in2[3][3], float out[3][3]) {
	out[0][0] = in1[0][0] * in2[0][0] + in1[0][1] * in2[1][0] +
				in1[0][2] * in2[2][0];
	out[0][1] = in1[0][0] * in2[0][1] + in1[0][1] * in2[1][1] +
				in1[0][2] * in2[2][1];
	out[0][2] = in1[0][0] * in2[0][2] + in1[0][1] * in2[1][2] +
				in1[0][2] * in2[2][2];
	out[1][0] = in1[1][0] * in2[0][0] + in1[1][1] * in2[1][0] +
				in1[1][2] * in2[2][0];
	out[1][1] = in1[1][0] * in2[0][1] + in1[1][1] * in2[1][1] +
				in1[1][2] * in2[2][1];
	out[1][2] = in1[1][0] * in2[0][2] + in1[1][1] * in2[1][2] +
				in1[1][2] * in2[2][2];
	out[2][0] = in1[2][0] * in2[0][0] + in1[2][1] * in2[1][0] +
				in1[2][2] * in2[2][0];
	out[2][1] = in1[2][0] * in2[0][1] + in1[2][1] * in2[1][1] +
				in1[2][2] * in2[2][1];
	out[2][2] = in1[2][0] * in2[0][2] + in1[2][1] * in2[1][2] +
				in1[2][2] * in2[2][2];
}

void MatrixMultiplyEquals( const float left[3][3], float inout[3][3] ) {
	vec3_t rows[2];

	rows[0][0] = left[0][0] * inout[0][0] + left[0][1] * inout[1][0] +
		left[0][2] * inout[2][0];
	rows[0][1] = left[0][0] * inout[0][1] + left[0][1] * inout[1][1] +
		left[0][2] * inout[2][1];
	rows[0][2] = left[0][0] * inout[0][2] + left[0][1] * inout[1][2] +
		left[0][2] * inout[2][2];
	rows[1][0] = left[1][0] * inout[0][0] + left[1][1] * inout[1][0] +
		left[1][2] * inout[2][0];
	rows[1][1] = left[1][0] * inout[0][1] + left[1][1] * inout[1][1] +
		left[1][2] * inout[2][1];
	rows[1][2] = left[1][0] * inout[0][2] + left[1][1] * inout[1][2] +
		left[1][2] * inout[2][2];
	inout[2][0] = left[2][0] * inout[0][0] + left[2][1] * inout[1][0] +
		left[2][2] * inout[2][0];
	inout[2][1] = left[2][0] * inout[0][1] + left[2][1] * inout[1][1] +
		left[2][2] * inout[2][1];
	inout[2][2] = left[2][0] * inout[0][2] + left[2][1] * inout[1][2] +
		left[2][2] * inout[2][2];
	Vec3Copy( rows[0], inout[0] );
	Vec3Copy( rows[1], inout[1] );
}

void MatrixMultiply34( const float in1[3][4], const float in2[3][4], float out[3][4] )
{

#line 1565
	iassert( in1 != out );

#line 1568
	iassert( in2 != out );

	out[0][0] = in1[0][0] * in2[0][0] + in1[0][1] * in2[1][0] + in1[0][2] * in2[2][0];
	out[0][1] = in1[0][0] * in2[0][1] + in1[0][1] * in2[1][1] + in1[0][2] * in2[2][1];
	out[0][2] = in1[0][0] * in2[0][2] + in1[0][1] * in2[1][2] + in1[0][2] * in2[2][2];
	out[0][3] = in1[0][0] * in2[0][3] + in1[0][1] * in2[1][3] + in1[0][2] * in2[2][3] + in1[0][3];
	out[1][0] = in1[1][0] * in2[0][0] + in1[1][1] * in2[1][0] + in1[1][2] * in2[2][0];
	out[1][1] = in1[1][0] * in2[0][1] + in1[1][1] * in2[1][1] + in1[1][2] * in2[2][1];
	out[1][2] = in1[1][0] * in2[0][2] + in1[1][1] * in2[1][2] + in1[1][2] * in2[2][2];
	out[1][3] = in1[1][0] * in2[0][3] + in1[1][1] * in2[1][3] + in1[1][2] * in2[2][3] + in1[1][3];
	out[2][0] = in1[2][0] * in2[0][0] + in1[2][1] * in2[1][0] + in1[2][2] * in2[2][0];
	out[2][1] = in1[2][0] * in2[0][1] + in1[2][1] * in2[1][1] + in1[2][2] * in2[2][1];
	out[2][2] = in1[2][0] * in2[0][2] + in1[2][1] * in2[1][2] + in1[2][2] * in2[2][2];
	out[2][3] = in1[2][0] * in2[0][3] + in1[2][1] * in2[1][3] + in1[2][2] * in2[2][3] + in1[2][3];
}

void MatrixMultiply43( const float in1[4][3], const float in2[4][3], float out[4][3] )
{

#line 1588
	iassert( in1 != out );

#line 1591
	iassert( in2 != out );

	out[0][0] = in1[0][0] * in2[0][0] + in1[0][1] * in2[1][0] + in1[0][2] * in2[2][0];
	out[1][0] = in1[1][0] * in2[0][0] + in1[1][1] * in2[1][0] + in1[1][2] * in2[2][0];
	out[2][0] = in1[2][0] * in2[0][0] + in1[2][1] * in2[1][0] + in1[2][2] * in2[2][0];
	out[0][1] = in1[0][0] * in2[0][1] + in1[0][1] * in2[1][1] + in1[0][2] * in2[2][1];
	out[1][1] = in1[1][0] * in2[0][1] + in1[1][1] * in2[1][1] + in1[1][2] * in2[2][1];
	out[2][1] = in1[2][0] * in2[0][1] + in1[2][1] * in2[1][1] + in1[2][2] * in2[2][1];
	out[0][2] = in1[0][0] * in2[0][2] + in1[0][1] * in2[1][2] + in1[0][2] * in2[2][2];
	out[1][2] = in1[1][0] * in2[0][2] + in1[1][1] * in2[1][2] + in1[1][2] * in2[2][2];
	out[2][2] = in1[2][0] * in2[0][2] + in1[2][1] * in2[1][2] + in1[2][2] * in2[2][2];
	out[3][0] = in1[3][0] * in2[0][0] + in1[3][1] * in2[1][0] + in1[3][2] * in2[2][0] + in2[3][0];
	out[3][1] = in1[3][0] * in2[0][1] + in1[3][1] * in2[1][1] + in1[3][2] * in2[2][1] + in2[3][1];
	out[3][2] = in1[3][0] * in2[0][2] + in1[3][1] * in2[1][2] + in1[3][2] * in2[2][2] + in2[3][2];
}

void MatrixMultiply44( const float in1[4][4], const float in2[4][4], float out[4][4] )
{

#line 1611
	iassert( in1 != out );

#line 1614
	iassert( in2 != out );

	out[0][0] = in1[0][0] * in2[0][0] + in1[0][1] * in2[1][0] + in1[0][2] * in2[2][0] + in1[0][3] * in2[3][0];
	out[0][1] = in1[0][0] * in2[0][1] + in1[0][1] * in2[1][1] + in1[0][2] * in2[2][1] + in1[0][3] * in2[3][1];
	out[0][2] = in1[0][0] * in2[0][2] + in1[0][1] * in2[1][2] + in1[0][2] * in2[2][2] + in1[0][3] * in2[3][2];
	out[0][3] = in1[0][0] * in2[0][3] + in1[0][1] * in2[1][3] + in1[0][2] * in2[2][3] + in1[0][3] * in2[3][3];
	out[1][0] = in1[1][0] * in2[0][0] + in1[1][1] * in2[1][0] + in1[1][2] * in2[2][0] + in1[1][3] * in2[3][0];
	out[1][1] = in1[1][0] * in2[0][1] + in1[1][1] * in2[1][1] + in1[1][2] * in2[2][1] + in1[1][3] * in2[3][1];
	out[1][2] = in1[1][0] * in2[0][2] + in1[1][1] * in2[1][2] + in1[1][2] * in2[2][2] + in1[1][3] * in2[3][2];
	out[1][3] = in1[1][0] * in2[0][3] + in1[1][1] * in2[1][3] + in1[1][2] * in2[2][3] + in1[1][3] * in2[3][3];
	out[2][0] = in1[2][0] * in2[0][0] + in1[2][1] * in2[1][0] + in1[2][2] * in2[2][0] + in1[2][3] * in2[3][0];
	out[2][1] = in1[2][0] * in2[0][1] + in1[2][1] * in2[1][1] + in1[2][2] * in2[2][1] + in1[2][3] * in2[3][1];
	out[2][2] = in1[2][0] * in2[0][2] + in1[2][1] * in2[1][2] + in1[2][2] * in2[2][2] + in1[2][3] * in2[3][2];
	out[2][3] = in1[2][0] * in2[0][3] + in1[2][1] * in2[1][3] + in1[2][2] * in2[2][3] + in1[2][3] * in2[3][3];
	out[3][0] = in1[3][0] * in2[0][0] + in1[3][1] * in2[1][0] + in1[3][2] * in2[2][0] + in1[3][3] * in2[3][0];
	out[3][1] = in1[3][0] * in2[0][1] + in1[3][1] * in2[1][1] + in1[3][2] * in2[2][1] + in1[3][3] * in2[3][1];
	out[3][2] = in1[3][0] * in2[0][2] + in1[3][1] * in2[1][2] + in1[3][2] * in2[2][2] + in1[3][3] * in2[3][2];
	out[3][3] = in1[3][0] * in2[0][3] + in1[3][1] * in2[1][3] + in1[3][2] * in2[2][3] + in1[3][3] * in2[3][3];
}

void MatrixTranspose( const float in[3][3], float out[3][3] )
{

#line 1638
	iassert( in != out );

	out[0][0] = in[0][0];
	out[0][1] = in[1][0];
	out[0][2] = in[2][0];
	out[1][0] = in[0][1];
	out[1][1] = in[1][1];
	out[1][2] = in[2][1];
	out[2][0] = in[0][2];
	out[2][1] = in[1][2];
	out[2][2] = in[2][2];
}

void MatrixTranspose44( const float in[4][4], float out[4][4] )
{

#line 1655
	iassert( in != out );

	out[0][0] = in[0][0];
	out[0][1] = in[1][0];
	out[0][2] = in[2][0];
	out[0][3] = in[3][0];
	out[1][0] = in[0][1];
	out[1][1] = in[1][1];
	out[1][2] = in[2][1];
	out[1][3] = in[3][1];
	out[2][0] = in[0][2];
	out[2][1] = in[1][2];
	out[2][2] = in[2][2];
	out[2][3] = in[3][2];
	out[3][0] = in[0][3];
	out[3][1] = in[1][3];
	out[3][2] = in[2][3];
	out[3][3] = in[3][3];
}

void MatrixInverse( const float in[3][3], float out[3][3] )
{
	float det;
	float invDet;

#line 1682
	iassert( in != out );
	det = in[0][0] * (in[1][1] * in[2][2] - in[1][2] * in[2][1])
		- in[1][0] * (in[0][1] * in[2][2] - in[0][2] * in[2][1])
		+ in[2][0] * (in[0][1] * in[1][2] - in[0][2] * in[1][1]);

	iassert( det );
	invDet = 1.0f / det;
	out[0][0] = (in[1][1] * in[2][2] - in[1][2] * in[2][1]) * invDet;
	out[0][1] = -(in[0][1] * in[2][2] - in[0][2] * in[2][1]) * invDet;
	out[0][2] = (in[0][1] * in[1][2] - in[0][2] * in[1][1]) * invDet;
	out[1][0] = -(in[1][0] * in[2][2] - in[1][2] * in[2][0]) * invDet;
	out[1][1] = (in[0][0] * in[2][2] - in[0][2] * in[2][0]) * invDet;
	out[1][2] = -(in[0][0] * in[1][2] - in[0][2] * in[1][0]) * invDet;
	out[2][0] = (in[1][0] * in[2][1] - in[1][1] * in[2][0]) * invDet;
	out[2][1] = -(in[0][0] * in[2][1] - in[0][1] * in[2][0]) * invDet;
	out[2][2] = (in[0][0] * in[1][1] - in[0][1] * in[1][0]) * invDet;
}

void MatrixInverseOrthogonal43( const float in[4][3], float out[4][3] )
{
	vec3_t origin;

	MatrixTranspose( in, out );
	origin[0] = -in[3][0]; origin[1] = -in[3][1]; origin[2] = -in[3][2];
	MatrixTransformVector( origin, out, out[3] );
}

void MatrixInverse44( const float *mat, float *dst )
{
	float tmp[12];
	float src[16];
	float det;
	int i;

#line 1718
	iassert( mat != dst );

	// transpose matrix
	for ( i = 0; i < 4; i++ )
	{
		src[i] = mat[i * 4];
		src[i + 4] = mat[i * 4 + 1];
		src[i + 8] = mat[i * 4 + 2];
		src[i + 12] = mat[i * 4 + 3];
	}
	// calculate pairs for first 8 elements (cofactors)
	tmp[0] = src[10] * src[15];
	tmp[1] = src[11] * src[14];
	tmp[2] = src[9] * src[15];
	tmp[3] = src[11] * src[13];
	tmp[4] = src[9] * src[14];
	tmp[5] = src[10] * src[13];
	tmp[6] = src[8] * src[15];
	tmp[7] = src[11] * src[12];
	tmp[8] = src[8] * src[14];
	tmp[9] = src[10] * src[12];
	tmp[10] = src[8] * src[13];
	tmp[11] = src[9] * src[12];
	// calculate first 8 elements (cofactors)
	dst[0] = tmp[0] * src[5] + tmp[3] * src[6] + tmp[4] * src[7];
	dst[0] -= tmp[1] * src[5] + tmp[2] * src[6] + tmp[5] * src[7];
	dst[1] = tmp[1] * src[4] + tmp[6] * src[6] + tmp[9] * src[7];
	dst[1] -= tmp[0] * src[4] + tmp[7] * src[6] + tmp[8] * src[7];
	dst[2] = tmp[2] * src[4] + tmp[7] * src[5] + tmp[10] * src[7];
	dst[2] -= tmp[3] * src[4] + tmp[6] * src[5] + tmp[11] * src[7];
	dst[3] = tmp[5] * src[4] + tmp[8] * src[5] + tmp[11] * src[6];
	dst[3] -= tmp[4] * src[4] + tmp[9] * src[5] + tmp[10] * src[6];
	dst[4] = tmp[1] * src[1] + tmp[2] * src[2] + tmp[5] * src[3];
	dst[4] -= tmp[0] * src[1] + tmp[3] * src[2] + tmp[4] * src[3];
	dst[5] = tmp[0] * src[0] + tmp[7] * src[2] + tmp[8] * src[3];
	dst[5] -= tmp[1] * src[0] + tmp[6] * src[2] + tmp[9] * src[3];
	dst[6] = tmp[3] * src[0] + tmp[6] * src[1] + tmp[11] * src[3];
	dst[6] -= tmp[2] * src[0] + tmp[7] * src[1] + tmp[10] * src[3];
	dst[7] = tmp[4] * src[0] + tmp[9] * src[1] + tmp[10] * src[2];
	dst[7] -= tmp[5] * src[0] + tmp[8] * src[1] + tmp[11] * src[2];
	// calculate pairs for second 8 elements (cofactors)
	tmp[0] = src[2] * src[7];
	tmp[1] = src[3] * src[6];
	tmp[2] = src[1] * src[7];
	tmp[3] = src[3] * src[5];
	tmp[4] = src[1] * src[6];
	tmp[5] = src[2] * src[5];
	tmp[6] = src[0] * src[7];
	tmp[7] = src[3] * src[4];
	tmp[8] = src[0] * src[6];
	tmp[9] = src[2] * src[4];
	tmp[10] = src[0] * src[5];
	tmp[11] = src[1] * src[4];
	// calculate second 8 elements (cofactors)
	dst[8] = tmp[0] * src[13] + tmp[3] * src[14] + tmp[4] * src[15];
	dst[8] -= tmp[1] * src[13] + tmp[2] * src[14] + tmp[5] * src[15];
	dst[9] = tmp[1] * src[12] + tmp[6] * src[14] + tmp[9] * src[15];
	dst[9] -= tmp[0] * src[12] + tmp[7] * src[14] + tmp[8] * src[15];
	dst[10] = tmp[2] * src[12] + tmp[7] * src[13] + tmp[10] * src[15];
	dst[10] -= tmp[3] * src[12] + tmp[6] * src[13] + tmp[11] * src[15];
	dst[11] = tmp[5] * src[12] + tmp[8] * src[13] + tmp[11] * src[14];
	dst[11] -= tmp[4] * src[12] + tmp[9] * src[13] + tmp[10] * src[14];
	dst[12] = tmp[2] * src[10] + tmp[5] * src[11] + tmp[1] * src[9];
	dst[12] -= tmp[4] * src[11] + tmp[0] * src[9] + tmp[3] * src[10];
	dst[13] = tmp[8] * src[11] + tmp[0] * src[8] + tmp[7] * src[10];
	dst[13] -= tmp[6] * src[10] + tmp[9] * src[11] + tmp[1] * src[8];
	dst[14] = tmp[6] * src[9] + tmp[11] * src[11] + tmp[3] * src[8];
	dst[14] -= tmp[10] * src[11] + tmp[2] * src[8] + tmp[7] * src[9];
	dst[15] = tmp[10] * src[10] + tmp[4] * src[8] + tmp[9] * src[9];
	dst[15] -= tmp[8] * src[9] + tmp[11] * src[10] + tmp[5] * src[8];

	// calculate determinant
	det = src[0] * dst[0] + src[1] * dst[1] + src[2] * dst[2] + src[3] * dst[3];

#line 1793
	iassert( det );

	// calculate matrix inverse
	det = 1.0f / det;
	for ( i = 0; i < (sizeof(src) / sizeof((src)[0])); i++ )
		dst[i] *= det;
}

/*
=============
MatrixTransformVector44
=============
*/
void MatrixTransformVector44( const vec4_t vec, const float mat[4][4], vec4_t out )
{

#line 1814
	iassert( vec != out );

	out[0] = vec[0] * mat[0][0] + vec[1] * mat[1][0] + vec[2] * mat[2][0] + vec[3] * mat[3][0];
	out[1] = vec[0] * mat[0][1] + vec[1] * mat[1][1] + vec[2] * mat[2][1] + vec[3] * mat[3][1];
	out[2] = vec[0] * mat[0][2] + vec[1] * mat[1][2] + vec[2] * mat[2][2] + vec[3] * mat[3][2];
	out[3] = vec[0] * mat[0][3] + vec[1] * mat[1][3] + vec[2] * mat[2][3] + vec[3] * mat[3][3];
}

/*
=============
MatrixTransposeTransformVector
=============
*/
void MatrixTransposeTransformVector( const vec3_t in1, const float in2[3][3], vec3_t out )
{

#line 1831
	iassert( in1 != out );

	out[0] = in1[0] * in2[0][0] + in1[1] * in2[0][1] + in1[2] * in2[0][2];
	out[1] = in1[0] * in2[1][0] + in1[1] * in2[1][1] + in1[2] * in2[1][2];
	out[2] = in1[0] * in2[2][0] + in1[1] * in2[2][1] + in1[2] * in2[2][2];
}

/*
=============
MatrixTransformVector43
=============
*/
void MatrixTransformVector43( const vec3_t in1, const float in2[4][3], vec3_t out )
{

#line 1847
	iassert( in1 != out );

	out[0] = in1[0] * in2[0][0] + in1[1] * in2[1][0] + in1[2] * in2[2][0] + in2[3][0];
	out[1] = in1[0] * in2[0][1] + in1[1] * in2[1][1] + in1[2] * in2[2][1] + in2[3][1];
	out[2] = in1[0] * in2[0][2] + in1[1] * in2[1][2] + in1[2] * in2[2][2] + in2[3][2];
}

/*
=============
MatrixTransposeTransformVector43
=============
*/
void MatrixTransposeTransformVector43( const vec3_t in1, const float in2[4][3], vec3_t out )
{
	vec3_t temp;

#line 1865
	iassert( in1 != out );

	Vec3Sub( in1, in2[3], temp );
	out[0] = temp[0] * in2[0][0] + temp[1] * in2[0][1] + temp[2] * in2[0][2];
	out[1] = temp[0] * in2[1][0] + temp[1] * in2[1][1] + temp[2] * in2[1][2];
	out[2] = temp[0] * in2[2][0] + temp[1] * in2[2][1] + temp[2] * in2[2][2];
}

/*
=============
MatrixTransformVector43Equals
=============
*/

/*
=============
VectorAngleMultiply
=============
*/
void VectorAngleMultiply( vec3_t v, float degrees ) {
	float angle, s, c, x;
	angle = degrees * ( M_PI * 2 / 360 );
	FastSinCos( angle, &s, &c );
	x = c * v[0] - s * v[1];
	v[1] = s * v[0] + c * v[1];
	v[0] = x;
}

/*
=============
QuatInverse
=============
*/
void QuatInverse( const vec4_t in, vec4_t out ) {
	out[0] = -in[0];
	out[1] = -in[1];
	out[2] = -in[2];
	out[3] = in[3];
}

/*
=============
QuatToAxis
=============
*/

void QuatToAxis( const vec4_t quat, vec3_t axis[3] )
{
	float xx, xy, xz, xw;
	float yy, yz, yw;
	float zz, zw;
	float ww;
	float magSqr;
	float scale;
	float scaledX, scaledY;

	xx = quat[0] * quat[0];
	yy = quat[1] * quat[1];
	zz = quat[2] * quat[2];
	ww = quat[3] * quat[3];
	magSqr = xx + yy + zz + ww;

#line 1931
	iassert( magSqr > 0.0f );
	scale = 2.0f / magSqr;
	xx *= scale;
	yy *= scale;
	zz *= scale;
	scaledX = scale * quat[0];
	xy = scaledX * quat[1];
	xz = scaledX * quat[2];
	xw = scaledX * quat[3];
	scaledY = scale * quat[1];
	yz = scaledY * quat[2];
	yw = scaledY * quat[3];
	zw = scale * quat[2] * quat[3];

	axis[0][0] = 1.0f - (yy + zz);
	axis[0][1] = xy + zw;
	axis[0][2] = xz - yw;
	axis[1][0] = xy - zw;
	axis[1][1] = 1.0f - (xx + zz);
	axis[1][2] = yz + xw;
	axis[2][0] = xz + yw;
	axis[2][1] = yz - xw;
	axis[2][2] = 1.0f - (xx + yy);
}

/*
=============
UnitQuatToAxis
=============
*/
void UnitQuatToAxis( const float *quat, float axis[3][3] )
{
	float xx, xy, xz, xw;
	float yy, yz, yw;
	float zz, zw;
	float x2, y2, z2;

#line 1969
	assertMsg( Vec4IsNormalized( quat ), va( "%g %g %g %g", quat[0], quat[1], quat[2], quat[3] ) );
	x2 = quat[0] + quat[0];
	xx = x2 * quat[0];
	xy = x2 * quat[1];
	xz = x2 * quat[2];
	xw = x2 * quat[3];
	y2 = quat[1] + quat[1];
	yy = y2 * quat[1];
	yz = y2 * quat[2];
	yw = y2 * quat[3];
	z2 = quat[2] + quat[2];
	zw = z2 * quat[3];
	zz = z2 * quat[2];

	axis[0][0] = 1.0f - (yy + zz);
	axis[0][1] = xy + zw;
	axis[0][2] = xz - yw;
	axis[1][0] = xy - zw;
	axis[1][1] = 1.0f - (xx + zz);
	axis[1][2] = yz + xw;
	axis[2][0] = xz + yw;
	axis[2][1] = yz - xw;
	axis[2][2] = 1.0f - (xx + yy);
}

/*
=============
UnitQuatToForward
=============
*/

/*
=============
QuatEigenTrace
=============
*/
float QuatEigenTrace( float *q ) {
	float xx, yy, zz, lengthSquared;

	xx = q[0] * q[0];
	yy = q[1] * q[1];
	zz = q[2] * q[2];
	lengthSquared = xx + yy + zz + q[3] * q[3];
	if ( lengthSquared != 0.0f ) {
		lengthSquared = 1.0f / lengthSquared;
		xx *= lengthSquared;
		yy *= lengthSquared;
		zz *= lengthSquared;
		return xx + yy + zz;
	}
	return 0.0f;
}

/*
=============
AngleEigenTrace
=============
*/
float AngleEigenTrace( float degrees ) {
	double s = sin( degrees * ( M_PI / 180.0f ) );

	return (float)( s * s );
}

/*
=============
QuatRatioEigenTrace
=============
*/

/*
=============
RotationToYaw
=============
*/

float Com_NegOneDead( float x ) { return x < -1.0f ? -1.0f : x; }

float RotationToYaw( const vec2_t rot )
{
	float xx;
	float r;
	float zz;
	float y;

	xx = rot[0] * rot[0];
	r = rot[1] * rot[1] + xx;

#line 2058
	iassert( r );

	zz = 2.0f / r;
	y = rot[1] * rot[0] * zz;
	return atan2( y, 1.0f - zz * xx ) * (180.0f / M_PI);
}

/*
=============
PitchToQuat
=============
*/
void PitchToQuat( float degrees, vec4_t q ) {
	degrees = degrees * ( M_PI / 360.0f );
	q[0] = 0.0f;
	q[2] = 0.0f;
	FastSinCos( degrees, &q[1], &q[3] );
}

/*
=============
YawToQuat
=============
*/

/*
=============
RollToQuat
=============
*/
void RollToQuat( float degrees, vec4_t q ) {
	degrees = degrees * ( M_PI / 360.0f );
	q[1] = 0.0f;
	q[2] = 0.0f;
	FastSinCos( degrees, &q[0], &q[3] );
}

/*
=============
AngleAxisToQuat
=============
*/
void AngleAxisToQuat( float angle, const vec3_t axis, vec4_t quat )
{
	float s;

	FastSinCos( angle * (M_PI / 360.0f), &s, &quat[3] );
	quat[0] = s * axis[0];
	quat[1] = s * axis[1];
	quat[2] = s * axis[2];
}

/*
=============
MatrixRotationX
=============
*/

/*
=============
MatrixRotationY
=============
*/
void MatrixRotationY( float mat[3][3], float angle )
{
	float c, s;

	FastSinCos( angle * (M_PI / 180.0f), &s, &c );
	mat[0][0] = c;
	mat[0][1] = 0.0f;
	mat[0][2] = s;
	mat[1][0] = 0.0f;
	mat[1][1] = 1.0f;
	mat[1][2] = 0.0f;
	mat[2][0] = -s;
	mat[2][1] = 0.0f;
	mat[2][2] = c;
}

/*
=============
MatrixRotationZ
=============
*/
void MatrixRotationZ( float mat[3][3], float angle )
{
	float c, s;

	FastSinCos( angle * (M_PI / 180.0f), &s, &c );
	mat[0][0] = c;
	mat[0][1] = -s;
	mat[0][2] = 0.0f;
	mat[1][0] = s;
	mat[1][1] = c;
	mat[1][2] = 0.0f;
	mat[2][0] = 0.0f;
	mat[2][1] = 0.0f;
	mat[2][2] = 1.0f;
}

/*
=============
InfinitePerspectiveMatrix
=============
*/

void InfinitePerspectiveMatrix( float mtx[4][4], float tanHalfFovX, float tanHalfFovY, float zNear )
{

#line 2168
	iassert( mtx );
	iassert( zNear > 0 );
	memset( mtx, 0, sizeof( float[4][4] ) );
	mtx[0][0] = 0.99951171875 / tanHalfFovX;
	mtx[1][1] = 0.99951171875 / tanHalfFovY;
	mtx[2][2] = 0.99951171875f;
	mtx[2][3] = 1.0f;
	mtx[3][2] = -zNear * 0.99951171875;
}

/*
=============
OrthographicMatrix
=============
*/
void OrthographicMatrix( float mtx[4][4], float width, float height, float depth )
{

#line 2188
	iassert( mtx );

#line 2191
	iassert( width != 0 );

#line 2194
	iassert( height != 0 );

#line 2197
	iassert( depth != 0 );

	memset( mtx, 0, sizeof( float[4][4] ) );
	mtx[0][0] = 2.0f / width;
	mtx[1][1] = 2.0f / height;
	mtx[2][2] = 0.5f / depth;
	mtx[3][2] = 0.5f;
	mtx[3][3] = 1.0f;
}

/*
=============
MatrixForViewer
=============
*/
void MatrixForViewer( float mtx[4][4], const vec3_t origin, const vec3_t axis[3] )
{

	iassert( mtx );

#line 2218
	iassert( origin );

#line 2221
	iassert( axis );

	mtx[0][0] = -axis[1][0];
	mtx[1][0] = -axis[1][1];
	mtx[2][0] = -axis[1][2];
	mtx[3][0] = -(origin[0] * mtx[0][0] + origin[1] * mtx[1][0] + origin[2] * mtx[2][0]);
	mtx[0][1] = axis[2][0];
	mtx[1][1] = axis[2][1];
	mtx[2][1] = axis[2][2];
	mtx[3][1] = -(origin[0] * mtx[0][1] + origin[1] * mtx[1][1] + origin[2] * mtx[2][1]);
	mtx[0][2] = axis[0][0];
	mtx[1][2] = axis[0][1];
	mtx[2][2] = axis[0][2];
	mtx[3][2] = -(origin[0] * mtx[0][2] + origin[1] * mtx[1][2] + origin[2] * mtx[2][2]);
	mtx[0][3] = 0.0f;
	mtx[1][3] = 0.0f;
	mtx[2][3] = 0.0f;
	mtx[3][3] = 1.0f;
}

/*
=============
ColorBytes3
=============
*/

/*
=============
ColorBytes4
=============
*/

/*
=============
NormalizeColor
=============
*/
float NormalizeColor( const vec3_t in, vec3_t out ) {
	float max;

	max = in[0];
	if ( in[1] > max ) {
		max = in[1];
	}
	if ( in[2] > max ) {
		max = in[2];
	}
	if ( !max ) {
		Vec3Clear( out );
	} else {
		out[0] = in[0] / max;
		out[1] = in[1] / max;
		out[2] = in[2] / max;
	}
	return max;
}

/*
=============
AngleMod
=============
*/

/*
=============
LerpAngle
=============
*/
float AngleNormalize180( float angle ) {
	float scale = angle * (1.0f / 360.0f);
	return (scale - floorf( scale + 0.5f )) * 360.0f;
}

/*
=============
AngleSubtract
=============
*/
float AngleSubtract( float a1, float a2 ) {
	return AngleNormalize180( a1 - a2 );
}

/*
=============
AnglesSubtract
=============
*/
void AnglesSubtract( const vec3_t v1, const vec3_t v2, vec3_t v3 ) {
	v3[0] = AngleSubtract( v1[0], v2[0] );
	v3[1] = AngleSubtract( v1[1], v2[1] );
	v3[2] = AngleSubtract( v1[2], v2[2] );
}

/*
=============
AngleNormalize360
=============
*/
float AngleNormalize360( float angle ) {
	float scale;
	float res;

	scale = angle * (1.0f / 360.0f);
	res = (scale - floorf( scale )) * 360.0f;
	return I_fsel( res - 360.0f, res - 360.0f, res );
}

/*
=============
AngleNormalize180
=============
*/

/*
=============
AngleNormalize360Accurate
=============
*/

/*
=============
AngleNormalize180Accurate
=============
*/
float AngleNormalize180Accurate( float angle ) {
	if ( angle <= -180.0f ) {
		do {
			angle += 360.0f;
		} while ( angle <= -180.0f );
	} else {
		while ( angle > 180.0f ) {
			angle -= 360.0f;
		}
	}
	return angle;
}

/*
=============
AngleDelta
=============
*/
float AngleDelta( float angle1, float angle2 ) {
	return AngleNormalize180( angle1 - angle2 );
}

/*
=============
RadiusFromBounds
=============
*/
float RadiusFromBoundsSq( const vec3_t mins, const vec3_t maxs );
float RadiusFromBounds( const vec3_t mins, const vec3_t maxs ) {
	return sqrt( RadiusFromBoundsSq( mins, maxs ) );
}

float RadiusFromBoundsSq( const vec3_t mins, const vec3_t maxs ) {
	int i;
	vec3_t corner;
	float a, b;

	for ( i = 0; i < 3; i++ ) {
		a = fabs( mins[i] );
		b = fabs( maxs[i] );
		corner[i] = a > b ? a : b;
	}
	return Vec3LengthSq( corner );
}

/*
=============
RadiusFromBounds2D
=============
*/
float RadiusFromBounds2DSq( const vec2_t mins, const vec2_t maxs );

float RadiusFromBounds2DSq( const vec2_t mins, const vec2_t maxs )
{
	int i;
	vec2_t corner;
	float a, b;

	for ( i = 0; i < 2; i++ )
	{
		a = fabs( mins[i] );
		b = fabs( maxs[i] );
		corner[i] = a > b ? a : b;
	}
	return Vec2LengthSq( corner );
}

/*
=============
ExtendBounds
=============
*/
void ExtendBounds( vec3_t mins, vec3_t maxs, const vec3_t offset )
{
	if ( offset[0] > 0.0f )
		maxs[0] += offset[0];
	else
		mins[0] += offset[0];
	if ( offset[1] > 0.0f )
		maxs[1] += offset[1];
	else
		mins[1] += offset[1];
	if ( offset[2] > 0.0f )
		maxs[2] += offset[2];
	else
		mins[2] += offset[2];
}

/*
=============
ExpandBoundsToWidth
=============
*/

#ifndef CONVERTER_TARGET_XENON
void ExpandBoundsToWidth( vec3_t mins, vec3_t maxs )
{
	vec3_t size;
	float width;
	float diff;

#line 2452
	iassert( maxs[0] >= mins[0] );

#line 2455
	iassert( maxs[1] >= mins[1] );

#line 2458
	iassert( maxs[2] >= mins[2] );

	Vec3Sub( maxs, mins, size );
	width = I_fmax( size[0], size[1] );
	if ( width > size[2] )
	{
		diff = (width - size[2]) * 0.5f;
		mins[2] -= diff;
		maxs[2] += diff;
	}
}
#endif

/*
=============
ShrinkBoundsToHeight
=============
*/
void ShrinkBoundsToHeight( vec3_t mins, vec3_t maxs )
{
	vec3_t size;
	float diff;

#line 2482
	vassert( maxs[0] >= mins[0], "%g, %g", maxs[0], mins[0] );

	vassert( maxs[1] >= mins[1], "%g, %g", maxs[1], mins[1] );

	vassert( maxs[2] >= mins[2], "%g, %g", maxs[2], mins[2] );
	Vec3Sub( maxs, mins, size );
	if ( size[0] > size[2] )
	{
		diff = (size[0] - size[2]) * 0.5f;
		mins[0] += diff;
		maxs[0] -= diff;
	}
	if ( size[1] > size[2] )
	{
		diff = (size[1] - size[2]) * 0.5f;
		mins[1] += diff;
		maxs[1] -= diff;
	}
}

/*
=============
ClearBounds
=============
*/
void ClearBounds( vec3_t mins, vec3_t maxs )
{
	mins[0] = 131072.0f;
	mins[1] = 131072.0f;
	mins[2] = 131072.0f;
	maxs[0] = -131072.0f;
	maxs[1] = -131072.0f;
	maxs[2] = -131072.0f;
}

/*
=============
ClearBounds2D
=============
*/

void ClearBounds2D( vec2_t mins, vec2_t maxs )
{
	mins[0] = 131072.0f;
	mins[1] = 131072.0f;
	maxs[0] = -131072.0f;
	maxs[1] = -131072.0f;
}

/*
=============
AddPointToBounds
=============
*/
void AddPointToBounds( const vec3_t v, vec3_t mins, vec3_t maxs ) {
	if ( v[0] < mins[0] ) {
		mins[0] = v[0];
	}
	if ( v[0] > maxs[0] ) {
		maxs[0] = v[0];
	}
	if ( v[1] < mins[1] ) {
		mins[1] = v[1];
	}
	if ( v[1] > maxs[1] ) {
		maxs[1] = v[1];
	}
	if ( v[2] < mins[2] ) {
		mins[2] = v[2];
	}
	if ( v[2] > maxs[2] ) {
		maxs[2] = v[2];
	}
}

/*
=============
AddPointToBounds2D
=============
*/
void AddPointToBounds2D( const vec2_t v, vec2_t mins, vec2_t maxs )
{
	if ( v[0] < mins[0] )
		mins[0] = v[0];
	if ( v[0] > maxs[0] )
		maxs[0] = v[0];
	if ( v[1] < mins[1] )
		mins[1] = v[1];
	if ( v[1] > maxs[1] )
		maxs[1] = v[1];
}

/*
=============
PointInBounds
=============
*/
int PointInBounds( const vec3_t v, const vec3_t mins, const vec3_t maxs )
{

#line 2583
	iassert( v );

#line 2586
	iassert( mins );

#line 2589
	iassert( maxs );

	if ( v[0] < mins[0] || v[0] > maxs[0] )
		return 0;
	if ( v[1] < mins[1] || v[1] > maxs[1] )
		return 0;
	if ( v[2] < mins[2] || v[2] > maxs[2] )
		return 0;
	return 1;
}

/*
=============
PointInBounds2D
=============
*/
int PointInBounds2D( const vec2_t v, const vec2_t mins, const vec2_t maxs )
{

	iassert( v );

#line 2611
	iassert( mins );

#line 2614
	iassert( maxs );

	if ( v[0] < mins[0] || v[0] > maxs[0] )
		return 0;
	if ( v[1] < mins[1] || v[1] > maxs[1] )
		return 0;
	return 1;
}

/*
=============
BoundsOverlap
=============
*/
int BoundsOverlap( const vec3_t mins0, const vec3_t maxs0, const vec3_t mins1, const vec3_t maxs1 )
{
	if ( mins0[0] > maxs1[0] || mins1[0] > maxs0[0] )
		return 0;
	if ( mins0[1] > maxs1[1] || mins1[1] > maxs0[1] )
		return 0;
	if ( mins0[2] > maxs1[2] || mins1[2] > maxs0[2] )
		return 0;
	return 1;
}

/*
=============
BoundsOverlap2D
=============
*/
int BoundsOverlap2D( const vec2_t mins0, const vec2_t maxs0, const vec2_t mins1, const vec2_t maxs1 )
{
	if ( mins0[0] > maxs1[0] || mins1[0] > maxs0[0] )
		return 0;
	if ( mins0[1] > maxs1[1] || mins1[1] > maxs0[1] )
		return 0;
	return 1;
}

/*
=============
BoundsOverlapEpsilon
=============
*/
int BoundsOverlapEpsilon( const vec3_t mins0, const vec3_t maxs0, const vec3_t mins1, const vec3_t maxs1, float epsilon )
{
	if ( mins0[0] > maxs1[0] + epsilon || mins1[0] > maxs0[0] + epsilon )
		return 0;
	if ( mins0[1] > maxs1[1] + epsilon || mins1[1] > maxs0[1] + epsilon )
		return 0;
	if ( mins0[2] > maxs1[2] + epsilon || mins1[2] > maxs0[2] + epsilon )
		return 0;
	return 1;
}

/*
=============
BoundsOverlapEpsilon2D
=============
*/
int BoundsOverlapEpsilon2D( const vec2_t mins0, const vec2_t maxs0, const vec2_t mins1, const vec2_t maxs1, float epsilon )
{
	if ( mins0[0] > maxs1[0] + epsilon || mins1[0] > maxs0[0] + epsilon )
		return 0;
	if ( mins0[1] > maxs1[1] + epsilon || mins1[1] > maxs0[1] + epsilon )
		return 0;
	return 1;
}

/*
=============
ExpandBounds
=============
*/
void ExpandBounds( const vec3_t mins, const vec3_t maxs, vec3_t outMins, vec3_t outMaxs ) {
	int i;

	for ( i = 0; i < 3; i++ ) {
		if ( outMins[i] > mins[i] ) {
			outMins[i] = mins[i];
		}
		if ( outMaxs[i] < maxs[i] ) {
			outMaxs[i] = maxs[i];
		}
	}
}

/*
=============
ExpandBounds2D
=============
*/
void ExpandBounds2D( const vec2_t mins, const vec2_t maxs, vec2_t outMins, vec2_t outMaxs )
{
	if ( outMins[0] > mins[0] )
		outMins[0] = mins[0];
	if ( outMaxs[0] < maxs[0] )
		outMaxs[0] = maxs[0];
	if ( outMins[1] > mins[1] )
		outMins[1] = mins[1];
	if ( outMaxs[1] < maxs[1] )
		outMaxs[1] = maxs[1];
}

/*
=============
GetRotatedBounds
=============
*/
void GetRotatedBounds( const vec3_t baseBounds[2], const vec3_t origin, const vec3_t axis[3], vec3_t rotatedBounds[2] )
{
	int axisIndex, j;
	int offset;

	for ( axisIndex = 0; axisIndex < 3; axisIndex++ )
	{
		rotatedBounds[0][axisIndex] = origin[axisIndex];
		rotatedBounds[1][axisIndex] = origin[axisIndex];
		for ( j = 0; j < 3; j++ )
		{
			offset = *(int *)&axis[j][axisIndex] < 0 ? sizeof( vec3_t ) : 0;
			rotatedBounds[0][axisIndex] += ( (const float *)( (const char *)baseBounds + offset ) )[j] * axis[j][axisIndex];
			rotatedBounds[1][axisIndex] += ( (const float *)( (const char *)baseBounds[1] - offset ) )[j] * axis[j][axisIndex];
		}
	}
}

/*
=============
ExpandRotatedBounds
=============
*/
void ExpandRotatedBounds( const vec3_t bounds[2], const vec3_t origin, const vec3_t axis[3], vec3_t outBounds[2] )
{
	vec3_t rotated[2];

	GetRotatedBounds( bounds, origin, axis, rotated );
	ExpandBounds( rotated[0], rotated[1], outBounds[0], outBounds[1] );
}

/*
=============
AxisClear
=============
*/
float BoundsVolume(const float *mins, const float *maxs)
{
	return (maxs[0] - mins[0]) * (maxs[1] - mins[1]) * (maxs[2] - mins[2]);
}

void AxisClear( vec3_t axis[3] ) {
	axis[0][0] = 1;
	axis[0][1] = 0;
	axis[0][2] = 0;
	axis[1][0] = 0;
	axis[1][1] = 1;
	axis[1][2] = 0;
	axis[2][0] = 0;
	axis[2][1] = 0;
	axis[2][2] = 1;
}

/* Dead-code reconstruction (not original source): MatrixCopy.
   The 3x3 matrix copy shared with the axis-copy interface. Every caller uses
   the inline expansion, so this standalone copy is unreferenced.
 */
void MatrixCopy( const vec3_t in[3], vec3_t out[3] ) {
	Vec3Copy( in[0], out[0] );
	Vec3Copy( in[1], out[1] );
	Vec3Copy( in[2], out[2] );
}

/*
=============
AxisCopy
=============
*/
void AxisCopy( const vec3_t in[3], vec3_t out[3] ) {
	MatrixCopy(in, out);
}

/*
=============
AxisTranspose
=============
*/

void AxisTranspose( const vec3_t in[3], vec3_t out[3] )
{

#line 2807
	iassert( in != out );

	out[0][0] = in[0][0];
	out[0][1] = in[1][0];
	out[0][2] = in[2][0];
	out[1][0] = in[0][1];
	out[1][1] = in[1][1];
	out[1][2] = in[2][1];
	out[2][0] = in[0][2];
	out[2][1] = in[1][2];
	out[2][2] = in[2][2];
}

void AxisTransformVec3(const float axes[3][3], const float vec[3], float out[3])
{
	out[0] = axes[0][0] * vec[0] + axes[1][0] * vec[1] + axes[2][0] * vec[2];
	out[1] = axes[0][1] * vec[0] + axes[1][1] * vec[1] + axes[2][1] * vec[2];
	out[2] = axes[0][2] * vec[0] + axes[1][2] * vec[1] + axes[2][2] * vec[2];
}

/*
=============
AxisTransformVector
=============
*/
void AxisTransformVector( const vec3_t axis[3], float x, float y, float z, vec3_t out )
{
	out[0] = x * axis[0][0] + y * axis[1][0] + z * axis[2][0];
	out[1] = x * axis[0][1] + y * axis[1][1] + z * axis[2][1];
	out[2] = x * axis[0][2] + y * axis[1][2] + z * axis[2][2];
}

/*
=============
YawToAxis
=============
*/
void YawToAxis( float yaw, vec3_t axis[3] ) {
	vec3_t right;

	YawVectors( yaw, axis[0], right );
	axis[2][0] = 0;
	axis[2][1] = 0;
	axis[2][2] = 1;
	axis[1][0] = -right[0]; axis[1][1] = -right[1]; axis[1][2] = -right[2];
}

/*
=============
AxisToAngles
=============
*/
void AxisToAngles( const vec3_t axis[3], vec3_t angles ) {
	vec3_t right;
	float angle, s, c, t, roll;

	// first get the pitch and yaw from the forward vector
	vectoangles( axis[0], angles );

	// now get the roll from the right vector, reverse-rotated by yaw then pitch
	Vec3Copy( axis[1], right );

	angle = COM_DEG2RAD( -angles[1] );
	FastSinCos( angle, &s, &c );
	t        = c * right[0] - s * right[1];
	right[1] = c * right[1] + s * right[0];

	angle = COM_DEG2RAD( -angles[0] );
	FastSinCos( angle, &s, &c );
	right[0] = t * c + s * right[2];
	right[2] = c * right[2] - t * s;

	roll = vectosignedpitch( right );
	if ( right[1] < 0.0f ) {
		angles[2] = ( roll < 0.0f ? 180.0f : -180.0f ) + roll;
	} else {
		angles[2] = -roll;
	}
}

/*
=============
AxisToSignedAngles
=============
*/
void AxisToSignedAngles( const vec3_t axis[3], vec3_t angles ) {
	vec3_t right;
	float angle, s, c, t, roll;

	// first get the pitch and yaw from the forward vector
	vectosignedangles( axis[0], angles );

	// now get the roll from the right vector, reverse-rotated by yaw then pitch
	Vec3Copy( axis[1], right );

	angle = COM_DEG2RAD( -angles[1] );
	FastSinCos( angle, &s, &c );
	t        = c * right[0] - s * right[1];
	right[1] = c * right[1] + s * right[0];

	angle = COM_DEG2RAD( -angles[0] );
	FastSinCos( angle, &s, &c );
	right[0] = t * c + s * right[2];
	right[2] = c * right[2] - t * s;

	roll = vectosignedpitch( right );
	if ( right[1] < 0.0f ) {
		angles[2] = ( roll < 0.0f ? 180.0f : -180.0f ) + roll;
	} else {
		angles[2] = -roll;
	}
}

/*
=============
IntersectPlanes
=============
*/
int IntersectPlanes( const float *plane[3], vec3_t xyz )
{
	double t0, t1, t2;
	double determinant;

	t0 = plane[0][0] * (plane[1][1] * plane[2][2] - plane[1][2] * plane[2][1]);
	t1 = plane[1][0] * (plane[2][1] * plane[0][2] - plane[2][2] * plane[0][1]);
	t2 = plane[2][0] * (plane[0][1] * plane[1][2] - plane[0][2] * plane[1][1]);
	determinant = t2 + t1 + t0;
	if ( fabs( determinant ) < 0.001f )
		return 0;
	determinant = 1.0 / determinant;
	t0 = plane[0][3] * (plane[1][1] * plane[2][2] - plane[1][2] * plane[2][1]);
	t1 = plane[1][3] * (plane[2][1] * plane[0][2] - plane[2][2] * plane[0][1]);
	t2 = plane[2][3] * (plane[0][1] * plane[1][2] - plane[0][2] * plane[1][1]);
	xyz[0] = (t2 + t1 + t0) * determinant;
	t0 = plane[0][3] * (plane[1][2] * plane[2][0] - plane[1][0] * plane[2][2]);
	t1 = plane[1][3] * (plane[2][2] * plane[0][0] - plane[2][0] * plane[0][2]);
	t2 = plane[2][3] * (plane[0][2] * plane[1][0] - plane[0][0] * plane[1][2]);
	xyz[1] = (t2 + t1 + t0) * determinant;
	t0 = plane[0][3] * (plane[1][0] * plane[2][1] - plane[1][1] * plane[2][0]);
	t1 = plane[1][3] * (plane[2][0] * plane[0][1] - plane[2][1] * plane[0][0]);
	t2 = plane[2][3] * (plane[0][0] * plane[1][1] - plane[0][1] * plane[1][0]);
	xyz[2] = (t2 + t1 + t0) * determinant;
	return 1;
}

/*
=============
SnapPointToIntersectingPlanes
=============
*/
void SnapPointToIntersectingPlanes( const float *planes[3], vec3_t xyz, float snapGrid, float snapEpsilon )
{
	int axis;
	int planeIndex;
	vec3_t snapped;
	float baseError;
	float snapError;
	float maxBaseError;
	float maxSnapError;
	float rounded;

	for ( axis = 0; axis < 3; axis++ )
	{
		rounded = ftol( xyz[axis] / snapGrid ) * snapGrid;
		if ( I_fabs( rounded - xyz[axis] ) < snapEpsilon )
			snapped[axis] = rounded;
		else
			snapped[axis] = xyz[axis];
	}

	if ( snapped[0] == xyz[0] && snapped[1] == xyz[1] && snapped[2] == xyz[2] )
		return;

	maxSnapError = 0.0f;
	maxBaseError = snapEpsilon;
	for ( planeIndex = 0; planeIndex < 3; planeIndex++ )
	{
		snapError = I_fabs( Vec3Dot( planes[planeIndex], snapped ) - planes[planeIndex][3] );
		if ( maxSnapError < snapError )
			maxSnapError = snapError;
		baseError = I_fabs( Vec3Dot( planes[planeIndex], snapped ) - planes[planeIndex][3] );
		if ( maxBaseError < baseError )
			maxBaseError = baseError;
	}

	if ( maxSnapError < maxBaseError )
		Vec3Copy( snapped, xyz );
}

/*
=============
SnapPointToPlanes
=============
*/

/*
=============
WindingContainsCoplanarPoint
=============
*/
#ifndef CONVERTER_TARGET_XENON
int WindingContainsCoplanarPoint( const vec3_t *points, int pointCount, const vec3_t normal, const vec3_t pt )
{
	int xCoord, yCoord;
	int pointIndex;
	int prevIndex;
	vec2_t edge;
	vec2_t delta;
	float dot;

	Vec3ProjectionCoords( normal, &xCoord, &yCoord );
	prevIndex = pointCount - 1;
	for ( pointIndex = 0; pointIndex < pointCount; pointIndex++ )
	{
		edge[0] = points[pointIndex][yCoord] - points[prevIndex][yCoord];
		edge[1] = points[prevIndex][xCoord] - points[pointIndex][xCoord];
		delta[0] = pt[xCoord] - points[prevIndex][xCoord];
		delta[1] = pt[yCoord] - points[prevIndex][yCoord];
		dot = Vec2Dot( delta, edge );
		if ( dot < 0.0f )
			return 0;
		prevIndex = pointIndex;
	}
	return 1;
}
#endif

/*
=============
PlaneFromPoints
=============
*/
qboolean PlaneFromPoints( vec4_t plane, const vec3_t a, const vec3_t b, const vec3_t c )
{
	vec3_t d1, d2;
	float lenSq;
	float len;

	Vec3Sub( b, a, d1 );
	Vec3Sub( c, a, d2 );
	Vec3Cross( d2, d1, plane );
	lenSq = Vec3LengthSq( plane );
	if ( lenSq < 2.0f )
	{
		if ( lenSq == 0.0f )
			return qfalse;
		if ( lenSq <= Vec3LengthSq( d1 ) * Vec3LengthSq( d2 ) * (0.001f * 0.001f) )
		{
			Vec3Sub( c, b, d1 );
			Vec3Sub( a, b, d2 );
			Vec3Cross( d2, d1, plane );
			if ( lenSq <= Vec3LengthSq( d1 ) * Vec3LengthSq( d2 ) * (0.001f * 0.001f) )
				return qfalse;
		}
	}
	len = I_sqrt( lenSq );
	plane[0] /= len;
	plane[1] /= len;
	plane[2] /= len;
	plane[3] = Vec3Dot( a, plane );
	return qtrue;
}

/*
=============
ProjectPointOnPlane
=============
*/

void ProjectPointOnPlane( const vec3_t p, const vec3_t normal, vec3_t dst )
{

#line 3084
	assertMsg( Vec3IsNormalized( normal ), va( "(%g %g %g) len %g", normal[0], normal[1], normal[2], Vec3Length( normal ) ) );
	Vec3Mad( p, -Vec3Dot( normal, p ), normal, dst );
}

/*
=============
SetPlaneSignbits
=============
*/

int BoxOnPlaneSide( vec3_t emins, vec3_t emaxs, struct cplane_s *p )
{
	float dist1, dist2;
	int sides;

	switch ( p->signbits )
	{
	case 0:
		dist1 = p->normal[0] * emaxs[0] + p->normal[1] * emaxs[1] + p->normal[2] * emaxs[2];
		dist2 = p->normal[0] * emins[0] + p->normal[1] * emins[1] + p->normal[2] * emins[2];
		break;
	case 1:
		dist1 = p->normal[0] * emins[0] + p->normal[1] * emaxs[1] + p->normal[2] * emaxs[2];
		dist2 = p->normal[0] * emaxs[0] + p->normal[1] * emins[1] + p->normal[2] * emins[2];
		break;
	case 2:
		dist1 = p->normal[0] * emaxs[0] + p->normal[1] * emins[1] + p->normal[2] * emaxs[2];
		dist2 = p->normal[0] * emins[0] + p->normal[1] * emaxs[1] + p->normal[2] * emins[2];
		break;
	case 3:
		dist1 = p->normal[0] * emins[0] + p->normal[1] * emins[1] + p->normal[2] * emaxs[2];
		dist2 = p->normal[0] * emaxs[0] + p->normal[1] * emaxs[1] + p->normal[2] * emins[2];
		break;
	case 4:
		dist1 = p->normal[0] * emaxs[0] + p->normal[1] * emaxs[1] + p->normal[2] * emins[2];
		dist2 = p->normal[0] * emins[0] + p->normal[1] * emins[1] + p->normal[2] * emaxs[2];
		break;
	case 5:
		dist1 = p->normal[0] * emins[0] + p->normal[1] * emaxs[1] + p->normal[2] * emins[2];
		dist2 = p->normal[0] * emaxs[0] + p->normal[1] * emins[1] + p->normal[2] * emaxs[2];
		break;
	case 6:
		dist1 = p->normal[0] * emaxs[0] + p->normal[1] * emins[1] + p->normal[2] * emins[2];
		dist2 = p->normal[0] * emins[0] + p->normal[1] * emaxs[1] + p->normal[2] * emaxs[2];
		break;
	case 7:
		dist1 = p->normal[0] * emins[0] + p->normal[1] * emins[1] + p->normal[2] * emins[2];
		dist2 = p->normal[0] * emaxs[0] + p->normal[1] * emaxs[1] + p->normal[2] * emaxs[2];
		break;
	default:
		dist1 = dist2 = 0.0f;
#line 3136
		assertMsg( 0, "BoxOnPlaneSide: invalid signbits for plane" );
		break;
	}

	sides = 0;
	if ( dist1 >= p->dist )
		sides = 1;
	if ( dist2 < p->dist )
		sides |= 2;
	return sides;
}

/*
=============
IsPosInsideArc
=============
*/
int IsPosInsideArc( const vec3_t pos, float posRadius, const vec3_t arcOrigin, float arcRadius, float arcAngle0, float arcAngle1, float arcHalfHeight )
{
	vec3_t delta;
	float dist;
	float deltaRadius;
	float yaw;
	float angle;

#line 3162
	iassert( pos );
	iassert( arcOrigin );
	Vec3Sub( pos, arcOrigin, delta );
	dist = Vec2Normalize( delta );
	deltaRadius = dist - posRadius;
	if ( deltaRadius * deltaRadius > arcRadius * arcRadius )
		return 0;
	if ( pos[2] < arcOrigin[2] - arcHalfHeight || pos[2] > arcOrigin[2] + arcHalfHeight )
		return 0;
	yaw = vectoyaw( delta );
	angle = AngleNormalize360( yaw );
	if ( arcAngle0 < arcAngle1 )
		return angle < arcAngle1 && angle > arcAngle0;
	return angle < arcAngle1 || angle > arcAngle0;
}

/*
=============
BoxDistSqrdExceeds
=============
*/

/*
=============
Q_rint
=============
*/
vec_t Q_rint (vec_t in)
{
	return floor (in + 0.5f);
}

/*
=============
ColorNormalize
=============
*/

/*
=============
VectorRotateAngles
=============
*/
void VectorRotateAngles( const vec3_t in, const vec3_t angles, vec3_t out ) {
	vec3_t v, r;
	int pair[3][2];
	double s, c;
	int i;

	Vec3Copy( in, v );
	Vec3Copy( v, r );
	pair[0][0] = 1; pair[0][1] = 2;
	pair[1][0] = 2; pair[1][1] = 0;
	pair[2][0] = 0; pair[2][1] = 1;

	for ( i = 0 ; i < 3 ; i++ ) {
		if ( angles[i] != 0.0f ) {
			FastSinCosDouble( (angles[i] * M_PI / 180.0), &s, &c );

			r[pair[i][0]] = v[pair[i][0]] * c - v[pair[i][1]] * s;
			r[pair[i][1]] = v[pair[i][1]] * c + v[pair[i][0]] * s;
		}
		Vec3Copy( r, v );
	}

	Vec3Copy( r, out );
}

#ifdef CONVERTER_TARGET_XENON
void VectorRotateAnglesAroundPoint( const vec3_t point, const vec3_t angles,
							   const vec3_t pivot, vec3_t out ) {
	vec3_t rel, res;

	Vec3Sub( point, pivot, rel );
	VectorRotateAngles( rel, angles, res );
	Vec3Add( res, pivot, out );
}
#endif

/*
=============
VectorPolar
=============
*/
void VectorPolar( vec3_t out, float radius, float angle ) {
	float s1, c1, s2, c2;
	FastSinCos( angle, &s1, &c1 );
	FastSinCos( angle, &s2, &c2 );
	out[0] = c2 * c1 * radius;
	out[1] = c2 * s1 * radius;
	out[2] = s2 * radius;
}

/*
=============
PitchForYawOnNormal
=============
*/

/*
=============
Rand_Init
=============
*/
float Com_AtanDead( float x ) { holdrand++; return (float)atan( (double)x ); }

void Rand_Init( int seed ) {
	com_randSeed = seed;
}

/*
=============
flrand
=============
*/
float flrand( float lo, float hi ) {
	float value;

	com_randSeed = 214013 * com_randSeed + 2531011;
	value = (unsigned)com_randSeed >> 17;
	value = ( hi - lo ) * value / 32768.0f + lo;
	return value;
}

/*
=============
irand
=============
*/
int irand( int lo, int hi ) {
	com_randSeed = 214013 * com_randSeed + 2531011;
	return ( (__int64)( (unsigned)com_randSeed >> 17 ) * ( hi - lo ) >> 15 ) + lo;
}

/*
=============
MatrixTransformVectorQuatTrans
=============
*/

/*
=============
ConvertMatToQuat
=============
*/

/*
=============
SinCosDeg
=============
*/
void SinCosDeg( float angle, float *s, float *c )
{
#line 3319
	iassert( s );
	iassert( c );
	if ( angle < 0.0f )
		angle += 360.0f;
	if ( angle == 0.0f )
	{
		*c = 1.0f;
		*s = 0.0f;
	}
	else if ( angle == 90.0f )
	{
		*c = 0.0f;
		*s = 1.0f;
	}
	else if ( angle == 180.0f )
	{
		*c = -1.0f;
		*s = 0.0f;
	}
	else if ( angle == 270.0f )
	{
		*c = 0.0f;
		*s = -1.0f;
	}
	else
	{
		FastSinCos( angle * (M_PI / 180.0f), s, c );
	}
}

/*
=============
FudgeFloat
=============
*/
float FudgeFloat( float value, int fudge, int bits )
{
	int mask;
	int low;

	mask = 1 << bits;
	low = *(int *)&value & (mask - 1);
	if ( low <= fudge )
		*(int *)&value -= low;
	else if ( mask - low <= fudge )
		*(int *)&value += mask - low;
	return value;
}

/*
=============
SnapFloat
=============
*/
float SnapFloat( float value, float granularity, float epsilon )
{
	float snapped;
	float error;

#line 3379
	com_assertWithFloat( granularity > 0, granularity );
	com_assertWithFloat( epsilon > 0, epsilon );
	assertMsg( epsilon < 0.5f / granularity, va( "%g, %g", epsilon, granularity ) );
	value = FudgeFloat( value, 4, 12 );
	snapped = ftol( value * granularity ) / granularity;
	error = I_fabs( snapped - value );
	if ( error <= epsilon )
		return snapped;
	return value;
}

/*
=============
LinearTrackAngle
=============
*/
float LinearTrackAngle( float tgt, float cur, float rate, float deltaTime )
{
	float angle;

	while ( tgt - cur > 180.0f )
		tgt -= 360.0f;
	while ( tgt - cur < -180.0f )
		tgt += 360.0f;
	angle = LinearTrack( tgt, cur, rate, deltaTime ) * (1.0f / 360.0f);
	return (angle - floorf( angle + 0.5f )) * 360.0f;
}

/*
=============
DiffTrackAngle
=============
*/
float DiffTrackAngle( float tgt, float cur, float rate, float deltaTime )
{
	float angle;

	while ( tgt - cur > 180.0f )
		tgt -= 360.0f;
	while ( tgt - cur < -180.0f )
		tgt += 360.0f;
	angle = DiffTrack( tgt, cur, rate, deltaTime ) * (1.0f / 360.0f);
	return (angle - floorf( angle + 0.5f )) * 360.0f;
}

/*
=============
DistanceFromConeToPoint
=============
*/

void Vec3Basis_LeftHanded(const vec3_t forward, vec3_t right, vec3_t up)
{
	PerpendicularVector(forward, up);
	Vec3Cross(forward, up, right);
}

void Vec3Basis_RightHanded(const vec3_t forward, vec3_t left, vec3_t up)
{
	PerpendicularVector(forward, up);
	Vec3Cross(up, forward, left);
}

float PointToLineDistSq2D( const vec2_t point, const vec2_t start, const vec2_t end )
{
	vec2_t dir, pVec, proj;
	float dot;
	float segDot;

	Vec2Sub( end, start, dir );
	Vec2Sub( point, start, pVec );
	dot = Vec2Dot( pVec, dir );
	segDot = Vec2LengthSq( dir );

#line 3456
	iassert( segDot );
	segDot = -(dot / segDot);
	Vec2Mad( pVec, segDot, dir, proj );
	return Vec2LengthSq( proj );
}

#ifndef CONVERTER_TARGET_XENON
float PointToLineDistSqUsingDir(const vec3_t pt, const vec3_t start, const vec3_t dir)
{
	vec3_t delta;
	float dot;

	iassert( Vec3IsNormalized( dir ) );
	Vec3Sub(pt, start, delta);
	dot = -Vec3Dot(delta, dir);
	Vec3Mad(delta, dot, dir, delta);
	return Vec3LengthSq(delta);
}
#endif

#ifndef CONVERTER_TARGET_XENON
void ClosestApproachOfTwoLines(const vec3_t p1, const vec3_t dir1, const vec3_t p2, const vec3_t dir2, float *s, float *t)
{
	vec3_t delta;
	float dir1LenSq, dir2LenSq, negDirDot, deltaDot1, deltaDot2, det, invDet, detEpsilon;
	Vec3Sub(p1, p2, delta);
	dir1LenSq = Vec3LengthSq(dir1);
	dir2LenSq = Vec3LengthSq(dir2);
	negDirDot = -Vec3Dot(dir1, dir2);
	deltaDot1 = Vec3Dot(dir1, delta);
	det = dir1LenSq * dir2LenSq - negDirDot * negDirDot;
	detEpsilon = 0.0001f * I_fabs(dir1LenSq * dir2LenSq);
	if (det * det > detEpsilon)
	{
		deltaDot2 = -Vec3Dot(dir2, delta);
		invDet = 1.0f / det;
		*s = (negDirDot * deltaDot2 - dir2LenSq * deltaDot1) * invDet;
		*t = (negDirDot * deltaDot1 - dir1LenSq * deltaDot2) * invDet;
	}
	else
	{

#line 3501
		iassert( dir1LenSq > 0.00001f );
		*s = -deltaDot1 / dir1LenSq;
		*t = 0.0f;
	}
}
#endif

bool CullBoxFromSphere( const vec3_t sphereOrg, float radius, const vec3_t boxCenter, const vec3_t boxHalfSize )
{
	vec3_t distance;
	int axis;
	for ( axis = 0; axis < 3; ++axis )
		distance[axis] = I_fmax( I_fabs( sphereOrg[axis] - boxCenter[axis] ) - boxHalfSize[axis], 0.0f );
	return Vec3LengthSq( distance ) > radius * radius;
}

int ProjectedWindingContainsCoplanarPointEpsilon( const vec3_t *verts, int vertCount, int x, int y, const vec3_t point, float epsilon )
{
	int vertIndex;
	int vertIndexPrev;
	vec2_t edgeNormal;
	vec2_t pointDelta;
	float projectionDist;

	vertIndexPrev = vertCount - 1;
	for ( vertIndex = 0; vertIndex < vertCount; ++vertIndex )
	{
		edgeNormal[0] = verts[vertIndex][y] - verts[vertIndexPrev][y];
		edgeNormal[1] = verts[vertIndexPrev][x] - verts[vertIndex][x];
		pointDelta[0] = point[x] - verts[vertIndexPrev][x];
		pointDelta[1] = point[y] - verts[vertIndexPrev][y];
		projectionDist = Vec2Dot( pointDelta, edgeNormal );
		if ( projectionDist < 0.0f && projectionDist * projectionDist > Vec2LengthSq( edgeNormal ) * epsilon )
			return 0;
		vertIndexPrev = vertIndex;
	}
	return 1;
}

/*
=============
UnitQuatToAngles
=============
*/

/*
=============
ProjectedWindingSegmentFractionToEdge
=============
*/
#ifdef CONVERTER_TARGET_XENON
int ProjectedWindingSegmentFractionToEdge( const float (*verts)[3], int vertCount, int axisX, int axisY, const float *start, const float *end, float *outFrac )
{
	int vertIndex;
	int vertIndexPrev;
	float edgeNormal[2];
	float delta0[2];
	float delta1[2];
	float d0, d1;
	float bestFraction;
	int hit;
#endif

#ifdef CONVERTER_TARGET_XENON
	bestFraction = 3.402823466e+38F;
	hit = 0;
	vertIndexPrev = vertCount - 1;
	for ( vertIndex = 0; vertIndex < vertCount; vertIndexPrev = vertIndex++ )
	{
		edgeNormal[0] = verts[vertIndex][axisY] - verts[vertIndexPrev][axisY];
		edgeNormal[1] = verts[vertIndexPrev][axisX] - verts[vertIndex][axisX];
		delta0[0] = start[axisX] - verts[vertIndexPrev][axisX];
		delta0[1] = start[axisY] - verts[vertIndexPrev][axisY];
		d0 = Vec2Dot( delta0, edgeNormal );
		if ( d0 < 0.0f )
		{
			delta1[0] = end[axisX] - verts[vertIndexPrev][axisX];
			delta1[1] = end[axisY] - verts[vertIndexPrev][axisY];
			d1 = Vec2Dot( delta1, edgeNormal );
			if ( !(d1 < 0.0f) )
			{
				float frac = d1 / (d1 - d0);
				bestFraction = I_fmin( frac, bestFraction );
				hit = 1;
			}
		}
	}
	*outFrac = bestFraction;
	return hit;
}

float DistanceFromConeToPoint(const float coneOrg[3], const float coneDir[3], float cosHalfFov, const float point[3])
{

#line 3603
	iassert(cosHalfFov >= 0.0f);
	vec3_t delta;
	Vec3Sub(point, coneOrg, delta);
	float axial = Vec3Dot(delta, coneDir);
	vec3_t perpendicular;
	Vec3Mad(delta, -axial, coneDir, perpendicular);
	float perpendicularDistance = Vec3Length(perpendicular);
	float sinHalfFovSq = 1.0f - cosHalfFov * cosHalfFov;
	float sinHalfFov = sqrt(sinHalfFovSq);
	if (axial > 0.0f && perpendicularDistance * sinHalfFov < axial * cosHalfFov)
		return Vec3Length(delta);
	float sideDistance = axial * sinHalfFov + perpendicularDistance * cosHalfFov;
	return I_fmax(0.0f, sideDistance);
}
bool IsClearedBounds(const float *mins, const float *maxs)
{
	if ( mins[0] == 131072.0f && mins[1] == 131072.0f && mins[2] == 131072.0f
	    && maxs[0] == -131072.0f && maxs[1] == -131072.0f && maxs[2] == -131072.0f )
		return true;
	return false;
}
float RadiusFromBounds2D( const vec2_t mins, const vec2_t maxs )
{
	return sqrt( RadiusFromBounds2DSq( mins, maxs ) );
}
void RotateAroundDirection( vec3_t axis[3], float yaw ) {
	PerpendicularVector( axis[0], axis[1] );

	if ( yaw ) {
		vec3_t temp;

		Vec3Copy( axis[1], temp );
		RotatePointAroundVector( axis[1], axis[0], temp, yaw );
	}

	Vec3Cross( axis[0], axis[1], axis[2] );
}
#endif
