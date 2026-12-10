/*
===========================================================================
Call of Duty 4 converter tools.
Shared file, string, subasset and binary conversion utilities.
===========================================================================
*/

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "assertive.h"
#include "../format_limits.h"
#include "../utils.h"
#include "../../convert_value.h"

#include "../convert_utils_types.h"

/* aitype.dll and mptype.dll were built from the converter project folders (relative source path), the other
   converters from the C:\Trees checkout. */
#if defined( AITYPE_EXPORTS ) || defined( MPTYPE_EXPORTS )
#define UTILS_SOURCE_PATH "..\\shared\\utils.cpp"
#else
#define UTILS_SOURCE_PATH "C:\\Trees\\cod3\\cod3src\\converters\\shared\\utils.cpp"
#endif

extern "C" void __cdecl __debugbreak(void);
/*
=============
breakpoint
=============
*/
void breakpoint() { __debugbreak(); }

/*
Dead-code reconstruction (not original source).
The shared converter utility unit (converters/shared/utils.cpp, the file its
assertion messages name). IsHex and GetValues are the original names; the
other function names are descriptive. Functions this converter does not
call are discarded by the linker.
*/

/*
=============
Com_Printf
=============
*/
void Com_Printf(int channel, const char *format, ...) {
    va_list argptr;
    va_start(argptr, format);
    vprintf(format, argptr);
    va_end(argptr);
}

/*
=============
FindExtension
=============
*/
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

/*
=============
SkipPath
=============
*/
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

/*
=============
FindLastSubstring
=============
*/
const char *FindLastSubstring(const char *str, const char *sub) {
    const char *found;
    const char *last;
#line 70 UTILS_SOURCE_PATH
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

/*
=============
LoadRawFile
=============
*/
int LoadRawFile( const char *filename, char **raw ) {
	FILE *fp;
	int size;
	int bytesRead;

#line 96 UTILS_SOURCE_PATH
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

/*
=============
GetValues
=============
*/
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

/*
=============
CreatePath
=============
*/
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

/*
=============
Com_Tokenize
=============
*/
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

/*
=============
va
=============
*/
char *va(const char *format, ...) {
    static int index;
    va_list argptr;
    char *buf;
    int len;

    va_start(argptr, format);
    vsprintf(temp_buffer, format, argptr);
    va_end(argptr);
    len = strlen(temp_buffer);
#line 211 UTILS_SOURCE_PATH
    assert(len < MAX_VA_STRING);
    if (len + index >= MAX_VA_STRING - 1) {
        index = 0;
    }
    buf = &string[index];
    memcpy(buf, temp_buffer, len + 1);
    index += len + 1;
    return buf;
}

/*
=============
OpenSubAssetFile
=============
*/
FILE *OpenSubAssetFile(const char *filename, const char *name, const char *type) {
    FILE *subAssetFile;
    subAssetFile = fopen(filename, "w");
    if (!subAssetFile) {
        throw (breakpoint(), va("Could not open SubAsset file \"%s\" for writing.", filename));
    }
    fprintf(subAssetFile, "{\n \"%s\" ( \"%s\" )\n {\n", name, type);
    return subAssetFile;
}

/*
=============
WriteSubAssetString
=============
*/
void WriteSubAssetString(FILE *subAssetFile, const char *key, const char *value) {
#line 243
    assert(subAssetFile != NULL);
    fprintf(subAssetFile, "  \"%s\" \"%s\"\n", key, value);
}

/*
=============
WriteSubAssetHex
=============
*/
void WriteSubAssetHex(FILE *subAssetFile, const char *key, unsigned value) {
#line 250
    assert(subAssetFile != NULL);
    fprintf(subAssetFile, "  \"%s\" \"%08x\"\n", key, value);
}

/*
=============
BeginSubAssetString
=============
*/
void BeginSubAssetString(FILE *subAssetFile, const char *key) {
#line 257
    assert(subAssetFile != NULL);
    fprintf(subAssetFile, "  \"%s\" \"", key);
}

/*
=============
EndSubAssetString
=============
*/
void EndSubAssetString(FILE *subAssetFile) {
#line 264
    assert(subAssetFile != NULL);
    fprintf(subAssetFile, "\"\n");
}

/*
=============
CloseSubAssetFile
=============
*/
void CloseSubAssetFile(FILE *subAssetFile) {
#line 271
    assert(subAssetFile != NULL);
    fprintf(subAssetFile, " }\n}\n");
    fclose(subAssetFile);
}

/*
=============
IsHex
=============
*/
static inline int IsHex(char value) {
    return (value >= '0' && value <= '9') || (value >= 'a' && value <= 'f');
}

/*
=============
HexDigitValue
=============
*/
static inline byte HexDigitValue(byte value) {
#line 285
    assert(IsHex( value ));
    if (value >= '0' && value <= '9') {
        return value - '0';
    }
    return value - 'a' + 10;
}

/*
=============
HexStringToBinary
=============
*/
void HexStringToBinary(const char *string, byte **binaryData, int *binaryDataLen) {
    const char *end;
    const char *current;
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
    current = string;
    while (current != end) {
        *data = (HexDigitValue(current[0]) << 4) + HexDigitValue(current[1]);
        current += 2;
        data++;
    }
}

/*
=============
SwapShortInPlace
=============
*/
void SwapShortInPlace(short *value) {
    union { short value; byte bytes[2]; } result;
    result.value = *value;
    byte first = result.bytes[0];
    result.bytes[0] = result.bytes[1];
    result.bytes[1] = first;
    *value = result.value;
}

/*
=============
SwapLongInPlace
=============
*/
void SwapLongInPlace(int *value) {
    int result = *value;
    byte *bytes = (byte *)&result;
    byte first = bytes[0];
    bytes[0] = bytes[3];
    bytes[3] = first;
    first = bytes[1];
    bytes[1] = bytes[2];
    bytes[2] = first;
    *value = result;
}

/*
=============
SwapUnsignedShortInPlace
=============
*/
void SwapUnsignedShortInPlace(unsigned short *value) {
    SwapShortInPlace((short *)value);
}

/*
=============
SwapFloatInPlace
=============
*/
void SwapFloatInPlace(float *value) {
    SwapLongInPlace((int *)value);
}

/*
=============
CopyNormalizedPath
=============
*/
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

/*
=============
StringToEnum
=============
*/
int StringToEnum( const char *string, const EnumName *names, int count, const char *errorFormat ) {
	int i;

	for ( i = 0; i < count; i++ ) {
		if ( !strcmp( string, names[i].name ) ) {
			return names[i].value;
		}
	}
	throw va( errorFormat, string );
}

/*
=============
TouchTargetFile
=============
*/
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

/*
=============
I_strcmp
=============
*/
int I_strcmp(const char *str0, const char *str1) {
    return strcmp(str0, str1);
}

/*
=============
I_stricmp
=============
*/
int I_stricmp(const char *str0, const char *str1) {
    return stricmp(str0, str1);
}

/*
=============
I_strstr
=============
*/
const char *I_strstr(const char *str, const char *sub) {
    return strstr(str, sub);
}

/*
=============
I_strncpyz
=============
*/
void I_strncpyz(char *dest, const char *src, int destsize) {
#line 458 UTILS_SOURCE_PATH
    assert(src);
    assert(dest);
    assertWithInt(destsize >= 1, destsize);
    strncpy(dest, src, destsize - 1);
    dest[destsize - 1] = 0;
}

/*
=============
GetExeDirectory
=============
*/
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
