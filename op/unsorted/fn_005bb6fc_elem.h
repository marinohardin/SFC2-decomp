//	unsorted/fn_005bb6fc_elem.h
//
//	The element of the two vectors in fn_005bc018_vector.h and fn_005bce21_vector.h. The functions
//	that use it are in unsorted/fn_005BC000.cpp.

#if !defined( fn_005bb6fc_elem_h )
#define fn_005bb6fc_elem_h

// HYPOTHESIS: a 20-byte element with a virtual destructor in vtable slot 0;
// 0x005b69b0 is its assignment operator.
struct fn_005bc249_elem
{
	virtual ~fn_005bc249_elem();
	fn_005bc249_elem &FUN_005b69b0(const fn_005bc249_elem &_X);

	char m04[0x10];
};

// HYPOTHESIS: a 24-byte element whose destructor is 0x005bb6fc: a dword
// followed by a fn_005bc249_elem (0x005bce21 assigns it field by field).
struct fn_005bb6fc_elem
{
	int m00;
	fn_005bc249_elem m04;

	void FUN_005bb6fc();
	fn_005bb6fc_elem &operator=(const fn_005bb6fc_elem &_X)
		{m00 = _X.m00;
		m04.FUN_005b69b0(_X.m04);
		return (*this); }
};

// HYPOTHESIS: the library's _Construct(_P, _V) for this element.
void FUN_005bd32e(fn_005bb6fc_elem *_P, const fn_005bb6fc_elem &_V);

#endif
