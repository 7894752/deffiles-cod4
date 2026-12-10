/* Material template compilation and raw material output. */
#line 1 "C:\\Trees\\cod3\\cod3src\\converters\\material\\compile.cpp"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../material_common/material_properties.h"
#include "../material_common/image_assertive.h"
#include "../material_common/utils.h"
#ifdef MATERIAL_XENON_EXPORTS
#include <math.h>
#include "../material_xenon/universal/com_math.h"
#else
#include "../common/round.h"
#endif
#include "../convert_value.h"
#ifdef MATERIAL_XENON_EXPORTS
#define LIGHT_XENON_D3DFORMAT_H
#include <d3d9.h>
#include <xgraphics.h>
#endif
#include "../material_common/image.h"
#include "../material_common/filebuffer.h"
#include "surface_flags.h"
#include "../material_common/parser/parse_types.h"
#include "../material_common/parser/eval.h"
#include "../material_common/parser/parse_inline.h"

#ifndef MATERIAL_XENON_EXPORTS
#include "../universal/com_math.h"
#endif
unsigned char Material_UsageForName( const char *usageName );
int Material_GetLocale( ConvertValue *cv );
void Material_Compile( FILE *fp, const char *text, ConvertValue *cv );

enum {
	GFXS1_STENCIL_FRONT_ENABLE = 0x40,
	GFXS1_STENCIL_BACK_ENABLE = 0x80
};

#define MAX_MATERIAL_LITERALS		128
#define MAX_MATERIAL_TEXTURES		128
#define MAX_COMPOSITE_CHANNELS		4
#define MAX_ASSET_REFERENCES		4096
#define MAX_ASSET_NAME				64

struct MaterialWater
{
    int M;
    float Lx;
    float Lz;
    float windvel;
    float amplitude;
    float winddir[2];
    GfxImage *image;
};

struct CompileTextureDef
{
    char *name;
    unsigned char samplerState;
    unsigned char semantic;
    int format;
    union
    {
        GfxImage *image;
        MaterialWater water;
    };
};

struct MaterialLiteral
{
    char *name;
    float value[4];
};

struct CompileMaterial
{
    GfxImage *refImage;
    short width;
    short height;
    unsigned char gameFlags;
    bool allocLightmapGiven;
    unsigned char usage;
    int locale;
    char sort;
    bool sortGiven;
    bool clamp;
    bool clampGiven;
    unsigned char textureAtlasRowCount;
    unsigned char textureAtlasColumnCount;
    bool textureAtlasGiven;
    float tessSize;
    bool tessSizeGiven;
    unsigned char cameraRegion;
    float maxDeformMove;
    MaterialProperties properties;
    char *techniqueSet;
    int literalCount;
    MaterialLiteral literals[MAX_MATERIAL_LITERALS];
    int textureCount;
    CompileTextureDef textures[MAX_MATERIAL_TEXTURES];
    unsigned int stateBits[2];
    bool alphaFuncGiven;
    bool blendFuncRgbGiven;
    bool blendFuncAlphaGiven;
    bool colorWriteGiven;
    bool cullFaceGiven;
    bool depthFuncGiven;
    bool depthWriteGiven;
    bool forModelGiven;
    bool forWorldGiven;
    bool hasEditorMaterialGiven;
    bool polygonOffsetGiven;
    bool stencilGiven;
    bool stencilOpGiven[2];
    bool stencilFuncGiven[2];
};

struct CompileGlob
{
    ConvertValue *cv;
    CompileMaterial material;
    int assetCount;
    char assets[MAX_ASSET_REFERENCES][MAX_ASSET_NAME];
};

#include "../material_common/material_raw.h"

static CompileGlob s_compile;

/*
=============
Material_SkipToToken
=============
*/
void Material_SkipToToken( Parse *parse, Token *token, int tokenType )
{
#line 39
	assert( parse );
	assert( token );

	Parse_GetToken( parse, token, true );
	while ( token->type != tokenType )
	{
		if ( !token->type )
			throw Exception( va( "unexpected end of file" ) );
		Parse_GetToken( parse, token, true );
	}
}

/*
=============
Material_ParseAllocLightmap
=============
*/
static int Material_ParseAllocLightmap( Parse *parse, Token *token )
{
	int allocLightmap;

#line 57
	assert( parse );
	assert( token );

	if ( s_compile.material.allocLightmapGiven )
		Parse_Error( parse, "'allocLightmap' specified more than once" );
	s_compile.material.allocLightmapGiven = true;

	((Parser *)parse)->ExpectTokenType( token, TOKEN_LPAREN );
	((Parser *)parse)->EvalInteger( &allocLightmap );
	((Parser *)parse)->ExpectTokenType( token, TOKEN_RPAREN );
	((Parser *)parse)->ExpectTokenType( token, TOKEN_SEMICOLON );

	if ( allocLightmap )
		s_compile.material.gameFlags |= 2;
	return 0;
}

/*
=============
Material_ParseAllocReflectionProbe
=============
*/
static int Material_ParseAllocReflectionProbe( Parse *parse, Token *token )
{
#line 78
    assert( parse );
    assert( token );
    Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
    Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
    Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );
    s_compile.material.gameFlags |= 0x10;
    return 0;
}

/*
=============
Material_ParseClamp
=============
*/
static int Material_ParseClamp( Parse *parse, Token *token )
{
	int clamp;

	if ( s_compile.material.clampGiven )
		Parse_FatalError( parse, "clamp already given" );
	s_compile.material.clampGiven = true;

	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	Parse_EvalInteger( parse, &clamp );
	s_compile.material.clamp = clamp != 0;
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );
	return 0;
}

/*
=============
Material_ParseFlag
=============
*/
static int Material_ParseFlag( Parse *parse, Token *token, const char *name, bool *given, unsigned short flag )
{
    int enabled;
#line 470
    assert( parse );
    assert( token );
    if ( *given )
        Parse_Error( parse, va( "'%s' specified more than once", name ) );
    *given = true;
    Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
    Parse_EvalInteger( parse, &enabled );
    Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
    Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );
    if ( enabled )
        s_compile.material.properties.toolFlags |= flag;
    return 0;
}

/*
=============
Material_ParseForModel
=============
*/
static int Material_ParseForModel( Parse *parse, Token *token )
{
    return Material_ParseFlag( parse, token, "forModel", &s_compile.material.forModelGiven, 0x200 );
}

/*
=============
Material_ParseForWorld
=============
*/
static int Material_ParseForWorld( Parse *parse, Token *token )
{
    return Material_ParseFlag( parse, token, "forWorld", &s_compile.material.forWorldGiven, 0x800 );
}

/*
=============
Material_ParsePolygonOffset
=============
*/
static int Material_ParsePolygonOffset( Parse *parse, Token *token )
{
	int polygonOffset;

#line 505
	assert( parse );
	assert( token );

	if ( s_compile.material.polygonOffsetGiven )
		Parse_Error( parse, "'polygonOffset' specified more than once" );
	s_compile.material.polygonOffsetGiven = true;

	((Parser *)parse)->ExpectTokenType( token, TOKEN_LPAREN );
	((Parser *)parse)->ReadInteger( &polygonOffset );
	switch ( polygonOffset )
	{
	case 0:
		break;
	case 1:
		s_compile.material.stateBits[1] |= 0x10;
		break;
	case 2:
		s_compile.material.stateBits[1] |= 0x20;
		break;
	default:
		Parse_ErrorExpected( parse, "0, 1, or 2", va( "%i", polygonOffset ) );
		break;
	}
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );
	return 0;
}

/*
=============
Material_LoadImage
=============
*/
GfxImage *Material_LoadImage( const char *name, int mapType, bool imageDefFlagsValid, unsigned imageDefFlags )
{
#line 570
	assert( name );

	if ( !name[0] )
		throw Exception( va( "a required image is blank" ) );
	if ( name[0] == '$' )
		return Image_LoadBuiltinImage( name, mapType );
	return Image_Load( s_compile.cv, name, mapType, imageDefFlagsValid, imageDefFlags, s_compile.material.textureAtlasRowCount, s_compile.material.textureAtlasColumnCount );
}

