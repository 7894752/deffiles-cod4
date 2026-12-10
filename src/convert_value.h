/*
===========================================================================
Call of Duty 4 converter tools.

Asset values, file dependencies and the conversion platform.
===========================================================================
*/

// Converter value tree supplied by the asset manager.
// The asset manager also tracks source assets and debug files for this conversion.

#ifndef CONVERT_VALUE_H
#define CONVERT_VALUE_H

#include <stdio.h>
#include <stdlib.h>
#include "shared/convert_types.h"

class ConvertValue {
public:
	int version;

	virtual const char *GetName() = 0;
	virtual int GetVerbose() = 0;
	virtual const char *GetSourceDirectory() = 0;
	virtual const char *GetTargetDirectory( unsigned index ) = 0;
	virtual const char *GetRelativeTargetDirectory( unsigned index ) = 0;
	virtual const char *GetSourceRootDirectory() = 0;
	virtual const char *GetTargetRootDirectory() = 0;
	virtual const char *GetTargetPlatformRootDirectory() = 0;
	virtual const char *GetTargetSharedRootDirectory() = 0;
	virtual const char *GetNextKey( const char *key ) = 0;
	virtual ConvertValue *GetValue( const char *key ) = 0;
	virtual bool IsPrimType() = 0;
	virtual const char *GetString() = 0;
	virtual int GetInteger() = 0;
	virtual float GetFloat() = 0;
	virtual void AddTargetFile( const char *path ) = 0;
	virtual void AddUnchangedTargetFile( const char *path ) = 0;
	virtual void AddSourceFile( const char *path ) = 0;
	virtual void AddSourceAsset( const char *dir, const char *name, const char *extension ) = 0;
	virtual int GetPrimType() = 0;
	virtual void AddDebugFile( const char *path ) = 0;
	virtual Platform GetPlatform() = 0;
	virtual const char *GetPlatformName() = 0;
};

/*
=============
CheckConvertValueVersion
=============
*/
static inline void CheckConvertValueVersion( ConvertValue *cv ) {
	if ( cv->version != 2 ) {
		printf( "\n************ FATAL ERROR ************\n" );
		printf( "Converter DLL version %i doesn't match converter EXE version %i\n", 2, cv->version );
		printf( "Fix this by updating.\n" );
		printf( "\nPress the <ENTER> key to quit.\n" );
		getchar();
		exit( 1 );
	}
}

extern "C" __declspec( dllexport ) int Convert( ConvertValue *cv );

#endif
