/*
===========================================================================
Light converter interfaces.
===========================================================================
*/
#ifndef LIGHT_H
#define LIGHT_H

#include "convert_value.h"
#include "../shared/assertive.h"
#include "../shared/utils.h"
#include "image_types.h"

#include "exceptions.h"

struct GfxImage;

char *FindExtension( char *name );
const char *SkipPath( const char *path );
void Image_SetTargetDirectoryIndex( int index );
void Image_BeginConversion( ConvertValue *cv );
void Image_WriteCacheDependencies( ConvertValue *cv );
void Image_EndConversion();
GfxImage *Image_Load( ConvertValue *cv, const char *name, int mapType, bool imageDefFlagsValid, unsigned imageDefFlags, int minMipHeight, int minMipWidth );
void Image_Save( ConvertValue *cv, const char *name, int format, GfxImage *image, unsigned char semantic );

#endif
