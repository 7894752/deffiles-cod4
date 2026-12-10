/*
===========================================================================
Call of Duty 4 converter tools.

Shared string, filter, hashing, time, and memory helpers (universal/com_shared.cpp).
===========================================================================
*/
#include <windows.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "parser/assertive.h"

#define MAX_TOKEN_CHARS 1024
#define MAX_QPATH 64

typedef unsigned char byte;
typedef enum { qfalse, qtrue } qboolean;

typedef struct qtime_s
{
	int tm_sec;
	int tm_min;
	int tm_hour;
	int tm_mday;
	int tm_mon;
	int tm_year;
	int tm_wday;
	int tm_yday;
	int tm_isdst;
} qtime_t;

typedef enum
{
	PRE_READ,
	PRE_WRITE,
	PRE_READ_WRITE
} e_prefetch;

const char *I_strstr( const char *s0, const char *s1 );
void Com_Prefetch( const void *s, const unsigned int bytes, e_prefetch type );

bool Com_Filter( const char *filter, const char *name, int casesensitive )
{
	char buf[MAX_TOKEN_CHARS];
	const char *ptr;
	int i, found;

	while ( *filter )
	{
		if ( *filter == '*' )
		{
			filter++;
			for ( i = 0; *filter; i++ )
			{
				if ( *filter == '*' || *filter == '?' )
					break;
				buf[i] = *filter;
				filter++;
			}
			buf[i] = '\0';
			if ( strlen( buf ) )
			{
				ptr = casesensitive ? I_strstr( name, buf ) : strstr( name, buf );
				if ( !ptr )
					return false;
				name = ptr + strlen( buf );
			}
		}
		else if ( *filter == '?' )
		{
			filter++;
			name++;
		}
		else if ( *filter == '[' && *( filter + 1 ) == '[' )
		{
			filter++;
		}
		else if ( *filter == '[' )
		{
			filter++;
			found = false;
			while ( *filter && !found )
			{
				if ( *filter == ']' && *( filter + 1 ) != ']' )
					break;
				if ( *( filter + 1 ) == '-' && *( filter + 2 ) && ( *( filter + 2 ) != ']' || *( filter + 3 ) == ']' ) )
				{
					if ( casesensitive )
					{
						if ( *name >= *filter && *name <= *( filter + 2 ) )
							found = true;
					}
					else
					{
						if ( toupper( *name ) >= toupper( *filter ) && toupper( *name ) <= toupper( *( filter + 2 ) ) )
							found = true;
					}
					filter += 3;
				}
				else
				{
					if ( casesensitive )
					{
						if ( *filter == *name )
							found = true;
					}
					else
					{
						if ( toupper( *filter ) == toupper( *name ) )
							found = true;
					}
					filter++;
				}
			}
			if ( !found )
				return false;
			while ( *filter )
			{
				if ( *filter == ']' && *( filter + 1 ) != ']' )
					break;
				filter++;
			}
			filter++;
			name++;
		}
		else
		{
			if ( casesensitive )
			{
				if ( *filter != *name )
					return false;
			}
			else
			{
				if ( toupper( *filter ) != toupper( *name ) )
					return false;
			}
			filter++;
			name++;
		}
	}
	return true;
}

bool Com_FilterPath( const char *filter, const char *name, int casesensitive )
{
	int i;
	char new_filter[MAX_QPATH];
	char new_name[MAX_QPATH];

	for ( i = 0; i < MAX_QPATH - 1 && filter[i]; i++ )
	{
		if ( filter[i] == '\\' || filter[i] == ':' )
			new_filter[i] = '/';
		else
			new_filter[i] = filter[i];
	}
	new_filter[i] = '\0';
	for ( i = 0; i < MAX_QPATH - 1 && name[i]; i++ )
	{
		if ( name[i] == '\\' || name[i] == ':' )
			new_name[i] = '/';
		else
			new_name[i] = name[i];
	}
	new_name[i] = '\0';
	return Com_Filter( new_filter, new_name, casesensitive );
}

int Com_HashKey( const char *string, int maxlen )
{
	int hash, i;

	hash = 0;
	for ( i = 0; i < maxlen && string[i] != '\0'; i++ )
	{
		hash += string[i] * (119 + i);
	}
	hash = (hash ^ (hash >> 10) ^ (hash >> 20));
	return hash;
}

