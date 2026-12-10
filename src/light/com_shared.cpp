/* Dead-code reconstruction (not original source):
   universal/com_shared.cpp (Com_StringContains, Com_Filter, Com_FilterPath, Com_HashKey,
   Com_RealTime, Com_Memset, Com_Memcmp, Com_Memcpy), written in C++ without inline assembly.
   Nothing in light.dll calls these functions, but the linker still keeps the C runtime
   functions they use (character classification, locale and time conversion) and the data
   of those functions. */
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "image_assertive.h"

typedef struct qtime_s {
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

const char *Com_StringContains( const char *str1, const char *str2, int casesensitive ) {
	int len, i, j;

	len = (int)(strlen(str1) - strlen(str2));
	for (i = 0; i <= len; i++, str1++) {
		for (j = 0; str2[j]; j++) {
			if (casesensitive) {
				if (str1[j] != str2[j]) {
					break;
				}
			}
			else {
				if (toupper(str1[j]) != toupper(str2[j])) {
					break;
				}
			}
		}
		if (!str2[j]) {
			return str1;
		}
	}
	return NULL;
}

bool Com_Filter( const char *filter, const char *name, int casesensitive ) {
	char buf[1000];
	const char *ptr;
	int i, found;

	while (*filter) {
		if (*filter == '*') {
			filter++;
			for (i = 0; *filter; i++) {
				if (*filter == '*' || *filter == '?') break;
				buf[i] = *filter;
				filter++;
			}
			buf[i] = '\0';
			if (strlen(buf)) {
				ptr = Com_StringContains(name, buf, casesensitive);
				if (!ptr) return false;
				name = ptr + strlen(buf);
			}
		}
		else if (*filter == '?') {
			filter++;
			name++;
		}
		else if (*filter == '[' && *(filter + 1) == '[') {
			filter++;
		}
		else if (*filter == '[') {
			filter++;
			found = false;
			while (*filter && !found) {
				if (*filter == ']' && *(filter + 1) != ']') break;
				if (*(filter + 1) == '-' && *(filter + 2) && (*(filter + 2) != ']' || *(filter + 3) == ']')) {
					if (casesensitive) {
						if (*name >= *filter && *name <= *(filter + 2)) found = true;
					}
					else {
						if (toupper(*name) >= toupper(*filter) &&
							toupper(*name) <= toupper(*(filter + 2))) found = true;
					}
					filter += 3;
				}
				else {
					if (casesensitive) {
						if (*filter == *name) found = true;
					}
					else {
						if (toupper(*filter) == toupper(*name)) found = true;
					}
					filter++;
				}
			}
			if (!found) return false;
			while (*filter) {
				if (*filter == ']' && *(filter + 1) != ']') break;
				filter++;
			}
			filter++;
			name++;
		}
		else {
			if (casesensitive) {
				if (*filter != *name) return false;
			}
			else {
				if (toupper(*filter) != toupper(*name)) return false;
			}
			filter++;
			name++;
		}
	}
	return true;
}

bool Com_FilterPath( const char *filter, const char *name, int casesensitive ) {
	int i;
	char new_filter[64];
	char new_name[64];

	for (i = 0; i < 63 && filter[i]; i++) {
		if (filter[i] == '\\' || filter[i] == ':') new_filter[i] = '/';
		else new_filter[i] = filter[i];
	}
	new_filter[i] = '\0';
	for (i = 0; i < 63 && name[i]; i++) {
		if (name[i] == '\\' || name[i] == ':') new_name[i] = '/';
		else new_name[i] = name[i];
	}
	new_name[i] = '\0';
	return Com_Filter(new_filter, new_name, casesensitive);
}

int Com_HashKey( const char *string, int maxlen ) {
	int hash = 0, i;
	for (i = 0; i < maxlen && string[i] != '\0'; i++) {
		hash += string[i] * (119 + i);
	}
	return (hash ^ (hash >> 10) ^ (hash >> 20));
}

int Com_RealTime( qtime_t *qtime ) {
	time_t t;
	struct tm *tms;
	t = time(NULL);
	if (!qtime) return (int)t;
	tms = localtime(&t);
	if (tms) {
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

void Com_Memset( void *dest, const int val, const int count ) {
	unsigned char *d = (unsigned char *)dest;
	for (int i = 0; i < count; i++) d[i] = (unsigned char)val;
}

int Com_Memcmp( const void *src0, const void *src1, const unsigned int count ) {
	const unsigned char *d = (const unsigned char *)src0;
	const unsigned char *s = (const unsigned char *)src1;
	for (unsigned int i = 0; i < count; i++) {
		if (d[i] != s[i]) return 0;
	}
	return 1;
}

void Com_Memcpy( void *dest, const void *src, const int count ) {
#ifdef CONVERTER_TARGET_XENON
#line 183 "c:\\trees\\cod3-ref\\cod3src\\src\\universal\\com_shared.cpp"
#endif
	assert(src || !count);
	assert(dest || !count);
	unsigned char *d = (unsigned char *)dest;
	const unsigned char *s = (const unsigned char *)src;
	for (int i = 0; i < count; i++) d[i] = s[i];
}

#ifdef CONVERTER_TARGET_XENON
/* Dead-code reconstruction (not original source): unreferenced universal/com_shared.cpp
   offset helpers retained for Xenon VC7.1 /OPT:ICF alignment against official
   October 2006 XDK 4802 libraries. */
int Com_AdvanceByteOffset( int offset ) { return offset + 1; }
int Com_AdvanceShortOffset( int offset ) { return offset + 2; }
int Com_AdvanceTripletOffset( int offset ) { return offset + 3; }
int Com_AdvanceWordOffset( int offset ) { return offset + 4; }
int Com_AdvancePadOffset( int offset ) { return offset + 5; }
int Com_AdvanceHeaderOffset( int offset ) { return offset + 6; }
#endif
