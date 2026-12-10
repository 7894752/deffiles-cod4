/*
===========================================================================
Call of Duty 4 converter tools.

Shared string, byte, color, bitfield, geometry, and utility helpers.
Dead-code reconstruction (not original source): no function in this unit is
called by material.dll and the linker discards them all. They still count:
the linker's folding of identical functions (/OPT:ICF) depends on the full
set of functions in the objects, and this set reproduces the original link.
The functions of the original unit are not known; these are stand-ins.
===========================================================================
*/
#include <windows.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

typedef struct qtime_s {
    int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst;
} qtime_t;

const char *Com_StringContains( const char *str1, const char *str2, int casesensitive ) {
    int len = (int)(strlen(str1) - strlen(str2));
    for (int i = 0; i <= len; i++, str1++) {
        int j;
        for (j = 0; str2[j]; j++) {
            if (casesensitive) { if (str1[j] != str2[j]) break; }
            else { if (toupper(str1[j]) != toupper(str2[j])) break; }
        }
        if (!str2[j]) return str1;
    }
    return NULL;
}

bool Com_Filter( const char *filter, const char *name, int casesensitive ) {
    char buf[1024];
    const char *ptr;
    int i, found;
    while (*filter) {
        if (*filter == '*') {
            filter++;
            for (i = 0; *filter; i++) {
                if (*filter == '*' || *filter == '?') break;
                buf[i] = *filter++;
            }
            buf[i] = '\0';
            if (strlen(buf)) {
                ptr = Com_StringContains(name, buf, casesensitive);
                if (!ptr) return false;
                name = ptr + strlen(buf);
            }
        } else if (*filter == '?') {
            filter++; name++;
        } else if (*filter == '[' && *(filter + 1) == '[') {
            filter++;
        } else if (*filter == '[') {
            filter++; found = false;
            while (*filter && !found) {
                if (*filter == ']' && *(filter + 1) != ']') break;
                if (*(filter + 1) == '-' && *(filter + 2) && (*(filter + 2) != ']' || *(filter + 3) == ']')) {
                    if (casesensitive) { if (*name >= *filter && *name <= *(filter + 2)) found = true; }
                    else { if (toupper(*name) >= toupper(*filter) && toupper(*name) <= toupper(*(filter + 2))) found = true; }
                    filter += 3;
                } else {
                    if (casesensitive) { if (*filter == *name) found = true; }
                    else { if (toupper(*filter) == toupper(*name)) found = true; }
                    filter++;
                }
            }
            if (!found) return false;
            while (*filter) { if (*filter == ']' && *(filter + 1) != ']') break; filter++; }
            filter++; name++;
        } else {
            if (casesensitive) { if (*filter != *name) return false; }
            else { if (toupper(*filter) != toupper(*name)) return false; }
            filter++; name++;
        }
    }
    return true;
}

bool Com_FilterPath( const char *filter, const char *name, int casesensitive ) {
    int i;
    char new_filter[64], new_name[64];
    for (i = 0; i < 63 && filter[i]; i++) new_filter[i] = (filter[i] == '\\' || filter[i] == ':') ? '/' : filter[i];
    new_filter[i] = '\0';
    for (i = 0; i < 63 && name[i]; i++) new_name[i] = (name[i] == '\\' || name[i] == ':') ? '/' : name[i];
    new_name[i] = '\0';
    return Com_Filter(new_filter, new_name, casesensitive);
}

int Com_HashKey( char *string, int maxlen ) {
    int hash = 0;
    for (int i = 0; i < maxlen && string[i] != '\0'; i++) hash += string[i] * (119 + i);
    return hash ^ (hash >> 10) ^ (hash >> 20);
}

int Com_RealTime( qtime_t *qtime ) {
    time_t t = time( NULL );
    if ( !qtime ) return (int)t;
    struct tm *tms = localtime( &t );
    if ( tms ) {
        qtime->tm_sec = tms->tm_sec; qtime->tm_min = tms->tm_min; qtime->tm_hour = tms->tm_hour;
        qtime->tm_mday = tms->tm_mday; qtime->tm_mon = tms->tm_mon; qtime->tm_year = tms->tm_year;
        qtime->tm_wday = tms->tm_wday; qtime->tm_yday = tms->tm_yday; qtime->tm_isdst = tms->tm_isdst;
    }
    return (int)t;
}

void Com_Memset( void *dest, const int val, const int count ) {
    memset( dest, val, count );
}

extern "C" void Com_Memcpy( void *dest, const void *src, const size_t count ) {
    memcpy( dest, src, count );
}

