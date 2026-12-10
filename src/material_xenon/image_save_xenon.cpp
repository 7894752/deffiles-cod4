#include <algorithm>
#include <windows.h>
#define LIGHT_XENON_D3DFORMAT_H
#include <d3d9.h>
#include <xgraphics.h>

#include "image.h"
#include "exceptions.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>

#include "image_format_mapping.h"

const ImageFormatMapping s_mappings[] =
{
	{ IMG_FORMAT_BITMAP_RGBA, D3DFMT_A8R8G8B8, D3DFMT_A8R8G8B8, NULL },
	{ IMG_FORMAT_BITMAP_RGBA, D3DFMT_X8R8G8B8, D3DFMT_UNKNOWN, "refusing to write RGBA; source has no alpha channel" },
	{ IMG_FORMAT_BITMAP_RGBA, D3DFMT_A8L8, D3DFMT_UNKNOWN, "refusing to write RGBA; source is grayscale with alpha" },
	{ IMG_FORMAT_BITMAP_RGBA, D3DFMT_L8, D3DFMT_UNKNOWN, "refusing to write RGBA; source is grayscale" },
	{ IMG_FORMAT_BITMAP_RGBA, D3DFMT_DXT1, D3DFMT_UNKNOWN, "refusing to write RGBA; source is DXT1" },
	{ IMG_FORMAT_BITMAP_RGBA, D3DFMT_DXT3, D3DFMT_UNKNOWN, "refusing to write RGBA; source is DXT3" },
	{ IMG_FORMAT_BITMAP_RGBA, D3DFMT_DXT5, D3DFMT_UNKNOWN, "refusing to write RGBA; source is DXT5" },
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_BITMAP_RGBA, D3DFMT_DXN, D3DFMT_UNKNOWN, "refusing to write RGBA; source is DXN" },
#endif
	{ IMG_FORMAT_BITMAP_RGB, D3DFMT_A8R8G8B8, D3DFMT_UNKNOWN, "refusing to write RGB; source has an alpha channel" },
	{ IMG_FORMAT_BITMAP_RGB, D3DFMT_X8R8G8B8, D3DFMT_X8R8G8B8, NULL },
	{ IMG_FORMAT_BITMAP_RGB, D3DFMT_A8L8, D3DFMT_UNKNOWN, "refusing to write RGB; source is grayscale with alpha" },
	{ IMG_FORMAT_BITMAP_RGB, D3DFMT_L8, D3DFMT_UNKNOWN, "refusing to write RGB; source is grayscale" },
	{ IMG_FORMAT_BITMAP_RGB, D3DFMT_DXT1, D3DFMT_UNKNOWN, "refusing to write RGB; source is DXT1" },
	{ IMG_FORMAT_BITMAP_RGB, D3DFMT_DXT3, D3DFMT_UNKNOWN, "refusing to write RGB; source is DXT3" },
	{ IMG_FORMAT_BITMAP_RGB, D3DFMT_DXT5, D3DFMT_UNKNOWN, "refusing to write RGB; source is DXT5" },
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_BITMAP_RGB, D3DFMT_DXN, D3DFMT_UNKNOWN, "refusing to write RGB; source is DXN" },
#endif
	{ IMG_FORMAT_BITMAP_LUMINANCE_ALPHA, D3DFMT_A8R8G8B8, D3DFMT_UNKNOWN, "refusing to write LA; source is full color with alpha" },
	{ IMG_FORMAT_BITMAP_LUMINANCE_ALPHA, D3DFMT_X8R8G8B8, D3DFMT_UNKNOWN, "refusing to write LA; source is full color" },
	{ IMG_FORMAT_BITMAP_LUMINANCE_ALPHA, D3DFMT_A8L8, D3DFMT_A8L8, NULL },
	{ IMG_FORMAT_BITMAP_LUMINANCE_ALPHA, D3DFMT_L8, D3DFMT_UNKNOWN, "refusing to write LA; source is grayscale but has no alpha" },
	{ IMG_FORMAT_BITMAP_LUMINANCE_ALPHA, D3DFMT_DXT1, D3DFMT_UNKNOWN, "refusing to write LA; source is DXT1" },
	{ IMG_FORMAT_BITMAP_LUMINANCE_ALPHA, D3DFMT_DXT3, D3DFMT_UNKNOWN, "refusing to write LA; source is DXT3" },
	{ IMG_FORMAT_BITMAP_LUMINANCE_ALPHA, D3DFMT_DXT5, D3DFMT_UNKNOWN, "refusing to write LA; source is DXT5" },
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_BITMAP_LUMINANCE_ALPHA, D3DFMT_DXN, D3DFMT_UNKNOWN, "refusing to write LA; source is DXN" },
#endif
	{ IMG_FORMAT_BITMAP_LUMINANCE, D3DFMT_A8R8G8B8, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is full color with alpha" },
	{ IMG_FORMAT_BITMAP_LUMINANCE, D3DFMT_X8R8G8B8, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is full color" },
	{ IMG_FORMAT_BITMAP_LUMINANCE, D3DFMT_A8L8, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is grayscale with alpha" },
	{ IMG_FORMAT_BITMAP_LUMINANCE, D3DFMT_L8, D3DFMT_L8, NULL },
	{ IMG_FORMAT_BITMAP_LUMINANCE, D3DFMT_DXT1, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is DXT1" },
	{ IMG_FORMAT_BITMAP_LUMINANCE, D3DFMT_DXT3, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is DXT3" },
	{ IMG_FORMAT_BITMAP_LUMINANCE, D3DFMT_DXT5, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is DXT5" },
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_BITMAP_LUMINANCE, D3DFMT_DXN, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is DXN" },
#endif
	{ IMG_FORMAT_BITMAP_ALPHA, D3DFMT_A8R8G8B8, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is full color with alpha" },
	{ IMG_FORMAT_BITMAP_ALPHA, D3DFMT_X8R8G8B8, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is full color" },
	{ IMG_FORMAT_BITMAP_ALPHA, D3DFMT_A8L8, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is grayscale with alpha" },
	{ IMG_FORMAT_BITMAP_ALPHA, D3DFMT_L8, D3DFMT_L8, NULL },
	{ IMG_FORMAT_BITMAP_ALPHA, D3DFMT_DXT1, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is DXT1" },
	{ IMG_FORMAT_BITMAP_ALPHA, D3DFMT_DXT3, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is DXT3" },
	{ IMG_FORMAT_BITMAP_ALPHA, D3DFMT_DXT5, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is DXT5" },
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_BITMAP_ALPHA, D3DFMT_DXN, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is DXN" },
#endif
	{ IMG_FORMAT_WAVELET_RGBA, D3DFMT_A8R8G8B8, D3DFMT_A8R8G8B8, NULL },
	{ IMG_FORMAT_WAVELET_RGBA, D3DFMT_X8R8G8B8, D3DFMT_UNKNOWN, "refusing to write RGBA; source has no alpha channel" },
	{ IMG_FORMAT_WAVELET_RGBA, D3DFMT_A8L8, D3DFMT_UNKNOWN, "refusing to write RGBA; source is grayscale with alpha" },
	{ IMG_FORMAT_WAVELET_RGBA, D3DFMT_L8, D3DFMT_UNKNOWN, "refusing to write RGBA; source is grayscale" },
	{ IMG_FORMAT_WAVELET_RGBA, D3DFMT_DXT1, D3DFMT_UNKNOWN, "refusing to write RGBA; source is DXT1" },
	{ IMG_FORMAT_WAVELET_RGBA, D3DFMT_DXT3, D3DFMT_UNKNOWN, "refusing to write RGBA; source is DXT3" },
	{ IMG_FORMAT_WAVELET_RGBA, D3DFMT_DXT5, D3DFMT_UNKNOWN, "refusing to write RGBA; source is DXT5" },
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_WAVELET_RGBA, D3DFMT_DXN, D3DFMT_UNKNOWN, "refusing to write RGBA; source is DXN" },
#endif
	{ IMG_FORMAT_WAVELET_RGB, D3DFMT_A8R8G8B8, D3DFMT_UNKNOWN, "refusing to write RGB; source has an alpha channel" },
	{ IMG_FORMAT_WAVELET_RGB, D3DFMT_X8R8G8B8, D3DFMT_X8R8G8B8, NULL },
	{ IMG_FORMAT_WAVELET_RGB, D3DFMT_A8L8, D3DFMT_UNKNOWN, "refusing to write RGB; source is grayscale with alpha" },
	{ IMG_FORMAT_WAVELET_RGB, D3DFMT_L8, D3DFMT_UNKNOWN, "refusing to write RGB; source is grayscale" },
	{ IMG_FORMAT_WAVELET_RGB, D3DFMT_DXT1, D3DFMT_UNKNOWN, "refusing to write RGB; source is DXT1" },
	{ IMG_FORMAT_WAVELET_RGB, D3DFMT_DXT3, D3DFMT_UNKNOWN, "refusing to write RGB; source is DXT3" },
	{ IMG_FORMAT_WAVELET_RGB, D3DFMT_DXT5, D3DFMT_UNKNOWN, "refusing to write RGB; source is DXT5" },
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_WAVELET_RGB, D3DFMT_DXN, D3DFMT_UNKNOWN, "refusing to write RGB; source is DXN" },
#endif
	{ IMG_FORMAT_WAVELET_LUMINANCE_ALPHA, D3DFMT_A8R8G8B8, D3DFMT_UNKNOWN, "refusing to write LA; source is full color with alpha" },
	{ IMG_FORMAT_WAVELET_LUMINANCE_ALPHA, D3DFMT_X8R8G8B8, D3DFMT_UNKNOWN, "refusing to write LA; source is full color" },
	{ IMG_FORMAT_WAVELET_LUMINANCE_ALPHA, D3DFMT_A8L8, D3DFMT_A8L8, NULL },
	{ IMG_FORMAT_WAVELET_LUMINANCE_ALPHA, D3DFMT_L8, D3DFMT_UNKNOWN, "refusing to write LA; source is grayscale but has no alpha" },
	{ IMG_FORMAT_WAVELET_LUMINANCE_ALPHA, D3DFMT_DXT1, D3DFMT_UNKNOWN, "refusing to write LA; source is DXT1" },
	{ IMG_FORMAT_WAVELET_LUMINANCE_ALPHA, D3DFMT_DXT3, D3DFMT_UNKNOWN, "refusing to write LA; source is DXT3" },
	{ IMG_FORMAT_WAVELET_LUMINANCE_ALPHA, D3DFMT_DXT5, D3DFMT_UNKNOWN, "refusing to write LA; source is DXT5" },
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_WAVELET_LUMINANCE_ALPHA, D3DFMT_DXN, D3DFMT_UNKNOWN, "refusing to write LA; source is DXN" },
#endif
	{ IMG_FORMAT_WAVELET_LUMINANCE, D3DFMT_A8R8G8B8, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is full color with alpha" },
	{ IMG_FORMAT_WAVELET_LUMINANCE, D3DFMT_X8R8G8B8, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is full color" },
	{ IMG_FORMAT_WAVELET_LUMINANCE, D3DFMT_A8L8, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is grayscale with alpha" },
	{ IMG_FORMAT_WAVELET_LUMINANCE, D3DFMT_L8, D3DFMT_L8, NULL },
	{ IMG_FORMAT_WAVELET_LUMINANCE, D3DFMT_DXT1, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is DXT1" },
	{ IMG_FORMAT_WAVELET_LUMINANCE, D3DFMT_DXT3, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is DXT3" },
	{ IMG_FORMAT_WAVELET_LUMINANCE, D3DFMT_DXT5, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is DXT5" },
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_WAVELET_LUMINANCE, D3DFMT_DXN, D3DFMT_UNKNOWN, "refusing to write LUMINANCE; source is DXN" },
#endif
	{ IMG_FORMAT_WAVELET_ALPHA, D3DFMT_A8R8G8B8, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is full color with alpha" },
	{ IMG_FORMAT_WAVELET_ALPHA, D3DFMT_X8R8G8B8, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is full color" },
	{ IMG_FORMAT_WAVELET_ALPHA, D3DFMT_A8L8, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is grayscale with alpha" },
	{ IMG_FORMAT_WAVELET_ALPHA, D3DFMT_L8, D3DFMT_L8, NULL },
	{ IMG_FORMAT_WAVELET_ALPHA, D3DFMT_DXT1, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is DXT1" },
	{ IMG_FORMAT_WAVELET_ALPHA, D3DFMT_DXT3, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is DXT3" },
	{ IMG_FORMAT_WAVELET_ALPHA, D3DFMT_DXT5, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is DXT5" },
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_WAVELET_ALPHA, D3DFMT_DXN, D3DFMT_UNKNOWN, "refusing to write ALPHA; source is DXN" },
#endif
	{ IMG_FORMAT_DXT1, D3DFMT_A8R8G8B8, D3DFMT_A8R8G8B8, NULL },
	{ IMG_FORMAT_DXT1, D3DFMT_X8R8G8B8, D3DFMT_A8R8G8B8, NULL },
	{ IMG_FORMAT_DXT1, D3DFMT_A8L8, D3DFMT_UNKNOWN, "refusing to write DXT1; source is grayscale with alpha" },
	{ IMG_FORMAT_DXT1, D3DFMT_L8, D3DFMT_A8R8G8B8, NULL },
	{ IMG_FORMAT_DXT1, D3DFMT_DXT1, D3DFMT_DXT1, NULL },
	{ IMG_FORMAT_DXT1, D3DFMT_DXT3, D3DFMT_UNKNOWN, "refusing to write DXT1; source is DXT3" },
	{ IMG_FORMAT_DXT1, D3DFMT_DXT5, D3DFMT_UNKNOWN, "refusing to write DXT1; source is DXT5" },
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_DXT1, D3DFMT_DXN, D3DFMT_UNKNOWN, "refusing to write DXT1; source is DXN" },
#endif
	{ IMG_FORMAT_DXT3, D3DFMT_A8R8G8B8, D3DFMT_A8R8G8B8, NULL },
	{ IMG_FORMAT_DXT3, D3DFMT_X8R8G8B8, D3DFMT_UNKNOWN, "refusing to write DXT3; source is full color without alpha" },
	{ IMG_FORMAT_DXT3, D3DFMT_A8L8, D3DFMT_A8R8G8B8, NULL },
	{ IMG_FORMAT_DXT3, D3DFMT_L8, D3DFMT_UNKNOWN, "refusing to write DXT3; source is grayscale without alpha" },
	{ IMG_FORMAT_DXT3, D3DFMT_DXT1, D3DFMT_UNKNOWN, "refusing to write DXT3; source is DXT1" },
	{ IMG_FORMAT_DXT3, D3DFMT_DXT3, D3DFMT_DXT3, NULL },
	{ IMG_FORMAT_DXT3, D3DFMT_DXT5, D3DFMT_UNKNOWN, "refusing to write DXT3; source is DXT5" },
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_DXT3, D3DFMT_DXN, D3DFMT_UNKNOWN, "refusing to write DXT3; source is DXN" },
#endif
	{ IMG_FORMAT_DXT5, D3DFMT_A8R8G8B8, D3DFMT_A8R8G8B8, NULL },
	{ IMG_FORMAT_DXT5, D3DFMT_X8R8G8B8, D3DFMT_UNKNOWN, "refusing to write DXT5; source is full color without alpha" },
	{ IMG_FORMAT_DXT5, D3DFMT_A8L8, D3DFMT_A8R8G8B8, NULL },
	{ IMG_FORMAT_DXT5, D3DFMT_L8, D3DFMT_UNKNOWN, "refusing to write DXT5; source is grayscale without alpha" },
	{ IMG_FORMAT_DXT5, D3DFMT_DXT1, D3DFMT_UNKNOWN, "refusing to write DXT5; source is DXT1" },
	{ IMG_FORMAT_DXT5, D3DFMT_DXT3, D3DFMT_UNKNOWN, "refusing to write DXT5; source is DXT3" },
	{ IMG_FORMAT_DXT5, D3DFMT_DXT5, D3DFMT_DXT5, NULL },
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_DXT5, D3DFMT_DXN, D3DFMT_UNKNOWN, "refusing to write DXT5; source is DXN" },
#endif
#if defined(CONVERTER_TARGET_XENON)
	{ IMG_FORMAT_DXN, D3DFMT_A8R8G8B8, D3DFMT_A8R8G8B8, NULL },
	{ IMG_FORMAT_DXN, D3DFMT_X8R8G8B8, D3DFMT_UNKNOWN, "refusing to write DXN; source is full color without alpha" },
	{ IMG_FORMAT_DXN, D3DFMT_A8L8, D3DFMT_A8R8G8B8, NULL },
	{ IMG_FORMAT_DXN, D3DFMT_L8, D3DFMT_UNKNOWN, "refusing to write DXN; source is grayscale without alpha" },
	{ IMG_FORMAT_DXN, D3DFMT_DXT1, D3DFMT_UNKNOWN, "refusing to write DXN; source is DXT1" },
	{ IMG_FORMAT_DXN, D3DFMT_DXT3, D3DFMT_UNKNOWN, "refusing to write DXN; source is DXT3" },
	{ IMG_FORMAT_DXN, D3DFMT_DXT5, D3DFMT_UNKNOWN, "refusing to write DXN; source is DXT5" },
	{ IMG_FORMAT_DXN, D3DFMT_DXN, D3DFMT_DXN, NULL },
#endif
	{ IMG_FORMAT_INVALID, D3DFMT_UNKNOWN, D3DFMT_UNKNOWN, NULL }
};

static void Image_ResizeIwiHeader( GfxImageFileHeader *header, int mipLevel )
{
	header->dimensions[0] = ((header->dimensions[0] - 1) >> mipLevel) + 1;
	header->dimensions[1] = ((header->dimensions[1] - 1) >> mipLevel) + 1;
	header->dimensions[2] = ((header->dimensions[2] - 1) >> mipLevel) + 1;
}

bool Image_CanStream( const GfxImage *img )
{
	if ( img->width < 16 || img->height < 16
		|| img->width * img->height * img->depth < 0x40000 )
		return false;
	if ( img->mipmapCount == 1 )
		return false;
	return true;
}

static void Image_WriteIwiHeader( FILE *fp, const GfxImageFileHeader *header )
{
	fwrite( header, sizeof( *header ), 1, fp );
}

static void Image_CopyBitmapWithAlpha( unsigned char *out, const unsigned char *in,
	int width, int height, int depth, const BitmapChannelMap *channelMap )
{
	int pixelIndex, channel;
	for ( pixelIndex = 0; pixelIndex < width * height * depth; pixelIndex++ )
	{
		for ( channel = 0; channel < channelMap->channelCount; channel++ )
			*out++ = in[channelMap->channelOffset[channel]];
		*out++ = 255;
		in += channelMap->bytesPerPixel;
	}
}

static void Image_WriteBitmapMip( FILE *fp, const GfxImage *img, int mipLevel,
	int faceCount, const BitmapChannelMap *channelMap )
{
	int width = max( 1, img->width >> mipLevel );
	int height = max( 1, img->height >> mipLevel );
	int depth = max( 1, img->depth >> mipLevel );
	int face, pixelIndex, channel;
	const unsigned char *pixels;
	for ( face = 0; face < faceCount; face++ )
	{
		pixels = img->pixels[face][mipLevel];
		for ( pixelIndex = 0; pixelIndex < width * height * depth; pixelIndex++ )
		{
			for ( channel = 0; channel < channelMap->channelCount; channel++ )
				fputc( pixels[channelMap->channelOffset[channel]], fp );
			pixels += channelMap->bytesPerPixel;
		}
	}
}

static void Image_WriteDxtMip( FILE *fp, const GfxImage *img, int mipLevel,
	int faceCount, int blockSize )
{
	int width = max( 1, img->width >> mipLevel );
	int height = max( 1, img->height >> mipLevel );
	int mipSize = ((height + 3) >> 2) * ((width + 3) >> 2) * blockSize;
	int face;
	for ( face = 0; face < faceCount; face++ )
		fwrite( img->pixels[face][mipLevel], 1, mipSize, fp );
}

static void Image_SwizzleMip( D3DFORMAT format, unsigned char *pixels, int width, int height )
{
	UINT blockWidth, blockHeight;
	XGGetBlockDimensions( XGGetGpuFormat( format ), &blockWidth, &blockHeight );
	int bitsPerPixel = XGBitsPerPixelFromFormat( format );
	UINT bytesPerBlock = (bitsPerPixel * blockWidth * blockHeight) >> 3;
	unsigned int mipSize = bitsPerPixel * width * height / 8;
	unsigned char *swizzled = (unsigned char *)malloc( mipSize );
	if ( !swizzled )
		throw Exception( "Image_SwizzleMip: Out of memory" );
	unsigned int i;
	if ( bytesPerBlock != 1 )
	{
		if ( bytesPerBlock == 4 )
		{
			for ( i = 0; i != mipSize / 4; i++ )
			{
				std::swap( pixels[i * 4], pixels[i * 4 + 3] );
				std::swap( pixels[i * 4 + 1], pixels[i * 4 + 2] );
			}
		}
		else
		{
			for ( i = 0; i != mipSize / 2; i++ )
			{
				std::swap( pixels[i * 2], pixels[i * 2 + 1] );
			}
		}
	}
	XGTileTextureLevel( width, height, 0, XGGetGpuFormat( format ), 0, swizzled, NULL,
		pixels, ((width - 1) / blockWidth + 1) * bytesPerBlock, NULL );
	memcpy( pixels, swizzled, mipSize );
	free( swizzled );
}

static void Image_SaveBitmap( FILE *fp, const GfxImage *img, int faceCount,
	const BitmapChannelMap *channelMap )
{
	int face;
	if ( img->format == D3DFMT_X8R8G8B8 )
	{
		int size = img->width * img->height * img->depth * 4;
		unsigned char *pixels = (unsigned char *)malloc( size );
		if ( !pixels )
			throw Exception( "Image_SaveBitmap: Out of memory" );
		for ( face = 0; face < faceCount; face++ )
		{
			Image_CopyBitmapWithAlpha( pixels, img->pixels[face][0], img->width,
				img->height, img->depth, channelMap );
			Image_SwizzleMip( D3DFMT_X8R8G8B8, pixels, img->width, img->height );
			fwrite( pixels, size, 1, fp );
		}
		free( pixels );
	}
	else
	{
		for ( face = 0; face < faceCount; face++ )
			Image_SwizzleMip( img->format, img->pixels[face][0], img->width, img->height );
		Image_WriteBitmapMip( fp, img, 0, faceCount, channelMap );
	}
}

void Image_WriteBitmap( FILE *fp, FILE *fpHighMip, GfxImageFileHeader *header,
	const GfxImage *img, const BitmapChannelMap *channelMap )
{
	int faceCount = Image_GetFaceCount( img );
	int firstMip;
	int mipLevel;
	unsigned int picmipIndex;
	Image_WriteIwiHeader( fp, header );
	if ( fpHighMip )
	{
		Image_SaveBitmap( fpHighMip, img, faceCount, channelMap );
		Image_ResizeIwiHeader( header, 1 );
		firstMip = 1;
	}
	else
		firstMip = 0;
	for ( mipLevel = img->mipmapCount - 1; mipLevel >= firstMip; mipLevel-- )
	{
		Image_WriteBitmapMip( fp, img, mipLevel, faceCount, channelMap );
		picmipIndex = mipLevel - firstMip;
		if ( picmipIndex < ARRAY_COUNT( header->fileSizeForPicmip ) )
			header->fileSizeForPicmip[picmipIndex] = ftell( fp );
	}
	for ( picmipIndex = img->mipmapCount - firstMip; picmipIndex < ARRAY_COUNT( header->fileSizeForPicmip ); picmipIndex++ )
		header->fileSizeForPicmip[picmipIndex] = header->fileSizeForPicmip[img->mipmapCount - firstMip - 1];
	fseek( fp, 0, SEEK_SET );
	Image_WriteIwiHeader( fp, header );
}

void Image_WriteDxt( FILE *fp, FILE *fpHighMip, GfxImageFileHeader *header,
	int blockSize, GfxImage *img )
{
	GfxImage *dxtImg;
	if ( img->format == D3DFMT_A8R8G8B8 )
		dxtImg = Image_CompressDxt( img, header->format );
	else
		dxtImg = img;
	int faceCount = Image_GetFaceCount( img );
	int firstMip;
	int face, mipLevel;
	unsigned int picmipIndex;
	Image_WriteIwiHeader( fp, header );
	if ( fpHighMip )
	{
		for ( face = 0; face < faceCount; face++ )
			Image_SwizzleMip( dxtImg->format, dxtImg->pixels[face][0], dxtImg->width, dxtImg->height );
		Image_WriteDxtMip( fpHighMip, dxtImg, 0, faceCount, blockSize );
		Image_ResizeIwiHeader( header, 1 );
		firstMip = 1;
	}
	else
		firstMip = 0;
	for ( mipLevel = dxtImg->mipmapCount - 1; mipLevel >= firstMip; mipLevel-- )
	{
		Image_WriteDxtMip( fp, dxtImg, mipLevel, faceCount, blockSize );
		picmipIndex = mipLevel - firstMip;
		if ( picmipIndex < ARRAY_COUNT( header->fileSizeForPicmip ) )
			header->fileSizeForPicmip[picmipIndex] = ftell( fp );
	}
	for ( picmipIndex = dxtImg->mipmapCount - firstMip; picmipIndex < ARRAY_COUNT( header->fileSizeForPicmip ); picmipIndex++ )
		header->fileSizeForPicmip[picmipIndex] = header->fileSizeForPicmip[dxtImg->mipmapCount - firstMip - 1];
	fseek( fp, 0, SEEK_SET );
	Image_WriteIwiHeader( fp, header );
	fclose( fp );
	if ( dxtImg != img )
		Image_Free( dxtImg );
}
