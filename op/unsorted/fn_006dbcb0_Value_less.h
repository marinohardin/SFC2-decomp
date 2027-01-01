//	fn_006dbcb0_Value_less.h: the order of the values of the tree in unsorted/fn_006dd420_tree.h,
//	shared by unsorted/fn_006DC000.cpp and unsorted/fn_006DD000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006dbcb0_Value_less_h
#define fn_006dbcb0_Value_less_h 1

#include "unsorted/fn_005d6fea_String.h"
#include "unsorted/fn_006dbcb0_Value.h"

// HYPOTHESIS: the value starts with the string that orders the tree; 0x005d6fea compares two.
inline bool operator<( const fn_006dbcb0_Value& left, const fn_006dbcb0_Value& right )
{
	return ( (const fn_005d6fea_String&)left ).fn_005d6fea( (const fn_005d6fea_String&)right ) < 0;
}

#endif	// fn_006dbcb0_Value_less_h
