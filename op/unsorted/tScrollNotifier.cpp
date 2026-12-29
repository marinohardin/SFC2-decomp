// Unit:      unsorted/tScrollNotifier.cpp
// Functions: 0x00687330 to 0x006873a0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <set>

class tNotifiee;

template<> void std::_Tree<tNotifiee *, tNotifiee *, std::set<tNotifiee *>::_Kfn, std::less<tNotifiee *>, std::allocator<tNotifiee *> >::_Init();

#include "unsorted/tValueBase.h"

// MATCH-ONLY: the original expands tNotifier's constructor here (unsorted/tValueBase.h).
inline tNotifier::tNotifier()
{
}

// The class is in unsorted/tScrollNotifier.h; empty lines keep the line numbers.
#include "unsorted/tScrollNotifier.h"










// MATCH-ONLY: the original expands the set's constructors and calls the tree's _Init
// (0x00436a66); at /O2 VC6 expands that too unless the depth stops it. Not restored: the
// templates are instantiated at the end of the unit, under the depth in force there.
#pragma inline_depth( 3 )
// FUNCTION: STARFLEETOP 0x00687330
tScrollNotifier::tScrollNotifier()
{
	fn_00688240();
}

// The body is empty in the original: all of it is the compiler's own work.
// FUNCTION: STARFLEETOP 0x00687390
inline tScrollNotifier::~tScrollNotifier()	// MATCH-ONLY: inline, as unsorted/fn_006873C0.cpp expands it
{
}

#pragma inline_depth( 0 )	// MATCH-ONLY: the original calls the destructor
// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x006873a0
tScrollNotifier *tScrollNotifier::scalar_deleting_destructor( unsigned char flags )
{
	this->tScrollNotifier::~tScrollNotifier();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
#pragma inline_depth( 3 )	// MATCH-ONLY: the depth of the constructor is in force again at the end
