/*
===========================================================================
Call of Duty 4 converter tools.

Surface type and content flag lookup utilities shared by the converter family.
Dead-code reconstruction (not original source): the linker discards these
functions; the unit keeps the object the original link layout reflects.
===========================================================================
*/
#include <string.h>

int Com_SurfaceTypeFromName( const char *name ) {
	if ( !stricmp( name, "default" ) ) return 0;
	if ( !stricmp( name, "bark" ) ) return 1;
	if ( !stricmp( name, "brick" ) ) return 2;
	if ( !stricmp( name, "carpet" ) ) return 3;
	if ( !stricmp( name, "cloth" ) ) return 4;
	if ( !stricmp( name, "concrete" ) ) return 5;
	if ( !stricmp( name, "dirt" ) ) return 6;
	if ( !stricmp( name, "flesh" ) ) return 7;
	if ( !stricmp( name, "foliage" ) ) return 8;
	if ( !stricmp( name, "glass" ) ) return 9;
	if ( !stricmp( name, "grass" ) ) return 10;
	if ( !stricmp( name, "gravel" ) ) return 11;
	if ( !stricmp( name, "ice" ) ) return 12;
	if ( !stricmp( name, "metal" ) ) return 13;
	if ( !stricmp( name, "mud" ) ) return 14;
	if ( !stricmp( name, "paper" ) ) return 15;
	if ( !stricmp( name, "plaster" ) ) return 16;
	if ( !stricmp( name, "rock" ) ) return 17;
	if ( !stricmp( name, "sand" ) ) return 18;
	if ( !stricmp( name, "snow" ) ) return 19;
	if ( !stricmp( name, "water" ) ) return 20;
	if ( !stricmp( name, "wood" ) ) return 21;
	if ( !stricmp( name, "asphalt" ) ) return 22;
	if ( !stricmp( name, "ceramic" ) ) return 23;
	if ( !stricmp( name, "plastic" ) ) return 24;
	if ( !stricmp( name, "rubber" ) ) return 25;
	if ( !stricmp( name, "cushion" ) ) return 26;
	if ( !stricmp( name, "fruit" ) ) return 27;
	if ( !stricmp( name, "paintedmetal" ) ) return 28;
	if ( !stricmp( name, "opaqueglass" ) ) return 9;
	return -1;
}

const char *Com_SurfaceTypeToName( int typeIndex ) {
	if ( typeIndex == 1 ) return "bark";
	if ( typeIndex == 2 ) return "brick";
	if ( typeIndex == 3 ) return "carpet";
	if ( typeIndex == 4 ) return "cloth";
	if ( typeIndex == 5 ) return "concrete";
	if ( typeIndex == 6 ) return "dirt";
	if ( typeIndex == 7 ) return "flesh";
	if ( typeIndex == 8 ) return "foliage";
	if ( typeIndex == 9 ) return "glass";
	if ( typeIndex == 10 ) return "grass";
	if ( typeIndex == 11 ) return "gravel";
	if ( typeIndex == 12 ) return "ice";
	if ( typeIndex == 13 ) return "metal";
	if ( typeIndex == 14 ) return "mud";
	if ( typeIndex == 15 ) return "paper";
	if ( typeIndex == 16 ) return "plaster";
	if ( typeIndex == 17 ) return "rock";
	if ( typeIndex == 18 ) return "sand";
	if ( typeIndex == 19 ) return "snow";
	if ( typeIndex == 20 ) return "water";
	if ( typeIndex == 21 ) return "wood";
	if ( typeIndex == 22 ) return "asphalt";
	if ( typeIndex == 23 ) return "ceramic";
	if ( typeIndex == 24 ) return "plastic";
	if ( typeIndex == 25 ) return "rubber";
	if ( typeIndex == 26 ) return "cushion";
	if ( typeIndex == 27 ) return "fruit";
	if ( typeIndex == 28 ) return "paintedmetal";
	return "default";
}

