//	fn_005bc938_elem.h: the 32-byte element of an STL vector, and its _Construct.
// Evidence:  fn_005BC000.cpp's vector of these elements and fn_005AB000.cpp's members (original class unknown)

#ifndef fn_005bc938_elem_h
#define fn_005bc938_elem_h 1

#include <vector>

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

// MATCH-ONLY: the library's copy constructor of std::vector< fn_005bc938_elem >, written out as the
// instance's explicit specialization, so that every unit that emits it compiles the claimed copy.
// FUNCTION: STARFLEETOP 0x005bbe42
template<>
inline std::vector< fn_005bc938_elem >::vector( const std::vector< fn_005bc938_elem >& x )
	: allocator( x.allocator )
{
	_First = allocator.allocate( x.size(), (void*)0 );
	fn_005bc938_elem* last = x._Last;
	fn_005bc938_elem* src = x._First;
	fn_005bc938_elem* dst = _First;
	for( ; src != last; ++dst, ++src )
		FUN_005ab4ac( dst, *src );
	_Last = dst;
	_End = dst;
}

#endif	// fn_005bc938_elem_h