/*
=============
Material_ParseHasEditorMaterial
=============
*/
static int Material_ParseHasEditorMaterial( Parse *parse, Token *token )
{
    return Material_ParseFlag( parse, token, "hasEditorMaterial", &s_compile.material.hasEditorMaterialGiven, 0x1000 );
}

/*
=============
Material_ParseSort
=============
*/
static int Material_ParseSort( Parse *parse, Token *token )
{
	int sort;

	if ( s_compile.material.sortGiven )
		Parse_FatalError( parse, "sort already given" );
	s_compile.material.sortGiven = true;

	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	Parse_EvalInteger( parse, &sort );
	if ( sort < 0 || sort > 63 )
		Parse_FatalError( parse, va( "sort value %i not in range [0, 63]\n", sort ) );
	s_compile.material.sort = sort;
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );
	return 0;
}

/*
=============
Material_StencilSide
=============
*/
static int Material_StencilSide( Parse *parse, Token *token )
{
	static const EnumName s_stencilSideNames[] =
	{
		{ "Front", 0 },
		{ "Back", 1 },
	};
	Parse_ExpectTokenType( parse, token, TOKEN_NAME );
	return StringToEnum( token->text, s_stencilSideNames, ARRAY_COUNT( s_stencilSideNames ), "stencil side '%s' should be 'Front' or 'Back'" );
}

/*
=============
Material_ParseStencilFunc
=============
*/
static int Material_ParseStencilFunc( Parse *parse, Token *token )
{
	static const EnumName s_stencilFuncNames[] =
	{
		{ "Never", 0 },
		{ "Less", 1 },
		{ "Equal", 2 },
		{ "LessEqual", 3 },
		{ "Greater", 4 },
		{ "NotEqual", 5 },
		{ "GreaterEqual", 6 },
		{ "Always", 7 },
	};
	int funcShift[2] = { 17, 29 };
	int side;

#line 713
	assert( parse );
	assert( token );

	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	side = Material_StencilSide( parse, token );
	if ( s_compile.material.stencilFuncGiven[side] )
		Parse_Error( parse, va( "'stencilFunc' already specified for side '%s'\n", token->text ) );
	s_compile.material.stencilFuncGiven[side] = true;

	Parse_ExpectTokenType( parse, token, TOKEN_COMMA );
	Parse_ExpectTokenType( parse, token, TOKEN_NAME );
	s_compile.material.stateBits[1] |= StringToEnum( token->text, s_stencilFuncNames, ARRAY_COUNT( s_stencilFuncNames ), "unknown stencil func '%s'" ) << funcShift[side];
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );
	return 0;
}

/*
=============
Material_ParseStencilOp
=============
*/
static int Material_ParseStencilOp( Parse *parse, Token *token )
{
	static const EnumName s_stencilOpNames[] =
	{
		{ "Keep", 0 },
		{ "Zero", 1 },
		{ "Replace", 2 },
		{ "IncrSat", 3 },
		{ "DecrSat", 4 },
		{ "Invert", 5 },
		{ "Incr", 6 },
		{ "Decr", 7 },
	};
	int opShift[2][3] = { { 11, 14, 8 }, { 23, 26, 20 } };
	int side;
	int opIndex;

#line 757
	assert( parse );
	assert( token );

	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	side = Material_StencilSide( parse, token );
	if ( s_compile.material.stencilOpGiven[side] )
		Parse_Error( parse, va( "'stencilOp' already specified for side '%s'\n", token->text ) );
	s_compile.material.stencilOpGiven[side] = true;

	for ( opIndex = 0; opIndex < 3; opIndex++ )
	{
		Parse_ExpectTokenType( parse, token, TOKEN_COMMA );
		Parse_ExpectTokenType( parse, token, TOKEN_NAME );
		s_compile.material.stateBits[1] |= StringToEnum( token->text, s_stencilOpNames, ARRAY_COUNT( s_stencilOpNames ), "unknown stencil op '%s'" ) << opShift[side][opIndex];
	}
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );
	return 0;
}

/*
=============
Material_ParseTechniqueSet
=============
*/
static int Material_ParseTechniqueSet( Parse *parse, Token *token )
{
	if ( s_compile.material.techniqueSet )
		Parse_Error( parse, "techniqueSet already specified" );
	((Parser *)parse)->ReadString( token );
	s_compile.material.techniqueSet = strdup( token->text );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );
	return 0;
}

/*
=============
Material_ParseTessSize
=============
*/
static int Material_ParseTessSize( Parse *parse, Token *token )
{
	if ( s_compile.material.tessSizeGiven )
		((Parser *)parse)->FatalError( "tessSize already given" );
	s_compile.material.tessSizeGiven = true;

	((Parser *)parse)->ExpectTokenType( token, TOKEN_LPAREN );
	((Parser *)parse)->EvalNumber( &s_compile.material.tessSize );
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );
	return 0;
}

/*
=============
Material_ParseTextureAtlas
=============
*/
static int Material_ParseTextureAtlas( Parse *parse, Token *token )
{
	int textureAtlasRowCount;
	int textureAtlasColumnCount;

	if ( s_compile.material.textureAtlasGiven )
		Parse_FatalError( parse, "textureAtlas already specified" );
	s_compile.material.textureAtlasGiven = true;

	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	Parse_EvalInteger( parse, &textureAtlasRowCount );
	Parse_ExpectTokenType( parse, token, TOKEN_COMMA );
	Parse_EvalInteger( parse, &textureAtlasColumnCount );
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );

#line 822
	assertWithInt( textureAtlasRowCount > 0, textureAtlasRowCount );
	assertWithInt( textureAtlasColumnCount > 0, textureAtlasColumnCount );
	assertWithInt( textureAtlasRowCount <= 64, textureAtlasRowCount );
	assertWithInt( textureAtlasColumnCount <= 64, textureAtlasColumnCount );

	s_compile.material.textureAtlasRowCount = textureAtlasRowCount;
	s_compile.material.textureAtlasColumnCount = textureAtlasColumnCount;
	return 0;
}

/*
=============
Material_GetNormalMapFlags
=============
*/
static unsigned Material_GetNormalMapFlags( unsigned imageDefFlags )
{
    imageDefFlags |= IMGDEF_NORMALMAP;
    if ( s_compile.cv->GetValue( "useLegacyNormalEncoding" )->GetInteger() )
        imageDefFlags |= IMGDEF_LEGACY_NORMALS;
    return imageDefFlags;
}

/*
=============
Material_GetTextureImage
=============
*/
static GfxImage *Material_GetTextureImage( const CompileTextureDef *texdef )
{
#line 961
	assert( texdef );
	assert( texdef->semantic != TS_WATER_MAP );
	return texdef->image;
}

/*
=============
Material_GetTextureName
=============
*/
static const char *Material_GetTextureName( const CompileTextureDef *texdef )
{
	return Material_GetTextureImage( texdef )->name;
}

/*
=============
Material_BuildRemap
=============
*/
static void Material_BuildRemap( unsigned char *remap, float scale, float bias )
{
	int index;

	for ( index = 0; index < 256; index++ )
#ifdef MATERIAL_XENON_EXPORTS
		remap[index] = min( 255, max( 0, FastRound( index * scale + bias ) ) );
#else
		remap[index] = min( 255, max( 0, RoundToInt( index * scale + bias ) ) );
#endif
}

/*
=============
Material_AddAsset
=============
*/
const char *Material_AddAsset( const char *name )
{
	int assetIndex;

	for ( assetIndex = 0; assetIndex < s_compile.assetCount; assetIndex++ )
	{
		if ( !strcmp( s_compile.assets[assetIndex], name ) )
			return s_compile.assets[assetIndex];
	}

#line 1264
	assert( assetIndex == s_compile.assetCount );
	if ( assetIndex >= ARRAY_COUNT( s_compile.assets ) )
		throw Exception( va( "more than %i asset references", ARRAY_COUNT( s_compile.assets ) ) );
	if ( strlen( name ) >= sizeof( s_compile.assets[0] ) )
		throw Exception( va( "asset name '%s' is too long (more than %i characters)", sizeof( s_compile.assets[0] ) - 1 ) );
	s_compile.assetCount++;
	strcpy( s_compile.assets[assetIndex], name );
	return s_compile.assets[assetIndex];
}

