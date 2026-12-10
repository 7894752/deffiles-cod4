/*
===========================================================================
Light definition converter.
===========================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef CONVERTER_TARGET_XENON
#include <windows.h>
#include <d3d9.h>
#include <xgraphics.h>
#endif
#include "light.h"

static char s_outputPath[1024];
/* Dead-code reconstruction (not original source): unreferenced file-scope converter state. */
#ifdef CONVERTER_TARGET_XENON
static int s_lightReserved[2] = { 0, 0 };
#else
static int s_lightUnused = 0;
#endif

/*
=============
CheckConvertValueVersion
=============
*/
void CheckConvertValueVersion( ConvertValue *cv ) {
	if ( cv->version != 2 ) {
		printf( "\n************ FATAL ERROR ************\n" );
		printf( "Converter DLL version %i doesn't match converter EXE version %i\n", 2, cv->version );
		printf( "Fix this by updating.\n" );
		printf( "\nPress the <ENTER> key to quit.\n" );
		getchar();
		exit( 1 );
	}
}

/*
=============
GetValue
=============
*/
static inline ConvertValue *GetValue( ConvertValue *cv, const char *key ) {
	ConvertValue *value;

	value = cv->GetValue( key );
	if ( !value ) {
		throw va( "missing value for key '%s'", key );
	}
	return value;
}

/*
=============
WriteImage
=============
*/
static void WriteImage( FILE *fp, ConvertValue *cv, const char *imageKey ) {
	const char *imageName;
	char name[64];
	char *extension;
	GfxImage *image;

	imageName = GetValue( cv, imageKey )->GetString();
	strcpy( name, SkipPath( imageName ) );
	extension = FindExtension( name );
	if ( *extension ) {
#line 50 ".\\light.cpp"
		assert( extension[-1] == '.' );
		extension[-1] = 0;
	}
	if ( *imageName ) {
		image = Image_Load( cv, imageName, MAPTYPE_2D, true, IMGDEF_NOPICMIP, 1, 1 );
		Image_Save( cv, name, IMG_FORMAT_BITMAP_RGBA, image, TS_FUNCTION );
	}

	fputc( SAMPLER_FILTER_LINEAR | SAMPLER_CLAMP_U | SAMPLER_CLAMP_V, fp );
	fputs( name, fp );
	fputc( 0, fp );
}

static inline void WriteLight( FILE *fp, ConvertValue *cv ) {
	WriteImage( fp, cv, "attenuationMap" );
}

/*
=============
Convert
=============
*/
int Convert( ConvertValue *cv ) {
	FILE *fp;

	CheckConvertValueVersion( cv );
	Image_SetTargetDirectoryIndex( 1 );
	fp = NULL;
	try {
		sprintf( s_outputPath, "%s%s", cv->GetTargetDirectory( 0 ), cv->GetName() );
		cv->AddTargetFile( s_outputPath );
		Image_BeginConversion( cv );
		fp = fopen( s_outputPath, "wb" );
		if ( !fp ) {
			printf( "Cannot open '%s'\n", s_outputPath );
			fflush( stdout );
			Image_EndConversion();
			return 1;
		}
		WriteLight( fp, cv );
		fclose( fp );
		fflush( stdout );
		Image_WriteCacheDependencies( cv );
		Image_EndConversion();
		return 0;
	} catch ( const char *message ) {
		if ( *message ) {
			printf( "\n************ ERROR ************\n" );
			printf( "%s\n\n", message );
		}
	} catch ( Exception &e ) {
		printf( "\n************ ERROR ************\n" );
		printf( "%s\n\n", e.m_msg );
	} catch ( ... ) {
		printf( "\n************ ERROR ************\n" );
		printf( "Unhandled exception\n\n" );
	}
	if ( fp ) {
		fclose( fp );
	}
	fflush( stdout );
	Image_EndConversion();
	return 1;
}
