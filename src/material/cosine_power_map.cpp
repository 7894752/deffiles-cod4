/*
===========================================================================
Call of Duty 4 converter tools.

Cosine power lookup table generator.
Dead-code reconstruction (not original source): unreferenced in material.dll
and discarded by the linker; kept because the material converter project
compiles this unit.
===========================================================================
*/
#include <windows.h>
#include <math.h>
#include "../common/round.h"
#define M_PI 3.14159265358979323846f
void BuildCosinePowerMap( float minGlossiness, unsigned char *pic ) {
    float power; double glossiness;
    float value;
    int x, y;
    for ( x = 0; x < 32; x++ ) {
        if ( x == 31 ) {
            power = 30.0f;
        } else {
            glossiness = x * ( 1.0f / 30.0f ) + minGlossiness;
            glossiness = min( 1.0, max( 0.0, glossiness ) );
            power = (float)( log( 0.1f ) / log( cos( ( 180.0 - glossiness * 175.0 ) * ( M_PI / 720.0 ) ) ) );
        }
        for ( y = 0; y < 256; y++ ) {
            value = (float)( pow( (double)( y * ( 1.0f / 255.0f ) ), (double)power ) * 255.0 );
            pic[y * 32 + x] = RoundToInt( value );
        }
    }
}
