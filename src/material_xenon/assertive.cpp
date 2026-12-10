/*
===========================================================================
Call of Duty 4 converter tools.
Assertion messages and symbolic stack traces.
===========================================================================
*/

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>

#include "../shared/vc8/stack_frames.h"

#include "../shared/vc8/assertive.h"
#include "../shared/vc8/q_shared.h"

struct AddressInfo {
    unsigned address;
    char moduleName[64];
    char bestFunction[64];
    char bestFunctionFilename[64];
    unsigned bestFunctionAddress;
    char bestLineFilename[64];
    unsigned bestLineAddress;
    unsigned bestLineNumber;
};

static char lineBuffer[256] = {0};
static char *startOfStackTrace = NULL;
static int lineBufferEndPos = 0;
static char modulePath[MAX_PATH] = {0};
static int lineBufferStartPos = 0;
static AddressInfo g_assertAddress[32] = {0};
static char stackTrace[4096] = {0};
static int g_assertAddressCount = 0;
int alwaysfails = 0;
static bool shouldQuitOnError = false;
int isHandlingAssert = 0;
static void (*AssertCallback)(const char *message) = 0;

/*
=============
FixWindowsDesktop
=============
*/
void FixWindowsDesktop() {
	unsigned short ramp[3][256];
	unsigned short i;
	HWND window;
	HDC dc;

	ChangeDisplaySettingsA( NULL, 0 );
	window = GetDesktopWindow();
	dc = GetDC( window );
	for ( i = 0; i < 256; i++ ) {
		ramp[0][i] = i * 257;
		ramp[1][i] = i * 257;
		ramp[2][i] = i * 257;
	}
	SetDeviceGammaRamp( dc, ramp );
	ReleaseDC( window, dc );
}

/*
=============
ParseError
=============
*/
static void ParseError(const char *msg) {
    MessageBoxA(GetActiveWindow(), msg, ".map parse error", MB_ICONERROR);
}

/*
=============
ReadLine
=============
*/
static bool ReadLine(FILE *fp) {
    bool skipLine;
    int i;

restart:
    skipLine = false;
    lineBufferEndPos -= lineBufferStartPos;
    memmove(lineBuffer, lineBuffer + lineBufferStartPos, lineBufferEndPos);
    lineBufferStartPos = 0;

retry:
    lineBufferEndPos += fread(lineBuffer + lineBufferEndPos, 1, sizeof(lineBuffer) - lineBufferEndPos - 1, fp);
    lineBuffer[lineBufferEndPos] = 0;
    if (!lineBufferEndPos) {
        return false;
    }
    for (i = 0; i < lineBufferEndPos; i++) {
        if (lineBuffer[i] == '\n') {
            lineBuffer[i] = 0;
            if (lineBuffer[i + 1] == '\r') {
                lineBufferStartPos = i + 2;
            } else {
                lineBufferStartPos = i + 1;
            }
            if (skipLine) {
                goto restart;
            }
            return true;
        }
    }
    skipLine = true;
    lineBufferEndPos = 0;
    goto retry;
}

/*
=============
SkipLines
=============
*/
static bool SkipLines(int lineCount, FILE *fp, bool warn) {
    int i;

    for (i = 0; i < lineCount; i++) {
        if (!ReadLine(fp)) {
            return false;
        }
    }
    return true;
}

