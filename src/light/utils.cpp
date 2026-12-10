/*
===========================================================================
Converter path, formatting and file utilities.
===========================================================================
*/
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "../shared/assertive.h"
#include "../shared/format_limits.h"
#include "../shared/utils.h"
#include "convert_value.h"
#include "../shared/convert_utils_types.h"

__declspec( dllimport ) inline void breakpoint() { __asm { int 3 } }

/*
Dead-code reconstruction (not original source).
The shared converter utility unit (converters/shared/utils.cpp, the file its
assertion messages name). IsHex and GetValues are the original names; the
other function names are descriptive. Functions this converter does not
call are discarded by the linker.
*/

void Com_Printf(int channel, const char *format, ...) {
    va_list argptr;
    va_start(argptr, format);
    vprintf(format, argptr);
    va_end(argptr);
}

char *FindExtension( char *name ) {
	char *extension;

	extension = 0;
	for ( ; *name; name++ ) {
		if ( *name == '.' ) {
			extension = name + 1;
		} else if ( *name == '/' || *name == '\\' ) {
			extension = 0;
		}
	}
	if ( extension ) {
		return extension;
	}
	return name;
}

const char *SkipPath( const char *path ) {
	const char *last;

	last = path;
	for ( ; *path; path++ ) {
		if ( *path == '/' || *path == '\\' ) {
			last = path + 1;
		}
	}
	return last;
}

char *FindLastSubstring(const char *str, const char *sub) {
    char *found;
    char *last;
#line 70 "\\trees\\cod3-ref\\cod3src\\converters\\shared\\utils.cpp"
    assert(str);
    assert(sub);
    assert(sub[0]);
    last = NULL;
    for (found = strstr(str, sub); found; found = strstr(found + 1, sub)) {
        last = found;
#line 83
        sanityCheck(found[0]);
    }
    return last;
}

int LoadRawFile( const char *filename, char **raw ) {
	FILE *fp;
	int size;
	int bytesRead;

#line 96 "\\trees\\cod3-ref\\cod3src\\converters\\shared\\utils.cpp"
	assert( filename );
	assert( raw );

	*raw = 0;
	fp = fopen( filename, "rb" );
	if ( !fp ) {
		throw va( "file '%s' not found", filename );
	}
	fseek( fp, 0, SEEK_END );
	size = ftell( fp );
	fseek( fp, 0, SEEK_SET );
	*raw = new char[size + 1];
	if ( !*raw ) {
		throw va( "Out of memory reading file %s of size %i", filename, size );
	}
	bytesRead = fread( *raw, 1, size, fp );
	fclose( fp );
	if ( bytesRead != size ) {
		throw ( breakpoint(), va( "error reading file '%s'", filename ) );
	}
	return size;
}

void GetValues(ConvertValue *cv, const KeyValue *keyValues)
{
    const KeyValue *kv;
    ConvertValue *value;
    const char *string;

    for (kv = keyValues; kv->key; kv++)
    {
        value = cv->GetValue(kv->key);
        if (!value)
            throw (breakpoint(), va("Couldn't get value for key \"%s\"", kv->key));
        string = value->GetString();
        if (!string)
            throw (breakpoint(), va("Couldn't get value for key \"%s\"", kv->key));
        *kv->value = string;
    }
}

void CreatePath( const char *path ) {
	char dir[MAX_PATH];
	char *p;

	strncpy( dir, path, sizeof( dir ) );
	dir[sizeof( dir ) - 1] = 0;
	for ( p = dir; *p; p++ ) {
		if ( *p == '/' || *p == '\\' ) {
			if ( p != dir && p[-1] != ':' ) {
				*p = 0;
				CreateDirectoryA( dir, NULL );
			}
			*p = '\\';
		}
	}
}

char *Com_Tokenize(char *string, char delimiter) {
    static char *next;
    char *start;
    if (!string) {
        string = next;
        if (!string) {
            return NULL;
        }
    }
    start = string;
    while (*string && *string != delimiter) {
        string++;
    }
    if (*string) {
        *string = 0;
        next = string + 1;
        return start;
    }
    if (start == string) {
        start = NULL;
    }
    next = NULL;
    return start;
}

static char temp_buffer[MAX_VA_STRING];
static char string[MAX_VA_STRING];
static int index = 0;


char *va(const char *format, ...) {
    va_list argptr;
    char *buf;
    int len;

    va_start(argptr, format);
    vsprintf(temp_buffer, format, argptr);
    va_end(argptr);
    len = strlen(temp_buffer);
#line 211 "\\trees\\cod3-ref\\cod3src\\converters\\shared\\utils.cpp"
    assert(len < MAX_VA_STRING);
    if (len + index >= MAX_VA_STRING - 1) {
        index = 0;
    }
    buf = &string[index];
    memcpy(buf, temp_buffer, len + 1);
    index += len + 1;
    return buf;
}

FILE *OpenSubAssetFile(const char *filename, const char *name, const char *type) {
    FILE *subAssetFile;
    subAssetFile = fopen(filename, "w");
    if (!subAssetFile) {
        throw (breakpoint(), va("Could not open SubAsset file \"%s\" for writing.", filename));
    }
    fprintf(subAssetFile, "{\n \"%s\" ( \"%s\" )\n {\n", name, type);
    return subAssetFile;
}

