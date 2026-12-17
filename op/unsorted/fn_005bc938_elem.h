//	fn_005bc938_elem.h: the 32-byte element of an STL vector, and its _Construct.
// Evidence:  fn_005BC000.cpp's vector of these elements and fn_005AB000.cpp's members (original class unknown)

#ifndef fn_005bc938_elem_h
#define fn_005bc938_elem_h 1

// HYPOTHESIS: a 32-byte element of another STL vector; 0x005aae47 is its
// destructor and 0x005ab4d9 its assignment.
struct fn_005bc938_elem
{
	char m00[0x20];

	void FUN_005aae47();
	fn_005bc938_elem &FUN_005ab4d9(const fn_005bc938_elem &_X);
	// HYPOTHESIS: its deleting destructor, which calls the destructor 0x005aae47.
	fn_005bc938_elem *FUN_005ab527(unsigned char flags);
};

// HYPOTHESIS: the library's _Construct(_P, _V) for this element.
void FUN_005ab4ac(fn_005bc938_elem *_P, const fn_005bc938_elem &_V);

#endif	// fn_005bc938_elem_h
