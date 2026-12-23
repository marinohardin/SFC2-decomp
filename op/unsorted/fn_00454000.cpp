// Unit:      unsorted/fn_00454000.cpp
// Functions: 0x00454339 to 0x00454339, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern float g_00797080;	// 30.0f
extern float g_00798378;	// 90.0f
extern float g_0079e28c;	// 150.0f
extern float g_0079e288;	// 210.0f
extern float g_00798364;	// 270.0f
extern float g_0079e284;	// 330.0f

// HYPOTHESIS: the argument is an angle in 1/8192 of a turn and the result one of six flags for the
// 60-degree sector it falls in; below 30 degrees and from 330 degrees on both give 1.
// FUNCTION: STARFLEETOP 0x00454339
int fn_00454339( unsigned int angle )
{
	float degrees = (float)( (short)angle * 0.0439453125 );
	if ( degrees < g_00797080 )
		return 1;
	if ( degrees < g_00798378 )
		return 2;
	if ( degrees < g_0079e28c )
		return 4;
	if ( degrees < g_0079e288 )
		return 8;
	if ( degrees < g_00798364 )
		return 0x10;
	if ( degrees < g_0079e284 )
		return 0x20;
	return 1;
}
