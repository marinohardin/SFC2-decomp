//	c_005cf073_Object.h: the one-byte class two globals own through an auto_ptr.

#ifndef c_005cf073_Object_h
#define c_005cf073_Object_h 1

#include "unsorted/c_auto_ptr.h"

// HYPOTHESIS: a one-byte class whose constructor is 0x005cf073; its instances are owned by
// the auto_ptrs at 0x0091f928 and 0x00c38840 and created on first use (0x004bdc4d, 0x005b6e73).
class c_005cf073_Object
{
public:
	c_005cf073_Object();
	~c_005cf073_Object();
};

// The assignment both globals use is at 0x006071f6, defined in unsorted/fn_00607000.cpp.
template<>
c_auto_ptr<c_005cf073_Object> &c_auto_ptr<c_005cf073_Object>::operator=( const c_auto_ptr<c_005cf073_Object> &_Y ) throw();

#endif	// c_005cf073_Object_h
