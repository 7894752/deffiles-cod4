/* Cubemap face orientation shared by the image converters. */
#include "../material_common/r_cubemap_utils.h"
#include "cubemap_math.h"

#define CUBE_MAP_HIGH_MIP_SIZE 64
#define DEG2RAD(a) ((a) * (3.14159265358979323846f / 180.0f))

static vec3_t cubeMapDirs[6][CUBE_MAP_HIGH_MIP_SIZE][CUBE_MAP_HIGH_MIP_SIZE];
static bool cubeMapDirsInitialized = false;

static void R_TransposeCubemapFace( unsigned int *pixels, int size )
{
	int i, j;
	unsigned int temp;

	for ( i = 1; i < size; i++ )
	{
		for ( j = 0; j < i; j++ )
		{
			temp = pixels[j * size + i];
			pixels[j * size + i] = pixels[i * size + j];
			pixels[i * size + j] = temp;
		}
	}
}

static void R_FlipCubemapFaceHorizontal( unsigned int *pixels, int size )
{
	int row;
	int i;
	unsigned int temp;

	for ( row = 0; row < size; row++ )
	{
		unsigned int *line = pixels + row * size;
		unsigned int *right = line + size - 1;
		int halfWidth = size / 2;
		for ( i = 0; i < halfWidth; i++ )
		{
			temp = line[i];
			line[i] = right[-i];
			right[-i] = temp;
		}
	}
}

void R_FlipCubemapFaceVertical( unsigned int *pixels, int size )
{
	int column;
	int i;
	unsigned int temp;

	int lastRow = ( size - 1 ) * size;
	for ( column = 0; column < size; column++ )
	{
		unsigned int *line = &pixels[column];
		for ( i = 0; i < size / 2; i++ )
		{
			temp = line[i * size];
			line[i * size] = line[lastRow - i * size];
			line[lastRow - i * size] = temp;
		}
	}
}

void R_OrientCubemapFaces( unsigned int *pixels[6], int size )
{
	R_TransposeCubemapFace( pixels[0], size );
	R_TransposeCubemapFace( pixels[1], size );
	R_FlipCubemapFaceHorizontal( pixels[1], size );
	R_FlipCubemapFaceVertical( pixels[1], size );
	R_FlipCubemapFaceVertical( pixels[2], size );
	R_FlipCubemapFaceHorizontal( pixels[3], size );
	R_TransposeCubemapFace( pixels[4], size );
	R_TransposeCubemapFace( pixels[5], size );
}

static void Image_CubeMapDir( int face, vec3_t dir )
{
	switch ( face )
	{
	case 0: Vec3Set( dir, 1, 0, 0 ); break;
	case 1: Vec3Set( dir, -1, 0, 0 ); break;
	case 2: Vec3Set( dir, 0, 1, 0 ); break;
	case 3: Vec3Set( dir, 0, -1, 0 ); break;
	case 4: Vec3Set( dir, 0, 0, 1 ); break;
	case 5: Vec3Set( dir, 0, 0, -1 ); break;
	default:
#line 166 "\\trees\\cod3-ref\\cod3src\\src\\gfx_d3d\\r_cubemap_utils.cpp"
		assertFail( va( "Image_CubeMapDir: unknown face %d", face ) );
		break;
	}
}

static void Image_CubeMapDir( int face, int x, int y, int size, vec3_t dir )
{
	float scale;

	switch ( face )
	{
	case 0: Vec3Set( dir, size - 1, size - y - 1, size - x - 1 ); break;
	case 1: Vec3Set( dir, 0, size - y - 1, x ); break;
	case 2: Vec3Set( dir, x, size - 1, y ); break;
	case 3: Vec3Set( dir, x, 0, size - y - 1 ); break;
	case 4: Vec3Set( dir, x, size - y - 1, size - 1 ); break;
	case 5: Vec3Set( dir, size - x - 1, size - y - 1, 0 ); break;
	default:
#line 206
		assertFail( va( "Image_CubeMapDir: unknown face %d", face ) );
		break;
	}
	scale = 1.0f / (size - 1);
	dir[0] = 2 * (dir[0] * scale) - 1;
	dir[1] = 2 * (dir[1] * scale) - 1;
	dir[2] = 2 * (dir[2] * scale) - 1;
	Vec3Normalize( dir );
}


