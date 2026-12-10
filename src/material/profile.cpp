/*
===========================================================================
Call of Duty 4 converter tools.

Converter profiling utilities.
Dead-code reconstruction (not original source): all functions in this unit
are unreferenced in material.dll and discarded by the linker; the unit is
kept because the material converter project compiles it.

===========================================================================
*/
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <string.h>
#include <intrin.h>
#include "parser/assertive.h"
static const char *s_profileNames[] = {
	"PROF_TOTAL",
	"PROF_PREPROCESS",
	"PROF_COMPILE",
	"PROF_WRITE_MATERIAL",
	"PROF_IMAGE_LOAD",
	"PROF_CONVERT",
	"PROF_IMAGE_LOAD_CACHE_FILE",
	"PROF_WRITE_REQUIRED_IMAGES",
	"PROF_ASSEMBLE_SOURCE_TEXT",
	"PROF_IMAGE_SAVE_CACHE_FILE",
	"PROF_IMAGE_FREE_ALL",
	"PROF_EXTERNAL",
	"PROF_PARSE_SINGLE_TECHNIQUE",
	"PROF_DX9_PASS",
	"PROF_OGL_PASS",
	"PROF_OGL_WRITE_MATERIAL",
	"PROF_COPY_SOURCE_FILE",
	"PROF_DX9_STAGE",
	"PROF_PARSE_GET_TOKEN",
	"PROF_UPDATE_TARGET_FILE_TIME",
	"PROF_IMAGE_MAP_SOURCE",
	"PROF_IMAGE_SAVE_SOURCE",
	"PROF_PICK_COMPRESSED_SAVE_FORMAT",
	"PROF_PICK_UNCOMPRESSED_SAVE_FORMAT",
	"PROF_IMAGE_SAVE_TARGET_INFO",
	"PROF_IMAGE_TARGET_STILL_VALID",
	"PROF_IMAGE_OPEN_FILE_TO_SAVE",
	"PROF_IMAGE_SAVE",
	"PROF_IMAGE_PERFORM_COMPOSITE",
	"PROF_EVAL_SOLVE",
	"PROF_ASSEMBLE_FILENAME",
	"PROF_DX9_CACHED_COMPILE_FOR_TARGET",
	"PROF_D3DX_COMPILE_SHADER",
	"PROF_D3DX_ASSEMBLE_SHADER",
	"PROF_DX9_COMPILE_FOR_TARGET",
	"PROF_PARSE_CODE_CONSTANT_SOURCE",
	"PROF_DX_PARSE_SAMPLER",
	"PROF_DX_COMPOSITE_TEX_SPEC",
	"PROF_DX_COMPOSITE_TEX_LIST",
	"PROF_DX9_PARSE_CONSTANT_SOURCE",
	"PROF_DX_TEXTURE_FUNCTION",
	"PROF_DX9_PARSE_SHADER_ARGS",
	"PROF_DX9_PARSE_SHADER",
	"PROF_EMIT_STRING_REFERENCE",
	"PROF_EVAL_PREPROCESSOR_CONDITION",
	"PROF_EVAL_PREPROCESSOR_IFDEF",
	"PROF_EVAL_PREPROCESSOR_INCLUDE",
	"PROF_EVAL_PREPROCESSOR_DEFINE",
	"PROF_EVAL_PREPROCESSOR_UNDEFINE",
	"PROF_EVAL_PREPROCESSOR_LOOP",
	"PROF_EVAL_PREPROCESSOR_ENDLOOP",
	"PROF_IMAGE_FIND_EXISTING",
	"PROF_IMAGE_LOAD_INTERNAL",
	"PROF_IMAGE_LOAD_CACHE_FILE_OPEN",
	"PROF_IMAGE_LOAD_CACHE_FILE_READ_AND_CLOSE",
	"PROF_PARSE_UNGET",
	"PROF_FIND_CACHED_TEMPLATE",
	"PROF_FIND_CACHED_TEMPLATE_OPEN",
	"PROF_FIND_CACHED_TEMPLATE_READ_CLOSE",
	"PROF_TRANSLATE_AND_EMIT_STRING",
	"PROF_EVAL_REPLACE_LABELS",
	"PROF_IMAGE_ALLOC",
	"PROF_IMAGE_GENERATE_MIPMAPS",
	"PROF_IMAGE_LOAD_TEXTURE",
	"PROF_CUBE_MAP_FLIP",
	"PROF_IMAGE_SAVE_BITMAP",
	"PROF_IMAGE_SAVE_DXTC",
	"PROF_IMAGE_COMPRESS_DXTC",
	"PROF_NV_DXT_COMPRESS",
};
#define PROF_COUNT (sizeof(s_profileNames) / sizeof(s_profileNames[0]))
#define PROF_DEPTH 16
struct ProfileRecord { unsigned __int64 startCycles, totalCycles, selfCycles; int index; };
static ProfileRecord s_profileRecords[69];
static int s_profileStack[PROF_DEPTH];
static int g_prof_depth;
static DWORD s_profileStartTime;
static DWORD s_profileElapsedTime;
static unsigned __int64 s_profilePauseCycles;
void Profile_Init() {
	memset( s_profileRecords, 0, sizeof( s_profileRecords ) );
	for ( int i = 0; i < (int)PROF_COUNT; i++ ) s_profileRecords[i].index = i;
	g_prof_depth = 0; s_profileElapsedTime = 0; s_profileStartTime = timeGetTime(); s_profilePauseCycles = 0;
}
void Profile_Begin( int profIdx ) {
	assert( profIdx >= 0 && profIdx < (int)PROF_COUNT );
	assert( g_prof_depth < PROF_DEPTH );
	s_profileStack[g_prof_depth++] = profIdx;
	s_profileRecords[profIdx].startCycles = __rdtsc();
}
void Profile_End() {
	unsigned __int64 cycles = __rdtsc();
	assert( g_prof_depth > 0 );
	int profIdx = s_profileStack[--g_prof_depth];
	ProfileRecord &record = s_profileRecords[profIdx];
	unsigned __int64 delta = cycles - record.startCycles;
	record.totalCycles += delta; record.selfCycles += delta;
	if ( g_prof_depth > 0 ) s_profileRecords[s_profileStack[g_prof_depth - 1]].selfCycles -= delta;
}
void Profile_Pause() {
	unsigned __int64 cycles = __rdtsc();
	s_profileElapsedTime += timeGetTime() - s_profileStartTime;
	s_profilePauseCycles = cycles;
	for ( int i = 0; i < g_prof_depth; i++ ) {
		ProfileRecord &record = s_profileRecords[s_profileStack[i]];
		unsigned __int64 delta = cycles - record.startCycles;
		record.totalCycles += delta; record.selfCycles += delta;
		if ( i ) s_profileRecords[s_profileStack[i - 1]].selfCycles -= delta;
	}
}
void Profile_Resume() {
	s_profileStartTime = timeGetTime();
	unsigned __int64 cycles = __rdtsc();
	for ( int i = 0; i < g_prof_depth; i++ ) s_profileRecords[s_profileStack[i]].startCycles = cycles;
}
void Profile_FormatReport( char *reportBuf, int reportSize ) {
	ProfileRecord sorted[69];
	assert( reportBuf && reportSize > 0 );
	memcpy( sorted, s_profileRecords, sizeof( sorted ) );
	for ( int i = 1; i < (int)PROF_COUNT; i++ ) {
		ProfileRecord key = sorted[i]; int j = i - 1;
		while ( j >= 0 && sorted[j].totalCycles < key.totalCycles ) { sorted[j + 1] = sorted[j]; j--; }
		sorted[j + 1] = key;
	}
	int pos = sprintf( reportBuf, "Total time: %u ms\n", s_profileElapsedTime );
	for ( int i = 0; i < (int)PROF_COUNT && pos + 80 < reportSize; i++ ) {
		if ( sorted[i].totalCycles ) pos += sprintf( reportBuf + pos, "  %-36s %I64u %I64u\n", s_profileNames[sorted[i].index], sorted[i].totalCycles, sorted[i].selfCycles );
	}
}

