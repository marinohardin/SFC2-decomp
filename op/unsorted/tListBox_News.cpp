// Unit:      unsorted/tListBox_News.cpp
// Functions: 0x004bd3f9 to 0x004bd432, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tListBox_News.h"

// FUNCTION: STARFLEETOP 0x004bd3f9
tListBox_News::tListBox_News()
{
	vfunction50( true );
}

// The destructor the atexit stubs of the library's statics register: it only returns.
// FUNCTION: STARFLEETOP 0x004bd431
void fn_004bd431()
{
}

// FUNCTION: STARFLEETOP 0x004bd432
bool tListBox_News::vfunction44( c_tListBox_Base_DrawItem *item )
{
	return tListBox_Base::vfunction44( item );
}
