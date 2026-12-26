//	fn_0042c10c_Vector.h: the vector of tHexPoint whose insert is 0x0042c10c.
// Evidence:  calls (original file unknown)

#ifndef fn_0042c10c_Vector_h
#define fn_0042c10c_Vector_h 1

#include "unsorted/tHexPoint.h"
typedef tHexPoint fn_0042c10c_Elem;

// HYPOTHESIS: a library vector of 0x14-byte elements: allocator byte, then first, last, end.
class fn_0042c10c_Vector
{
public:
	void fn_0042c10c(fn_0042c10c_Elem* p, unsigned int m, const fn_0042c10c_Elem& x);
	unsigned int size() const;
	void _Destroy(fn_0042c10c_Elem* f, fn_0042c10c_Elem* l);
	fn_0042c10c_Elem* _Ucopy(const fn_0042c10c_Elem* f, const fn_0042c10c_Elem* l, fn_0042c10c_Elem* p);
	void _Ufill(fn_0042c10c_Elem* f, unsigned int n, const fn_0042c10c_Elem& x);

	char m00_allocator[0x4];
	fn_0042c10c_Elem* m04_first;
	fn_0042c10c_Elem* m08_last;
	fn_0042c10c_Elem* m0c_end;
};

// MATCH-ONLY: the library's insert of a count of values, an inline specialization that calls it by the
// name it is claimed under, so that every unit's copy of vector::push_back is the exe's (0x0042b0e4,
// claimed in unsorted/fn_0042B000.cpp); unsorted/tHexPoint.h includes this file.
template<> inline void std::vector< tHexPoint >::insert( iterator _P, size_type _M, const tHexPoint& _X )
{
	( (fn_0042c10c_Vector*)this )->fn_0042c10c( _P, _M, _X );
}

#endif	// fn_0042c10c_Vector_h
