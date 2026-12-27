// Unit:      unsorted/fn_006F1000.cpp
// Functions: 0x006f1980 to 0x006f1f50, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define FN_006ED560_OBJECT_FN_005DA180_STRING	// MATCH-ONLY: the string members at 0x005da180 are called by their claimed names
#define FN_005DA180_STRING_DEFAULT_CONSTRUCTOR	// MATCH-ONLY: for 0x006f1ae0
#define FN_005DA180_STRING_FN_006F1000	// MATCH-ONLY: the string's erase expanded in 0x006f1980
#include "unsorted/fn_006f07e0_object.h"
#include "unsorted/fn_006f1ae0_object.h"

// HYPOTHESIS: packs the bytes into count words.
void fn_006f1a80( const char* in, int inIndex, unsigned long* out, int outIndex, int count );

// HYPOTHESIS: makes a string of size bytes for 0x006f1ba0.
std::basic_string<unsigned char> fn_006f1f50( int size );

// Turns the string's bytes into the block's sixteen words and empties the string.
// HYPOTHESIS: not exact in two places, as 0x006f0280: before the call to 0x005da242 the original
// loads ecx and then pushes the size, this body the other way round, and it loads that ecx once,
// ahead of the branch that leads to this call or to the call of 0x005da20a.
// FUNCTION: STARFLEETOP 0x006f1980
void fn_006f07e0_object::fn_006f1980()
{
	fn_006f1a80( field_0.c_str(), 0, field_10, 0, 16 );
	field_0._EraseExpanded();
}

// Stores count words, each from four bytes, low byte first.
// FUNCTION: STARFLEETOP 0x006f1a80
void fn_006f1a80( const char* in, int inIndex, unsigned long* out, int outIndex, int count )
{
	for( int i = 0; i < count; ++i )
	{
		out[outIndex + i] = (unsigned char)in[inIndex++];
		out[outIndex + i] |= (unsigned long)(unsigned char)in[inIndex++] << 8;
		out[outIndex + i] |= (unsigned long)(unsigned char)in[inIndex++] << 16;
		out[outIndex + i] |= (unsigned long)(unsigned char)in[inIndex++] << 24;
	}
}

// FUNCTION: STARFLEETOP 0x006f1ae0
fn_006f1ae0_object::fn_006f1ae0_object()
{
	fn_006f1ba0( fn_006f1f50( 20 ) );
}
