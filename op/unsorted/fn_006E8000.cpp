// Unit:      unsorted/fn_006E8000.cpp
// Functions: 0x006e8090 to 0x006e8fb0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_006e8520_node
{
	fn_006e8520_node* _Left;
	fn_006e8520_node* _Parent;
	fn_006e8520_node* _Right;
	char value[0x10];
	char _Color;
	char _Isnil;
};

class fn_006e8520_owner
{
public:
	void fn_006e8520();

	fn_006e8520_node* _Ptr;
};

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
