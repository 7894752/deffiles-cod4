/*
===========================================================================
Call of Duty 4 converter tools.

Model alias converter includes, limits and assertion support.

Distributed under the terms in
COPYING (GPL version 3 or later, with id Software's additional terms).
===========================================================================
*/

#ifndef XMODELALIAS_H
#define XMODELALIAS_H

#include <windows.h>
#include <string>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>

#include "../convert_value.h"

// The .gdf defines model1 through model50.
#define MAX_XMODELALIAS 50
#include "../shared/format_limits.h"

#include "../shared/assertive.h"

char *va( const char *format, ... );

#endif