/*
=============
ParseMapFile
=============
*/
static bool ParseMapFile( FILE *fp, unsigned baseAddress, const char *mapName )
{
    unsigned loadAddress;
    unsigned group, offset, address;
    unsigned endAddress;
    unsigned actualAddress;
    char function[1024];
    char filenameBuffer[1024];
    int lineNumber[4], lineGroup[4], lineOffset[4];
    int count, i, k;
    AddressInfo *info;
    const char *filename;
    const char *shortFilename;
    char *functionName, *functionEnd;
    char *start, *end;

    do
    {
        if ( !ReadLine( fp ) )
            return false;
    } while ( sscanf( lineBuffer, " Preferred load address is %x\r\n", &loadAddress ) != 1 );
    if ( !SkipLines( 2, fp, true ) )
        return false;

    endAddress = 0;
    for ( ;; )
    {
        if ( !ReadLine( fp ) )
            return false;
        if ( !lineBuffer[0] )
            break;
        if ( sscanf( lineBuffer, "%x:%x %xH %s %s", &group, &offset, &address, function, filenameBuffer ) != 5 )
        {
            ParseError( "Unknown line format in the segments section" );
            return false;
        }
        if ( group == 1 && endAddress < offset + address + baseAddress + 0x1000 )
            endAddress = offset + address + baseAddress + 0x1000;
    }
    for ( i = 0; i < g_assertAddressCount; i++ )
    {
        info = &g_assertAddress[i];
        if ( info->address < baseAddress || info->address >= endAddress )
            continue;
        I_strncpyz( info->moduleName, mapName, sizeof( info->moduleName ) );
    }

    do
    {
        if ( !ReadLine( fp ) )
            return false;
    } while ( !strstr( lineBuffer, "Publics by Value" ) );
    if ( !SkipLines( 1, fp, true ) )
        return false;
    for ( ;; )
    {
        if ( !ReadLine( fp ) )
            return false;
        if ( !lineBuffer[0] )
            break;
        if ( sscanf( lineBuffer, "%x:%x %s %x", &group, &offset, function, &address ) != 4 )
        {
            ParseError( "Unknown line format in the public symbols section" );
            return false;
        }
        filename = strrchr( lineBuffer, ' ' );
        if ( !filename || sscanf( filename + 1, "%s", filenameBuffer ) != 1 )
        {
            ParseError( "Couldn't parse file name in the public symbols section" );
            return false;
        }
        actualAddress = address;
        for ( i = 0; i < g_assertAddressCount; i++ )
        {
            info = &g_assertAddress[i];
            if ( info->address < baseAddress || info->address >= endAddress )
                continue;
            if ( actualAddress <= info->address &&
                ( !info->bestFunction[0] || info->bestFunctionAddress < actualAddress ) )
            {
                info->bestFunctionAddress = actualAddress;
                functionName = function;
                if ( *functionName == '_' || *functionName == '?' )
                    functionName++;
                I_strncpyz( info->bestFunction, functionName, sizeof( info->bestFunction ) );
                functionEnd = strchr( info->bestFunction, '@' );
                if ( functionEnd )
                    *functionEnd = 0;
                shortFilename = strrchr( filenameBuffer, '\\' );
                if ( shortFilename )
                    shortFilename++;
                else
                    shortFilename = filenameBuffer;
                I_strncpyz( info->bestFunctionFilename, shortFilename, sizeof( info->bestFunctionFilename ) );
            }
        }
    }

    if ( !SkipLines( 2, fp, true ) )
        return false;
    if ( !ReadLine( fp ) )
        return false;
    if ( !strcmp( lineBuffer, " Static symbols\r" ) )
    {
        if ( !SkipLines( 1, fp, true ) )
            return false;
        for ( ;; )
        {
            if ( !ReadLine( fp ) )
                break;
            if ( !lineBuffer[0] )
                break;
            if ( sscanf( lineBuffer, "%x:%x %s %x", &group, &offset, function, &address ) != 4 )
            {
                ParseError( "Unknown line format in the static symbols section" );
                return false;
            }
            filename = strrchr( lineBuffer, ' ' );
            if ( !filename || sscanf( filename + 1, "%s", filenameBuffer ) != 1 )
            {
                ParseError( "Couldn't parse file name in the static symbols section" );
                return false;
            }
            actualAddress = address;
            for ( i = 0; i < g_assertAddressCount; i++ )
            {
                info = &g_assertAddress[i];
                if ( info->address < baseAddress || info->address >= endAddress )
                    continue;
                if ( actualAddress <= info->address &&
                    ( !info->bestFunction[0] || info->bestFunctionAddress < actualAddress ) )
                {
                    info->bestFunctionAddress = actualAddress;
                    functionName = function;
                    if ( *functionName == '_' || *functionName == '?' )
                        functionName++;
                    I_strncpyz( info->bestFunction, functionName, sizeof( info->bestFunction ) );
                    functionEnd = strchr( info->bestFunction, '@' );
                    if ( functionEnd )
                        *functionEnd = 0;
                    shortFilename = strrchr( filenameBuffer, '\\' );
                    if ( shortFilename )
                        shortFilename++;
                    else
                        shortFilename = filenameBuffer;
                    I_strncpyz( info->bestFunctionFilename, shortFilename, sizeof( info->bestFunctionFilename ) );
                }
            }
        }
    }
    for ( ;; )
    {
        if ( !ReadLine( fp ) )
            break;
        if ( strncmp( lineBuffer, "Line numbers for ", 17 ) )
        {
            ParseError( "Expected line number section" );
            return false;
        }
        start = strchr( lineBuffer, '(' );
        if ( !start )
        {
            ParseError( "Couldn't find '(' for the name of the source file in line number section" );
            return false;
        }
        end = strchr( start, ')' );
        if ( !end )
        {
            ParseError( "Couldn't find ')' for the name of the source file in line number section" );
            return false;
        }
        strncpy( filenameBuffer, start + 1, end - start - 1 );
        filenameBuffer[end - start - 1] = 0;
        filename = filenameBuffer;
        if ( !SkipLines( 1, fp, true ) )
            return false;
        for ( ;; )
        {
            if ( !ReadLine( fp ) )
                break;
            if ( !lineBuffer[0] )
                break;
            count = sscanf( lineBuffer, "%i %x:%x %i %x:%x %i %x:%x %i %x:%x\r\n",
                &lineNumber[0], &lineGroup[0], &lineOffset[0],
                &lineNumber[1], &lineGroup[1], &lineOffset[1],
                &lineNumber[2], &lineGroup[2], &lineOffset[2],
                &lineNumber[3], &lineGroup[3], &lineOffset[3] );
            if ( count % 3 || count / 3 <= 0 )
            {
                ParseError( "unknown line format in the line number section" );
                return false;
            }
            for ( k = 0; k * 3 < count; k++ )
            {
                actualAddress = lineOffset[k] + baseAddress + 0x1000;
                for ( i = 0; i < g_assertAddressCount; i++ )
                {
                    info = &g_assertAddress[i];
                    if ( info->address < baseAddress || info->address >= endAddress )
                        continue;
                    if ( actualAddress <= info->address &&
                        ( !info->bestLineFilename[0] || info->bestLineAddress < actualAddress ) )
                    {
                        info->bestLineAddress = actualAddress;
                        info->bestLineNumber = lineNumber[k];
                        shortFilename = strrchr( filename, '\\' );
                        if ( shortFilename )
                            shortFilename++;
                        else
                            shortFilename = filename;
                        I_strncpyz( info->bestLineFilename, shortFilename, sizeof( info->bestLineFilename ) );
                    }
                }
            }
        }
    }
    return true;
}

