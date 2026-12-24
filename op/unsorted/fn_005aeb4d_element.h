//	fn_005aeb4d_element.h: the element whose copy constructor is 0x005aeb4d.
// Evidence:  fn_005AF000.cpp's _Construct and fn_005AE5EC.cpp's definition (original class unknown)

#ifndef fn_005aeb4d_element_h
#define fn_005aeb4d_element_h 1

#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the element type whose copy constructor is 0x005aeb4d; not identified.
struct fn_005aeb4d_element
{
	fn_005aeb4d_element( const fn_005aeb4d_element& other );
	// HYPOTHESIS: the members, by the copy constructor's body.
	int field_00;
	tHexPoint field_04;
	int field_18[2];
};

#endif	// fn_005aeb4d_element_h
