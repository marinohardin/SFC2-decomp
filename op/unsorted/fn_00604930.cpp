// Unit:      unsorted/fn_00604930.cpp
// Functions: 0x00604930 to 0x00604e08, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// The class is in unsorted/fn_00604930_object.h; empty lines keep the line numbers.
#include "unsorted/fn_00604930_object.h"











// FUNCTION: STARFLEETOP 0x00604930
fn_00604930_object::~fn_00604930_object()
{
}

#include "unsorted/tLiveHelpTopic.h"

// FUNCTION: STARFLEETOP 0x00604e08
tLiveHelpTopic::tLiveHelpTopic( std::string param_1, std::string param_2, tCallback<long>* callback,
	long param_4 ) :
	tHelpTopic( param_1, param_2 ),
	m24( callback ),
	m28( param_4 )
{
}