unsigned int Com_ContentsFlagFromName( const char *name ) {
	if ( !stricmp( name, "clipmissile" ) ) return 0x80;
	if ( !stricmp( name, "ai_nosight" ) ) return 0x1000;
	if ( !stricmp( name, "clipshot" ) ) return 0x2000;
	if ( !stricmp( name, "playerclip" ) ) return 0x10000;
	if ( !stricmp( name, "monsterclip" ) ) return 0x20000;
	if ( !stricmp( name, "vehicleclip" ) ) return 0x200;
	if ( !stricmp( name, "itemclip" ) ) return 0x400;
	if ( !stricmp( name, "nodrop" ) ) return 0x80000000;
	if ( !stricmp( name, "trans" ) ) return 0x20000000;
	if ( !stricmp( name, "noncolliding" ) ) return 0x4;
	if ( !stricmp( name, "detail" ) ) return 0x8000000;
	if ( !stricmp( name, "structural" ) ) return 0x10000000;
	if ( !stricmp( name, "canshootclip" ) ) return 0x40;
	if ( !stricmp( name, "sky" ) ) return 0x800;
	if ( !stricmp( name, "mantleOn" ) ) return 0x1000000;
	if ( !stricmp( name, "mantleOver" ) ) return 0x1000000;
	return 0;
}

unsigned int Com_SurfaceFlagFromName( const char *name ) {
	if ( !stricmp( name, "nonsolid" ) ) return 0x4000;
	if ( !stricmp( name, "portal" ) ) return 0x80000000;
	if ( !stricmp( name, "sky" ) ) return 0x4;
	if ( !stricmp( name, "nocastshadow" ) ) return 0x40000;
	if ( !stricmp( name, "slick" ) ) return 0x2;
	if ( !stricmp( name, "noimpact" ) ) return 0x10;
	if ( !stricmp( name, "nomarks" ) ) return 0x20;
	if ( !stricmp( name, "nopenetrate" ) ) return 0x100;
	if ( !stricmp( name, "ladder" ) ) return 0x8;
	if ( !stricmp( name, "nodamage" ) ) return 0x1;
	if ( !stricmp( name, "mantleOn" ) ) return 0x2000000;
	if ( !stricmp( name, "mantleOver" ) ) return 0x4000000;
	if ( !stricmp( name, "nosteps" ) ) return 0x2000;
	if ( !stricmp( name, "nodraw" ) ) return 0x80;
	if ( !stricmp( name, "nolightmap" ) ) return 0x400;
	if ( !stricmp( name, "nodlight" ) ) return 0x20000;
	return 0;
}

unsigned int Com_ToolFlagFromName( const char *name ) {
	if ( !stricmp( name, "origin" ) ) return 0x4;
	if ( !stricmp( name, "physicsGeom" ) ) return 0x400;
	if ( !stricmp( name, "lightPortal" ) ) return 0x2000;
	if ( !stricmp( name, "collision" ) ) return 0x8000;
	if ( !stricmp( name, "caulk" ) ) return 0x10000;
	if ( !stricmp( name, "hint" ) ) return 0x20000;
	if ( !stricmp( name, "skip" ) ) return 0x40000;
	if ( !stricmp( name, "areaportal" ) ) return 0x80000;
	if ( !stricmp( name, "clusterportal" ) ) return 0x100000;
	if ( !stricmp( name, "trigger" ) ) return 0x200000;
	if ( !stricmp( name, "clip" ) ) return 0x400000;
	if ( !stricmp( name, "weapclip" ) ) return 0x800000;
	if ( !stricmp( name, "ai_sight" ) ) return 0x1000000;
	if ( !stricmp( name, "mantle" ) ) return 0x2000000;
	return 0;
}

const char *Com_SurfaceFlagToName( unsigned int flag ) {
	if ( flag == 0x1 ) return "nodamage";
	if ( flag == 0x2 ) return "slick";
	if ( flag == 0x4 ) return "sky";
	if ( flag == 0x8 ) return "ladder";
	if ( flag == 0x10 ) return "noimpact";
	if ( flag == 0x20 ) return "nomarks";
	if ( flag == 0x80 ) return "nodraw";
	if ( flag == 0x100 ) return "nopenetrate";
	if ( flag == 0x400 ) return "nolightmap";
	if ( flag == 0x2000 ) return "nosteps";
	if ( flag == 0x4000 ) return "nonsolid";
	if ( flag == 0x20000 ) return "nodlight";
	if ( flag == 0x40000 ) return "nocastshadow";
	if ( flag == 0x2000000 ) return "mantleOn";
	if ( flag == 0x4000000 ) return "mantleOver";
	if ( flag == 0x80000000 ) return "portal";
	return "none";
}