static void Image_AddCubeMapSample( const vec3_t dir, int face, int x, int y,
	unsigned char *sourcePixels[6][15], int sourceSize, float cosineLimit,
	vec4_t color, float *weight )
{
	float cosine;
	float sampleWeight;
	const unsigned char *pixel;
	vec4_t sampleColor;

	cosine = Vec3Dot( cubeMapDirs[face][y][x], dir );
	if ( !(cosine > cosineLimit) )
		return;
	sampleWeight = cosine - cosineLimit;
	pixel = &sourcePixels[face][0][(y * sourceSize + x) * 4];
	sampleColor[0] = pixel[0] * (1.0f / 255.0f);
	sampleColor[1] = pixel[1] * (1.0f / 255.0f);
	sampleColor[2] = pixel[2] * (1.0f / 255.0f);
	sampleColor[3] = pixel[3] * (1.0f / 255.0f);
	color[0] += sampleWeight * sampleColor[0];
	color[1] += sampleWeight * sampleColor[1];
	color[2] += sampleWeight * sampleColor[2];
	color[3] += sampleWeight * sampleColor[3];
	*weight += sampleWeight;
}

static void Image_FilterCubeMapPixel( const vec3_t dir, unsigned char *outPixel,
	unsigned char *sourcePixels[6][15], int sourceSize, float cosineLimit )
{
	float weight = 0;
	vec4_t color = { 0, 0, 0, 0 };
	float inverseWeight;
	int face, x, y, channel;

	for ( face = 0; face < 6; face++ )
	{
		for ( y = 0; y < sourceSize; y++ )
		{
			for ( x = 0; x < sourceSize; x++ )
				Image_AddCubeMapSample( dir, face, x, y, sourcePixels, sourceSize, cosineLimit, color, &weight );
		}
	}
#line 256
	sanityCheck( weight > 0.0f );
	inverseWeight = 1.0f / weight;
	for ( channel = 0; channel < 4; channel++ )
	{
		color[channel] *= inverseWeight;
		if ( color[channel] > 1.0f )
			color[channel] = 1.0f;
		outPixel[channel] = (unsigned char)(color[channel] * 255.0f);
	}
}

static float Image_CubeMapMipCosine( int mipSize )
{
	switch ( mipSize )
	{
	case 32: return cos( DEG2RAD( 5 ) );
	case 16: return cos( DEG2RAD( 11 ) );
	case 8: return cos( DEG2RAD( 22 ) );
	case 4: return cos( DEG2RAD( 45 ) );
	case 2: return cos( DEG2RAD( 90 ) );
	case 1: return cos( DEG2RAD( 180 ) );
	default:
#line 295
		assertFail( va( "ERROR: mipSize %d unexpected for cube map", mipSize ) );
		return cos( DEG2RAD( 5 ) );
	}
}

enum CubeMapEdge
{
	CUBE_X0,
	CUBE_X1,
	CUBE_Y0,
	CUBE_Y1
};

unsigned char *Image_CubeMapEdgePixel( unsigned char *pixels, int pos, int size, int edge )
{
	switch ( edge )
	{
	case CUBE_X0: return pixels + 4 * (pos * size);
	case CUBE_X1: return pixels + 4 * ((pos + 1) * size - 1);
	case CUBE_Y0: return pixels + 4 * pos;
	case CUBE_Y1: return pixels + 4 * ((size - 1) * size + pos);
	default:
#line 328
		assertFail( va( "Unhandled edge %d", edge ) );
		return 0;
	}
}

void Image_StitchCubeMapEdge( unsigned char *pixels0, unsigned char *pixels1,
	int size, int edge0, int edge1, int reverse )
{
	int i;
	for ( i = 0; i < size; i++ )
	{
		int j = reverse == 1 ? size - i - 1 : i;
		unsigned char *p0 = Image_CubeMapEdgePixel( pixels0, i, size, edge0 );
		unsigned char *p1 = Image_CubeMapEdgePixel( pixels1, j, size, edge1 );
		int channel;
		for ( channel = 0; channel < 4; channel++ )
		{
			p0[channel] = (p0[channel] + p1[channel]) / 2;
			p1[channel] = p0[channel];
		}
	}
}