/*
=============
Material_AddAssetPath
=============
*/
static const char *Material_AddAssetPath( const char *path )
{
	const char *name;
	char lowerName[MAX_ASSET_NAME];

	name = SkipPath( path );
	if ( strlen( name ) >= MAX_ASSET_NAME )
		throw Exception( va( "asset name '%s' is too long (more than %i characters)", MAX_ASSET_NAME - 1 ) );
	strcpy( lowerName, name );
	strlwr( lowerName );
	return Material_AddAsset( lowerName );
}

static void Material_WriteAssetPath( FileBuffer *fbuf, const char *path )
{
	FileBuffer_WritePointer( fbuf, Material_AddAssetPath( path ) );
}

/*
=============
Material_WriteAsset
=============
*/
static void Material_WriteAsset( FileBuffer *fbuf, const char *name )
{
	FileBuffer_WritePointer( fbuf, Material_AddAsset( name ) );
}

/*
=============
Material_WriteImageName
=============
*/
static void Material_WriteImageName( const char *imagePath, char *imageName, FileBuffer *fbuf, int imageNameSize )
{
	const char *name;
	char *extension;
	int length;

	name = SkipPath( imagePath );
	extension = FindExtension( (char *)name );
	if ( *extension )
	{
		extension--;
#line 1317
		assert( *extension == '.' );
	}
	length = extension - name;
	if ( length >= imageNameSize )
		throw Exception( va( "image name '%s' (minus extension) is longer than %i characters", name, imageNameSize - 1 ) );
	memcpy( imageName, name, length );
	imageName[length] = 0;
	Material_WriteAssetPath( fbuf, imageName );
}

static void Material_WriteTexture( FileBuffer *fbuf, GfxImage *image, int format, unsigned char semantic )
{
	char imageName[MAX_ASSET_NAME];

	Material_WriteImageName( image->name, imageName, fbuf, sizeof( imageName ) );
	Image_Save( s_compile.cv, imageName, format, image, semantic );
}

/*
=============
Material_WriteTextureTable
=============
*/
static void Material_WriteTextureTable( FileBuffer *fbuf, CompileTextureDef *textures, int textureCount )
{
	int textureIndex;
	CompileTextureDef *texdef;
	int start;
	int end;

	for ( textureIndex = 0; textureIndex < textureCount; textureIndex++ )
	{
		texdef = &textures[textureIndex];
		start = fbuf->sizeUsed;
		Material_WriteAsset( fbuf, texdef->name );
		FileBuffer_WriteByte( fbuf, texdef->samplerState );
		FileBuffer_WriteByte( fbuf, texdef->semantic );
		FileBuffer_WriteByte( fbuf, 0 );
		FileBuffer_WriteByte( fbuf, 0 );
		if ( texdef->semantic == TS_WATER_MAP )
		{
			FileBuffer_WritePointer( fbuf, &texdef->water );
		}
		else
		{
			Material_WriteTexture( fbuf, texdef->image, texdef->format, texdef->semantic );
		}
		end = fbuf->sizeUsed;
#line 1370
		assertWithInt( end - start == sizeof( MaterialTextureDef ), end - start );
	}

	for ( textureIndex = 0; textureIndex < textureCount; textureIndex++ )
	{
		texdef = &textures[textureIndex];
		if ( texdef->semantic == TS_WATER_MAP )
		{
			FileBuffer_ResolvePointer( fbuf, &texdef->water );
			FileBuffer_WriteLong( fbuf, texdef->water.M );
			FileBuffer_WriteFloat( fbuf, texdef->water.Lx );
			FileBuffer_WriteFloat( fbuf, texdef->water.Lz );
			FileBuffer_WriteFloat( fbuf, texdef->water.windvel );
			FileBuffer_WriteFloat( fbuf, texdef->water.amplitude );
			FileBuffer_WriteFloats( fbuf, texdef->water.winddir, 2 );
			FileBuffer_WriteLong( fbuf, 0 );
		}
	}
}

/*
=============
Material_WriteLiteralTable
=============
*/
static void Material_WriteLiteralTable( FileBuffer *fbuf, const MaterialLiteral *literals, int literalCount )
{
	int literalIndex;

	for ( literalIndex = 0; literalIndex < literalCount; literalIndex++ )
	{
		Material_WriteAsset( fbuf, literals[literalIndex].name );
		FileBuffer_WriteFloat( fbuf, literals[literalIndex].value[0] );
		FileBuffer_WriteFloat( fbuf, literals[literalIndex].value[1] );
		FileBuffer_WriteFloat( fbuf, literals[literalIndex].value[2] );
		FileBuffer_WriteFloat( fbuf, literals[literalIndex].value[3] );
	}
}

/*
=============
Material_WriteAssetTable
=============
*/
static void Material_WriteAssetTable( FileBuffer *fbuf, const char (*assets)[MAX_ASSET_NAME], int assetCount )
{
    int assetIndex;
    for ( assetIndex = 0; assetIndex < assetCount; ++assetIndex )
    {
        FileBuffer_ResolvePointer( fbuf, assets[assetIndex] );
        FileBuffer_WriteString( fbuf, assets[assetIndex] );
    }
}

/*
=============
Material_WriteGameFlags
=============
*/
static void Material_WriteGameFlags( FileBuffer *fbuf )
{
    unsigned char gameFlags;
    gameFlags = s_compile.material.gameFlags;
    if ( s_compile.material.properties.surfaceFlags & SURF_HDRPORTAL )
        gameFlags |= 0x20;
    if ( s_compile.material.properties.surfaceFlags & SURF_NOMARKS )
        gameFlags |= 4;
    if ( s_compile.material.properties.surfaceFlags & SURF_SKY )
        gameFlags |= 8;
    FileBuffer_WriteByte( fbuf, gameFlags );
}

/*
=============
Material_WriteStateFlags
=============
*/
static void Material_WriteStateFlags( FileBuffer *fbuf )
{
    unsigned short stateFlags;
    stateFlags = s_compile.material.properties.toolFlags;
    if ( s_compile.material.clamp )
        stateFlags |= 0x80;
    FileBuffer_WriteShort( fbuf, stateFlags );
}

/*
=============
Material_Write
=============
*/
static void Material_Write( FILE *fp, const char *materialName )
{
	FileBuffer fbuf;
	char name[MAX_PATH];
	char refImageName[MAX_ASSET_NAME];

	FileBuffer_Init( &fbuf );
	fbuf.bigEndian = false;
	CopyNormalizedPath( materialName, name, sizeof( name ) );
	FileBuffer_WritePointer( &fbuf, name );
#line 1470
	assert( s_compile.material.refImage );
	Material_WriteImageName( s_compile.material.refImage->name, refImageName, &fbuf, sizeof( refImageName ) );
	Material_WriteGameFlags( &fbuf );
	FileBuffer_WriteByte( &fbuf, s_compile.material.sort );
	FileBuffer_WriteByte( &fbuf, s_compile.material.textureAtlasRowCount );
	FileBuffer_WriteByte( &fbuf, s_compile.material.textureAtlasColumnCount );
	FileBuffer_WriteFloat( &fbuf, s_compile.material.maxDeformMove );
	FileBuffer_WriteByte( &fbuf, s_compile.material.cameraRegion );
	FileBuffer_WriteByte( &fbuf, s_compile.material.usage );
	Material_WriteStateFlags( &fbuf );
	FileBuffer_WriteLong( &fbuf, s_compile.material.locale );
	FileBuffer_WriteShort( &fbuf, s_compile.material.width );
	FileBuffer_WriteShort( &fbuf, s_compile.material.height );
	FileBuffer_WriteFloat( &fbuf, s_compile.material.tessSize );
	FileBuffer_WriteLong( &fbuf, s_compile.material.properties.surfaceFlags );
	FileBuffer_WriteLong( &fbuf, s_compile.material.properties.contents );
#line 1492
	assert( fbuf.sizeUsed == sizeof( MaterialInfoRaw ) );

	FileBuffer_WriteLong( &fbuf, s_compile.material.stateBits[0] );
	FileBuffer_WriteLong( &fbuf, s_compile.material.stateBits[1] );

	FileBuffer_WriteShort( &fbuf, s_compile.material.textureCount );
	FileBuffer_WriteShort( &fbuf, s_compile.material.literalCount );

	FileBuffer_WritePointer( &fbuf, s_compile.material.techniqueSet );
	FileBuffer_WritePointer( &fbuf, s_compile.material.textures );
	FileBuffer_WritePointer( &fbuf, s_compile.material.literals );
	assert( fbuf.sizeUsed == sizeof( MaterialRaw ) );

	FileBuffer_ResolvePointer( &fbuf, s_compile.material.textures );
	Material_WriteTextureTable( &fbuf, s_compile.material.textures, s_compile.material.textureCount );
	FileBuffer_ResolvePointer( &fbuf, s_compile.material.literals );
	Material_WriteLiteralTable( &fbuf, s_compile.material.literals, s_compile.material.literalCount );
	FileBuffer_ResolvePointer( &fbuf, s_compile.material.techniqueSet );
	FileBuffer_WriteString( &fbuf, s_compile.material.techniqueSet );
	free( s_compile.material.techniqueSet );
	s_compile.material.techniqueSet = NULL;
	FileBuffer_ResolvePointer( &fbuf, name );
	FileBuffer_WriteString( &fbuf, name );
	Material_WriteAssetTable( &fbuf, s_compile.assets, s_compile.assetCount );
	s_compile.assetCount = 0;
	FileBuffer_WriteToFile( &fbuf, materialName, fp );
	FileBuffer_Free( &fbuf );
}

