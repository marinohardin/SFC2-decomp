// Unit:      unsorted/fn_00511000.cpp

#include <vector>
#include "unsorted/fn_00510f11_record.h"

// HYPOTHESIS: the library's vector range erase for the voice queue's records (+0xc of the queue).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00511007
template<> std::vector<fn_00510f11_record>::iterator std::vector<fn_00510f11_record>::erase( iterator first, iterator last )
{
	iterator s = std::copy( last, end(), first );
	_Destroy( s, end() );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_00511007_use( std::vector<fn_00510f11_record>& v )
{
	fn_00510f11_record* (std::vector<fn_00510f11_record>::*range_erase)( fn_00510f11_record*, fn_00510f11_record* ) = &std::vector<fn_00510f11_record>::erase;
	(v.*range_erase)( v.begin(), v.end() );
}
