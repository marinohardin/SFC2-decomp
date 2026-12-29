//	fn_006dbd80_Value_less.h: the order of the values of the tree in unsorted/fn_006dc870_tree.h,
//	shared by unsorted/fn_006DC000.cpp and unsorted/fn_006DD000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006dbd80_Value_less_h
#define fn_006dbd80_Value_less_h 1

#include "unsorted/fn_006cf780_object.h"
#include "unsorted/fn_006dbd80_Value.h"

// HYPOTHESIS: the value starts with the object whose six bytes 0x006cf780 compares.
inline bool operator<( const fn_006dbd80_Value& left, const fn_006dbd80_Value& right )
{
	return ( (const fn_006cf780_object&)left ).fn_006cf780( (const fn_006cf780_object&)right );
}

#endif	// fn_006dbd80_Value_less_h