/*
=============
Material_SetUsage
=============
*/
void Material_SetUsage( CompileMaterial *material, ConvertValue *cv )
{
	ConvertValue *value;
	const char *usageName;

#line 1532
	assert( material->usage == 0 );
	assert( material->locale == 0 );

	value = cv->GetValue( "usage" );
	if ( value )
	{
		usageName = value->GetString();
		if ( usageName[0] == '-' )
			throw Exception( va( "Material usage '%s' is a separator, not a valid value", usageName ) );
		if ( strcmp( usageName, "<not in editor>" ) )
		{
			material->usage = Material_UsageForName( usageName );
			if ( !material->usage )
				throw Exception( va( "Material usage '%s' is not valid.\nEither the GDT or 'materials/usage.txt' is out of date.\n", usageName ) );
		}
	}
	material->locale = Material_GetLocale( cv );
}

/*
=============
Material_CheckKeys
=============
*/
static void Material_CheckKeys( Parse *parse )
{
	if ( !s_compile.material.techniqueSet )
		Parse_FatalError( parse, "No techniqueSet specified" );
	if ( !s_compile.material.sortGiven )
		Parse_FatalError( parse, "No sort key specified" );
	if ( !s_compile.material.clampGiven )
		Parse_FatalError( parse, "No clamp key specified" );
	if ( !s_compile.material.allocLightmapGiven )
		Parse_FatalError( parse, "No allocLightmap key specified" );
	if ( !s_compile.material.tessSizeGiven )
		Parse_FatalError( parse, "No tessSize key specified" );
	if ( !s_compile.material.textureAtlasGiven )
		Parse_FatalError( parse, "No textureAtlas key specified" );
	if ( !s_compile.material.alphaFuncGiven )
		Parse_FatalError( parse, "No alphaTest key specified" );
	if ( !s_compile.material.blendFuncRgbGiven )
		Parse_FatalError( parse, "No blendFunc key specified" );
	if ( !s_compile.material.blendFuncAlphaGiven )
		Parse_FatalError( parse, "No separateAlphaBlendFunc key specified" );
	if ( !s_compile.material.colorWriteGiven )
		Parse_FatalError( parse, "No colorWrite key specified" );
	if ( !s_compile.material.cullFaceGiven )
		Parse_FatalError( parse, "No cull key specified" );
	if ( !s_compile.material.depthFuncGiven )
		Parse_FatalError( parse, "No depthTest key specified" );
	if ( !s_compile.material.depthWriteGiven )
		Parse_FatalError( parse, "No depthWrite key specified" );
	if ( !s_compile.material.forModelGiven )
		Parse_FatalError( parse, "No forModel key specified" );
	if ( !s_compile.material.hasEditorMaterialGiven )
		Parse_FatalError( parse, "No hasEditorMaterial key specified" );
	if ( !s_compile.material.polygonOffsetGiven )
		Parse_FatalError( parse, "No polygonOffset key specified" );
	if ( !s_compile.material.stencilGiven )
		Parse_FatalError( parse, "No stencil key specified" );

	if ( s_compile.material.stateBits[1] & GFXS1_STENCIL_FRONT_ENABLE )
	{
		if ( !s_compile.material.stencilFuncGiven[0] )
			Parse_FatalError( parse, "front stencil func in use but unspecified" );
		if ( !s_compile.material.stencilOpGiven[0] )
			Parse_FatalError( parse, "front stencil func in use but unspecified" );
	}
	else
	{
		if ( s_compile.material.stencilFuncGiven[0] )
			Parse_FatalError( parse, "front stencil func unused but specified" );
		if ( s_compile.material.stencilOpGiven[0] )
			Parse_FatalError( parse, "front stencil func unused but specified" );
	}

	if ( s_compile.material.stateBits[1] & GFXS1_STENCIL_BACK_ENABLE )
	{
		if ( !s_compile.material.stencilFuncGiven[1] )
			Parse_FatalError( parse, "back stencil func in use but unspecified" );
		if ( !s_compile.material.stencilOpGiven[1] )
			Parse_FatalError( parse, "back stencil func in use but unspecified" );
	}
	else
	{
		if ( s_compile.material.stencilFuncGiven[1] )
			Parse_FatalError( parse, "back stencil func unused but specified" );
		if ( s_compile.material.stencilOpGiven[1] )
			Parse_FatalError( parse, "back stencil func unused but specified" );
	}
}

#ifndef MATERIAL_XENON_EXPORTS
#include "../material_common/parser/parse.h"
#endif
#include "../material_common/parser/eval.h"

/*
=============
Material_ParseAlphaTest
=============
*/
static int Material_ParseAlphaTest( Parse *parse, Token *token )
{
	static const EnumName s_alphaTestNames[] =
	{
		{ "Always", 0x800 },
		{ "GT0", 0x1000 },
		{ "LT128", 0x2000 },
		{ "GE128", 0x3000 },
	};
	TokenBuffer<256> name;

#line 103
	assert( parse );
	assert( token );

	if ( s_compile.material.alphaFuncGiven )
		Parse_Error( parse, "'alphaFunc' specified more than once" );
	s_compile.material.alphaFuncGiven = true;

	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	Parse_ExpectTokenType( parse, &name, TOKEN_NAME );
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );

	s_compile.material.stateBits[0] |= StringToEnum( name.text, s_alphaTestNames, ARRAY_COUNT( s_alphaTestNames ), "unknown alphaFunc '%s'" );
	return 0;
}

/*
=============
Material_ParseBlendFunc
=============
*/
static void Material_ParseBlendFunc( Parse *parse, int *blendOp, Token *token, int *srcBlend, int *destBlend )
{
	static const EnumName s_blendOpNames[] =
	{
		{ "Disable", 0 },
		{ "Add", 1 },
		{ "Subtract", 2 },
		{ "RevSubtract", 3 },
		{ "Min", 4 },
		{ "Max", 5 },
	};
	static const EnumName s_blendNames[] =
	{
		{ "Zero", 1 },
		{ "One", 2 },
		{ "SrcColor", 3 },
		{ "InvSrcColor", 4 },
		{ "SrcAlpha", 5 },
		{ "InvSrcAlpha", 6 },
		{ "DestAlpha", 7 },
		{ "InvDestAlpha", 8 },
		{ "DestColor", 9 },
		{ "InvDestColor", 10 },
	};
	TokenBuffer<256> opName;
	TokenBuffer<256> srcName;
	TokenBuffer<256> destName;

#line 153
	assert( parse );
	assert( token );

	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	Parse_ExpectTokenType( parse, &opName, TOKEN_NAME );
	Parse_ExpectTokenType( parse, token, TOKEN_COMMA );
	Parse_ExpectTokenType( parse, &srcName, TOKEN_NAME );
	Parse_ExpectTokenType( parse, token, TOKEN_COMMA );
	Parse_ExpectTokenType( parse, &destName, TOKEN_NAME );
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );

	*blendOp = StringToEnum( opName.text, s_blendOpNames, ARRAY_COUNT( s_blendOpNames ), "unknown source blend op '%s'" );
	*srcBlend = StringToEnum( srcName.text, s_blendNames, ARRAY_COUNT( s_blendNames ), "unknown source blend '%s'" );
	*destBlend = StringToEnum( destName.text, s_blendNames, ARRAY_COUNT( s_blendNames ), "unknown destination blend '%s'" );
	if ( ( *blendOp == 1 || *blendOp == 2 ) && *srcBlend == 2 && *destBlend == 1 )
		*blendOp = 0;
}