/* Unreferenced utility helpers (dead-code reconstruction, not original source). */
int I_clampInt( int val, int lo, int hi ) { return val < lo ? lo : (val > hi ? hi : val); }
unsigned int I_clampUInt( unsigned int val, unsigned int lo, unsigned int hi ) { return val < lo ? lo : (val > hi ? hi : val); }
short I_clampShort( int val ) { return val < -32768 ? -32768 : (val > 32767 ? 32767 : (short)val); }
unsigned short I_clampUShort( int val ) { return val < 0 ? 0 : (val > 65535 ? 65535 : (unsigned short)val); }
signed char I_clampSChar( int val ) { return val < -128 ? -128 : (val > 127 ? 127 : (signed char)val); }
unsigned char I_clampByte( int val ) { return val < 0 ? 0 : (val > 255 ? 255 : (unsigned char)val); }
int I_minInt( int a, int b ) { return a < b ? a : b; }
int I_maxInt( int a, int b ) { return a > b ? a : b; }
int I_min3Int( int a, int b, int c ) { int m = a < b ? a : b; return m < c ? m : c; }
int I_max3Int( int a, int b, int c ) { int m = a > b ? a : b; return m > c ? m : c; }
unsigned int I_minUInt( unsigned int a, unsigned int b ) { return a < b ? a : b; }
unsigned int I_maxUInt( unsigned int a, unsigned int b ) { return a > b ? a : b; }
int I_absInt( int v ) { return v < 0 ? -v : v; }
int I_signInt( int v ) { return (v > 0) - (v < 0); }
int I_wrapInt( int v, int range ) { if ( range <= 0 ) return 0; v %= range; return v < 0 ? v + range : v; }
int I_lerpInt( int a, int b, int num, int den ) { return den ? a + ((b - a) * num) / den : a; }
int I_alignUpInt( int val, int align ) { int m = align - 1; return (val + m) & ~m; }
int I_alignDownInt( int val, int align ) { return val & ~(align - 1); }
unsigned int I_alignUpUInt( unsigned int val, unsigned int align ) { unsigned int m = align - 1; return (val + m) & ~m; }
unsigned int I_alignDownUInt( unsigned int val, unsigned int align ) { return val & ~(align - 1); }
bool I_isPowerOfTwo( unsigned int v ) { return v != 0 && (v & (v - 1)) == 0; }
unsigned int I_nextPowerOfTwo( unsigned int v ) { if ( v <= 1 ) return 1; v--; v |= v >> 1; v |= v >> 2; v |= v >> 4; v |= v >> 8; v |= v >> 16; return v + 1; }
unsigned int I_prevPowerOfTwo( unsigned int v ) { v |= v >> 1; v |= v >> 2; v |= v >> 4; v |= v >> 8; v |= v >> 16; return v - (v >> 1); }
int I_log2Floor( unsigned int v ) { int r = 0; while ( v >>= 1 ) r++; return r; }
int I_log2Ceil( unsigned int v ) { if ( v <= 1 ) return 0; int r = 0; v--; while ( v ) { v >>= 1; r++; } return r; }
int I_countLeadingZeros( unsigned int v ) { if ( !v ) return 32; int n = 0; while ( !(v & 0x80000000u) ) { n++; v <<= 1; } return n; }
int I_countTrailingZeros( unsigned int v ) { if ( !v ) return 32; int n = 0; while ( !(v & 1u) ) { n++; v >>= 1; } return n; }
int I_countBitsSet( unsigned int v ) { int c = 0; while ( v ) { v &= v - 1; c++; } return c; }
unsigned int I_reverseBits32( unsigned int v ) { unsigned int r = 0; for ( int i = 0; i < 32; i++ ) { r = (r << 1) | (v & 1u); v >>= 1; } return r; }
unsigned int I_rotateLeft32( unsigned int v, int s ) { s &= 31; return (v << s) | (v >> (32 - s)); }
unsigned int I_rotateRight32( unsigned int v, int s ) { s &= 31; return (v >> s) | (v << (32 - s)); }
unsigned int I_parity32( unsigned int v ) { v ^= v >> 16; v ^= v >> 8; v ^= v >> 4; return (0x6996u >> (v & 15)) & 1u; }
unsigned int I_lowestBit32( unsigned int v ) { return v & (0u - v); }
unsigned int I_clearLowestBit32( unsigned int v ) { return v & (v - 1u); }
unsigned int I_bitMaskRange( int start, int count ) { if ( count <= 0 ) return 0; unsigned int m = (count >= 32) ? 0xFFFFFFFFu : ((1u << count) - 1u); return m << (start & 31); }
unsigned int I_extractBits( unsigned int v, int start, int count ) { unsigned int m = (count >= 32) ? 0xFFFFFFFFu : ((1u << count) - 1u); return (v >> (start & 31)) & m; }
unsigned int I_insertBits( unsigned int dst, unsigned int val, int start, int count ) { unsigned int m = ((count >= 32) ? 0xFFFFFFFFu : ((1u << count) - 1u)) << (start & 31); return (dst & ~m) | ((val << (start & 31)) & m); }
unsigned int I_interleaveBits16( unsigned short x, unsigned short y ) { unsigned int a = x, b = y; a = (a | (a << 8)) & 0x00FF00FFu; a = (a | (a << 4)) & 0x0F0F0F0Fu; a = (a | (a << 2)) & 0x33333333u; a = (a | (a << 1)) & 0x55555555u; b = (b | (b << 8)) & 0x00FF00FFu; b = (b | (b << 4)) & 0x0F0F0F0Fu; b = (b | (b << 2)) & 0x33333333u; b = (b | (b << 1)) & 0x55555555u; return a | (b << 1); }
unsigned short I_deinterleaveEven16( unsigned int v ) { v &= 0x55555555u; v = (v | (v >> 1)) & 0x33333333u; v = (v | (v >> 2)) & 0x0F0F0F0Fu; v = (v | (v >> 4)) & 0x00FF00FFu; v = (v | (v >> 8)) & 0x0000FFFFu; return (unsigned short)v; }
unsigned short I_deinterleaveOdd16( unsigned int v ) { v = (v >> 1) & 0x55555555u; v = (v | (v >> 1)) & 0x33333333u; v = (v | (v >> 2)) & 0x0F0F0F0Fu; v = (v | (v >> 4)) & 0x00FF00FFu; v = (v | (v >> 8)) & 0x0000FFFFu; return (unsigned short)v; }
int I_gcdInt( int a, int b ) { if ( a < 0 ) a = -a; if ( b < 0 ) b = -b; while ( b ) { int t = a % b; a = b; b = t; } return a; }
int I_lcmInt( int a, int b ) { if ( !a || !b ) return 0; int x = a < 0 ? -a : a, y = b < 0 ? -b : b, p = x, q = y; while ( q ) { int t = p % q; p = q; q = t; } return (x / p) * y; }
int I_divRoundUp( int n, int d ) { return d > 0 ? (n + d - 1) / d : 0; }
int I_divRoundNearest( int n, int d ) { return d > 0 ? (n + (d >> 1)) / d : 0; }
int I_satAddInt( int a, int b ) { int s = a + b; if ( a > 0 && b > 0 && s < 0 ) return 0x7FFFFFFF; if ( a < 0 && b < 0 && s > 0 ) return (-0x7FFFFFFF - 1); return s; }
int I_satSubInt( int a, int b ) { int s = a - b; if ( a > 0 && b < 0 && s < 0 ) return 0x7FFFFFFF; if ( a < 0 && b > 0 && s > 0 ) return (-0x7FFFFFFF - 1); return s; }
unsigned int I_satAddUInt( unsigned int a, unsigned int b ) { unsigned int s = a + b; return s < a ? 0xFFFFFFFFu : s; }
unsigned int I_satSubUInt( unsigned int a, unsigned int b ) { return a > b ? a - b : 0u; }
unsigned short ByteSwap16( unsigned short v ) { return (unsigned short)((v >> 8) | (v << 8)); }
unsigned int ByteSwap32( unsigned int v ) { return ((v & 0x000000FFu) << 24) | ((v & 0x0000FF00u) << 8) | ((v & 0x00FF0000u) >> 8) | ((v & 0xFF000000u) >> 24); }
unsigned __int64 ByteSwap64( unsigned __int64 v ) { unsigned int lo = (unsigned int)v, hi = (unsigned int)(v >> 32); unsigned int slo = ((lo & 0xFFu) << 24) | ((lo & 0xFF00u) << 8) | ((lo & 0xFF0000u) >> 8) | ((lo >> 24) & 0xFFu); unsigned int shi = ((hi & 0xFFu) << 24) | ((hi & 0xFF00u) << 8) | ((hi & 0xFF0000u) >> 8) | ((hi >> 24) & 0xFFu); return ((unsigned __int64)slo << 32) | shi; }
short LittleShortRead( const unsigned char *p ) { return (short)(p[0] | (p[1] << 8)); }
short BigShortRead( const unsigned char *p ) { return (short)((p[0] << 8) | p[1]); }
unsigned short LittleUShortRead( const unsigned char *p ) { return (unsigned short)(p[0] | (p[1] << 8)); }
unsigned short BigUShortRead( const unsigned char *p ) { return (unsigned short)((p[0] << 8) | p[1]); }
int LittleLongRead( const unsigned char *p ) { return (int)(p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24)); }
int BigLongRead( const unsigned char *p ) { return (int)((p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3]); }
unsigned int LittleULongRead( const unsigned char *p ) { return (unsigned int)p[0] | ((unsigned int)p[1] << 8) | ((unsigned int)p[2] << 16) | ((unsigned int)p[3] << 24); }
unsigned int BigULongRead( const unsigned char *p ) { return ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) | ((unsigned int)p[2] << 8) | (unsigned int)p[3]; }
void LittleShortWrite( unsigned char *p, short v ) { p[0] = (unsigned char)(v & 0xFF); p[1] = (unsigned char)((v >> 8) & 0xFF); }
void BigShortWrite( unsigned char *p, short v ) { p[0] = (unsigned char)((v >> 8) & 0xFF); p[1] = (unsigned char)(v & 0xFF); }
void LittleLongWrite( unsigned char *p, int v ) { p[0] = (unsigned char)(v & 0xFF); p[1] = (unsigned char)((v >> 8) & 0xFF); p[2] = (unsigned char)((v >> 16) & 0xFF); p[3] = (unsigned char)((v >> 24) & 0xFF); }
void BigLongWrite( unsigned char *p, int v ) { p[0] = (unsigned char)((v >> 24) & 0xFF); p[1] = (unsigned char)((v >> 16) & 0xFF); p[2] = (unsigned char)((v >> 8) & 0xFF); p[3] = (unsigned char)(v & 0xFF); }
void ByteSwapShortArray( unsigned short *arr, int count ) { for ( int i = 0; i < count; i++ ) { unsigned short v = arr[i]; arr[i] = (unsigned short)((v >> 8) | (v << 8)); } }
void ByteSwapLongArray( unsigned int *arr, int count ) { for ( int i = 0; i < count; i++ ) { unsigned int v = arr[i]; arr[i] = ((v & 0xFFu) << 24) | ((v & 0xFF00u) << 8) | ((v & 0xFF0000u) >> 8) | ((v >> 24) & 0xFFu); } }
unsigned int ReadUInt24LE( const unsigned char *p ) { return (unsigned int)p[0] | ((unsigned int)p[1] << 8) | ((unsigned int)p[2] << 16); }
unsigned int ReadUInt24BE( const unsigned char *p ) { return ((unsigned int)p[0] << 16) | ((unsigned int)p[1] << 8) | (unsigned int)p[2]; }
void WriteUInt24LE( unsigned char *p, unsigned int v ) { p[0] = (unsigned char)(v & 0xFF); p[1] = (unsigned char)((v >> 8) & 0xFF); p[2] = (unsigned char)((v >> 16) & 0xFF); }
void WriteUInt24BE( unsigned char *p, unsigned int v ) { p[0] = (unsigned char)((v >> 16) & 0xFF); p[1] = (unsigned char)((v >> 8) & 0xFF); p[2] = (unsigned char)(v & 0xFF); }
unsigned int MakeFourCCValue( unsigned char a, unsigned char b, unsigned char c, unsigned char d ) { return (unsigned int)a | ((unsigned int)b << 8) | ((unsigned int)c << 16) | ((unsigned int)d << 24); }
void SplitFourCCValue( unsigned int fcc, unsigned char out[4] ) { out[0] = (unsigned char)(fcc & 0xFF); out[1] = (unsigned char)((fcc >> 8) & 0xFF); out[2] = (unsigned char)((fcc >> 16) & 0xFF); out[3] = (unsigned char)((fcc >> 24) & 0xFF); }
bool MemIsZero( const unsigned char *buf, int len ) { for ( int i = 0; i < len; i++ ) if ( buf[i] ) return false; return true; }
int MemFirstDiff( const unsigned char *a, const unsigned char *b, int len ) { for ( int i = 0; i < len; i++ ) if ( a[i] != b[i] ) return i; return -1; }
int MemCountByte( const unsigned char *buf, int len, unsigned char val ) { int c = 0; for ( int i = 0; i < len; i++ ) if ( buf[i] == val ) c++; return c; }
void MemReverseBytes( unsigned char *buf, int len ) { for ( int i = 0, j = len - 1; i < j; i++, j-- ) { unsigned char t = buf[i]; buf[i] = buf[j]; buf[j] = t; } }
void MemXorBytes( unsigned char *dst, const unsigned char *src, int len ) { for ( int i = 0; i < len; i++ ) dst[i] ^= src[i]; }
unsigned int ColorPackRGBA( unsigned char r, unsigned char g, unsigned char b, unsigned char a ) { return (unsigned int)r | ((unsigned int)g << 8) | ((unsigned int)b << 16) | ((unsigned int)a << 24); }
unsigned int ColorPackBGRA( unsigned char r, unsigned char g, unsigned char b, unsigned char a ) { return (unsigned int)b | ((unsigned int)g << 8) | ((unsigned int)r << 16) | ((unsigned int)a << 24); }
unsigned int ColorPackARGB( unsigned char a, unsigned char r, unsigned char g, unsigned char b ) { return (unsigned int)b | ((unsigned int)g << 8) | ((unsigned int)r << 16) | ((unsigned int)a << 24); }
unsigned int ColorSwapRedBlue( unsigned int c ) { return (c & 0xFF00FF00u) | ((c & 0x00FF0000u) >> 16) | ((c & 0x000000FFu) << 16); }
unsigned char ColorGetRed( unsigned int c ) { return (unsigned char)(c & 0xFFu); }
unsigned char ColorGetGreen( unsigned int c ) { return (unsigned char)((c >> 8) & 0xFFu); }
unsigned char ColorGetBlue( unsigned int c ) { return (unsigned char)((c >> 16) & 0xFFu); }
unsigned char ColorGetAlpha( unsigned int c ) { return (unsigned char)((c >> 24) & 0xFFu); }
unsigned int ColorSetRed( unsigned int c, unsigned char r ) { return (c & 0xFFFFFF00u) | (unsigned int)r; }
unsigned int ColorSetGreen( unsigned int c, unsigned char g ) { return (c & 0xFFFF00FFu) | ((unsigned int)g << 8); }
unsigned int ColorSetBlue( unsigned int c, unsigned char b ) { return (c & 0xFF00FFFFu) | ((unsigned int)b << 16); }
unsigned int ColorSetAlpha( unsigned int c, unsigned char a ) { return (c & 0x00FFFFFFu) | ((unsigned int)a << 24); }
unsigned short ColorPackRGB565( unsigned char r, unsigned char g, unsigned char b ) { return (unsigned short)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)); }
void ColorUnpackRGB565( unsigned short c, unsigned char out[3] ) { unsigned char r = (unsigned char)((c >> 11) & 31); unsigned char g = (unsigned char)((c >> 5) & 63); unsigned char b = (unsigned char)(c & 31); out[0] = (unsigned char)((r << 3) | (r >> 2)); out[1] = (unsigned char)((g << 2) | (g >> 4)); out[2] = (unsigned char)((b << 3) | (b >> 2)); }
unsigned short ColorPackARGB1555( unsigned char a, unsigned char r, unsigned char g, unsigned char b ) { return (unsigned short)(((a ? 1 : 0) << 15) | ((r & 0xF8) << 7) | ((g & 0xF8) << 2) | (b >> 3)); }
void ColorUnpackARGB1555( unsigned short c, unsigned char out[4] ) { unsigned char r = (unsigned char)((c >> 10) & 31); unsigned char g = (unsigned char)((c >> 5) & 31); unsigned char b = (unsigned char)(c & 31); out[0] = (unsigned char)((r << 3) | (r >> 2)); out[1] = (unsigned char)((g << 3) | (g >> 2)); out[2] = (unsigned char)((b << 3) | (b >> 2)); out[3] = (c & 0x8000) ? 255 : 0; }
unsigned short ColorPackARGB4444( unsigned char a, unsigned char r, unsigned char g, unsigned char b ) { return (unsigned short)(((a & 0xF0) << 8) | ((r & 0xF0) << 4) | (g & 0xF0) | (b >> 4)); }
void ColorUnpackARGB4444( unsigned short c, unsigned char out[4] ) { unsigned char a = (unsigned char)((c >> 12) & 15); unsigned char r = (unsigned char)((c >> 8) & 15); unsigned char g = (unsigned char)((c >> 4) & 15); unsigned char b = (unsigned char)(c & 15); out[0] = (unsigned char)((r << 4) | r); out[1] = (unsigned char)((g << 4) | g); out[2] = (unsigned char)((b << 4) | b); out[3] = (unsigned char)((a << 4) | a); }
unsigned char ColorLuminanceByte( unsigned char r, unsigned char g, unsigned char b ) { return (unsigned char)((77 * r + 150 * g + 29 * b) >> 8); }
unsigned int ColorLerpRGBA( unsigned int c0, unsigned int c1, int t256 ) { int inv = 256 - t256; unsigned int r = (((c0 & 0xFF) * inv + (c1 & 0xFF) * t256) >> 8) & 0xFF; unsigned int g = ((((c0 >> 8) & 0xFF) * inv + ((c1 >> 8) & 0xFF) * t256) >> 8) & 0xFF; unsigned int b = ((((c0 >> 16) & 0xFF) * inv + ((c1 >> 16) & 0xFF) * t256) >> 8) & 0xFF; unsigned int a = ((((c0 >> 24) & 0xFF) * inv + ((c1 >> 24) & 0xFF) * t256) >> 8) & 0xFF; return r | (g << 8) | (b << 16) | (a << 24); }
unsigned int ColorModulateRGBA( unsigned int c0, unsigned int c1 ) { unsigned int r = ((c0 & 0xFF) * (c1 & 0xFF)) / 255; unsigned int g = (((c0 >> 8) & 0xFF) * ((c1 >> 8) & 0xFF)) / 255; unsigned int b = (((c0 >> 16) & 0xFF) * ((c1 >> 16) & 0xFF)) / 255; unsigned int a = (((c0 >> 24) & 0xFF) * ((c1 >> 24) & 0xFF)) / 255; return r | (g << 8) | (b << 16) | (a << 24); }
unsigned int ColorAddSatRGBA( unsigned int c0, unsigned int c1 ) { unsigned int r = (c0 & 0xFF) + (c1 & 0xFF); unsigned int g = ((c0 >> 8) & 0xFF) + ((c1 >> 8) & 0xFF); unsigned int b = ((c0 >> 16) & 0xFF) + ((c1 >> 16) & 0xFF); unsigned int a = ((c0 >> 24) & 0xFF) + ((c1 >> 24) & 0xFF); if ( r > 255 ) r = 255; if ( g > 255 ) g = 255; if ( b > 255 ) b = 255; if ( a > 255 ) a = 255; return r | (g << 8) | (b << 16) | (a << 24); }
unsigned int ColorSubSatRGBA( unsigned int c0, unsigned int c1 ) { int r = (int)(c0 & 0xFF) - (int)(c1 & 0xFF); int g = (int)((c0 >> 8) & 0xFF) - (int)((c1 >> 8) & 0xFF); int b = (int)((c0 >> 16) & 0xFF) - (int)((c1 >> 16) & 0xFF); int a = (int)((c0 >> 24) & 0xFF) - (int)((c1 >> 24) & 0xFF); if ( r < 0 ) r = 0; if ( g < 0 ) g = 0; if ( b < 0 ) b = 0; if ( a < 0 ) a = 0; return (unsigned int)r | ((unsigned int)g << 8) | ((unsigned int)b << 16) | ((unsigned int)a << 24); }
unsigned int ColorPremultiplyRGBA( unsigned int c ) { unsigned int a = (c >> 24) & 0xFF; unsigned int r = ((c & 0xFF) * a) / 255; unsigned int g = (((c >> 8) & 0xFF) * a) / 255; unsigned int b = (((c >> 16) & 0xFF) * a) / 255; return r | (g << 8) | (b << 16) | (a << 24); }
unsigned int ColorInvertRGB( unsigned int c ) { return (c & 0xFF000000u) | ((~c) & 0x00FFFFFFu); }
unsigned int ColorAverage2RGBA( unsigned int c0, unsigned int c1 ) { return (((c0 ^ c1) & 0xFEFEFEFEu) >> 1) + (c0 & c1); }
unsigned int ColorAverage4RGBA( unsigned int a, unsigned int b, unsigned int c, unsigned int d ) { unsigned int r = ((a & 0xFF) + (b & 0xFF) + (c & 0xFF) + (d & 0xFF) + 2) >> 2; unsigned int g = (((a >> 8) & 0xFF) + ((b >> 8) & 0xFF) + ((c >> 8) & 0xFF) + ((d >> 8) & 0xFF) + 2) >> 2; unsigned int bl = (((a >> 16) & 0xFF) + ((b >> 16) & 0xFF) + ((c >> 16) & 0xFF) + ((d >> 16) & 0xFF) + 2) >> 2; unsigned int al = (((a >> 24) & 0xFF) + ((b >> 24) & 0xFF) + ((c >> 24) & 0xFF) + ((d >> 24) & 0xFF) + 2) >> 2; return r | (g << 8) | (bl << 16) | (al << 24); }
int ColorDiffSqRGB( unsigned int c0, unsigned int c1 ) { int dr = (int)(c0 & 0xFF) - (int)(c1 & 0xFF); int dg = (int)((c0 >> 8) & 0xFF) - (int)((c1 >> 8) & 0xFF); int db = (int)((c0 >> 16) & 0xFF) - (int)((c1 >> 16) & 0xFF); return dr * dr + dg * dg + db * db; }
int ColorDiffSqRGBA( unsigned int c0, unsigned int c1 ) { int dr = (int)(c0 & 0xFF) - (int)(c1 & 0xFF); int dg = (int)((c0 >> 8) & 0xFF) - (int)((c1 >> 8) & 0xFF); int db = (int)((c0 >> 16) & 0xFF) - (int)((c1 >> 16) & 0xFF); int da = (int)((c0 >> 24) & 0xFF) - (int)((c1 >> 24) & 0xFF); return dr * dr + dg * dg + db * db + da * da; }
bool ColorIsGrayscale( unsigned int c ) { unsigned int r = c & 0xFF; return r == ((c >> 8) & 0xFF) && r == ((c >> 16) & 0xFF); }
bool ColorIsOpaque( unsigned int c ) { return ((c >> 24) & 0xFF) == 255; }
bool ColorIsTransparent( unsigned int c ) { return ((c >> 24) & 0xFF) == 0; }
unsigned int ColorScaleRGB( unsigned int c, int scale256 ) { unsigned int r = ((c & 0xFF) * scale256) >> 8; unsigned int g = (((c >> 8) & 0xFF) * scale256) >> 8; unsigned int b = (((c >> 16) & 0xFF) * scale256) >> 8; if ( r > 255 ) r = 255; if ( g > 255 ) g = 255; if ( b > 255 ) b = 255; return r | (g << 8) | (b << 16) | (c & 0xFF000000u); }
unsigned int ColorBiasRGB( unsigned int c, int bias ) { int r = (int)(c & 0xFF) + bias; int g = (int)((c >> 8) & 0xFF) + bias; int b = (int)((c >> 16) & 0xFF) + bias; r = r < 0 ? 0 : (r > 255 ? 255 : r); g = g < 0 ? 0 : (g > 255 ? 255 : g); b = b < 0 ? 0 : (b > 255 ? 255 : b); return (unsigned int)r | ((unsigned int)g << 8) | ((unsigned int)b << 16) | (c & 0xFF000000u); }
void ColorSwizzleBufferBGRA( unsigned char *pixels, int pixelCount ) { for ( int i = 0; i < pixelCount; i++, pixels += 4 ) { unsigned char t = pixels[0]; pixels[0] = pixels[2]; pixels[2] = t; } }
void ColorFillAlphaBuffer( unsigned char *pixels, int pixelCount, unsigned char alpha ) { for ( int i = 0; i < pixelCount; i++, pixels += 4 ) pixels[3] = alpha; }
void ColorCopyChannel( unsigned char *dst, int dstStride, const unsigned char *src, int srcStride, int count ) { for ( int i = 0; i < count; i++, dst += dstStride, src += srcStride ) *dst = *src; }
void ColorInvertChannel( unsigned char *buf, int stride, int count ) { for ( int i = 0; i < count; i++, buf += stride ) *buf = (unsigned char)(255 - *buf); }
int ColorMinChannel( const unsigned char *buf, int stride, int count ) { int m = 255; for ( int i = 0; i < count; i++, buf += stride ) if ( *buf < m ) m = *buf; return m; }
int ColorMaxChannel( const unsigned char *buf, int stride, int count ) { int m = 0; for ( int i = 0; i < count; i++, buf += stride ) if ( *buf > m ) m = *buf; return m; }
bool CharIsUpper( int c ) { return c >= 'A' && c <= 'Z'; }
bool CharIsLower( int c ) { return c >= 'a' && c <= 'z'; }
bool CharIsAlpha( int c ) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }
bool CharIsDigit( int c ) { return c >= '0' && c <= '9'; }
bool CharIsAlnum( int c ) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'); }
bool CharIsHexDigit( int c ) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'); }
bool CharIsOctDigit( int c ) { return c >= '0' && c <= '7'; }
bool CharIsSpace( int c ) { return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\v' || c == '\f'; }
bool CharIsBlank( int c ) { return c == ' ' || c == '\t'; }
bool CharIsPrint( int c ) { return c >= 0x20 && c <= 0x7E; }
bool CharIsIdentStart( int c ) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_'; }
bool CharIsIdentChar( int c ) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_'; }
bool CharIsPathSep( int c ) { return c == '/' || c == '\\'; }
int CharToLowerAscii( int c ) { return (c >= 'A' && c <= 'Z') ? (c + ('a' - 'A')) : c; }
int CharToUpperAscii( int c ) { return (c >= 'a' && c <= 'z') ? (c - ('a' - 'A')) : c; }
int CharHexValue( int c ) { if ( c >= '0' && c <= '9' ) return c - '0'; if ( c >= 'a' && c <= 'f' ) return 10 + (c - 'a'); if ( c >= 'A' && c <= 'F' ) return 10 + (c - 'A'); return -1; }
char CharFromHexNibble( int v ) { v &= 15; return (char)(v < 10 ? ('0' + v) : ('A' + v - 10)); }
char CharFromHexNibbleLower( int v ) { v &= 15; return (char)(v < 10 ? ('0' + v) : ('a' + v - 10)); }
int StrAsciiLength( const char *s ) { const char *p = s; while ( *p ) p++; return (int)(p - s); }
int StrAsciiLengthMax( const char *s, int maxLen ) { int n = 0; while ( n < maxLen && s[n] ) n++; return n; }
int StrAsciiCmp( const char *a, const char *b ) { while ( *a && *a == *b ) { a++; b++; } return (unsigned char)*a - (unsigned char)*b; }
int StrAsciiNCmp( const char *a, const char *b, int n ) { while ( n > 0 && *a && *a == *b ) { a++; b++; n--; } return n ? ((unsigned char)*a - (unsigned char)*b) : 0; }
int StrAsciiICmp( const char *a, const char *b ) { while ( *a && *b ) { int ca = (*a >= 'A' && *a <= 'Z') ? *a + 32 : *a; int cb = (*b >= 'A' && *b <= 'Z') ? *b + 32 : *b; if ( ca != cb ) return ca - cb; a++; b++; } return (unsigned char)*a - (unsigned char)*b; }
int StrAsciiNICmp( const char *a, const char *b, int n ) { while ( n > 0 && *a && *b ) { int ca = (*a >= 'A' && *a <= 'Z') ? *a + 32 : *a; int cb = (*b >= 'A' && *b <= 'Z') ? *b + 32 : *b; if ( ca != cb ) return ca - cb; a++; b++; n--; } return n ? ((unsigned char)*a - (unsigned char)*b) : 0; }
void StrToLowerInPlace( char *s ) { for ( ; *s; s++ ) if ( *s >= 'A' && *s <= 'Z' ) *s = (char)(*s + 32); }
void StrToUpperInPlace( char *s ) { for ( ; *s; s++ ) if ( *s >= 'a' && *s <= 'z' ) *s = (char)(*s - 32); }
void StrCopyBounded( char *dst, int dstSize, const char *src ) { if ( dstSize <= 0 ) return; int i = 0; while ( i < dstSize - 1 && src[i] ) { dst[i] = src[i]; i++; } dst[i] = 0; }
void StrAppendBounded( char *dst, int dstSize, const char *src ) { if ( dstSize <= 0 ) return; int i = 0; while ( i < dstSize - 1 && dst[i] ) i++; int j = 0; while ( i < dstSize - 1 && src[j] ) dst[i++] = src[j++]; dst[i] = 0; }
const char *StrFindChar( const char *s, char ch ) { for ( ; *s; s++ ) if ( *s == ch ) return s; return 0; }
const char *StrFindLastChar( const char *s, char ch ) { const char *last = 0; for ( ; *s; s++ ) if ( *s == ch ) last = s; return last; }
int StrCountChar( const char *s, char ch ) { int n = 0; for ( ; *s; s++ ) if ( *s == ch ) n++; return n; }
void StrReplaceChar( char *s, char fromCh, char toCh ) { for ( ; *s; s++ ) if ( *s == fromCh ) *s = toCh; }
void StrNormalizeSlashesForward( char *s ) { for ( ; *s; s++ ) if ( *s == '\\' ) *s = '/'; }
void StrNormalizeSlashesBack( char *s ) { for ( ; *s; s++ ) if ( *s == '/' ) *s = '\\'; }
void StrTrimTrailingWhitespace( char *s ) { int len = 0; while ( s[len] ) len++; while ( len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t' || s[len - 1] == '\r' || s[len - 1] == '\n') ) s[--len] = 0; }
const char *StrSkipLeadingWhitespace( const char *s ) { while ( *s == ' ' || *s == '\t' || *s == '\r' || *s == '\n' ) s++; return s; }
bool StrHasPrefix( const char *s, const char *prefix ) { while ( *prefix ) { if ( *s++ != *prefix++ ) return false; } return true; }
bool StrHasPrefixICase( const char *s, const char *prefix ) { while ( *prefix ) { int a = (*s >= 'A' && *s <= 'Z') ? *s + 32 : *s; int b = (*prefix >= 'A' && *prefix <= 'Z') ? *prefix + 32 : *prefix; if ( a != b ) return false; s++; prefix++; } return true; }
bool StrHasSuffix( const char *s, const char *suffix ) { int sl = 0, xl = 0; while ( s[sl] ) sl++; while ( suffix[xl] ) xl++; if ( xl > sl ) return false; for ( int i = 0; i < xl; i++ ) if ( s[sl - xl + i] != suffix[i] ) return false; return true; }
bool StrHasSuffixICase( const char *s, const char *suffix ) { int sl = 0, xl = 0; while ( s[sl] ) sl++; while ( suffix[xl] ) xl++; if ( xl > sl ) return false; for ( int i = 0; i < xl; i++ ) { int a = s[sl - xl + i], b = suffix[i]; if ( a >= 'A' && a <= 'Z' ) a += 32; if ( b >= 'A' && b <= 'Z' ) b += 32; if ( a != b ) return false; } return true; }
const char *PathBaseName( const char *path ) { const char *base = path; for ( const char *p = path; *p; p++ ) if ( *p == '/' || *p == '\\' ) base = p + 1; return base; }
const char *PathExtension( const char *path ) { const char *dot = 0; for ( const char *p = path; *p; p++ ) { if ( *p == '/' || *p == '\\' ) dot = 0; else if ( *p == '.' ) dot = p + 1; } return dot; }
void PathStripExtensionInPlace( char *path ) { char *dot = 0; for ( char *p = path; *p; p++ ) { if ( *p == '/' || *p == '\\' ) dot = 0; else if ( *p == '.' ) dot = p; } if ( dot ) *dot = 0; }
void PathStripFileNameInPlace( char *path ) { char *sep = 0; for ( char *p = path; *p; p++ ) if ( *p == '/' || *p == '\\' ) sep = p; if ( sep ) *sep = 0; else path[0] = 0; }
bool PathIsAbsolute( const char *path ) { if ( !path[0] ) return false; if ( path[0] == '/' || path[0] == '\\' ) return true; return ((path[0] >= 'A' && path[0] <= 'Z') || (path[0] >= 'a' && path[0] <= 'z')) && path[1] == ':'; }
int StrParseIntDec( const char *s ) { int sign = 1, v = 0; while ( *s == ' ' || *s == '\t' ) s++; if ( *s == '-' ) { sign = -1; s++; } else if ( *s == '+' ) s++; while ( *s >= '0' && *s <= '9' ) { v = v * 10 + (*s - '0'); s++; } return sign * v; }
unsigned int StrParseUIntHex( const char *s ) { unsigned int v = 0; while ( *s == ' ' || *s == '\t' ) s++; if ( s[0] == '0' && (s[1] == 'x' || s[1] == 'X') ) s += 2; for ( ; *s; s++ ) { int d = (*s >= '0' && *s <= '9') ? (*s - '0') : ((*s >= 'a' && *s <= 'f') ? (10 + *s - 'a') : ((*s >= 'A' && *s <= 'F') ? (10 + *s - 'A') : -1)); if ( d < 0 ) break; v = (v << 4) | (unsigned int)d; } return v; }
int StrCountLines( const char *s ) { int n = 1; for ( ; *s; s++ ) if ( *s == '\n' ) n++; return n; }
int StrWordCount( const char *s ) { int n = 0; bool inWord = false; for ( ; *s; s++ ) { bool sp = (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n'); if ( !sp && !inWord ) { n++; inWord = true; } else if ( sp ) inWord = false; } return n; }
bool StrIsAllDigits( const char *s ) { if ( !*s ) return false; for ( ; *s; s++ ) if ( *s < '0' || *s > '9' ) return false; return true; }
unsigned int HashFnv1aBytes( const unsigned char *data, int len ) { unsigned int h = 2166136261u; for ( int i = 0; i < len; i++ ) { h ^= data[i]; h *= 16777619u; } return h; }
unsigned int HashFnv1aString( const char *s ) { unsigned int h = 2166136261u; for ( ; *s; s++ ) { h ^= (unsigned char)*s; h *= 16777619u; } return h; }
unsigned int HashFnv1aStringICase( const char *s ) { unsigned int h = 2166136261u; for ( ; *s; s++ ) { int c = (*s >= 'A' && *s <= 'Z') ? (*s + 32) : *s; h ^= (unsigned char)c; h *= 16777619u; } return h; }
unsigned int HashDjb2String( const char *s ) { unsigned int h = 5381u; for ( ; *s; s++ ) h = ((h << 5) + h) + (unsigned char)*s; return h; }
unsigned int HashDjb2StringICase( const char *s ) { unsigned int h = 5381u; for ( ; *s; s++ ) { int c = (*s >= 'A' && *s <= 'Z') ? (*s + 32) : *s; h = ((h << 5) + h) + (unsigned char)c; } return h; }
unsigned int HashSdbmString( const char *s ) { unsigned int h = 0; for ( ; *s; s++ ) h = (unsigned char)*s + (h << 6) + (h << 16) - h; return h; }
unsigned int HashPathName( const char *s ) { unsigned int h = 0; int idx = 119; for ( ; *s; s++, idx++ ) { int c = *s; if ( c >= 'A' && c <= 'Z' ) c += 32; else if ( c == '\\' ) c = '/'; h += (unsigned int)(c * idx); } return h ^ (h >> 10) ^ (h >> 20); }
unsigned int HashJenkinsOneAtATime( const unsigned char *data, int len ) { unsigned int h = 0; for ( int i = 0; i < len; i++ ) { h += data[i]; h += (h << 10); h ^= (h >> 6); } h += (h << 3); h ^= (h >> 11); h += (h << 15); return h; }
unsigned int HashCombineUInt( unsigned int seed, unsigned int val ) { return seed ^ (val + 0x9E3779B9u + (seed << 6) + (seed >> 2)); }
unsigned int HashInt32Wang( unsigned int a ) { a = (a ^ 61u) ^ (a >> 16); a += (a << 3); a ^= (a >> 4); a *= 0x27D4EB2Du; a ^= (a >> 15); return a; }
unsigned int HashInt32MurmurFinal( unsigned int h ) { h ^= h >> 16; h *= 0x85EBCA6Bu; h ^= h >> 13; h *= 0xC2B2AE35u; h ^= h >> 16; return h; }
unsigned int ChecksumAdler32( const unsigned char *data, int len ) { unsigned int s1 = 1, s2 = 0; for ( int i = 0; i < len; i++ ) { s1 = (s1 + data[i]) % 65521u; s2 = (s2 + s1) % 65521u; } return (s2 << 16) | s1; }
unsigned int ChecksumFletcher16( const unsigned char *data, int len ) { unsigned int s1 = 0, s2 = 0; for ( int i = 0; i < len; i++ ) { s1 = (s1 + data[i]) % 255u; s2 = (s2 + s1) % 255u; } return (s2 << 8) | s1; }
unsigned int ChecksumCrc32Bitwise( const unsigned char *data, int len, unsigned int initCrc ) { unsigned int crc = ~initCrc; for ( int i = 0; i < len; i++ ) { crc ^= data[i]; for ( int b = 0; b < 8; b++ ) crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u))); } return ~crc; }
unsigned short ChecksumCrc16Ccitt( const unsigned char *data, int len ) { unsigned short crc = 0xFFFF; for ( int i = 0; i < len; i++ ) { crc ^= (unsigned short)(data[i] << 8); for ( int b = 0; b < 8; b++ ) crc = (crc & 0x8000) ? (unsigned short)((crc << 1) ^ 0x1021) : (unsigned short)(crc << 1); } return crc; }
unsigned int ChecksumSumBytes( const unsigned char *data, int len ) { unsigned int s = 0; for ( int i = 0; i < len; i++ ) s += data[i]; return s; }
unsigned int ChecksumXorWords( const unsigned int *words, int count ) { unsigned int x = 0; for ( int i = 0; i < count; i++ ) x ^= words[i]; return x; }
unsigned int RandLcgNext( unsigned int *seed ) { *seed = (*seed) * 214013u + 2531011u; return (*seed >> 16) & 0x7FFFu; }
unsigned int RandXorShift32( unsigned int *state ) { unsigned int x = *state; x ^= x << 13; x ^= x >> 17; x ^= x << 5; *state = x; return x; }
int RandRangeInt( unsigned int *seed, int lo, int hi ) { if ( hi <= lo ) return lo; *seed = (*seed) * 1664525u + 1013904223u; return lo + (int)((*seed) % (unsigned int)(hi - lo + 1)); }
unsigned int HashVec2Int( int x, int y ) { return ((unsigned int)x * 73856093u) ^ ((unsigned int)y * 19349663u); }
unsigned int HashVec3Int( int x, int y, int z ) { return ((unsigned int)x * 73856093u) ^ ((unsigned int)y * 19349663u) ^ ((unsigned int)z * 83492791u); }
unsigned int HashPointerValue( const void *ptr ) { unsigned int v = (unsigned int)(size_t)ptr; v ^= v >> 16; v *= 0x45D9F3Bu; v ^= v >> 16; return v; }
unsigned int HashTableBucket( unsigned int hash, unsigned int tableSize ) { return tableSize ? (hash & (tableSize - 1)) : 0; }
unsigned int HashStringLen( const char *s, int len ) { unsigned int h = 5381u; for ( int i = 0; i < len; i++ ) h = h * 33u + (unsigned char)s[i]; return h; }
unsigned int HashStringLenICase( const char *s, int len ) { unsigned int h = 5381u; for ( int i = 0; i < len; i++ ) { int c = (s[i] >= 'A' && s[i] <= 'Z') ? (s[i] + 32) : s[i]; h = h * 33u + (unsigned char)c; } return h; }
void Vec2IntSet( int out[2], int x, int y ) { out[0] = x; out[1] = y; }
void Vec2IntAdd( const int a[2], const int b[2], int out[2] ) { out[0] = a[0] + b[0]; out[1] = a[1] + b[1]; }
void Vec2IntSub( const int a[2], const int b[2], int out[2] ) { out[0] = a[0] - b[0]; out[1] = a[1] - b[1]; }
void Vec2IntScale( const int a[2], int s, int out[2] ) { out[0] = a[0] * s; out[1] = a[1] * s; }
int Vec2IntDot( const int a[2], const int b[2] ) { return a[0] * b[0] + a[1] * b[1]; }
int Vec2IntCross( const int a[2], const int b[2] ) { return a[0] * b[1] - a[1] * b[0]; }
int Vec2IntLengthSq( const int a[2] ) { return a[0] * a[0] + a[1] * a[1]; }
int Vec2IntManhattan( const int a[2], const int b[2] ) { int dx = a[0] - b[0], dy = a[1] - b[1]; return (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy); }
bool Vec2IntEqual( const int a[2], const int b[2] ) { return a[0] == b[0] && a[1] == b[1]; }
void Vec3IntSet( int out[3], int x, int y, int z ) { out[0] = x; out[1] = y; out[2] = z; }
void Vec3IntAdd( const int a[3], const int b[3], int out[3] ) { out[0] = a[0] + b[0]; out[1] = a[1] + b[1]; out[2] = a[2] + b[2]; }
void Vec3IntSub( const int a[3], const int b[3], int out[3] ) { out[0] = a[0] - b[0]; out[1] = a[1] - b[1]; out[2] = a[2] - b[2]; }
void Vec3IntScale( const int a[3], int s, int out[3] ) { out[0] = a[0] * s; out[1] = a[1] * s; out[2] = a[2] * s; }
int Vec3IntDot( const int a[3], const int b[3] ) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
void Vec3IntCross( const int a[3], const int b[3], int out[3] ) { out[0] = a[1] * b[2] - a[2] * b[1]; out[1] = a[2] * b[0] - a[0] * b[2]; out[2] = a[0] * b[1] - a[1] * b[0]; }
int Vec3IntLengthSq( const int a[3] ) { return a[0] * a[0] + a[1] * a[1] + a[2] * a[2]; }
bool Vec3IntEqual( const int a[3], const int b[3] ) { return a[0] == b[0] && a[1] == b[1] && a[2] == b[2]; }
void Vec3IntMin( const int a[3], const int b[3], int out[3] ) { out[0] = a[0] < b[0] ? a[0] : b[0]; out[1] = a[1] < b[1] ? a[1] : b[1]; out[2] = a[2] < b[2] ? a[2] : b[2]; }
void Vec3IntMax( const int a[3], const int b[3], int out[3] ) { out[0] = a[0] > b[0] ? a[0] : b[0]; out[1] = a[1] > b[1] ? a[1] : b[1]; out[2] = a[2] > b[2] ? a[2] : b[2]; }
void RectIntSet( int rect[4], int x0, int y0, int x1, int y1 ) { rect[0] = x0; rect[1] = y0; rect[2] = x1; rect[3] = y1; }
int RectIntWidth( const int rect[4] ) { return rect[2] > rect[0] ? rect[2] - rect[0] : 0; }
int RectIntHeight( const int rect[4] ) { return rect[3] > rect[1] ? rect[3] - rect[1] : 0; }
int RectIntArea( const int rect[4] ) { int w = rect[2] - rect[0], h = rect[3] - rect[1]; return (w > 0 && h > 0) ? w * h : 0; }
bool RectIntIsEmpty( const int rect[4] ) { return rect[2] <= rect[0] || rect[3] <= rect[1]; }
bool RectIntContainsPoint( const int rect[4], int x, int y ) { return x >= rect[0] && x < rect[2] && y >= rect[1] && y < rect[3]; }
bool RectIntOverlaps( const int a[4], const int b[4] ) { return a[0] < b[2] && a[2] > b[0] && a[1] < b[3] && a[3] > b[1]; }
void RectIntUnion( const int a[4], const int b[4], int out[4] ) { out[0] = a[0] < b[0] ? a[0] : b[0]; out[1] = a[1] < b[1] ? a[1] : b[1]; out[2] = a[2] > b[2] ? a[2] : b[2]; out[3] = a[3] > b[3] ? a[3] : b[3]; }
void RectIntIntersect( const int a[4], const int b[4], int out[4] ) { out[0] = a[0] > b[0] ? a[0] : b[0]; out[1] = a[1] > b[1] ? a[1] : b[1]; out[2] = a[2] < b[2] ? a[2] : b[2]; out[3] = a[3] < b[3] ? a[3] : b[3]; }
void RectIntInflate( int rect[4], int dx, int dy ) { rect[0] -= dx; rect[1] -= dy; rect[2] += dx; rect[3] += dy; }
void RectIntTranslate( int rect[4], int dx, int dy ) { rect[0] += dx; rect[1] += dy; rect[2] += dx; rect[3] += dy; }
int MipDimension( int baseDim, int mipLevel ) { int d = baseDim >> mipLevel; return d > 1 ? d : 1; }
int MipLevelCount2D( int width, int height ) { int n = 1; while ( width > 1 || height > 1 ) { if ( width > 1 ) width >>= 1; if ( height > 1 ) height >>= 1; n++; } return n; }
int MipLevelCount3D( int width, int height, int depth ) { int n = 1; while ( width > 1 || height > 1 || depth > 1 ) { if ( width > 1 ) width >>= 1; if ( height > 1 ) height >>= 1; if ( depth > 1 ) depth >>= 1; n++; } return n; }
int DxtBlockCount( int width, int height ) { int bx = (width + 3) >> 2; int by = (height + 3) >> 2; return (bx > 1 ? bx : 1) * (by > 1 ? by : 1); }
int DxtMipByteSize( int width, int height, int bytesPerBlock ) { int bx = (width + 3) >> 2; int by = (height + 3) >> 2; return (bx > 1 ? bx : 1) * (by > 1 ? by : 1) * bytesPerBlock; }
int LinearPixelOffset( int x, int y, int pitch, int bpp ) { return y * pitch + x * bpp; }
int ClampCoord( int c, int dim ) { return c < 0 ? 0 : (c >= dim ? dim - 1 : c); }
int WrapCoord( int c, int dim ) { if ( dim <= 0 ) return 0; c %= dim; return c < 0 ? c + dim : c; }
int MirrorCoord( int c, int dim ) { if ( dim <= 1 ) return 0; int p = dim * 2; c %= p; if ( c < 0 ) c += p; return c >= dim ? (p - 1 - c) : c; }
