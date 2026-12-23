// Unit:      unsorted/fn_00550000.cpp
// Functions: 0x00550092 to 0x005503ac, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

// HYPOTHESIS: a 0x20-byte element of the vector copied below; its real type is not known.
struct fn_00550092_elem
{
	char	pad00[0x20];
};

// HYPOTHESIS: the out-of-line element copy construction 0x005501ee (the library's _Construct).
void fn_005501ee( fn_00550092_elem* dst, const fn_00550092_elem& src );

// MATCH-ONLY: the library's copy constructor of std::vector< fn_00550092_elem > (0x20-byte
// elements), written out as the instance's explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x00550092
template<>
std::vector< fn_00550092_elem >::vector( const std::vector< fn_00550092_elem >& x )
	: allocator( x.allocator )
{
	_First = allocator.allocate( x.size(), (void*)0 );
	fn_00550092_elem* last = x._Last;
	fn_00550092_elem* src = x._First;
	fn_00550092_elem* dst = _First;
	for( ; src != last; ++dst, ++src )
		fn_005501ee( dst, *src );
	_Last = dst;
	_End = dst;
}

// MATCH-ONLY: never called; it makes the compiler emit the copy constructor above out of line.
std::vector< fn_00550092_elem > fn_00550092_use( const std::vector< fn_00550092_elem >& x )
{
	return x;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00550344_owner
{
public:
	int fn_00550344(int a1);
	int fn_005503ac(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x00550344
int fn_00550344_owner::fn_00550344(int a1)
{
	return fn_005503ac(m_8, 1, a1);
}