/*
=============
GetModuleBase
=============
*/
static unsigned GetModuleBase(const char *name) {
    char moduleName[MAX_PATH];
    int length, i;
    HMODULE module;

    length = strlen(name);
    for (i = length - 1; i >= 0; i--) {
        if (name[i] == '.' || name[i] == '/' || name[i] == '\\') {
            if (i >= 0 && name[i] == '.') {
                length = i;
            }
            break;
        }
    }
    memcpy(moduleName, name, length);
    strcpy(moduleName + length, ".exe");
    module = GetModuleHandleA(moduleName);
    if (!module) {
        strcpy(moduleName + length, ".dll");
        module = GetModuleHandleA(moduleName);
    }
    return (unsigned)module;
}

/*
=============
LoadMapFilesForDir
=============
*/
static void LoadMapFilesForDir(const char *dir) {
    char searchSpec[2048];
    char mapName[2048];
    WIN32_FIND_DATA wfd;
    HANDLE handle;
    FILE *fp;
    unsigned baseAddress;

    if (*dir) {
        sprintf(searchSpec, "%s\\*.map", dir);
    } else {
        strcpy(searchSpec, "*.map");
    }
    handle = FindFirstFileA(searchSpec, &wfd);
    if (handle == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        baseAddress = GetModuleBase(wfd.cFileName);
        if (!baseAddress) {
            continue;
        }
        fp = fopen(wfd.cFileName, "rb");
        if (fp) {
            strcpy(mapName, wfd.cFileName);
            mapName[strlen(mapName) - 4] = 0;
            ParseMapFile(fp, baseAddress, mapName);
            fclose(fp);
        }
    } while (FindNextFileA(handle, &wfd));
    FindClose(handle);
}

