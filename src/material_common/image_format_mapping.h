#ifndef IMAGE_FORMAT_MAPPING_H
#define IMAGE_FORMAT_MAPPING_H

// light.dll includes this header after its own revision of image.h, which has the same guard.
#ifndef IMAGE_H
#include "image.h"
#endif

struct ImageFormatMapping {
	int iwiFormat;
	D3DFORMAT srcFormat;
	D3DFORMAT dstFormat;		// D3DFMT_UNKNOWN = this source can't be written in this .iwi format
	const char *error;
};

extern const ImageFormatMapping s_mappings[];

#endif
