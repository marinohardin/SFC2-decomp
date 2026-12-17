// Unit:      unsorted/fn_00462000.cpp
// Functions: 0x00462fd2 to 0x00462fd8, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <vector>
// HYPOTHESIS: the type of this global is unknown.
extern char g_0090d340;

// HYPOTHESIS: the owner is unknown; the function answers the address of the global g_0090d340.
// FUNCTION: STARFLEETOP 0x00462fd2
char *fn_00462fd2()
{
	return &g_0090d340;
}

// HYPOTHESIS: an element of 0x28 bytes with an out-of-line copy constructor (the _Construct at
// 0x00463354); its class and its owner are not recovered.
class fn_00462fd8_elem
{
public:
	fn_00462fd8_elem( const fn_00462fd8_elem& other );

	char	pad00[0x28];
};

// The game's out-of-line copy of the library's vector copy constructor (<vector>) for that element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00462fd8
template<> std::vector< fn_00462fd8_elem >::vector( const std::vector< fn_00462fd8_elem >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void *)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}

// MATCH-ONLY: makes the unit emit the specialization above; the caller of the original is not recovered.
std::vector< fn_00462fd8_elem > fn_00462fd8_user( const std::vector< fn_00462fd8_elem >& v )
{
	return v;
}
