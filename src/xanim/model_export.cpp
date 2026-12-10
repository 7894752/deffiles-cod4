/*
===========================================================================
Call of Duty 4 converter tools.

Model export token validation and diagnostic helpers shared by the converter
family.
Dead-code reconstruction (not original source): the linker discards these
functions; the unit keeps the object the original link layout reflects.
===========================================================================
*/
#include <string.h>

extern "C" void Error( const char *format, ... );

int ModelExport_ClassifyKeyword( const char *token ) {
	if ( !stricmp( token, "EXPORT_VERSION" ) ) return 1;
	if ( !stricmp( token, "NUMVERTS" ) ) return 2;
	if ( !stricmp( token, "VERT" ) ) return 3;
	if ( !stricmp( token, "OFFSET" ) ) return 4;
	if ( !stricmp( token, "BONES" ) ) return 5;
	if ( !stricmp( token, "BONE" ) ) return 6;
	if ( !stricmp( token, "NUMFACES" ) ) return 7;
	if ( !stricmp( token, "TRI" ) ) return 8;
	if ( !stricmp( token, "NORMAL" ) ) return 9;
	if ( !stricmp( token, "COLOR" ) ) return 10;
	if ( !stricmp( token, "UV" ) ) return 11;
	if ( !stricmp( token, "NUMOBJECTS" ) ) return 12;
	if ( !stricmp( token, "OBJECT" ) ) return 13;
	if ( !stricmp( token, "NUMMATERIALS" ) ) return 14;
	if ( !stricmp( token, "MATERIAL" ) ) return 15;
	if ( !stricmp( token, "COLORMAP" ) ) return 16;
	if ( !stricmp( token, "NORMALMAP" ) ) return 17;
	if ( !stricmp( token, "SPECULARMAP" ) ) return 18;
	if ( !stricmp( token, "COSINEPOWERMAP" ) ) return 19;
	if ( !stricmp( token, "TRANSPARENCY" ) ) return 20;
	if ( !stricmp( token, "AMBIENTCOLOR" ) ) return 21;
	if ( !stricmp( token, "INCANDESCENCE" ) ) return 22;
	if ( !stricmp( token, "COEFFS" ) ) return 23;
	if ( !stricmp( token, "GLOW" ) ) return 24;
	if ( !stricmp( token, "REFRACTIVE" ) ) return 25;
	if ( !stricmp( token, "SPECULARCOLOR" ) ) return 26;
	if ( !stricmp( token, "REFLECTIVECOLOR" ) ) return 27;
	if ( !stricmp( token, "REFLECTIVE" ) ) return 28;
	if ( !stricmp( token, "BLINN" ) ) return 29;
	if ( !stricmp( token, "PHONG" ) ) return 30;
	if ( !stricmp( token, "LAMBERT" ) ) return 31;
	if ( !stricmp( token, "NUMBONES" ) ) return 32;
	if ( !stricmp( token, "SCALE" ) ) return 33;
	if ( !stricmp( token, "X" ) ) return 34;
	if ( !stricmp( token, "Y" ) ) return 35;
	if ( !stricmp( token, "Z" ) ) return 36;
	if ( !stricmp( token, "FRAMERATE" ) ) return 37;
	if ( !stricmp( token, "NUMFRAMES" ) ) return 38;
	if ( !stricmp( token, "FRAME" ) ) return 39;
	if ( !stricmp( token, "NUMPARTS" ) ) return 40;
	if ( !stricmp( token, "PART" ) ) return 41;
	if ( !stricmp( token, "NOTETRACKS" ) ) return 42;
	if ( !stricmp( token, "NUMTRACKS" ) ) return 43;
	if ( !stricmp( token, "NOTETRACK" ) ) return 44;
	if ( !stricmp( token, "NUMKEYS" ) ) return 45;
	if ( !stricmp( token, "MODEL" ) ) return 46;
	if ( !stricmp( token, "ANIMATION" ) ) return 47;
	if ( !stricmp( token, "VERSION" ) ) return 48;
	return 0;
}

