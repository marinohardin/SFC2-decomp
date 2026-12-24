// Unit:      unsorted/fn_006E9000.cpp
// Functions: 0x006e9190 to 0x006e9b60, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

// HYPOTHESIS: the class is not known; this is its scalar deleting destructor, written as a member.
class fn_006e9b10_object
{
public:
	void *fn_006e9b10( unsigned int flags );
	void fn_006e9290();
};

// FUNCTION: STARFLEETOP 0x006e9b10
void *fn_006e9b10_object::fn_006e9b10( unsigned int flags )
{
	fn_006e9290();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
