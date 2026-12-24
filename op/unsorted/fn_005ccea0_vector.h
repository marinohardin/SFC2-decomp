//	fn_005ccea0_vector.h: the destructor and copy constructor of the vector the table names as
//	std::vector<fn_005ccea0_object*>.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005ccea0_vector_h
#define fn_005ccea0_vector_h 1

#include <vector>
#include "unsorted/fn_005ccab3_entry.h"

class fn_005ccea0_object;

// HYPOTHESIS: the table names this destructor for a vector of pointers, but it walks the 0x8c-byte
// entries that 0x005ccab3 destroys.
// FUNCTION: STARFLEETOP 0x005cd1d2
template<> inline std::vector<fn_005ccea0_object*>::~vector()
{
	char* l = (char*)_Last;
	for( char* p = (char*)_First; p != l; p += 0x8c )
		((fn_005ccab3_entry*)p)->~fn_005ccab3_entry();
	operator delete( _First );
	_First = 0, _Last = 0, _End = 0;
}

struct fn_005cddb9_elem;
void fn_005cdd54(fn_005cddb9_elem* _P, const fn_005cddb9_elem& _V);

// HYPOTHESIS: the vector's element is 0x8c bytes, so it is not the pointer the table's name says.
struct fn_005cd525_elem
{
	char m00[0x8c];
};

// HYPOTHESIS: the library vector's layout, of such elements.
struct fn_005cd525_layout
{
	char				allocator;
	fn_005cd525_elem*	first;
	fn_005cd525_elem*	last;
	fn_005cd525_elem*	limit;

	unsigned int size() const { return first == 0 ? 0 : last - first; }
	static fn_005cd525_elem* allocate(unsigned int n)
		{return std::_Allocate((int)n, (fn_005cd525_elem*)0); }
};

// MATCH-ONLY: the library's _Ucopy, calling the construct helper by the name the tree gives it.
inline fn_005cd525_elem* fn_005cd525_ucopy(const fn_005cd525_elem* _F, const fn_005cd525_elem* _L,
	fn_005cd525_elem* _P)
{
	for (; _F != _L; ++_P, ++_F)
		fn_005cdd54((fn_005cddb9_elem*)_P, *(const fn_005cddb9_elem*)_F);
	return _P;
}

// MATCH-ONLY: the library's copy constructor of that vector, written out under the table's name.
// FUNCTION: STARFLEETOP 0x005cd525
template<> inline
std::vector<fn_005ccea0_object*>::vector(const std::vector<fn_005ccea0_object*>& _X)
	: allocator(_X.allocator)
{
	const fn_005cd525_layout& from = *(const fn_005cd525_layout*)&_X;
	_First = (iterator)fn_005cd525_layout::allocate(from.size());
	_Last = (iterator)fn_005cd525_ucopy(from.first, from.last, (fn_005cd525_elem*)_First);
	_End = _Last;
}

#endif // fn_005ccea0_vector_h