/*
=============
Material_ParseSeparateAlphaBlendFunc
=============
*/
static int Material_ParseSeparateAlphaBlendFunc( Parse *parse, Token *token )
{
	int blendOp;
	int srcBlend;
	int destBlend;

#line 185
	assert( parse );
	assert( token );

	if ( s_compile.material.blendFuncAlphaGiven )
		Parse_Error( parse, "'blendFuncAlpha' specified more than once" );
	s_compile.material.blendFuncAlphaGiven = true;

	Material_ParseBlendFunc( parse, &blendOp, token, &srcBlend, &destBlend );
	s_compile.material.stateBits[0] |= ( srcBlend | ( ( destBlend | ( blendOp << 4 ) ) << 4 ) ) << 16;
	return 0;
}

/*
=============
Material_ParseBlendFuncRgb
=============
*/
static int Material_ParseBlendFuncRgb( Parse *parse, Token *token )
{
	int blendOp;
	int srcBlend;
	int destBlend;

#line 205
	assert( parse );
	assert( token );

	if ( s_compile.material.blendFuncRgbGiven )
		Parse_Error( parse, "'blendFuncRgb' specified more than once" );
	s_compile.material.blendFuncRgbGiven = true;

	Material_ParseBlendFunc( parse, &blendOp, token, &srcBlend, &destBlend );
	s_compile.material.stateBits[0] |= srcBlend | ( ( destBlend | ( blendOp << 4 ) ) << 4 );
	return 0;
}

/*
=============
Material_ParseColorWrite
=============
*/
static int Material_ParseColorWrite( Parse *parse, Token *token )
{
	static const EnumName s_maskNames[] =
	{
		{ "Disable", 0 },
		{ "Enable", 1 },
	};
	TokenBuffer<256> redName;
	TokenBuffer<256> greenName;
	TokenBuffer<256> blueName;
	TokenBuffer<256> alphaName;
	int mask[4];

#line 251
	assert( parse );
	assert( token );

	if ( s_compile.material.colorWriteGiven )
		Parse_Error( parse, "'colorWrite' specified more than once" );
	s_compile.material.colorWriteGiven = true;

	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	Parse_ExpectTokenType( parse, &redName, TOKEN_NAME );
	Parse_ExpectTokenType( parse, token, TOKEN_COMMA );
	Parse_ExpectTokenType( parse, &greenName, TOKEN_NAME );
	Parse_ExpectTokenType( parse, token, TOKEN_COMMA );
	Parse_ExpectTokenType( parse, &blueName, TOKEN_NAME );
	Parse_ExpectTokenType( parse, token, TOKEN_COMMA );
	Parse_ExpectTokenType( parse, &alphaName, TOKEN_NAME );
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );

	mask[0] = StringToEnum( redName.text, s_maskNames, ARRAY_COUNT( s_maskNames ), "mode '%s' should be 'Enable' or 'Disable'" );
	mask[1] = StringToEnum( greenName.text, s_maskNames, ARRAY_COUNT( s_maskNames ), "mode '%s' should be 'Enable' or 'Disable'" );
	mask[2] = StringToEnum( blueName.text, s_maskNames, ARRAY_COUNT( s_maskNames ), "mode '%s' should be 'Enable' or 'Disable'" );
	mask[3] = StringToEnum( alphaName.text, s_maskNames, ARRAY_COUNT( s_maskNames ), "mode '%s' should be 'Enable' or 'Disable'" );
	if ( mask[0] != mask[1] || mask[0] != mask[2] )
		Parse_Error( parse, "red, green, and blue masks must be the same" );
	if ( mask[0] )
		s_compile.material.stateBits[0] |= 0x8000000;
	if ( mask[3] )
		s_compile.material.stateBits[0] |= 0x10000000;
	return 0;
}

/*
=============
Material_ParseLiteral
=============
*/
static void Material_ParseLiteral( Parser *parse, float *literal )
{
	TokenBuffer<256> token;
	int type;
	int channelsSpecified;

#line 291
	assert( parse );
	assert( literal );

	parse->m_info.evaluate = true;
	type = Parse_GetToken( &parse->m_info, &token, true );
	parse->m_info.evaluate = false;

	if ( type == TOKEN_NAME )
	{
		// a vector constructor: missing channels are 0 (alpha 1)
		literal[0] = 0.0f;
		literal[1] = 0.0f;
		literal[2] = 0.0f;
		channelsSpecified = 0;
		literal[3] = 1.0f;

		if ( !strcmp( token.text, "float1" ) )
			channelsSpecified = 1;
		else if ( !strcmp( token.text, "float2" ) )
			channelsSpecified = 2;
		else if ( !strcmp( token.text, "float3" ) )
			channelsSpecified = 3;
		else if ( !strcmp( token.text, "float4" ) )
			channelsSpecified = 4;
		else
		{
			parse->ErrorExpected( "'float1', 'float2', 'float3', 'float4', or a number", token->text );
			sanityCheck( channelsSpecified );
		}
		parse->ReadVector( literal, channelsSpecified );
		return;
	}

	if ( type == TOKEN_FLOAT )
		literal[0] = token->floatValue;
	else if ( type == TOKEN_INTEGER )
		literal[0] = token->intValue;
	else
		parse->ErrorExpected( "'float1', 'float2', 'float3', 'float4', or a number", token->text );
	literal[1] = literal[0];
	literal[2] = literal[0];
	literal[3] = literal[0];
}

/*
=============
Material_AddLiteral
=============
*/
static int Material_AddLiteral( Parse *parse, const char *name )
{
	TokenBuffer<256> token;
	int literalIndex;

	for ( literalIndex = 0; literalIndex < s_compile.material.literalCount; literalIndex++ )
	{
		if ( !stricmp( name, s_compile.material.literals[literalIndex].name ) )
			Parse_Error( parse, va( "Constant '%s' already specified", s_compile.material.literals[literalIndex].name ) );
	}
	if ( s_compile.material.literalCount == MAX_MATERIAL_LITERALS )
		Parse_Error( parse, va( "Cannot have more than %i constants in a material", MAX_MATERIAL_LITERALS ) );

	Parse_ExpectTokenType( parse, &token, TOKEN_ASSIGN );
#line 353
	sanityCheck( literalIndex == s_compile.material.literalCount );
	s_compile.material.literals[literalIndex].name = strdup( name );
	Material_ParseLiteral( (Parser *)parse, s_compile.material.literals[literalIndex].value );
	s_compile.material.literalCount++;
	Parse_ExpectTokenType( parse, &token, TOKEN_SEMICOLON );
	return 0;
}

/*
=============
Material_ParseConstantTable
=============
*/
static int Material_ParseConstantTable( Parse *parse, Token *token )
{
	Parse_ExpectTokenType( parse, token, TOKEN_LBRACE );
	for ( ;; )
	{
		( (Parser *)parse )->GetToken( token );
		if ( token->type == TOKEN_RBRACE )
			break;
		if ( token->type != TOKEN_STRING )
			Parse_ErrorExpected( parse, "a string or '}'", token->text );
		Material_AddLiteral( parse, token->text );
	}
	return 0;
}

