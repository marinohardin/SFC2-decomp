// Unit:      unsorted/fn_006E8000.cpp
// Functions: 0x006e8090 to 0x006e8fb0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006e8520_owner.h"


















// FUNCTION: STARFLEETOP 0x006e8520
void fn_006e8520_owner::fn_006e8520()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006e8520_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006e8520_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}
