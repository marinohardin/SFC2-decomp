//	fn_0048350d_Elem.h: the ship element of the vector whose members are in unsorted/fn_00483000.cpp
//	and unsorted/fn_005A1231.cpp.

#if !defined( fn_0048350d_Elem_h )
#define fn_0048350d_Elem_h

#include <vector>
#include "unsorted/tShip.h"

// HYPOTHESIS: the element of this vector is a ship (0x434 bytes, _Construct at 0x00427c1d) whose
// assignment is the out-of-line tShip::operator= (0x0045d230), which the inline one below calls.
class fn_0048350d_Elem : public tShip
{
public:
	fn_0048350d_Elem& operator=( const fn_0048350d_Elem& source ) { tShip::operator=( source ); return *this; }
};

// MATCH-ONLY: declared only, so that the library's _Construct stays a call.
namespace std { template<> void _Construct( fn_0048350d_Elem* _P, const fn_0048350d_Elem& _V ); }

#endif