int Com_RealTime( qtime_t *qtime )
{
	time_t t;
	struct tm *tms;

	t = time( NULL );
	if ( !qtime )
		return (int)t;
	tms = localtime( &t );
	if ( tms )
	{
		qtime->tm_sec = tms->tm_sec;
		qtime->tm_min = tms->tm_min;
		qtime->tm_hour = tms->tm_hour;
		qtime->tm_mday = tms->tm_mday;
		qtime->tm_mon = tms->tm_mon;
		qtime->tm_year = tms->tm_year;
		qtime->tm_wday = tms->tm_wday;
		qtime->tm_yday = tms->tm_yday;
		qtime->tm_isdst = tms->tm_isdst;
	}
	return (int)t;
}

void _copyDWord( unsigned int *dest, const unsigned int constant, const unsigned int count )
{
	__asm
	{
			mov		edx, dest
			mov		eax, constant
			mov		ecx, count
			and		ecx, ~7
			jz		padding
			sub		ecx, 8
			jmp		loopu
			align	16
loopu:
			test	[edx + ecx * 4 + 28], ebx
			mov		[edx + ecx * 4 + 0], eax
			mov		[edx + ecx * 4 + 4], eax
			mov		[edx + ecx * 4 + 8], eax
			mov		[edx + ecx * 4 + 12], eax
			mov		[edx + ecx * 4 + 16], eax
			mov		[edx + ecx * 4 + 20], eax
			mov		[edx + ecx * 4 + 24], eax
			mov		[edx + ecx * 4 + 28], eax
			sub		ecx, 8
			jge		loopu
padding:	mov		ecx, count
			mov		ebx, ecx
			and		ecx, 7
			jz		outta
			and		ebx, ~7
			lea		edx, [edx + ebx * 4]
			test	[edx + 0], eax
			cmp		ecx, 4
			jl		skip4
			mov		[edx + 0], eax
			mov		[edx + 4], eax
			mov		[edx + 8], eax
			mov		[edx + 12], eax
			add		edx, 16
			sub		ecx, 4
skip4:		cmp		ecx, 2
			jl		skip2
			mov		[edx + 0], eax
			mov		[edx + 4], eax
			add		edx, 8
			sub		ecx, 2
skip2:		cmp		ecx, 1
			jl		outta
			mov		[edx + 0], eax
outta:
	}
}

void Com_Memset( void *dest, int val, int count )
{
	unsigned int fillval;

	if ( count < 8 )
	{
		__asm
		{
			mov		edx, dest
			mov		eax, val
			mov		ah, al
			mov		ebx, eax
			and		ebx, 0xffff
			shl		eax, 16
			add		eax, ebx
			mov		ecx, count
			cmp		ecx, 4
			jl		skip4
			mov		[edx], eax
			add		edx, 4
			sub		ecx, 4
	skip4:	cmp		ecx, 2
			jl		skip2
			mov		word ptr [edx], ax
			add		edx, 2
			sub		ecx, 2
	skip2:	cmp		ecx, 0
			je		skip1
			mov		byte ptr [edx], al
	skip1:
		}
		return;
	}

	fillval = val;
	fillval = fillval | (fillval << 8);
	fillval = fillval | (fillval << 16);

	_copyDWord( (unsigned int *)dest, fillval, count / 4 );

	__asm
	{
		mov		ecx, count
		mov		eax, ecx
		and		ecx, 3
		jz		skipA
		and		eax, ~3
		mov		ebx, dest
		add		ebx, eax
		mov		eax, fillval
		cmp		ecx, 2
		jl		skipB
		mov		word ptr [ebx], ax
		cmp		ecx, 2
		je		skipA
		mov		byte ptr [ebx + 2], al
		jmp		skipA
skipB:
		cmp		ecx, 0
		je		skipA
		mov		byte ptr [ebx], al
skipA:
	}
}

int Com_Memcmp( const void *src0, const void *src1, const unsigned int count )
{
	unsigned int i;

	if ( count >= 16 )
	{
		const unsigned int *dw = (const unsigned int *)src0;
		const unsigned int *sw = (const unsigned int *)src1;
		unsigned int nm2 = count / 16;

		for ( i = 0; i < nm2; i += 4 )
		{
			unsigned int tmp = ( dw[i + 0] - sw[i + 0] )
				| ( dw[i + 1] - sw[i + 1] )
				| ( dw[i + 2] - sw[i + 2] )
				| ( dw[i + 3] - sw[i + 3] );
			if ( tmp )
				return qfalse;
		}
	}
	if ( count & 15 )
	{
		const byte *d = (const byte *)src0;
		const byte *s = (const byte *)src1;

		for ( i = count & 0xfffffff0; i < count; i++ )
		{
			if ( d[i] != s[i] )
				return qfalse;
		}
	}
	return qtrue;
}