unsigned char *Image_CubeMapCornerPixel( unsigned char *pixels, int coordx, int coordy, int size )
{
	int x, y;
#line 372
	assert( ( coordx == CUBE_X0 || coordx == CUBE_X1 ) && ( coordy == CUBE_Y0 || coordy == CUBE_Y1 ) );
	switch ( coordx )
	{
	case CUBE_X0: x = 0; break;
	case CUBE_X1: x = size - 1; break;
	default:
#line 385
		assertFail( va( "Unhandled coordx %d", coordx ) );
		return 0;
	}
	switch ( coordy )
	{
	case CUBE_Y0: y = 0; break;
	case CUBE_Y1: y = size - 1; break;
	default:
#line 401
		assertFail( va( "Unhandled coordy %d", coordy ) );
		return 0;
	}
	return pixels + 4 * (y * size + x);
}

void Image_StitchCubeMapCorner( unsigned char *pixels0, unsigned char *pixels1,
	unsigned char *pixels2, int size, int coordx0, int coordy0, int coordx1, int coordy1,
	int coordx2, int coordy2 )
{
	unsigned char *p0 = Image_CubeMapCornerPixel( pixels0, coordx0, coordy0, size );
	unsigned char *p1 = Image_CubeMapCornerPixel( pixels1, coordx1, coordy1, size );
	unsigned char *p2 = Image_CubeMapCornerPixel( pixels2, coordx2, coordy2, size );
	int channel;
	for ( channel = 0; channel < 4; channel++ )
	{
		p0[channel] = (unsigned char)((p0[channel] + p1[channel] + p2[channel]) * (1.0f / 3.0f));
		p1[channel] = p0[channel];
		p2[channel] = p0[channel];
	}
}

void Image_StitchCubeMapLastMip( unsigned char *pixels[6][15], int mipLevel )
{
	int channel, face;
	for ( channel = 0; channel < 4; channel++ )
	{
		float color = 0.0f;
		for ( face = 0; face < 6; face++ )
			color += pixels[face][mipLevel][channel];
		for ( face = 0; face < 6; face++ )
			pixels[face][mipLevel][channel] = (unsigned char)(color * (1.0f / 6.0f));
	}
}