/*
=============
LoadMapFiles
=============
*/
static int LoadMapFiles(char *msg) {
    char *out;
    int i;

    LoadMapFilesForDir("");
    out = msg;
    for (i = 0; i < g_assertAddressCount; i++) {
        if (!g_assertAddress[i].moduleName[0]) {
            continue;
        }
        out += sprintf(out, "%s:    ", g_assertAddress[i].moduleName);
        if (g_assertAddress[i].bestLineFilename[0]) {
            out += sprintf(out, "%s        ...%s, line %i", g_assertAddress[i].bestFunction,
                g_assertAddress[i].bestLineFilename, g_assertAddress[i].bestLineNumber);
        } else if (g_assertAddress[i].bestFunction[0]) {
            out += sprintf(out, "%s        ...%s, address %x", g_assertAddress[i].bestFunction,
                g_assertAddress[i].bestFunctionFilename, g_assertAddress[i].address);
        } else {
            out += sprintf(out, "%s, address %x", g_assertAddress[i].bestFunction, g_assertAddress[i].address);
        }
        out += sprintf(out, "\n");
    }
    return out - msg;
}

/*
=============
DoStackTrace
=============
*/
int DoStackTrace(char *msg, int skipCount, int type) {
    unsigned *frame;
    unsigned currentFrame;
    unsigned address;
    int i;

    memset(g_assertAddress, 0, sizeof(g_assertAddress));
    g_assertAddressCount = 0;
    __asm mov frame, ebp
    for (i = 0; i < 32 + skipCount; i++) {
        __asm {
            mov ecx, frame
            mov currentFrame, ecx
        }
        if (currentFrame <= 1024) {
            break;
        }
        __asm {
            mov eax, [ecx]
            mov frame, eax
            mov eax, [ecx + 4]
            mov address, eax
        }
        if (i >= skipCount) {
            g_assertAddress[g_assertAddressCount++].address = address - 5;
            if (!frame) {
                break;
            }
            int stackDistance = (char *)DoStackTrace - (char *)frame;
            if (stackDistance < -20 * 1024 * 1024 ||
                stackDistance > 20 * 1024 * 1024) {
                break;
            }
        }
    }
    return LoadMapFiles(msg);
}

void RestoreWindow()
{
}

void SetAssertCallbackHandler( void ( *AssertCallbackFunc )( const char *message ) )
{
	AssertCallback = AssertCallbackFunc;
}

/*
=============
CopyMessageToClipboard
=============
*/
static void CopyMessageToClipboard() {
    HGLOBAL global;
    char *text;

    if (OpenClipboard(GetDesktopWindow())) {
        EmptyClipboard();
        global = GlobalAlloc(GMEM_MOVEABLE, strlen(stackTrace) + 1);
        if (global) {
            text = (char *)GlobalLock(global);
            if (text) {
                strcpy(text, stackTrace);
                GlobalUnlock(global);
                SetClipboardData(CF_TEXT, global);
            }
        }
        CloseClipboard();
    }
}