/*
=============
Material_ParseCullFace
=============
*/
static int Material_ParseCullFace( Parse *parse, Token *token )
{
	static const EnumName s_cullFaceNames[] =
	{
		{ "None", 0x4000 },
		{ "Back", 0x8000 },
		{ "Front", 0xC000 },
	};
	TokenBuffer<256> name;

#line 389
	assert( parse );
	assert( token );

	if ( s_compile.material.cullFaceGiven )
		Parse_Error( parse, "'cullFace' specified more than once" );
	s_compile.material.cullFaceGiven = true;

	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	Parse_ExpectTokenType( parse, &name, TOKEN_NAME );
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );

	s_compile.material.stateBits[0] |= StringToEnum( name.text, s_cullFaceNames, ARRAY_COUNT( s_cullFaceNames ), "unknown cull face '%s'" );
	return 0;
}

/*
=============
Material_ParseDepthFunc
=============
*/
static int Material_ParseDepthFunc( Parse *parse, Token *token )
{
	static const EnumName s_depthTestNames[] =
	{
		{ "Disable", 2 },
		{ "Always", 0 },
		{ "Less", 4 },
		{ "Equal", 8 },
		{ "LessEqual", 12 },
	};
	TokenBuffer<256> name;

#line 420
	assert( parse );
	assert( token );

	if ( s_compile.material.depthFuncGiven )
		Parse_Error( parse, "'depthFunc' specified more than once" );
	s_compile.material.depthFuncGiven = true;

	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	Parse_ExpectTokenType( parse, &name, TOKEN_NAME );
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );

	s_compile.material.stateBits[1] |= StringToEnum( name.text, s_depthTestNames, ARRAY_COUNT( s_depthTestNames ), "unknown depthFunc '%s'" );
	return 0;
}

/*
=============
Material_ParseDepthWrite
=============
*/
static int Material_ParseDepthWrite( Parse *parse, Token *token )
{
	static const EnumName s_depthWriteNames[] =
	{
		{ "Disable", 0 },
		{ "Enable", 1 },
	};
	TokenBuffer<256> name;

#line 448
	assert( parse );
	assert( token );

	if ( s_compile.material.depthWriteGiven )
		Parse_Error( parse, "'depthWrite' specified more than once" );
	s_compile.material.depthWriteGiven = true;

	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	Parse_ExpectTokenType( parse, &name, TOKEN_NAME );
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );

	s_compile.material.stateBits[1] |= StringToEnum( name.text, s_depthWriteNames, ARRAY_COUNT( s_depthWriteNames ), "unknown depthWrite '%s'" );
	return 0;
}

/*
=============
Material_ParseRefBlend
=============
*/
static int Material_ParseRefBlend( Parse *parse, Token *token )
{
	static const EnumName s_refBlendNames[] =
	{
		{ "Opaque", 16 },
		{ "Blend", 32 },
		{ "GT0", 48 },
		{ "GE128", 64 },
		{ "LT128", 80 },
		{ "Add", 96 },
		{ "Multiply", 112 },
	};
	TokenBuffer<256> name;

	if ( s_compile.material.properties.toolFlags & 0x70 )
		Parse_FatalError( parse, "material 'refBlend' already given" );
	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	Parse_ReadString( parse, &name );
	s_compile.material.properties.toolFlags |= StringToEnum( name.text, s_refBlendNames, ARRAY_COUNT( s_refBlendNames ), "unknown refBlend '%s'" );
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );
	return 0;
}

/*
=============
Material_ParseRefImageForType
=============
*/
static int Material_ParseRefImageForType( Parse *parse, Token *token, int mapType )
{
	TokenBuffer<0x10000> name;
	char *space;
	GfxImage *image;

	if ( s_compile.material.width || s_compile.material.height )
		Parse_FatalError( parse, "material size already given" );
	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	((Parser *)parse)->ReadString( name );
	space = strchr( name->text, ' ' );
	if ( space )
		*space = 0;
	image = Material_LoadImage( name->text, mapType, false, 0 );
#line 597
	assert( image );
	assert( image->width > 0 );
	assert( image->height > 0 );
	s_compile.material.refImage = image;
	s_compile.material.width = image->width;
	s_compile.material.height = image->height;
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );
	return 0;
}

/*
=============
Material_ParseRefCubeImage
=============
*/
static int Material_ParseRefCubeImage( Parse *parse, Token *token )
{
	return Material_ParseRefImageForType( parse, token, MAPTYPE_CUBE );
}

/*
=============
Material_ParseRefImage
=============
*/
static int Material_ParseRefImage( Parse *parse, Token *token )
{
	return Material_ParseRefImageForType( parse, token, MAPTYPE_2D );
}

/*
=============
Material_ParseStencil
=============
*/
static int Material_ParseStencil( Parse *parse, Token *token )
{
	static const EnumName s_stencilNames[] =
	{
		{ "Disable", 0 },
		{ "OneSided", GFXS1_STENCIL_FRONT_ENABLE },
		{ "TwoSided", GFXS1_STENCIL_FRONT_ENABLE | GFXS1_STENCIL_BACK_ENABLE },
	};
	TokenBuffer<256> name;

#line 672
	assert( parse );
	assert( token );

	if ( s_compile.material.stencilGiven )
		Parse_Error( parse, "'stencil' specified more than once" );
	s_compile.material.stencilGiven = true;

	Parse_ExpectTokenType( parse, token, TOKEN_LPAREN );
	Parse_ExpectTokenType( parse, &name, TOKEN_NAME );
	Parse_ExpectTokenType( parse, token, TOKEN_RPAREN );
	Parse_ExpectTokenType( parse, token, TOKEN_SEMICOLON );

	s_compile.material.stateBits[1] |= StringToEnum( name.text, s_stencilNames, ARRAY_COUNT( s_stencilNames ), "unknown stencil mode '%s'" );
	return 0;
}

/*
=============
Material_ParseImage
=============
*/
static GfxImage *Material_ParseImage( CompileTextureDef *texdef, Parse *parse, int mapType, unsigned imageDefFlags )
{
	TokenBuffer<256> token;
	TokenBuffer<256> tileName;
	TokenBuffer<256> filterName;
	TokenBuffer<0x10000> imageName;
	int noPicmip;
	GfxImage *image;

	Parse_ExpectTokenType( parse, &token, TOKEN_LPAREN );
	Parse_ReadString( parse, &tileName );
	Parse_ExpectTokenType( parse, &token, TOKEN_COMMA );
	Parse_ReadString( parse, &filterName );
	Parse_ExpectTokenType( parse, &token, TOKEN_COMMA );
	Parse_ReadString( parse, &imageName );
	Parse_ExpectTokenType( parse, &token, TOKEN_COMMA );
	Parse_EvalInteger( parse, &noPicmip );
	Parse_ExpectTokenType( parse, &token, TOKEN_RPAREN );

	unsigned flags;

	memset( texdef, 0, sizeof( *texdef ) );
	texdef->samplerState = Image_SamplerStateFromStrings( tileName.text, filterName.text );
	flags = imageDefFlags;
	if ( noPicmip )
		flags |= IMGDEF_NOPICMIP;
	if ( !( texdef->samplerState & SAMPLER_MIPMAP_MASK ) )
		flags |= IMGDEF_NOMIPMAPS;
	if ( texdef->samplerState & SAMPLER_CLAMP_U )
		flags |= IMGDEF_CLAMP_U;
	if ( texdef->samplerState & SAMPLER_CLAMP_V )
		flags |= IMGDEF_CLAMP_V;
	image = Material_LoadImage( imageName.text, mapType, true, flags );
	texdef->image = image;
#if !defined(CONVERTER_TARGET_XENON)
	if ( ( ( image->width - 1 ) & image->width ) || ( ( image->height - 1 ) & image->height ) || ( ( image->depth - 1 ) & image->depth ) )
	{
		if ( ~texdef->samplerState & SAMPLER_CLAMP_MASK )
			throw Exception( va( "non-power-of-2 image '%s' must use 'no tile'", image->name ) );
		if ( !( texdef->samplerState & ( SAMPLER_FILTER_MASK | SAMPLER_MIPMAP_MASK ) ) )
			texdef->samplerState = SAMPLER_FILTER_LINEAR;
		else if ( texdef->samplerState & SAMPLER_MIPMAP_MASK )
			throw Exception( va( "non-power-of-2 image '%s' must not use a filtering method that requires mipmaps", image->name ) );
	}
#endif
	return image;
}

