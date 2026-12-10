#ifndef MATERIAL_IMAGE_MIPMAP_H
#define MATERIAL_IMAGE_MIPMAP_H
#include "image_types.h"

float Vec3Normalize( float v[3] );

template<bool CLAMP>
static inline int Image_ClampOrWrap( int coord, int size )
{
	if ( CLAMP )
		return I_clamp( coord, 0, size - 1 );
	return (coord + size) % size;
}

template<class Pixel, int CHANNEL_COUNT, bool CLAMP_U, bool CLAMP_V, bool GAMMA>
static float Image_FilterMipPixel( const Pixel *inImage, int outX, int outY,
	int inWidth, int inHeight, int channel )
{
	const double filter[4][4] =
	{
		{ 0.6 * 0.6, -0.6 * 3.3, -0.6 * 3.3, 0.6 * 0.6 },
		{ -0.6 * 3.3, 3.3 * 3.3, 3.3 * 3.3, -0.6 * 3.3 },
		{ -0.6 * 3.3, 3.3 * 3.3, 3.3 * 3.3, -0.6 * 3.3 },
		{ 0.6 * 0.6, -0.6 * 3.3, -0.6 * 3.3, 0.6 * 0.6 }
	};
	double color = 0.0;
	double weight = 0.0;
	int i, j;
	for ( i = 0; i != 4; i++ )
	{
		for ( j = 0; j != 4; j++ )
		{
			int x = (2 * outX - 1) + j;
			int y = (2 * outY - 1) + i;
			int sourceX, sourceY;
			sourceX = Image_ClampOrWrap<CLAMP_U>( x, inWidth );
			sourceY = Image_ClampOrWrap<CLAMP_V>( y, inHeight );
			double sampleWeight = filter[i][j];
			double sample = inImage[(sourceY * inWidth + sourceX) * CHANNEL_COUNT + channel];
			if ( GAMMA )
				sample = Image_SrgbToLinear( sample );
			color += sample * sampleWeight;
			weight += sampleWeight;
		}
	}
	if ( GAMMA )
		return Image_LinearToSrgb( color / weight );
	return color / weight;
}

template<class Pixel, int CHANNEL_COUNT, int MIN_VALUE, int MAX_VALUE, bool CLAMP_U, bool CLAMP_V>
static void Image_ResampleNormalMip( const Pixel *inImage, int inWidth, int inHeight,
	Pixel *outImage, int outWidth, int outHeight )
{
	int x, y, channel;
	for ( y = 0; y < outHeight; y++ )
	{
		for ( x = 0; x < outWidth; x++ )
		{
			float color[CHANNEL_COUNT];
			for ( channel = 0; channel != CHANNEL_COUNT; channel++ )
				color[channel] = Image_FilterMipPixel<Pixel, CHANNEL_COUNT, CLAMP_U, CLAMP_V, false>( inImage, x, y, inWidth, inHeight, channel );
			for ( channel = 0; channel != 3; channel++ )
				color[channel] = (color[channel] - MIN_VALUE) * 2.0f / 255.0f - 1.0f;
			Vec3Normalize( color );
			for ( channel = 0; channel != 3; channel++ )
				color[channel] = (color[channel] + 1.0f) * 0.5f * 255.0f + MIN_VALUE;
			for ( channel = 0; channel != CHANNEL_COUNT; channel++ )
			{
				int value = (int)(color[channel] + 0.5f);
				outImage[(y * outWidth + x) * CHANNEL_COUNT + channel] = value < MIN_VALUE ? MIN_VALUE : (value < MAX_VALUE ? value : MAX_VALUE);
			}
		}
	}
}

template<class Pixel, int CHANNEL_COUNT, int MIN_VALUE, int MAX_VALUE, bool CLAMP_U, bool CLAMP_V>
static void Image_ResampleColorMip( const Pixel *inImage, int inWidth, int inHeight,
	Pixel *outImage, int outWidth, int outHeight )
{
	int x, y, channel;
	for ( y = 0; y < outHeight; y++ )
	{
		for ( x = 0; x < outWidth; x++ )
		{
			float color[CHANNEL_COUNT];
			for ( channel = 0; channel != CHANNEL_COUNT; channel++ )
			{
				if ( CHANNEL_COUNT == 4 && channel == 3 )
					color[channel] = Image_FilterMipPixel<Pixel, CHANNEL_COUNT, CLAMP_U, CLAMP_V, false>( inImage, x, y, inWidth, inHeight, channel );
				else
					color[channel] = Image_FilterMipPixel<Pixel, CHANNEL_COUNT, CLAMP_U, CLAMP_V, true>( inImage, x, y, inWidth, inHeight, channel );
			}
			for ( channel = 0; channel != CHANNEL_COUNT; channel++ )
			{
				int value = (int)(color[channel] + 0.5f);
				outImage[(y * outWidth + x) * CHANNEL_COUNT + channel] = value < MIN_VALUE ? MIN_VALUE : (value < MAX_VALUE ? value : MAX_VALUE);
			}
		}
	}
}

template<class Pixel, int CHANNEL_COUNT, int MIN_VALUE, int MAX_VALUE>
static void Image_ResampleNormalMip( const Pixel *inImage, int inWidth, int inHeight,
	Pixel *outImage, int outWidth, int outHeight, unsigned imageDefFlags )
{
	if ( imageDefFlags & IMGDEF_CLAMP_U )
	{
		if ( imageDefFlags & IMGDEF_CLAMP_V )
			Image_ResampleNormalMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, true, true>( inImage, inWidth, inHeight, outImage, outWidth, outHeight );
		else
			Image_ResampleNormalMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, true, false>( inImage, inWidth, inHeight, outImage, outWidth, outHeight );
	}
	else
	{
		if ( imageDefFlags & IMGDEF_CLAMP_V )
			Image_ResampleNormalMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, false, true>( inImage, inWidth, inHeight, outImage, outWidth, outHeight );
		else
			Image_ResampleNormalMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, false, false>( inImage, inWidth, inHeight, outImage, outWidth, outHeight );
	}
}