/*
=============
DisplayAssertMessage
=============
*/
static bool DisplayAssertMessage(int type, int recursive) {
    const char *title;
    if (AssertCallback) {
        AssertCallback(stackTrace);
    }
    switch (type) {
    case 0:
        title = "ASSERTION FAILURE... (this text is on the clipboard)";
        break;
    case 1:
        title = "SANITY CHECK FAILURE... (this text is on the clipboard)";
        break;
    default:
        title = "INTERNAL ERROR";
        break;
    }
    switch (MessageBoxA(GetActiveWindow(), stackTrace, title,
        MB_OKCANCEL | MB_ICONERROR | MB_TASKMODAL | MB_SETFOREGROUND)) {
    case IDOK:
        if (recursive == 1) {
            return true;
        }
        ExitProcess(-1);
        break;
    }
    return true;
}

/*
=============
BuildAssertMessage
=============
*/
static void BuildAssertMessage(const char *expr, const char *filename, int line, int type, int skipLevels, char *message) {
    char unknown[] = "<unknown>";
    char *end;

    if (!filename) {
        filename = unknown;
    }
    if (!expr) {
        expr = unknown;
    }
    if (!GetModuleFileNameA(0, modulePath, sizeof(modulePath))) {
        strcpy(modulePath, "<unknown application>");
    }
    end = message + sprintf(message, "Expression:\n    %s\n\nModule:    %s\nFile:    %s\nLine:    %d\n\n",
        expr, modulePath, filename, line);
    DoStackTrace(end, skipLevels + 1, type);
}

/*
=============
RefreshQuitOnErrorCondition
=============
*/
void RefreshQuitOnErrorCondition() {
    shouldQuitOnError = false;
}

/*
=============
QuitOnError
=============
*/
bool QuitOnError() {
    RefreshQuitOnErrorCondition();
    return shouldQuitOnError;
}

void OutOfMemory( const char *file, int line )
{
	Com_Printf( 16, "Out of memory: filename '%s', line %d\n", file, line );
	exit( -1 );
}


/*
=============
MyAssertHandler
=============
*/
void MyAssertHandler(const char *filename, int line, int type, const char *fmt, ...) {
    static int lastAssertType;
    static char message[1024];
    va_list vargs;
    bool shouldBreak;

    va_start(vargs, fmt);
    _vsnprintf(message, sizeof(message), fmt, vargs);
    va_end(vargs);
    message[sizeof(message) - 1] = 0;

    if (isHandlingAssert) {
        CopyMessageToClipboard();
        DisplayAssertMessage(lastAssertType, true);
        BuildAssertMessage(message, filename, line, type, 1, stackTrace);
        if (isHandlingAssert == 1) {
            isHandlingAssert = 2;
            Com_Printf(16, "ASSERTBEGIN - ( Recursive assert )---------------------------------------------\n");
            Com_Printf(16, stackTrace);
            Com_Printf(16, "ASSERTEND - ( Recursive assert ) ----------------------------------------------\n\n");
        }
        exit(-1);
    }
    lastAssertType = type;
    isHandlingAssert = 1;
    BuildAssertMessage(message, filename, line, type, 1, stackTrace);
    Com_Printf(16, "ASSERTBEGIN -------------------------------------------------------------------\n");
    Com_Printf(16, "%s", stackTrace);
    Com_Printf(16, "ASSERTEND ---------------------------------------------------------------------\n");
    if (QuitOnError()) {
        ExitProcess(-1);
    }
    CopyMessageToClipboard();
    shouldBreak = DisplayAssertMessage(type, false);
    isHandlingAssert = 0;
    if (shouldBreak) {
        DebugBreak();
    }
}
