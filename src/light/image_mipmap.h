#ifndef LIGHT_IMAGE_MIPMAP_H
#define LIGHT_IMAGE_MIPMAP_H

float Vec3Normalize( float v[3] );

inline int I_clamp( int val, int lo, int hi ) { if ( val < lo ) return lo; if ( val >= hi ) return hi; return val; }
static inline double Image_GammaFromLinear( double v ) { return pow( v, 1.0 / 2.2 ); }
template<bool GAMMA>
static inline double Image_ApplyGammaIn( double v ) { return GAMMA ? Image_LinearFromGamma( v ) : v; }

template<class Pixel, int CHANNEL_COUNT, bool CLAMP_U, bool CLAMP_V, bool GAMMA>
static double Image_FilterMipPixel( const Pixel *inImage, int outX, int outY,
	int inWidth, int inHeight, int channel )
{
	const double filter[4][4] =
	{
		{ 0.6 * 0.6, -0.6 * 3.3, -0.6 * 3.3, 0.6 * 0.6 },
		{ -0.6 * 3.3, 3.3 * 3.3, 3.3 * 3.3, -0.6 * 3.3 },
		{ -0.6 * 3.3, 3.3 * 3.3, 3.3 * 3.3, -0.6 * 3.3 },
		{ 0.6 * 0.6, -0.6 * 3.3, -0.6 * 3.3, 0.6 * 0.6 }
	};
	assert( CHANNEL_COUNT == 1 || CHANNEL_COUNT == 4 );
	double color = 0.0;
	double weight = 0.0;
	int maxY = inHeight - 1;
	int i, j;
	for ( i = 0; i != 4; i++ )
	{
		for ( j = 0; j != 4; j++ )
		{
			int x = 2 * outX + j - 1;
			int y = 2 * outY + i - 1;
			int sourceX, sourceY;
			if ( CLAMP_U )
				sourceX = I_clamp( x, 0, inWidth - 1 );
			else
				sourceX = (x + inWidth) % inWidth;
			if ( CLAMP_V )
				sourceY = I_clamp( y, 0, maxY );
			else
				sourceY = (y + inHeight) % inHeight;
			double sampleWeight = filter[i][j];
			double sample = inImage[(sourceY * inWidth + sourceX) * CHANNEL_COUNT + channel];
			sample = Image_ApplyGammaIn<GAMMA>( sample );
			color += sample * sampleWeight;
			weight += sampleWeight;
		}
	}
	if ( GAMMA )
		return Image_GammaFromLinear( color / weight );
	return color / weight;
}

template<class Pixel, int CHANNEL_COUNT, int MIN_VALUE, int MAX_VALUE,
	bool NORMAL_MAP, bool CLAMP_U, bool CLAMP_V>
static void Image_ResampleMip( const Pixel *inImage, int inWidth, int inHeight,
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
				if ( NORMAL_MAP || (CHANNEL_COUNT == 4 && channel == 3) )
					color[channel] = (float)Image_FilterMipPixel<Pixel, CHANNEL_COUNT, CLAMP_U, CLAMP_V, false>( inImage, x, y, inWidth, inHeight, channel );
				else
					color[channel] = (float)Image_FilterMipPixel<Pixel, CHANNEL_COUNT, CLAMP_U, CLAMP_V, !NORMAL_MAP>( inImage, x, y, inWidth, inHeight, channel );
			}
			if ( NORMAL_MAP )
			{
				for ( channel = 0; channel != 3; channel++ )
				{
					color[channel] -= MIN_VALUE;
					color[channel] *= 2.0f / 255.0f;
					color[channel] -= 1.0f;
				}
				Vec3Normalize( color );
				for ( channel = 0; channel != 3; channel++ )
				{
					color[channel] = (color[channel] * 0.5f + 0.5f) * 255.0f + MIN_VALUE;
				}
			}
			for ( channel = 0; channel != CHANNEL_COUNT; channel++ )
			{
				int value = (int)(color[channel] + 0.5f);
				outImage[(y * outWidth + x) * CHANNEL_COUNT + channel] = value < MIN_VALUE ? MIN_VALUE : (value < MAX_VALUE ? value : MAX_VALUE);
			}
		}
	}
}

template<class Pixel, int CHANNEL_COUNT, int MIN_VALUE, int MAX_VALUE, bool NORMAL_MAP>
static void Image_ResampleMip( const Pixel *inImage, int inWidth, int inHeight,
	Pixel *outImage, int outWidth, int outHeight, unsigned imageDefFlags )
{
	if ( imageDefFlags & 0x20 )
	{
		if ( imageDefFlags & 0x40 )
			Image_ResampleMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, NORMAL_MAP, true, true>( inImage, inWidth, inHeight, outImage, outWidth, outHeight );
		else
			Image_ResampleMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, NORMAL_MAP, true, false>( inImage, inWidth, inHeight, outImage, outWidth, outHeight );
	}
	else
	{
		if ( imageDefFlags & 0x40 )
			Image_ResampleMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, NORMAL_MAP, false, true>( inImage, inWidth, inHeight, outImage, outWidth, outHeight );
		else
			Image_ResampleMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, NORMAL_MAP, false, false>( inImage, inWidth, inHeight, outImage, outWidth, outHeight );
	}
}

template<class Pixel, int CHANNEL_COUNT, int MIN_VALUE, int MAX_VALUE>
void Image_MipMapLevel( Pixel *inImage, int inWidth, int inHeight, unsigned imageDefFlags )
{
	bool normalMap = (imageDefFlags & 4) != 0;
	int outWidth, outHeight, outSize;
	Pixel *outImage;
#line 582 "\\trees\\cod3-ref\\cod3src\\converters\\material\\image_load.cpp"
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
		Image_ResampleMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, true>( inImage, inWidth, inHeight, outImage, outWidth, outHeight, imageDefFlags );
	else
		Image_ResampleMip<Pixel, CHANNEL_COUNT, MIN_VALUE, MAX_VALUE, false>( inImage, inWidth, inHeight, outImage, outWidth, outHeight, imageDefFlags );
	memcpy( inImage, outImage, outSize );
	free( outImage );
}

template<class Pixel, int CHANNEL_COUNT, int MIN_VALUE, int MAX_VALUE>
static void Image_MipMap( Pixel *inImage, int inWidth, int inHeight, unsigned imageDefFlags, int atlasRows, int atlasColumns )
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
