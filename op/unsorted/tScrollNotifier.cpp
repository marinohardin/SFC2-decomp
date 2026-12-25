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

// HYPOTHESIS: a tNotifier; only the members the two functions need. The class is declared
// nowhere else.
class tScrollNotifier : public tNotifier
{
public:
	tScrollNotifier();
	virtual ~tScrollNotifier();
	tScrollNotifier *scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: called by the constructor with no argument.
	void fn_00688240();
};

// MATCH-ONLY: the original expands the set's constructors and calls the tree's _Init
// (0x00436a66); at /O2 VC6 expands that too unless the depth stops it. Not restored: the
// templates are instantiated at the end of the unit, under the depth in force there.
#pragma inline_depth( 3 )
// FUNCTION: STARFLEETOP 0x00687330
tScrollNotifier::tScrollNotifier()
{
	fn_00688240();
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x006873a0
tScrollNotifier *tScrollNotifier::scalar_deleting_destructor( unsigned char flags )
{
	this->tScrollNotifier::~tScrollNotifier();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