void Image_StitchCubeMapMipmap( unsigned char *pixels[6][15], int mipLevel, int size )
{
	if ( size == 1 )
	{
		Image_StitchCubeMapLastMip( pixels, mipLevel );
		return;
	}
	Image_StitchCubeMapCorner( pixels[0][mipLevel], pixels[4][mipLevel], pixels[2][mipLevel], size, CUBE_X0, CUBE_Y0, CUBE_X1, CUBE_Y0, CUBE_X1, CUBE_Y1 );
	Image_StitchCubeMapCorner( pixels[0][mipLevel], pixels[4][mipLevel], pixels[3][mipLevel], size, CUBE_X0, CUBE_Y1, CUBE_X1, CUBE_Y1, CUBE_X1, CUBE_Y0 );
	Image_StitchCubeMapCorner( pixels[0][mipLevel], pixels[5][mipLevel], pixels[2][mipLevel], size, CUBE_X1, CUBE_Y0, CUBE_X0, CUBE_Y0, CUBE_X1, CUBE_Y0 );
	Image_StitchCubeMapCorner( pixels[0][mipLevel], pixels[5][mipLevel], pixels[3][mipLevel], size, CUBE_X1, CUBE_Y1, CUBE_X0, CUBE_Y1, CUBE_X1, CUBE_Y1 );
	Image_StitchCubeMapCorner( pixels[1][mipLevel], pixels[4][mipLevel], pixels[2][mipLevel], size, CUBE_X1, CUBE_Y0, CUBE_X0, CUBE_Y0, CUBE_X0, CUBE_Y1 );
	Image_StitchCubeMapCorner( pixels[1][mipLevel], pixels[4][mipLevel], pixels[3][mipLevel], size, CUBE_X1, CUBE_Y1, CUBE_X0, CUBE_Y1, CUBE_X0, CUBE_Y0 );
	Image_StitchCubeMapCorner( pixels[1][mipLevel], pixels[5][mipLevel], pixels[2][mipLevel], size, CUBE_X0, CUBE_Y0, CUBE_X1, CUBE_Y0, CUBE_X0, CUBE_Y0 );
	Image_StitchCubeMapCorner( pixels[1][mipLevel], pixels[5][mipLevel], pixels[3][mipLevel], size, CUBE_X0, CUBE_Y1, CUBE_X1, CUBE_Y1, CUBE_X0, CUBE_Y1 );
	Image_StitchCubeMapEdge( pixels[0][mipLevel], pixels[4][mipLevel], size, CUBE_X0, CUBE_X1, 0 );
	Image_StitchCubeMapEdge( pixels[0][mipLevel], pixels[5][mipLevel], size, CUBE_X1, CUBE_X0, 0 );
	Image_StitchCubeMapEdge( pixels[0][mipLevel], pixels[2][mipLevel], size, CUBE_Y0, CUBE_X1, 1 );
	Image_StitchCubeMapEdge( pixels[0][mipLevel], pixels[3][mipLevel], size, CUBE_Y1, CUBE_X1, 0 );
	Image_StitchCubeMapEdge( pixels[1][mipLevel], pixels[2][mipLevel], size, CUBE_Y0, CUBE_X0, 0 );
	Image_StitchCubeMapEdge( pixels[1][mipLevel], pixels[3][mipLevel], size, CUBE_Y1, CUBE_X0, 1 );
	Image_StitchCubeMapEdge( pixels[1][mipLevel], pixels[4][mipLevel], size, CUBE_X1, CUBE_X0, 0 );
	Image_StitchCubeMapEdge( pixels[1][mipLevel], pixels[5][mipLevel], size, CUBE_X0, CUBE_X1, 0 );
	Image_StitchCubeMapEdge( pixels[3][mipLevel], pixels[4][mipLevel], size, CUBE_Y0, CUBE_Y1, 0 );
	Image_StitchCubeMapEdge( pixels[3][mipLevel], pixels[5][mipLevel], size, CUBE_Y1, CUBE_Y1, 1 );
	Image_StitchCubeMapEdge( pixels[2][mipLevel], pixels[4][mipLevel], size, CUBE_Y1, CUBE_Y0, 0 );
	Image_StitchCubeMapEdge( pixels[2][mipLevel], pixels[5][mipLevel], size, CUBE_Y0, CUBE_Y0, 1 );
}


void Image_InitCubeMapDirs()
{
	int face, x, y;

	if ( cubeMapDirsInitialized )
		return;
	cubeMapDirsInitialized = true;
	for ( face = 0; face < 6; face++ )
	{
		for ( y = 0; y < CUBE_MAP_HIGH_MIP_SIZE; y++ )
		{
			for ( x = 0; x < CUBE_MAP_HIGH_MIP_SIZE; x++ )
				Image_CubeMapDir( face, x, y, CUBE_MAP_HIGH_MIP_SIZE, cubeMapDirs[face][y][x] );
		}
	}
}

void Image_GenerateCubeMip( unsigned char *outPixels, int size,
	unsigned char *sourcePixels[6][15], int sourceSize, int face )
{
	int mipSize;
	float cosineLimit;
	vec3_t dir;
	int x, y;

#line 520
	assert( size > 1 );
#line 522
	assert( sourceSize == CUBE_MAP_HIGH_MIP_SIZE );
	mipSize = size >> 1;
	cosineLimit = Image_CubeMapMipCosine( mipSize );
	if ( mipSize == 1 )
	{
		Image_CubeMapDir( face, dir );
		Image_FilterCubeMapPixel( dir, outPixels, sourcePixels, sourceSize, cosineLimit );
		return;
	}
	for ( y = 0; y < mipSize; y++ )
	{
		for ( x = 0; x < mipSize; x++ )
		{
			Image_CubeMapDir( face, x, y, mipSize, dir );
			Image_FilterCubeMapPixel( dir, &outPixels[(y * mipSize + x) * 4], sourcePixels, sourceSize, cosineLimit );
		}
	}
}