template<class Pixel, int CHANNEL_COUNT, int MIN_VALUE, int MAX_VALUE>
static void Image_ResampleColorMip( const Pixel *inImage, int inWidth, int inHeight,
	Pixel *outImage, int outWidth, int outHeight, unsigned imageDefFlags )
{
	if ( imageDefFlags & IMGDEF_CLAMP_U )
	{
		if ( imageDefFlags & IMGDEF_CLAMP_V )
			Image_ResampleColorMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, true, true>( inImage, inWidth, inHeight, outImage, outWidth, outHeight );
		else
			Image_ResampleColorMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, true, false>( inImage, inWidth, inHeight, outImage, outWidth, outHeight );
	}
	else
	{
		if ( imageDefFlags & IMGDEF_CLAMP_V )
			Image_ResampleColorMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, false, true>( inImage, inWidth, inHeight, outImage, outWidth, outHeight );
		else
			Image_ResampleColorMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, false, false>( inImage, inWidth, inHeight, outImage, outWidth, outHeight );
	}
}

template<class Pixel, int CHANNEL_COUNT, int MIN_VALUE, int MAX_VALUE>
void Image_MipMapLevel( Pixel *inImage, int inWidth, int inHeight, unsigned imageDefFlags )
{
	bool normalMap = (imageDefFlags & IMGDEF_NORMALMAP) != 0;
	int outWidth, outHeight, outSize;
	Pixel *outImage;
#line 582 "C:\\Trees\\cod3\\cod3src\\converters\\material\\image_load.cpp"
	assert( inWidth > 1 || inHeight > 1 );
	outWidth = inWidth >> 1;
	outHeight = inHeight >> 1;
	if ( !outWidth )
		outWidth = 1;
	if ( !outHeight )
		outHeight = 1;
	outSize = outWidth * outHeight * CHANNEL_COUNT;
	outImage = (Pixel *)malloc( outSize );
#line 594
	assert( outImage );
	if ( normalMap )
		Image_ResampleNormalMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE>( inImage, inWidth, inHeight, outImage, outWidth, outHeight, imageDefFlags );
	else
		Image_ResampleColorMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE>( inImage, inWidth, inHeight, outImage, outWidth, outHeight, imageDefFlags );
	memcpy( inImage, outImage, outSize );
	free( outImage );
}

template<class Pixel, int CHANNEL_COUNT, int MIN_VALUE, int MAX_VALUE>
static void Image_MipMap( Pixel *inImage, int inWidth, int inHeight, unsigned imageDefFlags,
	int atlasRows, int atlasColumns )
{
	int tileWidth, tileHeight;
	int outTileWidth, outTileHeight;
	int outWidth, outHeight;
	Pixel *tempSpace;
	int row, column, y;

	imageDefFlags |= 0x60;
#line 652
	assertWithInt( atlasColumns > 0, atlasColumns );
	assertWithInt( atlasRows > 0, atlasRows );
	if ( atlasColumns == 1 && atlasRows == 1 )
	{
		Image_MipMapLevel<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE>( inImage, inWidth, inHeight, imageDefFlags );
		return;
	}
#line 661
	assert( atlasColumns > 1 || atlasRows > 1 );
	tileWidth = inWidth / atlasColumns;
	tileHeight = inHeight / atlasRows;
	outTileWidth = tileWidth >> 1;
	outTileHeight = tileHeight >> 1;
	if ( outTileWidth < 1 || outTileHeight < 1 )
	{
		Image_MipMapLevel<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE>( inImage, inWidth, inHeight, imageDefFlags );
		return;
	}
	outWidth = inWidth >> 1;
	outHeight = inHeight >> 1;
#line 680
	assertWithInt( outWidth >= 1, outWidth );
	assertWithInt( outHeight >= 1, outHeight );
	tempSpace = (Pixel *)malloc( inWidth * inHeight * CHANNEL_COUNT );
#line 684
	assert( tempSpace );
	{
		Pixel *tileImage = tempSpace;
		for ( row = 0; row != atlasRows; row++ )
		{
			for ( column = 0; column != atlasColumns; column++ )
			{
				Pixel *src = &inImage[(row * tileHeight * inWidth + column * tileWidth) * CHANNEL_COUNT];
				Pixel *dst = tileImage;
				for ( y = 0; y != tileHeight; y++ )
				{
					memcpy( dst, src, tileWidth * CHANNEL_COUNT );
					src += inWidth * CHANNEL_COUNT;
					dst += tileWidth * CHANNEL_COUNT;
				}
				Image_MipMapLevel<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE>( tileImage, tileWidth, tileHeight, imageDefFlags );
				tileImage += tileWidth * tileHeight * CHANNEL_COUNT;
			}
		}
	}
	{
		Pixel *tileImage = tempSpace;
		for ( row = 0; row != atlasRows; row++ )
		{
			for ( column = 0; column != atlasColumns; column++ )
			{
				Pixel *src = tileImage;
				Pixel *dst = &inImage[(row * outTileHeight * outWidth + column * outTileWidth) * CHANNEL_COUNT];
				for ( y = 0; y != outTileHeight; y++ )
				{
					memcpy( dst, src, outTileWidth * CHANNEL_COUNT );
					src += outTileWidth * CHANNEL_COUNT;
					dst += outWidth * CHANNEL_COUNT;
				}
				tileImage += tileWidth * tileHeight * CHANNEL_COUNT;
			}
		}
	}
	free( tempSpace );
}

#endif