/*
=============
Material_ParseWaterMap
=============
*/
static void Material_ParseWaterMap( CompileTextureDef *texdef, Parse *parse )
{
	TokenBuffer<256> token;
	int M;
	float Lx;
	float Lz;
	float windvel;
	float amplitude;
	float winddir[2];

	Parse_ExpectTokenType( parse, &token, TOKEN_LPAREN );
	Parse_EvalInteger( parse, &M );
	Parse_ExpectTokenType( parse, &token, TOKEN_COMMA );
	Parse_EvalNumber( parse, &Lx );
	Parse_ExpectTokenType( parse, &token, TOKEN_COMMA );
	Parse_EvalNumber( parse, &Lz );
	Parse_ExpectTokenType( parse, &token, TOKEN_COMMA );
	Parse_EvalNumber( parse, &windvel );
	Parse_ExpectTokenType( parse, &token, TOKEN_COMMA );
	Parse_EvalNumber( parse, &amplitude );
	Parse_ExpectTokenType( parse, &token, TOKEN_COMMA );
	Parse_EvalNumber( parse, &winddir[0] );
	Parse_ExpectTokenType( parse, &token, TOKEN_COMMA );
	Parse_EvalNumber( parse, &winddir[1] );
	Parse_ExpectTokenType( parse, &token, TOKEN_RPAREN );

	if ( M > 128 )
		Parse_Error( parse, "Water Map Texture Width cannot be any greater than 128 pixels\n" );
	if ( M & ( M - 1 ) )
		Parse_Error( parse, "Water Map Texture Width must be a power of two\n" );
	Vec2Normalize( winddir );

	memset( texdef, 0, sizeof( *texdef ) );
	texdef->samplerState = Image_SamplerStateFromStrings( "tile both", "nomip bilinear" );
	texdef->format = IMG_FORMAT_BITMAP_RGBA;
	texdef->water.M = M;
	texdef->water.Lx = Lx;
	texdef->water.Lz = Lz;
	texdef->water.windvel = windvel;
	texdef->water.amplitude = amplitude;
#ifdef MATERIAL_XENON_EXPORTS
	Vec2Copy( winddir, texdef->water.winddir );
#else
	for ( int i = 0; i < 2; i++ )
		texdef->water.winddir[i] = winddir[i];
#endif
}

/*
=============
Material_ParseMapType
=============
*/
static bool Material_ParseMapType( Token *token, Parse *parse, CompileTextureDef *texdef, unsigned imageDefFlags )
{
	if ( !strcmp( token->text, "map" ) )
		Material_ParseImage( texdef, parse, MAPTYPE_2D, imageDefFlags );
	else if ( !strcmp( token->text, "normalMap" ) )
		Material_ParseImage( texdef, parse, MAPTYPE_2D, Material_GetNormalMapFlags( imageDefFlags ) );
	else if ( !strcmp( token->text, "cubemap" ) )
		Material_ParseImage( texdef, parse, MAPTYPE_CUBE, imageDefFlags );
	else if ( !strcmp( token->text, "volmap" ) )
		Material_ParseImage( texdef, parse, MAPTYPE_3D, imageDefFlags );
	else if ( !strcmp( token->text, "watermap" ) )
		Material_ParseWaterMap( texdef, parse );
	else
		return false;
	return true;
}

/*
=============
Material_ParseRemapNumber
=============
*/
static float Material_ParseRemapNumber( Parse *parse )
{
	TokenBuffer<256> token;
	float number;

	Parse_GetToken( parse, &token, true );
	if ( token.type == TOKEN_INTEGER )
		return token.intValue;
	if ( token.type == TOKEN_FLOAT )
		return token.floatValue;
	if ( token.type == TOKEN_LPAREN )
	{
		Parse_EvalNumber( parse, &number );
		Parse_ExpectTokenType( parse, &token, TOKEN_RPAREN );
		return number;
	}
	Parse_ErrorExpected( parse, "a number or number expression inside ()", token.text );
	return 0.0f;
}

/*
=============
Material_ParseImageChannel
=============
*/
static short Material_ParseImageChannel( Parser *parser, CompileTextureDef *texdef, unsigned char *remap, unsigned imageDefFlags )
{
	TokenBuffer<256> token;
	short chanIndex;
	float scale;
	float bias;

#line 1014
	assert( texdef );

	Parse_ExpectTokenType( &parser->m_info, &token, TOKEN_NAME );
	if ( !Material_ParseMapType( &token, &parser->m_info, texdef, imageDefFlags ) )
		Parse_ErrorExpected( &parser->m_info, "'map', etc.", token.text );

	Parse_GetToken( &parser->m_info, &token, true );
	chanIndex = -1;
	if ( token.type == TOKEN_DOT )
	{
		Parse_ExpectTokenType( &parser->m_info, &token, TOKEN_NAME );
		if ( !stricmp( token.text, "r" ) )
			chanIndex = 2;
		else if ( !stricmp( token.text, "g" ) )
			chanIndex = 1;
		else if ( !stricmp( token.text, "b" ) )
			chanIndex = 0;
		else if ( !stricmp( token.text, "a" ) )
			chanIndex = 3;
		else
			parser->ErrorExpected( "one of 'r', 'g', 'b' or 'a'", token.text );
		Parse_GetToken( &parser->m_info, &token, true );
	}

	scale = 1.0f;
	if ( token.type == TOKEN_MULTIPLY )
	{
		scale = Material_ParseRemapNumber( &parser->m_info );
		Parse_GetToken( &parser->m_info, &token, true );
	}
	bias = 0.0f;
	if ( token.type == TOKEN_PLUS || token.type == TOKEN_ADD )
	{
		bias = Material_ParseRemapNumber( &parser->m_info );
		Parse_GetToken( &parser->m_info, &token, true );
	}
	Material_BuildRemap( remap, scale, bias );
	Parse_UngetToken( &parser->m_info );
	return chanIndex;
}

/*
=============
Material_ParseComposite
=============
*/
static GfxImage *Material_ParseComposite( Parser *parser, CompileTextureDef *texdef, unsigned imageDefFlags )
{
	TokenBuffer<256> token;
	ImageComposite composite;
	CompileTextureDef channelDefs[MAX_COMPOSITE_CHANNELS];
	ImageChannel *channel;
	unsigned char samplerState;
	int channelIndex;
	int type;

#line 1073
	assert( texdef );

	composite.channelCount = 0;
	channel = &composite.channels[composite.channelCount];
	channel->chanIndex = Material_ParseImageChannel( parser, &channelDefs[composite.channelCount], channel->remap, imageDefFlags );
	composite.channelCount++;

	for ( type = Parse_GetToken( &parser->m_info, &token, true ); type != TOKEN_RPAREN; type = Parse_GetToken( &parser->m_info, &token, true ) )
	{
		if ( type != TOKEN_COMMA )
			Parse_ErrorExpected( &parser->m_info, "',' or ')'", token.text );
		if ( composite.channelCount >= ARRAY_COUNT( composite.channels ) )
			Parse_Error( &parser->m_info, va( "more than %i channels in composite image", ARRAY_COUNT( composite.channels ) ) );
		channel = &composite.channels[composite.channelCount];
		channel->chanIndex = Material_ParseImageChannel( parser, &channelDefs[composite.channelCount], channel->remap, imageDefFlags );
		composite.channelCount++;
	}

	assert( composite.channelCount >= 1 && composite.channelCount <= MAX_COMPOSITE_CHANNELS );

	samplerState = channelDefs[0].samplerState;
	for ( channelIndex = 0; channelIndex < composite.channelCount; channelIndex++ )
	{
		if ( channelDefs[channelIndex].samplerState != samplerState )
			throw Exception( va( "composite images %s and %s don't have the same sampler state", Material_GetTextureName( &channelDefs[0] ), Material_GetTextureName( &channelDefs[channelIndex] ) ) );
	}
	texdef->samplerState = samplerState;
	for ( channelIndex = 0; channelIndex < composite.channelCount; channelIndex++ )
		composite.channels[channelIndex].image = Material_GetTextureImage( &channelDefs[channelIndex] );
	texdef->image = Image_CreateComposite( s_compile.cv, &composite );
	return texdef->image;
}

