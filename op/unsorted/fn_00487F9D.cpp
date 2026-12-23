// Unit:      unsorted/fn_00487F9D.cpp
// Functions: 0x00487f9d to 0x00487fc1, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

// HYPOTHESIS: the owner is unknown; the shape is the only evidence: a table of 0x15c-based
// pointers indexed by the field at +0x224, whose selected entry gets a virtual call.
class fn_00487f9d_target
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual int v6( int a );
};

class fn_00487f9d_owner
{
public:
	int fn_00487f9d( int a );

	char	pad00[0x15c];
	fn_00487f9d_target*	fTable[ 0x20 ];
	char	pad_1dc[0x224 - 0x15c - 0x80];
	int	fIndex;
};

// FUNCTION: STARFLEETOP 0x00487f9d
int fn_00487f9d_owner::fn_00487f9d( int a )
{
	int result = 0;
	if( fIndex != -1 )
	{
		fn_00487f9d_target* target = fTable[ fIndex ];
		if( target )
		{
			result = target->v6( a );
		}
	}
	return result;
}

// HYPOTHESIS: a 0x20-byte element of a vector the exe copies at 0x00487fc1; its real type is not known.
struct fn_00487fc1_elem
{
	char	pad00[0x20];
};

// HYPOTHESIS: the out-of-line element copy construction 0x00452d93 (the library's _Construct).
void fn_00452d93( fn_00487fc1_elem* dst, const fn_00487fc1_elem& src );

template<>
std::vector< fn_00487fc1_elem >::vector( const std::vector< fn_00487fc1_elem >& x );

// MATCH-ONLY: the library's copy constructor of std::vector< fn_00487fc1_elem > (0x20-byte
// elements), written out as the instance's explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x00487fc1
template<>
std::vector< fn_00487fc1_elem >::vector( const std::vector< fn_00487fc1_elem >& x )
	: allocator( x.allocator )
{
	_First = allocator.allocate( x.size(), (void*)0 );
	fn_00487fc1_elem* last = x._Last;
	fn_00487fc1_elem* src = x._First;
	fn_00487fc1_elem* dst = _First;
	for( ; src != last; ++dst, ++src )
		fn_00452d93( dst, *src );
	_Last = dst;
	_End = dst;
}

// MATCH-ONLY: never called; it makes the compiler emit the copy constructor above out of line
// (the original's tItemRates copy constructor, 0x00487b7d, calls it).
std::vector< fn_00487fc1_elem > fn_00487fc1_use( const std::vector< fn_00487fc1_elem >& x )
{
	return x;
}
