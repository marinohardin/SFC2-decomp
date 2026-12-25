// Unit:      unsorted/tMachine.cpp
// Functions: 0x0067eb80 to 0x0067f490, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#define TMACHINE_SPELLED_DELETING_DESTRUCTOR	// MATCH-ONLY: declares the member defined below
#define TMACHINE_WRITTEN_OUT_MEMBERS	// MATCH-ONLY: the members as the destructor expands them
#include "unsorted/tVisGroup.h"

// MATCH-ONLY: spells out the compiler-generated deleting destructor; written before the destructor
// below was.
// FUNCTION: STARFLEETOP 0x0067eb80
void *tMachine::scalar_deleting_destructor( unsigned char flags )
{
	this->tMachine::~tMachine();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: what the list at +0x58 points to: an object whose first virtual is its destructor.
class fn_0067f490_item
{
public:
	virtual ~fn_0067f490_item();
};

// FUNCTION: STARFLEETOP 0x0067f490
tMachine::~tMachine()
{
	for ( std::list< tThread * >::iterator it = field_58.begin(); it != field_58.end(); ++it )
		delete (fn_0067f490_item*) *it;
	if ( field_54 )
		::operator delete( (void*) field_54 );
}