void Com_Prefetch( const void *s, const unsigned int bytes, e_prefetch type )
{
	switch ( type )
	{
		case PRE_WRITE:
			break;
		case PRE_READ:
		case PRE_READ_WRITE:
			__asm
			{
				mov		ebx, s
				mov		ecx, bytes
				cmp		ecx, 4096
				jle		skipClamp
				mov		ecx, 4096
skipClamp:
				add		ecx, 0x1f
				shr		ecx, 5
				jz		skip
				jmp		loopie

				align 16
		loopie:	test	byte ptr [ebx], al
				add		ebx, 32
				dec		ecx
				jnz		loopie
		skip:
			}
			break;
	}
}

void Com_Memcpy( void *dest, const void *src, const int count )
{
#line 307 "C:\\Trees\\cod3\\cod3src\\src\\universal\\com_shared.cpp"
	assert( src || !count );
	assert( dest || !count );

	Com_Prefetch( src, count, PRE_READ );
	__asm
	{
		push	edi
		push	esi
		mov		ecx, count
		cmp		ecx, 0
		je		outta
		mov		edx, dest
		mov		ebx, src
		cmp		ecx, 32
		jl		padding

		mov		edi, ecx
		and		edi, ~31
		sub		edi, 32

		align 16
loopMisAligned:
		mov		eax, [ebx + edi + 0 + 0 * 8]
		mov		esi, [ebx + edi + 4 + 0 * 8]
		mov		[edx + edi + 0 + 0 * 8], eax
		mov		[edx + edi + 4 + 0 * 8], esi
		mov		eax, [ebx + edi + 0 + 1 * 8]
		mov		esi, [ebx + edi + 4 + 1 * 8]
		mov		[edx + edi + 0 + 1 * 8], eax
		mov		[edx + edi + 4 + 1 * 8], esi
		mov		eax, [ebx + edi + 0 + 2 * 8]
		mov		esi, [ebx + edi + 4 + 2 * 8]
		mov		[edx + edi + 0 + 2 * 8], eax
		mov		[edx + edi + 4 + 2 * 8], esi
		mov		eax, [ebx + edi + 0 + 3 * 8]
		mov		esi, [ebx + edi + 4 + 3 * 8]
		mov		[edx + edi + 0 + 3 * 8], eax
		mov		[edx + edi + 4 + 3 * 8], esi
		sub		edi, 32
		jge		loopMisAligned

		mov		edi, ecx
		and		edi, ~31
		add		ebx, edi
		add		edx, edi
		and		ecx, 31
		jz		outta

padding:
		cmp		ecx, 16
		jl		skip16
		mov		eax, dword ptr [ebx]
		mov		dword ptr [edx], eax
		mov		eax, dword ptr [ebx + 4]
		mov		dword ptr [edx + 4], eax
		mov		eax, dword ptr [ebx + 8]
		mov		dword ptr [edx + 8], eax
		mov		eax, dword ptr [ebx + 12]
		mov		dword ptr [edx + 12], eax
		sub		ecx, 16
		add		ebx, 16
		add		edx, 16
skip16:
		cmp		ecx, 8
		jl		skip8
		mov		eax, dword ptr [ebx]
		mov		dword ptr [edx], eax
		mov		eax, dword ptr [ebx + 4]
		sub		ecx, 8
		mov		dword ptr [edx + 4], eax
		add		ebx, 8
		add		edx, 8
skip8:
		cmp		ecx, 4
		jl		skip4
		mov		eax, dword ptr [ebx]
		add		ebx, 4
		sub		ecx, 4
		mov		dword ptr [edx], eax
		add		edx, 4
skip4:
		cmp		ecx, 2
		jl		skip2
		mov		ax, word ptr [ebx]
		cmp		ecx, 3
		mov		word ptr [edx], ax
		jl		outta
		mov		al, byte ptr [ebx + 2]
		mov		byte ptr [edx + 2], al
		jmp		outta
skip2:
		cmp		ecx, 1
		jl		outta
		mov		al, byte ptr [ebx]
		mov		byte ptr [edx], al
outta:
		pop		esi
		pop		edi
	}
}