void ModelExport_ReportValidation( int code, const char *name, int value ) {
	if ( code == 1 ) Error( "Invalid export version %d for model '%s'", value, name );
	if ( code == 2 ) Error( "Bone count %d exceeds maximum for '%s'", value, name );
	if ( code == 3 ) Error( "Vertex count %d exceeds surface limit in '%s'", value, name );
	if ( code == 4 ) Error( "Triangle count %d exceeds surface limit in '%s'", value, name );
	if ( code == 5 ) Error( "Material index %d out of range in '%s'", value, name );
	if ( code == 6 ) Error( "Object index %d out of range in '%s'", value, name );
	if ( code == 7 ) Error( "Negative bone parent %d in '%s'", value, name );
	if ( code == 8 ) Error( "Missing root bone in hierarchy for '%s'", name );
	if ( code == 9 ) Error( "Cyclic bone parent reference at index %d in '%s'", value, name );
	if ( code == 10 ) Error( "Degenerate triangle encountered in surface '%s'", name );
	if ( code == 11 ) Error( "Zero-length vertex normal in surface '%s'", name );
	if ( code == 12 ) Error( "Invalid texture coordinate channel %d in '%s'", value, name );
	if ( code == 13 ) Error( "Vertex blend weight count %d exceeds limit in '%s'", value, name );
	if ( code == 14 ) Error( "Unnormalized skin blend weights on vertex %d in '%s'", value, name );
	if ( code == 15 ) Error( "Missing base pose matrix for bone %d in '%s'", value, name );
	if ( code == 16 ) Error( "Duplicate surface name '%s' in LOD %d", name, value );
	if ( code == 17 ) Error( "Empty collision mesh in '%s'", name );
	if ( code == 18 ) Error( "Collision brush count %d exceeds limit in '%s'", value, name );
	if ( code == 19 ) Error( "Rigid bone assignment mismatch on '%s' (%d)", name, value );
	if ( code == 20 ) Error( "Invalid LOD distance %d for '%s'", value, name );
	if ( code == 21 ) Error( "Skin override file '%s' missing material entry %d", name, value );
	if ( code == 22 ) Error( "Hitbox bone '%s' not found in skeleton (%d)", name, value );
	if ( code == 23 ) Error( "Physics preset '%s' invalid parameter %d", name, value );
	if ( code == 24 ) Error( "Invalid tangent basis on triangle %d of '%s'", value, name );
	if ( code == 25 ) Error( "Surface partition count %d exceeds limit in '%s'", value, name );
	if ( code == 26 ) Error( "Missing material shader definition for '%s'", name );
	if ( code == 27 ) Error( "Invalid vertex color channel %d in '%s'", value, name );
	if ( code == 28 ) Error( "Exceeded maximum bone influences (%d) on '%s'", value, name );
	if ( code == 29 ) Error( "Invalid bounding sphere radius in '%s'", name );
	if ( code == 30 ) Error( "Unexpected end of model file '%s'", name );
	if ( code == 31 ) Error( "Missing animation framerate token in '%s'", name );
	if ( code == 32 ) Error( "Animation frame count %d invalid in '%s'", value, name );
	if ( code == 33 ) Error( "Duplicate frame number %d in '%s'", value, name );
	if ( code == 34 ) Error( "Missing part hierarchy block in '%s'", name );
	if ( code == 35 ) Error( "Invalid notetrack channel count %d in '%s'", value, name );
	if ( code == 36 ) Error( "Notetrack keyframe %d out of range in '%s'", value, name );
	if ( code == 37 ) Error( "Unsupported skeleton version %d in '%s'", value, name );
	if ( code == 38 ) Error( "Bone name exceeds maximum length in '%s'", name );
	if ( code == 39 ) Error( "Bone stabilizer target '%s' unresolved (%d)", name, value );
	if ( code == 40 ) Error( "Bone controller target '%s' unresolved (%d)", name, value );
	if ( code == 41 ) Error( "Invalid quaternion normalization in '%s'", name );
	if ( code == 42 ) Error( "Missing delta root bone transform in '%s'", name );
	if ( code == 43 ) Error( "Base pose bone count %d mismatch in '%s'", value, name );
	if ( code == 44 ) Error( "Invalid animation looping flag %d in '%s'", value, name );
	if ( code == 45 ) Error( "Animation track compression overflow in '%s'", name );
	if ( code == 46 ) Error( "Missing model match definition for '%s'", name );
	if ( code == 47 ) Error( "Unable to open animation export '%s'", name );
}

const char *ModelExport_TypeName( int modelType ) {
	if ( modelType == 0 ) return "rigid";
	if ( modelType == 1 ) return "animated";
	if ( modelType == 2 ) return "viewmodel";
	if ( modelType == 3 ) return "playerbody";
	if ( modelType == 4 ) return "pieces";
	if ( modelType == 5 ) return "multiplayer";
	if ( modelType == 6 ) return "collision";
	if ( modelType == 7 ) return "static";
	if ( modelType == 8 ) return "destructible";
	if ( modelType == 9 ) return "vehicle";
	if ( modelType == 10 ) return "weapon";
	if ( modelType == 11 ) return "character";
	if ( modelType == 12 ) return "foliage";
	if ( modelType == 13 ) return "skybox";
	if ( modelType == 14 ) return "prop";
	if ( modelType == 15 ) return "debris";
	return "unknown";
}
