/*
===========================================================================
Converter file and string utilities.
===========================================================================
*/
#ifndef MATERIAL_UTILS_H
#define MATERIAL_UTILS_H

#include <stdio.h>
#include "../shared/format_limits.h"
#include "../shared/convert_types.h"

class ConvertValue;

void BuildCosinePowerMap( float minGlossiness, byte *pic );
void Com_Printf( int channel, const char *format, ... );
char *FindExtension( char *name );
const char *SkipPath( const char *path );
void CreatePath( const char *path );
char *va( const char *format, ... );
void CopyNormalizedPath( const char *src, char *dest, int destSize );
int StringToEnum( const char *string, const EnumName *names, int count, const char *errorFormat );
void TouchTargetFile( ConvertValue *cv, const char *path );
int LoadRawFile( const char *filename, char **raw );

#endif