/*
=============
Material_ParseTextureDef
=============
*/
static void Material_ParseTextureDef( Parser *parser, CompileTextureDef *texdef )
{
	static const EnumName s_semanticNames[] =
	{
		{ "2d", TS_2D },
		{ "function", TS_FUNCTION },
		{ "colorMap", TS_COLOR_MAP },
		{ "normalMap", TS_NORMAL_MAP },
		{ "specularMap", TS_SPECULAR_MAP },
		{ "waterMap", TS_WATER_MAP },
	};
	TokenBuffer<256> token;
	unsigned imageDefFlags;

	Parse_ExpectTokenType( &parser->m_info, &token, TOKEN_NAME );
	imageDefFlags = 0;
	if ( !strcmp( token.text, "streamable" ) )
	{
		imageDefFlags = IMGDEF_STREAMING;
		Parse_ExpectTokenType( &parser->m_info, &token, TOKEN_NAME );
		if ( !strcmp( token.text, "watermap" ) )
		{
			Parse_Error( &parser->m_info, "Cannot specify 'streamable' for 'watermap'." );
			imageDefFlags = 0;
		}
	}
	if ( !strcmp( token.text, "composite" ) )
	{
		Parse_ExpectTokenType( &parser->m_info, &token, TOKEN_LPAREN );
		Material_ParseComposite( parser, texdef, imageDefFlags );
	}
	else if ( !Material_ParseMapType( &token, &parser->m_info, texdef, imageDefFlags ) )
	{
		Parse_ErrorExpected( &parser->m_info, "'streamable', 'composite', 'map', 'cubemap', 'volmap' or 'watermap'", token.text );
	}
	Parse_ReadString( &parser->m_info, &token );
	texdef->format = Image_FormatFromString( token.text );
	Parse_ExpectTokenType( &parser->m_info, &token, TOKEN_COLON );
	Parse_ReadString( &parser->m_info, &token );
	texdef->semantic = StringToEnum( token.text, s_semanticNames, ARRAY_COUNT( s_semanticNames ), "unknown texture semantic '%s'" );
}

/*
=============
Material_AddTexture
=============
*/
static int Material_AddTexture( Parse *parse, const char *name )
{
	TokenBuffer<256> token;
	int textureIndex;

	for ( textureIndex = 0; textureIndex < s_compile.material.textureCount; textureIndex++ )
	{
		if ( !stricmp( name, s_compile.material.textures[textureIndex].name ) )
			( (Parser *)parse )->Error( va( "Texture '%s' already specified", s_compile.material.textures[textureIndex].name ) );
	}
	if ( s_compile.material.textureCount == MAX_MATERIAL_TEXTURES )
		( (Parser *)parse )->Error( va( "Cannot have more than %i textures in a material", MAX_MATERIAL_TEXTURES ) );

	Parse_ExpectTokenType( parse, &token, TOKEN_ASSIGN );
#line 1173
	sanityCheck( textureIndex == s_compile.material.textureCount );
	Material_ParseTextureDef( (Parser *)parse, &s_compile.material.textures[textureIndex] );
	s_compile.material.textures[textureIndex].name = strdup( name );
	s_compile.material.textureCount++;
	Parse_ExpectTokenType( parse, &token, TOKEN_SEMICOLON );
	return 0;
}

/*
=============
Material_ParseTextureTable
=============
*/
static int Material_ParseTextureTable( Parse *parse, Token *token )
{
	Parse_ExpectTokenType( parse, token, TOKEN_LBRACE );
	for ( ;; )
	{
		( (Parser *)parse )->GetToken( token );
		if ( token->type == TOKEN_RBRACE )
			break;
		if ( token->type != TOKEN_STRING )
			Parse_ErrorExpected( parse, "a string or '}'", token->text );
		Material_AddTexture( parse, token->text );
	}
	return 0;
}

static const ParseKeyword s_keywords[] =
{
	{ "allocLightmap", Material_ParseAllocLightmap },
	{ "allocReflectionProbe", Material_ParseAllocReflectionProbe },
	{ "alphaTest", Material_ParseAlphaTest },
	{ "blendFunc", Material_ParseBlendFuncRgb },
	{ "clamp", Material_ParseClamp },
	{ "colorWrite", Material_ParseColorWrite },
	{ "constantTable", Material_ParseConstantTable },
	{ "cull", Material_ParseCullFace },
	{ "depthTest", Material_ParseDepthFunc },
	{ "depthWrite", Material_ParseDepthWrite },
	{ "forModel", Material_ParseForModel },
	{ "forWorld", Material_ParseForWorld },
	{ "hasEditorMaterial", Material_ParseHasEditorMaterial },
	{ "polygonOffset", Material_ParsePolygonOffset },
	{ "refBlend", Material_ParseRefBlend },
	{ "refCubeImage", Material_ParseRefCubeImage },
	{ "refImage", Material_ParseRefImage },
	{ "separateAlphaBlendFunc", Material_ParseSeparateAlphaBlendFunc },
	{ "sort", Material_ParseSort },
	{ "stencil", Material_ParseStencil },
	{ "stencilFunc", Material_ParseStencilFunc },
	{ "stencilOp", Material_ParseStencilOp },
	{ "techniqueSet", Material_ParseTechniqueSet },
	{ "tessSize", Material_ParseTessSize },
	{ "textureAtlas", Material_ParseTextureAtlas },
	{ "textureTable", Material_ParseTextureTable },
};

/*
=============
Material_ParseKeyword
=============
*/
#ifdef MATERIAL_XENON_EXPORTS
#line 216 "c:\\trees\\cod3\\cod3src\\converters\\material\\parse.h"
template<typename T>
inline int Parse_DispatchKeyword( Parse *parse, Token *token, const T *table, int count )
{
	int low;
	int high;
	int mid;
	int cmp;

	high = count - 1;
	low = 0;
	while ( low <= high )
	{
		mid = ( low + high ) >> 1;
		cmp = stricmp( token->text, table[mid].name );
		if ( !cmp )
		{
			assert( table[mid].function );
			return table[mid].function( parse, token );
		}
		if ( cmp < 0 )
			high = mid - 1;
		else
			low = mid + 1;
	}
	return -1;
}
#line 1838 "C:\\Trees\\cod3\\cod3src\\converters\\material\\compile.cpp"

#endif
static bool Material_ParseKeyword( Parse *parse )
{
	TokenBuffer<256> token;

	if ( !((Parser *)parse)->AtEnd() )
	{
		if ( ((Parser *)parse)->GetToken( token ) == TOKEN_NAME && !Parse_DispatchKeyword( parse, token, s_keywords, ARRAY_COUNT( s_keywords ) ) )
			return true;
		((Parser *)parse)->UngetToken();
	}
	return false;
}

/*
=============
Material_Compile
=============
*/
void Material_Compile( FILE *fp, const char *text, ConvertValue *cv )
{
	Parser parser;
	char *materialName;

#line 1628
	assert( text );
	materialName = NULL;
	try
	{
		s_compile.cv = cv;
		memset( &s_compile.material, 0, sizeof( s_compile.material ) );
		Material_SetInfoParms( &s_compile.material.properties, cv );
		Material_SetUsage( &s_compile.material, cv );
		parser.SetText( text );
		parser.SetName( NULL );
		parser.SetRawWords( false );
		parser.SetAllowComments( false );
		parser.SetEvaluate( false );
		parser.SetAllowFunctions( true );
		parser.SetAllowConstants( true );
		parser.SetAllowEscapes( false );
		parser.SetUseExceptions( 1 );
		while ( Material_ParseKeyword( &parser.m_info ) )
			;
		Material_CheckKeys( &parser.m_info );
		materialName = strdup( Image_GetNameWithoutDirPrefix( cv ) );
		Material_Write( fp, materialName );
		free( materialName );
	}
	catch ( Exception &e )
	{
		free( materialName );
		throw e;
	}
}