/* Unreferenced profiler record accessors (dead-code reconstruction, not original source). */
void Profile_ResetRecord( ProfileRecord *record, int index ) { record->startCycles = 0; record->totalCycles = 0; record->selfCycles = 0; record->index = index; }
void Profile_AccumulateRecord( ProfileRecord *dst, const ProfileRecord *src ) { dst->totalCycles += src->totalCycles; dst->selfCycles += src->selfCycles; }
unsigned __int64 Profile_GetRecordTotalCycles( const ProfileRecord *record ) { return record->totalCycles; }
unsigned __int64 Profile_GetRecordSelfCycles( const ProfileRecord *record ) { return record->selfCycles; }
unsigned __int64 Profile_GetRecordChildCycles( const ProfileRecord *record ) { return record->totalCycles > record->selfCycles ? (record->totalCycles - record->selfCycles) : 0; }
int Profile_GetRecordIndex( const ProfileRecord *record ) { return record->index; }
bool Profile_IsRecordActive( const ProfileRecord *record ) { return record->totalCycles != 0 || record->startCycles != 0; }
int Profile_CompareTotalCycles( const ProfileRecord *a, const ProfileRecord *b ) { return a->totalCycles < b->totalCycles ? -1 : (a->totalCycles > b->totalCycles ? 1 : 0); }
int Profile_CompareSelfCycles( const ProfileRecord *a, const ProfileRecord *b ) { return a->selfCycles < b->selfCycles ? -1 : (a->selfCycles > b->selfCycles ? 1 : 0); }
int Profile_CompareIndex( const ProfileRecord *a, const ProfileRecord *b ) { return a->index - b->index; }
unsigned __int64 Profile_GetRecordStartCycles( const ProfileRecord *record ) { return record->startCycles; }
void Profile_SetRecordStartCycles( ProfileRecord *record, unsigned __int64 cycles ) { record->startCycles = cycles; }
void Profile_AddRecordCycles( ProfileRecord *record, unsigned __int64 delta ) { record->totalCycles += delta; record->selfCycles += delta; }
void Profile_SubtractSelfCycles( ProfileRecord *record, unsigned __int64 childDelta ) { if ( record->selfCycles > childDelta ) record->selfCycles -= childDelta; else record->selfCycles = 0; }
void Profile_CopyRecord( ProfileRecord *dst, const ProfileRecord *src ) { dst->startCycles = src->startCycles; dst->totalCycles = src->totalCycles; dst->selfCycles = src->selfCycles; dst->index = src->index; }
void Profile_SwapRecords( ProfileRecord *a, ProfileRecord *b ) { ProfileRecord t = *a; *a = *b; *b = t; }
void Profile_ClearRecordArray( ProfileRecord *records, int count ) { for ( int i = 0; i < count; i++ ) { records[i].startCycles = 0; records[i].totalCycles = 0; records[i].selfCycles = 0; records[i].index = i; } }
unsigned __int64 Profile_SumTotalCycles( const ProfileRecord *records, int count ) { unsigned __int64 sum = 0; for ( int i = 0; i < count; i++ ) sum += records[i].totalCycles; return sum; }
unsigned __int64 Profile_SumSelfCycles( const ProfileRecord *records, int count ) { unsigned __int64 sum = 0; for ( int i = 0; i < count; i++ ) sum += records[i].selfCycles; return sum; }
int Profile_FindMaxTotalIndex( const ProfileRecord *records, int count ) { int best = 0; for ( int i = 1; i < count; i++ ) if ( records[i].totalCycles > records[best].totalCycles ) best = i; return best; }
int Profile_FindMaxSelfIndex( const ProfileRecord *records, int count ) { int best = 0; for ( int i = 1; i < count; i++ ) if ( records[i].selfCycles > records[best].selfCycles ) best = i; return best; }
int Profile_CountActiveRecords( const ProfileRecord *records, int count ) { int n = 0; for ( int i = 0; i < count; i++ ) if ( records[i].totalCycles != 0 ) n++; return n; }
void Profile_SortByTotalDesc( ProfileRecord *records, int count ) { for ( int i = 1; i < count; i++ ) { ProfileRecord key = records[i]; int j = i - 1; while ( j >= 0 && records[j].totalCycles < key.totalCycles ) { records[j + 1] = records[j]; j--; } records[j + 1] = key; } }
void Profile_SortBySelfDesc( ProfileRecord *records, int count ) { for ( int i = 1; i < count; i++ ) { ProfileRecord key = records[i]; int j = i - 1; while ( j >= 0 && records[j].selfCycles < key.selfCycles ) { records[j + 1] = records[j]; j--; } records[j + 1] = key; } }
void Profile_SortByIndexAsc( ProfileRecord *records, int count ) { for ( int i = 1; i < count; i++ ) { ProfileRecord key = records[i]; int j = i - 1; while ( j >= 0 && records[j].index > key.index ) { records[j + 1] = records[j]; j--; } records[j + 1] = key; } }
int Profile_FindRecordByIndex( const ProfileRecord *records, int count, int targetIdx ) { for ( int i = 0; i < count; i++ ) if ( records[i].index == targetIdx ) return i; return -1; }
bool Profile_HasChildTime( const ProfileRecord *record ) { return record->totalCycles > record->selfCycles; }
void Profile_MergeRecordArrays( ProfileRecord *dst, const ProfileRecord *src, int count ) { for ( int i = 0; i < count; i++ ) { dst[i].totalCycles += src[i].totalCycles; dst[i].selfCycles += src[i].selfCycles; } }
unsigned int Profile_ElapsedDeltaMs( unsigned int startMs, unsigned int endMs ) { return endMs - startMs; }
unsigned int Profile_ClampDurationMs( unsigned int ms, unsigned int maxMs ) { return ms > maxMs ? maxMs : ms; }
unsigned int Profile_AverageMs( unsigned int totalMs, unsigned int sampleCount ) { return sampleCount ? (totalMs / sampleCount) : 0; }
unsigned int Profile_PercentPermille( unsigned int part, unsigned int total ) { return total ? ((part * 1000u) / total) : 0; }
unsigned int Profile_CyclesToLow32( unsigned __int64 cycles ) { return (unsigned int)(cycles & 0xFFFFFFFFu); }
unsigned int Profile_CyclesToHigh32( unsigned __int64 cycles ) { return (unsigned int)(cycles >> 32); }
unsigned __int64 Profile_MakeCycles64( unsigned int hi, unsigned int lo ) { return ((unsigned __int64)hi << 32) | (unsigned __int64)lo; }
unsigned __int64 Profile_CyclesDiff( unsigned __int64 endCycles, unsigned __int64 startCycles ) { return endCycles >= startCycles ? (endCycles - startCycles) : 0; }
unsigned __int64 Profile_MaxCycles( unsigned __int64 a, unsigned __int64 b ) { return a > b ? a : b; }
unsigned __int64 Profile_MinCycles( unsigned __int64 a, unsigned __int64 b ) { return a < b ? a : b; }
void Profile_HalveCycles( ProfileRecord *records, int count ) { for ( int i = 0; i < count; i++ ) { records[i].totalCycles >>= 1; records[i].selfCycles >>= 1; } }
int Profile_StackPush( int *stack, int *depth, int maxDepth, int value ) { if ( *depth >= maxDepth ) return 0; stack[(*depth)++] = value; return 1; }
int Profile_StackPop( const int *stack, int *depth ) { if ( *depth <= 0 ) return -1; return stack[--(*depth)]; }
int Profile_StackTop( const int *stack, int depth ) { return depth > 0 ? stack[depth - 1] : -1; }
bool Profile_StackIsEmpty( int depth ) { return depth <= 0; }
bool Profile_StackIsFull( int depth, int maxDepth ) { return depth >= maxDepth; }
void Profile_StackClear( int *depth ) { *depth = 0; }
bool Profile_StackContains( const int *stack, int depth, int value ) { for ( int i = 0; i < depth; i++ ) if ( stack[i] == value ) return true; return false; }
int Profile_StackCountOccurrences( const int *stack, int depth, int value ) { int n = 0; for ( int i = 0; i < depth; i++ ) if ( stack[i] == value ) n++; return n; }
int Profile_CountAboveThreshold( const ProfileRecord *records, int count, unsigned __int64 threshold ) { int n = 0; for ( int i = 0; i < count; i++ ) if ( records[i].totalCycles >= threshold ) n++; return n; }
int Profile_CountSelfAboveThreshold( const ProfileRecord *records, int count, unsigned __int64 threshold ) { int n = 0; for ( int i = 0; i < count; i++ ) if ( records[i].selfCycles >= threshold ) n++; return n; }
void Profile_FilterActive( const ProfileRecord *src, int count, ProfileRecord *dst, int *outCount ) { int n = 0; for ( int i = 0; i < count; i++ ) if ( src[i].totalCycles != 0 ) dst[n++] = src[i]; *outCount = n; }
unsigned int Profile_ComputeActiveCycle( unsigned int base, unsigned int stride ) { return base + stride * 2u; }
unsigned __int64 Profile_ComputeActiveTick( unsigned __int64 cycles ) { return (cycles * 4u) >> 2; }
int Profile_ComputeActiveFrame( unsigned int elapsed, unsigned int limit ) { return elapsed + 3u <= limit ? 1 : 0; }
unsigned int Profile_ComputeActiveSpan( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 58u; }
int Profile_ComputeActiveSlot( int slot, int count ) { int s = slot + 4; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeActiveBucket( unsigned int base, unsigned int stride ) { return base + stride * 7u; }
unsigned __int64 Profile_ComputeActiveEntry( unsigned __int64 cycles ) { return (cycles * 9u) >> 2; }
int Profile_ComputeActiveSample( unsigned int elapsed, unsigned int limit ) { return elapsed + 8u <= limit ? 1 : 0; }
unsigned int Profile_ComputeActiveRecord( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 143u; }
int Profile_ComputeActiveTimer( int slot, int count ) { int s = slot + 2; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeActiveCounter( unsigned int base, unsigned int stride ) { return base + stride * 12u; }
unsigned __int64 Profile_ComputeActiveWindow( unsigned __int64 cycles ) { return (cycles * 14u) >> 2; }
int Profile_ComputeActiveBudget( unsigned int elapsed, unsigned int limit ) { return elapsed + 13u <= limit ? 1 : 0; }
unsigned int Profile_ComputeActiveTrace( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 228u; }
int Profile_ComputeCachedCycle( int slot, int count ) { int s = slot + 0; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeCachedTick( unsigned int base, unsigned int stride ) { return base + stride * 17u; }
unsigned __int64 Profile_ComputeCachedFrame( unsigned __int64 cycles ) { return (cycles * 19u) >> 2; }
int Profile_ComputeCachedSpan( unsigned int elapsed, unsigned int limit ) { return elapsed + 18u <= limit ? 1 : 0; }
unsigned int Profile_ComputeCachedSlot( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 313u; }
int Profile_ComputeCachedBucket( int slot, int count ) { int s = slot + 5; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeCachedEntry( unsigned int base, unsigned int stride ) { return base + stride * 22u; }
unsigned __int64 Profile_ComputeCachedSample( unsigned __int64 cycles ) { return (cycles * 24u) >> 2; }
int Profile_ComputeCachedRecord( unsigned int elapsed, unsigned int limit ) { return elapsed + 23u <= limit ? 1 : 0; }
unsigned int Profile_ComputeCachedTimer( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 398u; }
int Profile_ComputeCachedCounter( int slot, int count ) { int s = slot + 3; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeCachedWindow( unsigned int base, unsigned int stride ) { return base + stride * 27u; }
unsigned __int64 Profile_ComputeCachedBudget( unsigned __int64 cycles ) { return (cycles * 29u) >> 2; }
int Profile_ComputeCachedTrace( unsigned int elapsed, unsigned int limit ) { return elapsed + 28u <= limit ? 1 : 0; }
unsigned int Profile_ComputeRawCycle( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 483u; }
int Profile_ComputeRawTick( int slot, int count ) { int s = slot + 1; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeRawFrame( unsigned int base, unsigned int stride ) { return base + stride * 32u; }
unsigned __int64 Profile_ComputeRawSpan( unsigned __int64 cycles ) { return (cycles * 34u) >> 2; }
int Profile_ComputeRawSlot( unsigned int elapsed, unsigned int limit ) { return elapsed + 33u <= limit ? 1 : 0; }
unsigned int Profile_ComputeRawBucket( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 568u; }
int Profile_ComputeRawEntry( int slot, int count ) { int s = slot + 6; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeRawSample( unsigned int base, unsigned int stride ) { return base + stride * 37u; }
unsigned __int64 Profile_ComputeRawRecord( unsigned __int64 cycles ) { return (cycles * 39u) >> 2; }
int Profile_ComputeRawTimer( unsigned int elapsed, unsigned int limit ) { return elapsed + 38u <= limit ? 1 : 0; }
unsigned int Profile_ComputeRawCounter( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 653u; }
int Profile_ComputeRawWindow( int slot, int count ) { int s = slot + 4; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeRawBudget( unsigned int base, unsigned int stride ) { return base + stride * 42u; }
unsigned __int64 Profile_ComputeRawTrace( unsigned __int64 cycles ) { return (cycles * 44u) >> 2; }
int Profile_ComputePeakCycle( unsigned int elapsed, unsigned int limit ) { return elapsed + 43u <= limit ? 1 : 0; }
unsigned int Profile_ComputePeakTick( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 738u; }
int Profile_ComputePeakFrame( int slot, int count ) { int s = slot + 2; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputePeakSpan( unsigned int base, unsigned int stride ) { return base + stride * 47u; }
unsigned __int64 Profile_ComputePeakSlot( unsigned __int64 cycles ) { return (cycles * 49u) >> 2; }
int Profile_ComputePeakBucket( unsigned int elapsed, unsigned int limit ) { return elapsed + 48u <= limit ? 1 : 0; }
unsigned int Profile_ComputePeakEntry( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 823u; }
int Profile_ComputePeakSample( int slot, int count ) { int s = slot + 0; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputePeakRecord( unsigned int base, unsigned int stride ) { return base + stride * 52u; }
unsigned __int64 Profile_ComputePeakTimer( unsigned __int64 cycles ) { return (cycles * 54u) >> 2; }
int Profile_ComputePeakCounter( unsigned int elapsed, unsigned int limit ) { return elapsed + 53u <= limit ? 1 : 0; }
unsigned int Profile_ComputePeakWindow( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 908u; }
int Profile_ComputePeakBudget( int slot, int count ) { int s = slot + 5; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputePeakTrace( unsigned int base, unsigned int stride ) { return base + stride * 57u; }
unsigned __int64 Profile_ComputeMeanCycle( unsigned __int64 cycles ) { return (cycles * 59u) >> 2; }
int Profile_ComputeMeanTick( unsigned int elapsed, unsigned int limit ) { return elapsed + 58u <= limit ? 1 : 0; }
unsigned int Profile_ComputeMeanFrame( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 993u; }
int Profile_ComputeMeanSpan( int slot, int count ) { int s = slot + 3; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeMeanSlot( unsigned int base, unsigned int stride ) { return base + stride * 62u; }
unsigned __int64 Profile_ComputeMeanBucket( unsigned __int64 cycles ) { return (cycles * 64u) >> 2; }
int Profile_ComputeMeanEntry( unsigned int elapsed, unsigned int limit ) { return elapsed + 63u <= limit ? 1 : 0; }
unsigned int Profile_ComputeMeanSample( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 1078u; }
int Profile_ComputeMeanRecord( int slot, int count ) { int s = slot + 1; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeMeanTimer( unsigned int base, unsigned int stride ) { return base + stride * 67u; }
unsigned __int64 Profile_ComputeMeanCounter( unsigned __int64 cycles ) { return (cycles * 69u) >> 2; }
int Profile_ComputeMeanWindow( unsigned int elapsed, unsigned int limit ) { return elapsed + 68u <= limit ? 1 : 0; }
unsigned int Profile_ComputeMeanBudget( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 1163u; }
int Profile_ComputeMeanTrace( int slot, int count ) { int s = slot + 6; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeTotalCycle( unsigned int base, unsigned int stride ) { return base + stride * 72u; }
unsigned __int64 Profile_ComputeTotalTick( unsigned __int64 cycles ) { return (cycles * 74u) >> 2; }
int Profile_ComputeTotalFrame( unsigned int elapsed, unsigned int limit ) { return elapsed + 73u <= limit ? 1 : 0; }
unsigned int Profile_ComputeTotalSpan( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 1248u; }
int Profile_ComputeTotalSlot( int slot, int count ) { int s = slot + 4; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeTotalBucket( unsigned int base, unsigned int stride ) { return base + stride * 77u; }
unsigned __int64 Profile_ComputeTotalEntry( unsigned __int64 cycles ) { return (cycles * 79u) >> 2; }
int Profile_ComputeTotalSample( unsigned int elapsed, unsigned int limit ) { return elapsed + 78u <= limit ? 1 : 0; }
unsigned int Profile_ComputeTotalRecord( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 1333u; }
int Profile_ComputeTotalTimer( int slot, int count ) { int s = slot + 2; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeTotalCounter( unsigned int base, unsigned int stride ) { return base + stride * 82u; }
unsigned __int64 Profile_ComputeTotalWindow( unsigned __int64 cycles ) { return (cycles * 84u) >> 2; }
int Profile_ComputeTotalBudget( unsigned int elapsed, unsigned int limit ) { return elapsed + 83u <= limit ? 1 : 0; }
unsigned int Profile_ComputeTotalTrace( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 1418u; }
int Profile_ComputeSelfCycle( int slot, int count ) { int s = slot + 0; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeSelfTick( unsigned int base, unsigned int stride ) { return base + stride * 87u; }
unsigned __int64 Profile_ComputeSelfFrame( unsigned __int64 cycles ) { return (cycles * 89u) >> 2; }
int Profile_ComputeSelfSpan( unsigned int elapsed, unsigned int limit ) { return elapsed + 88u <= limit ? 1 : 0; }
unsigned int Profile_ComputeSelfSlot( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 1503u; }
int Profile_ComputeSelfBucket( int slot, int count ) { int s = slot + 5; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeSelfEntry( unsigned int base, unsigned int stride ) { return base + stride * 92u; }
unsigned __int64 Profile_ComputeSelfSample( unsigned __int64 cycles ) { return (cycles * 94u) >> 2; }
int Profile_ComputeSelfRecord( unsigned int elapsed, unsigned int limit ) { return elapsed + 93u <= limit ? 1 : 0; }
unsigned int Profile_ComputeSelfTimer( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 1588u; }
int Profile_ComputeSelfCounter( int slot, int count ) { int s = slot + 3; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeSelfWindow( unsigned int base, unsigned int stride ) { return base + stride * 97u; }
unsigned __int64 Profile_ComputeSelfBudget( unsigned __int64 cycles ) { return (cycles * 99u) >> 2; }
int Profile_ComputeSelfTrace( unsigned int elapsed, unsigned int limit ) { return elapsed + 98u <= limit ? 1 : 0; }
unsigned int Profile_ComputeChildCycle( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 1673u; }
int Profile_ComputeChildTick( int slot, int count ) { int s = slot + 1; return s < 0 ? 0 : (s >= count ? count - 1 : s); }

unsigned int Profile_ComputeChildFrame( unsigned int base, unsigned int stride ) { return base + stride * 100u; }
unsigned __int64 Profile_ComputeChildSpan( unsigned __int64 cycles ) { return (cycles * 102u) >> 2; }
int Profile_ComputeChildSlot( unsigned int elapsed, unsigned int limit ) { return elapsed + 102u <= limit ? 1 : 0; }
unsigned int Profile_ComputeChildBucket( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 1751u; }
int Profile_ComputeChildEntry( int slot, int count ) { int s = slot + 5; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeChildSample( unsigned int base, unsigned int stride ) { return base + stride * 105u; }
unsigned __int64 Profile_ComputeChildRecord( unsigned __int64 cycles ) { return (cycles * 107u) >> 2; }
int Profile_ComputeChildTimer( unsigned int elapsed, unsigned int limit ) { return elapsed + 107u <= limit ? 1 : 0; }
unsigned int Profile_ComputeChildCounter( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 1836u; }
int Profile_ComputeChildWindow( int slot, int count ) { int s = slot + 10; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeChildBudget( unsigned int base, unsigned int stride ) { return base + stride * 110u; }
unsigned __int64 Profile_ComputeChildTrace( unsigned __int64 cycles ) { return (cycles * 112u) >> 2; }
int Profile_ComputeLocalCycle( unsigned int elapsed, unsigned int limit ) { return elapsed + 112u <= limit ? 1 : 0; }
unsigned int Profile_ComputeLocalTick( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 1921u; }
int Profile_ComputeLocalFrame( int slot, int count ) { int s = slot + 2; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeLocalSpan( unsigned int base, unsigned int stride ) { return base + stride * 115u; }
unsigned __int64 Profile_ComputeLocalSlot( unsigned __int64 cycles ) { return (cycles * 117u) >> 2; }
int Profile_ComputeLocalBucket( unsigned int elapsed, unsigned int limit ) { return elapsed + 117u <= limit ? 1 : 0; }
unsigned int Profile_ComputeLocalEntry( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 2006u; }
int Profile_ComputeLocalSample( int slot, int count ) { int s = slot + 7; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeLocalRecord( unsigned int base, unsigned int stride ) { return base + stride * 120u; }
unsigned __int64 Profile_ComputeLocalTimer( unsigned __int64 cycles ) { return (cycles * 122u) >> 2; }
int Profile_ComputeLocalCounter( unsigned int elapsed, unsigned int limit ) { return elapsed + 122u <= limit ? 1 : 0; }
unsigned int Profile_ComputeLocalWindow( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 2091u; }
int Profile_ComputeLocalBudget( int slot, int count ) { int s = slot + 12; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeLocalTrace( unsigned int base, unsigned int stride ) { return base + stride * 125u; }
unsigned __int64 Profile_ComputeGlobalCycle( unsigned __int64 cycles ) { return (cycles * 127u) >> 2; }
int Profile_ComputeGlobalTick( unsigned int elapsed, unsigned int limit ) { return elapsed + 127u <= limit ? 1 : 0; }
unsigned int Profile_ComputeGlobalFrame( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 2176u; }
int Profile_ComputeGlobalSpan( int slot, int count ) { int s = slot + 4; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeGlobalSlot( unsigned int base, unsigned int stride ) { return base + stride * 130u; }
unsigned __int64 Profile_ComputeGlobalBucket( unsigned __int64 cycles ) { return (cycles * 132u) >> 2; }
int Profile_ComputeGlobalEntry( unsigned int elapsed, unsigned int limit ) { return elapsed + 132u <= limit ? 1 : 0; }
unsigned int Profile_ComputeGlobalSample( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 2261u; }
int Profile_ComputeGlobalRecord( int slot, int count ) { int s = slot + 9; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeGlobalTimer( unsigned int base, unsigned int stride ) { return base + stride * 135u; }
unsigned __int64 Profile_ComputeGlobalCounter( unsigned __int64 cycles ) { return (cycles * 137u) >> 2; }
int Profile_ComputeGlobalWindow( unsigned int elapsed, unsigned int limit ) { return elapsed + 137u <= limit ? 1 : 0; }
unsigned int Profile_ComputeGlobalBudget( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 2346u; }
int Profile_ComputeGlobalTrace( int slot, int count ) { int s = slot + 1; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeMinCycle( unsigned int base, unsigned int stride ) { return base + stride * 140u; }
unsigned __int64 Profile_ComputeMinTick( unsigned __int64 cycles ) { return (cycles * 142u) >> 2; }
int Profile_ComputeMinFrame( unsigned int elapsed, unsigned int limit ) { return elapsed + 142u <= limit ? 1 : 0; }
unsigned int Profile_ComputeMinSpan( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 2431u; }
int Profile_ComputeMinSlot( int slot, int count ) { int s = slot + 6; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeMinBucket( unsigned int base, unsigned int stride ) { return base + stride * 145u; }
unsigned __int64 Profile_ComputeMinEntry( unsigned __int64 cycles ) { return (cycles * 147u) >> 2; }
int Profile_ComputeMinSample( unsigned int elapsed, unsigned int limit ) { return elapsed + 147u <= limit ? 1 : 0; }
unsigned int Profile_ComputeMinRecord( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 2516u; }
int Profile_ComputeMinTimer( int slot, int count ) { int s = slot + 11; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeMinCounter( unsigned int base, unsigned int stride ) { return base + stride * 150u; }
unsigned __int64 Profile_ComputeMinWindow( unsigned __int64 cycles ) { return (cycles * 152u) >> 2; }
int Profile_ComputeMinBudget( unsigned int elapsed, unsigned int limit ) { return elapsed + 152u <= limit ? 1 : 0; }
unsigned int Profile_ComputeMinTrace( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 2601u; }
int Profile_ComputeMaxCycle( int slot, int count ) { int s = slot + 3; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeMaxTick( unsigned int base, unsigned int stride ) { return base + stride * 155u; }
unsigned __int64 Profile_ComputeMaxFrame( unsigned __int64 cycles ) { return (cycles * 157u) >> 2; }
int Profile_ComputeMaxSpan( unsigned int elapsed, unsigned int limit ) { return elapsed + 157u <= limit ? 1 : 0; }
unsigned int Profile_ComputeMaxSlot( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 2686u; }
int Profile_ComputeMaxBucket( int slot, int count ) { int s = slot + 8; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeMaxEntry( unsigned int base, unsigned int stride ) { return base + stride * 160u; }
unsigned __int64 Profile_ComputeMaxSample( unsigned __int64 cycles ) { return (cycles * 162u) >> 2; }
int Profile_ComputeMaxRecord( unsigned int elapsed, unsigned int limit ) { return elapsed + 162u <= limit ? 1 : 0; }
unsigned int Profile_ComputeMaxTimer( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 2771u; }
int Profile_ComputeMaxCounter( int slot, int count ) { int s = slot + 13; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeMaxWindow( unsigned int base, unsigned int stride ) { return base + stride * 165u; }
unsigned __int64 Profile_ComputeMaxBudget( unsigned __int64 cycles ) { return (cycles * 167u) >> 2; }
int Profile_ComputeMaxTrace( unsigned int elapsed, unsigned int limit ) { return elapsed + 167u <= limit ? 1 : 0; }
unsigned int Profile_ComputeNetCycle( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 2856u; }
int Profile_ComputeNetTick( int slot, int count ) { int s = slot + 5; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeNetFrame( unsigned int base, unsigned int stride ) { return base + stride * 170u; }
unsigned __int64 Profile_ComputeNetSpan( unsigned __int64 cycles ) { return (cycles * 172u) >> 2; }
int Profile_ComputeNetSlot( unsigned int elapsed, unsigned int limit ) { return elapsed + 172u <= limit ? 1 : 0; }
unsigned int Profile_ComputeNetBucket( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 2941u; }
int Profile_ComputeNetEntry( int slot, int count ) { int s = slot + 10; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeNetSample( unsigned int base, unsigned int stride ) { return base + stride * 175u; }
unsigned __int64 Profile_ComputeNetRecord( unsigned __int64 cycles ) { return (cycles * 177u) >> 2; }
int Profile_ComputeNetTimer( unsigned int elapsed, unsigned int limit ) { return elapsed + 177u <= limit ? 1 : 0; }
unsigned int Profile_ComputeNetCounter( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 3026u; }
int Profile_ComputeNetWindow( int slot, int count ) { int s = slot + 2; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeNetBudget( unsigned int base, unsigned int stride ) { return base + stride * 180u; }
unsigned __int64 Profile_ComputeNetTrace( unsigned __int64 cycles ) { return (cycles * 182u) >> 2; }
int Profile_ComputeGrossCycle( unsigned int elapsed, unsigned int limit ) { return elapsed + 182u <= limit ? 1 : 0; }
unsigned int Profile_ComputeGrossTick( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 3111u; }
int Profile_ComputeGrossFrame( int slot, int count ) { int s = slot + 7; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeGrossSpan( unsigned int base, unsigned int stride ) { return base + stride * 185u; }
unsigned __int64 Profile_ComputeGrossSlot( unsigned __int64 cycles ) { return (cycles * 187u) >> 2; }
int Profile_ComputeGrossBucket( unsigned int elapsed, unsigned int limit ) { return elapsed + 187u <= limit ? 1 : 0; }
unsigned int Profile_ComputeGrossEntry( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 3196u; }
int Profile_ComputeGrossSample( int slot, int count ) { int s = slot + 12; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeGrossRecord( unsigned int base, unsigned int stride ) { return base + stride * 190u; }
unsigned __int64 Profile_ComputeGrossTimer( unsigned __int64 cycles ) { return (cycles * 192u) >> 2; }
int Profile_ComputeGrossCounter( unsigned int elapsed, unsigned int limit ) { return elapsed + 192u <= limit ? 1 : 0; }
unsigned int Profile_ComputeGrossWindow( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 3281u; }
int Profile_ComputeGrossBudget( int slot, int count ) { int s = slot + 4; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeGrossTrace( unsigned int base, unsigned int stride ) { return base + stride * 195u; }
unsigned __int64 Profile_ComputeCoreCycle( unsigned __int64 cycles ) { return (cycles * 197u) >> 2; }
int Profile_ComputeCoreTick( unsigned int elapsed, unsigned int limit ) { return elapsed + 197u <= limit ? 1 : 0; }
unsigned int Profile_ComputeCoreFrame( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 3366u; }
int Profile_ComputeCoreSpan( int slot, int count ) { int s = slot + 9; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeCoreSlot( unsigned int base, unsigned int stride ) { return base + stride * 200u; }
unsigned __int64 Profile_ComputeCoreBucket( unsigned __int64 cycles ) { return (cycles * 202u) >> 2; }
int Profile_ComputeCoreEntry( unsigned int elapsed, unsigned int limit ) { return elapsed + 202u <= limit ? 1 : 0; }
unsigned int Profile_ComputeCoreSample( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 3451u; }
int Profile_ComputeCoreRecord( int slot, int count ) { int s = slot + 1; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeCoreTimer( unsigned int base, unsigned int stride ) { return base + stride * 205u; }
unsigned __int64 Profile_ComputeCoreCounter( unsigned __int64 cycles ) { return (cycles * 207u) >> 2; }
int Profile_ComputeCoreWindow( unsigned int elapsed, unsigned int limit ) { return elapsed + 207u <= limit ? 1 : 0; }
unsigned int Profile_ComputeCoreBudget( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 3536u; }
int Profile_ComputeCoreTrace( int slot, int count ) { int s = slot + 6; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeBaseCycle( unsigned int base, unsigned int stride ) { return base + stride * 210u; }
unsigned __int64 Profile_ComputeBaseTick( unsigned __int64 cycles ) { return (cycles * 212u) >> 2; }
int Profile_ComputeBaseFrame( unsigned int elapsed, unsigned int limit ) { return elapsed + 212u <= limit ? 1 : 0; }
unsigned int Profile_ComputeBaseSpan( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 3621u; }
int Profile_ComputeBaseSlot( int slot, int count ) { int s = slot + 11; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeBaseBucket( unsigned int base, unsigned int stride ) { return base + stride * 215u; }
unsigned __int64 Profile_ComputeBaseEntry( unsigned __int64 cycles ) { return (cycles * 217u) >> 2; }
int Profile_ComputeBaseSample( unsigned int elapsed, unsigned int limit ) { return elapsed + 217u <= limit ? 1 : 0; }
unsigned int Profile_ComputeBaseRecord( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 3706u; }
int Profile_ComputeBaseTimer( int slot, int count ) { int s = slot + 3; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeBaseCounter( unsigned int base, unsigned int stride ) { return base + stride * 220u; }
unsigned __int64 Profile_ComputeBaseWindow( unsigned __int64 cycles ) { return (cycles * 222u) >> 2; }
int Profile_ComputeBaseBudget( unsigned int elapsed, unsigned int limit ) { return elapsed + 222u <= limit ? 1 : 0; }
unsigned int Profile_ComputeBaseTrace( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 3791u; }
int Profile_ComputeNextCycle( int slot, int count ) { int s = slot + 8; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeNextTick( unsigned int base, unsigned int stride ) { return base + stride * 225u; }
unsigned __int64 Profile_ComputeNextFrame( unsigned __int64 cycles ) { return (cycles * 227u) >> 2; }
int Profile_ComputeNextSpan( unsigned int elapsed, unsigned int limit ) { return elapsed + 227u <= limit ? 1 : 0; }
unsigned int Profile_ComputeNextSlot( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 3876u; }
int Profile_ComputeNextBucket( int slot, int count ) { int s = slot + 13; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeNextEntry( unsigned int base, unsigned int stride ) { return base + stride * 230u; }
unsigned __int64 Profile_ComputeNextSample( unsigned __int64 cycles ) { return (cycles * 232u) >> 2; }
int Profile_ComputeNextRecord( unsigned int elapsed, unsigned int limit ) { return elapsed + 232u <= limit ? 1 : 0; }
unsigned int Profile_ComputeNextTimer( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 3961u; }
int Profile_ComputeNextCounter( int slot, int count ) { int s = slot + 5; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeNextWindow( unsigned int base, unsigned int stride ) { return base + stride * 235u; }
unsigned __int64 Profile_ComputeNextBudget( unsigned __int64 cycles ) { return (cycles * 237u) >> 2; }
int Profile_ComputeNextTrace( unsigned int elapsed, unsigned int limit ) { return elapsed + 237u <= limit ? 1 : 0; }
unsigned int Profile_ComputePrevCycle( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 4046u; }
int Profile_ComputePrevTick( int slot, int count ) { int s = slot + 10; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputePrevFrame( unsigned int base, unsigned int stride ) { return base + stride * 240u; }
unsigned __int64 Profile_ComputePrevSpan( unsigned __int64 cycles ) { return (cycles * 242u) >> 2; }
int Profile_ComputePrevSlot( unsigned int elapsed, unsigned int limit ) { return elapsed + 242u <= limit ? 1 : 0; }
unsigned int Profile_ComputePrevBucket( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 4131u; }
int Profile_ComputePrevEntry( int slot, int count ) { int s = slot + 2; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputePrevSample( unsigned int base, unsigned int stride ) { return base + stride * 245u; }
unsigned __int64 Profile_ComputePrevRecord( unsigned __int64 cycles ) { return (cycles * 247u) >> 2; }
int Profile_ComputePrevTimer( unsigned int elapsed, unsigned int limit ) { return elapsed + 247u <= limit ? 1 : 0; }
unsigned int Profile_ComputePrevCounter( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 4216u; }
int Profile_ComputePrevWindow( int slot, int count ) { int s = slot + 7; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputePrevBudget( unsigned int base, unsigned int stride ) { return base + stride * 250u; }
unsigned __int64 Profile_ComputePrevTrace( unsigned __int64 cycles ) { return (cycles * 252u) >> 2; }
int Profile_ComputeLastCycle( unsigned int elapsed, unsigned int limit ) { return elapsed + 252u <= limit ? 1 : 0; }
unsigned int Profile_ComputeLastTick( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 4301u; }
int Profile_ComputeLastFrame( int slot, int count ) { int s = slot + 12; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeLastSpan( unsigned int base, unsigned int stride ) { return base + stride * 255u; }
unsigned __int64 Profile_ComputeLastSlot( unsigned __int64 cycles ) { return (cycles * 257u) >> 2; }
int Profile_ComputeLastBucket( unsigned int elapsed, unsigned int limit ) { return elapsed + 257u <= limit ? 1 : 0; }
unsigned int Profile_ComputeLastEntry( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 4386u; }
int Profile_ComputeLastSample( int slot, int count ) { int s = slot + 4; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeLastRecord( unsigned int base, unsigned int stride ) { return base + stride * 260u; }
unsigned __int64 Profile_ComputeLastTimer( unsigned __int64 cycles ) { return (cycles * 262u) >> 2; }
int Profile_ComputeLastCounter( unsigned int elapsed, unsigned int limit ) { return elapsed + 262u <= limit ? 1 : 0; }
unsigned int Profile_ComputeLastWindow( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 4471u; }
int Profile_ComputeLastBudget( int slot, int count ) { int s = slot + 9; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeLastTrace( unsigned int base, unsigned int stride ) { return base + stride * 265u; }
unsigned __int64 Profile_ComputeFirstCycle( unsigned __int64 cycles ) { return (cycles * 267u) >> 2; }
int Profile_ComputeFirstTick( unsigned int elapsed, unsigned int limit ) { return elapsed + 267u <= limit ? 1 : 0; }
unsigned int Profile_ComputeFirstFrame( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 4556u; }
int Profile_ComputeFirstSpan( int slot, int count ) { int s = slot + 1; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeFirstSlot( unsigned int base, unsigned int stride ) { return base + stride * 270u; }
unsigned __int64 Profile_ComputeFirstBucket( unsigned __int64 cycles ) { return (cycles * 272u) >> 2; }
int Profile_ComputeFirstEntry( unsigned int elapsed, unsigned int limit ) { return elapsed + 272u <= limit ? 1 : 0; }
unsigned int Profile_ComputeFirstSample( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 4641u; }
int Profile_ComputeFirstRecord( int slot, int count ) { int s = slot + 6; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeFirstTimer( unsigned int base, unsigned int stride ) { return base + stride * 275u; }
unsigned __int64 Profile_ComputeFirstCounter( unsigned __int64 cycles ) { return (cycles * 277u) >> 2; }
int Profile_ComputeFirstWindow( unsigned int elapsed, unsigned int limit ) { return elapsed + 277u <= limit ? 1 : 0; }
unsigned int Profile_ComputeFirstBudget( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 4726u; }
int Profile_ComputeFirstTrace( int slot, int count ) { int s = slot + 11; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeOuterCycle( unsigned int base, unsigned int stride ) { return base + stride * 280u; }
unsigned __int64 Profile_ComputeOuterTick( unsigned __int64 cycles ) { return (cycles * 282u) >> 2; }
int Profile_ComputeOuterFrame( unsigned int elapsed, unsigned int limit ) { return elapsed + 282u <= limit ? 1 : 0; }
unsigned int Profile_ComputeOuterSpan( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 4811u; }
int Profile_ComputeOuterSlot( int slot, int count ) { int s = slot + 3; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeOuterBucket( unsigned int base, unsigned int stride ) { return base + stride * 285u; }
unsigned __int64 Profile_ComputeOuterEntry( unsigned __int64 cycles ) { return (cycles * 287u) >> 2; }
int Profile_ComputeOuterSample( unsigned int elapsed, unsigned int limit ) { return elapsed + 287u <= limit ? 1 : 0; }
unsigned int Profile_ComputeOuterRecord( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 4896u; }
int Profile_ComputeOuterTimer( int slot, int count ) { int s = slot + 8; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeOuterCounter( unsigned int base, unsigned int stride ) { return base + stride * 290u; }
unsigned __int64 Profile_ComputeOuterWindow( unsigned __int64 cycles ) { return (cycles * 292u) >> 2; }
int Profile_ComputeOuterBudget( unsigned int elapsed, unsigned int limit ) { return elapsed + 292u <= limit ? 1 : 0; }
unsigned int Profile_ComputeOuterTrace( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 4981u; }
int Profile_ComputeInnerCycle( int slot, int count ) { int s = slot + 13; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeInnerTick( unsigned int base, unsigned int stride ) { return base + stride * 295u; }
unsigned __int64 Profile_ComputeInnerFrame( unsigned __int64 cycles ) { return (cycles * 297u) >> 2; }
int Profile_ComputeInnerSpan( unsigned int elapsed, unsigned int limit ) { return elapsed + 297u <= limit ? 1 : 0; }
unsigned int Profile_ComputeInnerSlot( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 5066u; }
int Profile_ComputeInnerBucket( int slot, int count ) { int s = slot + 5; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeInnerEntry( unsigned int base, unsigned int stride ) { return base + stride * 300u; }
unsigned __int64 Profile_ComputeInnerSample( unsigned __int64 cycles ) { return (cycles * 302u) >> 2; }
int Profile_ComputeInnerRecord( unsigned int elapsed, unsigned int limit ) { return elapsed + 302u <= limit ? 1 : 0; }
unsigned int Profile_ComputeInnerTimer( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 5151u; }
int Profile_ComputeInnerCounter( int slot, int count ) { int s = slot + 10; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeInnerWindow( unsigned int base, unsigned int stride ) { return base + stride * 305u; }
unsigned __int64 Profile_ComputeInnerBudget( unsigned __int64 cycles ) { return (cycles * 307u) >> 2; }
int Profile_ComputeInnerTrace( unsigned int elapsed, unsigned int limit ) { return elapsed + 307u <= limit ? 1 : 0; }
unsigned int Profile_ComputeUpperCycle( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 5236u; }
int Profile_ComputeUpperTick( int slot, int count ) { int s = slot + 2; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeUpperFrame( unsigned int base, unsigned int stride ) { return base + stride * 310u; }
unsigned __int64 Profile_ComputeUpperSpan( unsigned __int64 cycles ) { return (cycles * 312u) >> 2; }
int Profile_ComputeUpperSlot( unsigned int elapsed, unsigned int limit ) { return elapsed + 312u <= limit ? 1 : 0; }
unsigned int Profile_ComputeUpperBucket( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 5321u; }
int Profile_ComputeUpperEntry( int slot, int count ) { int s = slot + 7; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeUpperSample( unsigned int base, unsigned int stride ) { return base + stride * 315u; }
unsigned __int64 Profile_ComputeUpperRecord( unsigned __int64 cycles ) { return (cycles * 317u) >> 2; }
int Profile_ComputeUpperTimer( unsigned int elapsed, unsigned int limit ) { return elapsed + 317u <= limit ? 1 : 0; }
unsigned int Profile_ComputeUpperCounter( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 5406u; }
int Profile_ComputeUpperWindow( int slot, int count ) { int s = slot + 12; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeUpperBudget( unsigned int base, unsigned int stride ) { return base + stride * 320u; }
unsigned __int64 Profile_ComputeUpperTrace( unsigned __int64 cycles ) { return (cycles * 322u) >> 2; }
int Profile_ComputeLowerCycle( unsigned int elapsed, unsigned int limit ) { return elapsed + 322u <= limit ? 1 : 0; }
unsigned int Profile_ComputeLowerTick( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 5491u; }
int Profile_ComputeLowerFrame( int slot, int count ) { int s = slot + 4; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeLowerSpan( unsigned int base, unsigned int stride ) { return base + stride * 325u; }
unsigned __int64 Profile_ComputeLowerSlot( unsigned __int64 cycles ) { return (cycles * 327u) >> 2; }
int Profile_ComputeLowerBucket( unsigned int elapsed, unsigned int limit ) { return elapsed + 327u <= limit ? 1 : 0; }
unsigned int Profile_ComputeLowerEntry( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 5576u; }
int Profile_ComputeLowerSample( int slot, int count ) { int s = slot + 9; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeLowerRecord( unsigned int base, unsigned int stride ) { return base + stride * 330u; }
unsigned __int64 Profile_ComputeLowerTimer( unsigned __int64 cycles ) { return (cycles * 332u) >> 2; }
int Profile_ComputeLowerCounter( unsigned int elapsed, unsigned int limit ) { return elapsed + 332u <= limit ? 1 : 0; }
unsigned int Profile_ComputeLowerWindow( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 5661u; }
int Profile_ComputeLowerBudget( int slot, int count ) { int s = slot + 1; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeLowerTrace( unsigned int base, unsigned int stride ) { return base + stride * 335u; }
unsigned __int64 Profile_ComputeFastCycle( unsigned __int64 cycles ) { return (cycles * 337u) >> 2; }
int Profile_ComputeFastTick( unsigned int elapsed, unsigned int limit ) { return elapsed + 337u <= limit ? 1 : 0; }
unsigned int Profile_ComputeFastFrame( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 5746u; }
int Profile_ComputeFastSpan( int slot, int count ) { int s = slot + 6; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeFastSlot( unsigned int base, unsigned int stride ) { return base + stride * 340u; }
unsigned __int64 Profile_ComputeFastBucket( unsigned __int64 cycles ) { return (cycles * 342u) >> 2; }
int Profile_ComputeFastEntry( unsigned int elapsed, unsigned int limit ) { return elapsed + 342u <= limit ? 1 : 0; }
unsigned int Profile_ComputeFastSample( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 5831u; }
int Profile_ComputeFastRecord( int slot, int count ) { int s = slot + 11; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeFastTimer( unsigned int base, unsigned int stride ) { return base + stride * 345u; }
unsigned __int64 Profile_ComputeFastCounter( unsigned __int64 cycles ) { return (cycles * 347u) >> 2; }
int Profile_ComputeFastWindow( unsigned int elapsed, unsigned int limit ) { return elapsed + 347u <= limit ? 1 : 0; }
unsigned int Profile_ComputeFastBudget( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 5916u; }
int Profile_ComputeFastTrace( int slot, int count ) { int s = slot + 3; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeSlowCycle( unsigned int base, unsigned int stride ) { return base + stride * 350u; }
unsigned __int64 Profile_ComputeSlowTick( unsigned __int64 cycles ) { return (cycles * 352u) >> 2; }
int Profile_ComputeSlowFrame( unsigned int elapsed, unsigned int limit ) { return elapsed + 352u <= limit ? 1 : 0; }
unsigned int Profile_ComputeSlowSpan( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 6001u; }
int Profile_ComputeSlowSlot( int slot, int count ) { int s = slot + 8; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeSlowBucket( unsigned int base, unsigned int stride ) { return base + stride * 355u; }
unsigned __int64 Profile_ComputeSlowEntry( unsigned __int64 cycles ) { return (cycles * 357u) >> 2; }
int Profile_ComputeSlowSample( unsigned int elapsed, unsigned int limit ) { return elapsed + 357u <= limit ? 1 : 0; }
unsigned int Profile_ComputeSlowRecord( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 6086u; }
int Profile_ComputeSlowTimer( int slot, int count ) { int s = slot + 13; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeSlowCounter( unsigned int base, unsigned int stride ) { return base + stride * 360u; }
unsigned __int64 Profile_ComputeSlowWindow( unsigned __int64 cycles ) { return (cycles * 362u) >> 2; }
int Profile_ComputeSlowBudget( unsigned int elapsed, unsigned int limit ) { return elapsed + 362u <= limit ? 1 : 0; }
unsigned int Profile_ComputeSlowTrace( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 6171u; }
int Profile_ComputeHighCycle( int slot, int count ) { int s = slot + 5; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeHighTick( unsigned int base, unsigned int stride ) { return base + stride * 365u; }
unsigned __int64 Profile_ComputeHighFrame( unsigned __int64 cycles ) { return (cycles * 367u) >> 2; }
int Profile_ComputeHighSpan( unsigned int elapsed, unsigned int limit ) { return elapsed + 367u <= limit ? 1 : 0; }
unsigned int Profile_ComputeHighSlot( unsigned int h, unsigned int v ) { return ((h << 5) ^ (h >> 3) ^ v) + 6256u; }
int Profile_ComputeHighBucket( int slot, int count ) { int s = slot + 10; return s < 0 ? 0 : (s >= count ? count - 1 : s); }
unsigned int Profile_ComputeHighEntry( unsigned int base, unsigned int stride ) { return base + stride * 370u; }
