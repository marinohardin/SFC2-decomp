// Unit:      unsorted/fn_00561192.cpp
// Functions: 0x00561192 to 0x005613a2, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/fn_0054340c_owner.h"
#include "unsorted/tServCharacter.h"

// The library's insert for the same vector (0x0054091e); the resize calls it.
template<> void std::vector<tServCharacter>::insert( iterator _P, size_type _M, const tServCharacter& _X );

// MATCH-ONLY: a name for the claimed instance; inside a member of vector, `allocator` is the data
// member and the default template argument does not compile.
typedef std::vector<fn_0054340c_owner> fn_00561330_erased;

// The library's vector::resize for the 0x160-byte character record.
// MATCH-ONLY: written as a specialization so the body sits in this unit. The range erase
// (0x0053fd7e) is claimed on the placeholder class of the same record, which the casts name.
// FUNCTION: STARFLEETOP 0x00561330
template<> void std::vector<tServCharacter>::resize( size_type _N, const tServCharacter& _X )
{
	if (size() < _N)
		insert( end(), _N - size(), _X );
	else if (_N < size())
		((fn_00561330_erased*)this)->erase( (fn_0054340c_owner*)(begin() + _N), (fn_0054340c_owner*)end() );
}

// MATCH-ONLY: never called; makes VC6 emit the resize above out of line.
void fn_00561330_use( std::vector<tServCharacter> * characters, const tServCharacter& value )
{
	characters->resize( 0, value );
}