void WriteSubAssetString(FILE *subAssetFile, const char *key, const char *value) {
#line 243
    assert(subAssetFile != NULL);
    fprintf(subAssetFile, "  \"%s\" \"%s\"\n", key, value);
}

void WriteSubAssetHex(FILE *subAssetFile, const char *key, unsigned value) {
#line 250
    assert(subAssetFile != NULL);
    fprintf(subAssetFile, "  \"%s\" \"%08x\"\n", key, value);
}

void BeginSubAssetString(FILE *subAssetFile, const char *key) {
#line 257
    assert(subAssetFile != NULL);
    fprintf(subAssetFile, "  \"%s\" \"", key);
}

void EndSubAssetString(FILE *subAssetFile) {
#line 264
    assert(subAssetFile != NULL);
    fprintf(subAssetFile, "\"\n");
}

void CloseSubAssetFile(FILE *subAssetFile) {
#line 271
    assert(subAssetFile != NULL);
    fprintf(subAssetFile, " }\n}\n");
    fclose(subAssetFile);
}

static inline int IsHex(char value) {
    return (value >= '0' && value <= '9') || (value >= 'a' && value <= 'f');
}

static inline int HexDigitValue(byte value) {
#line 285
    assert(IsHex( value ));
    if (value >= '0' && value <= '9') {
        return value - '0';
    }
    return value - 'a' + 10;
}

void HexStringToBinary(const char *string, byte **binaryData, int *binaryDataLen) {
    const char *end;
    byte *data;
    int length;
#line 301
    assert(string);
    assert(binaryData);
    assert(binaryDataLen);
    for (end = string; IsHex(end[0]) && IsHex(end[1]); end += 2) {
    }
    length = (end - string) / 2;
    data = (byte *)malloc(length);
#line 314
    assert(data);
    *binaryData = data;
    *binaryDataLen = length;
    while (string != end) {
        *data = (HexDigitValue(string[0]) << 4) + HexDigitValue(string[1]);
        string += 2;
        data++;
    }
}

void SwapShortInPlace(short *value) {
    short result = *value;
    byte *bytes = (byte *)&result;
    byte first = bytes[0];
    bytes[0] = bytes[1];
    bytes[1] = first;
    *value = result;
}

void SwapLongInPlace(int *value) {
    int result = *value;
    byte *bytes = (byte *)&result;
    byte first = bytes[0];
    byte second = bytes[1];
    bytes[0] = bytes[3];
    bytes[1] = bytes[2];
    bytes[2] = second;
    bytes[3] = first;
    *value = result;
}

void SwapUnsignedShortInPlace(unsigned short *value) {
    SwapShortInPlace((short *)value);
}

void SwapFloatInPlace(float *value) {
    SwapLongInPlace((int *)value);
}

void CopyNormalizedPath( const char *src, char *dest, int destSize ) {
	int i;

	destSize--;
	for ( i = 0; src[i] && i < destSize; i++ ) {
		if ( src[i] == '\\' ) {
			dest[i] = '/';
		} else if ( src[i] >= 'A' && src[i] <= 'Z' ) {
			dest[i] = src[i] + 'a' - 'A';
		} else {
			dest[i] = src[i];
		}
	}
	dest[i] = 0;
}

int StringToEnum( const char *string, const EnumName *names, int count, const char *errorFormat ) {
	int i;

	for ( i = 0; i < count; i++ ) {
		if ( !strcmp( string, names[i].name ) ) {
			return names[i].value;
		}
	}
	throw va( errorFormat, string );
}

void TouchTargetFile( ConvertValue *cv, const char *path ) {
	HANDLE file;
	SYSTEMTIME systemTime;
	FILETIME fileTime;

	cv->AddUnchangedTargetFile( path );
	file = CreateFileA( path, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL );
	if ( file == INVALID_HANDLE_VALUE ) {
		return;
	}
	GetSystemTime( &systemTime );
	SystemTimeToFileTime( &systemTime, &fileTime );
	SetFileTime( file, &fileTime, &fileTime, &fileTime );
	CloseHandle( file );
}

static int s_targetPlatform = 0;

void SetTargetPlatform( int platform ) {
	s_targetPlatform = platform;
}

int GetTargetPlatform() {
	return s_targetPlatform;
}

bool IsTargetPlatformXenon() {
	return s_targetPlatform == CONVERTER_PLATFORM_XENON;
}

int I_strcmp(const char *str0, const char *str1) {
    return strcmp(str0, str1);
}

int I_stricmp(const char *str0, const char *str1) {
    return stricmp(str0, str1);
}

char *I_strstr(const char *str, const char *sub) {
    return strstr(str, sub);
}

void I_strncpyz(char *dest, const char *src, int destsize) {
#line 458 "\\trees\\cod3-ref\\cod3src\\converters\\shared\\utils.cpp"
    assert(src);
    assert(dest);
    assertWithInt(destsize >= 1, destsize);
    strncpy(dest, src, destsize - 1);
    dest[destsize - 1] = 0;
}

const char *GetExeDirectory()
{
    static char buffer[256];
    DWORD length;

    if (!buffer[0])
    {
        HMODULE module = GetModuleHandleA(NULL);
        length = GetModuleFileNameA(module, buffer, sizeof(buffer));
        if (length == sizeof(buffer))
            length = sizeof(buffer) - 1;
        while (length && buffer[length] != '\\' && buffer[length] != '/' && buffer[length] != ':')
            length--;
        buffer[length] = 0;
    }
    return buffer;
}
