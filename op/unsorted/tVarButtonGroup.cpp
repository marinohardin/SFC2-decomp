// Unit:      unsorted/tVarButtonGroup.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tVisGroup.h"
#include "unsorted/fn_004D3143.h"

// FUNCTION: STARFLEETOP 0x004bec5f
bool tVarButtonGroup::fn_004bec5f( c_tListBox_Base_Event *event )
{
	// HYPOTHESIS: the reduced declaration does not derive from tVisGroup yet, hence the cast.
	return ( (tVisGroup*) this )->tVisGroup::vfunction31( event );
}
