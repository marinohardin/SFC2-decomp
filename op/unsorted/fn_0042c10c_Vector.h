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

#endif	// fn_0042c10c_Vector_h
