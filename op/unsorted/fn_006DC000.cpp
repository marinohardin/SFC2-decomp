// Unit:      unsorted/fn_006DC000.cpp
// Functions: 0x006dc010 to 0x006dcfd0, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_006dc4c0_node
{
	fn_006dc4c0_node* _Left;
	fn_006dc4c0_node* _Parent;
	fn_006dc4c0_node* _Right;
	char value[0x20];
	char _Color;
	char _Isnil;
};

class fn_006dc4c0_owner
{
public:
	void fn_006dc4c0();

	fn_006dc4c0_node* _Ptr;
};

// FUNCTION: STARFLEETOP 0x006dc4c0
void fn_006dc4c0_owner::fn_006dc4c0()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006dc4c0_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006dc4c0_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_006dce00_node
{
	fn_006dce00_node* _Left;
	fn_006dce00_node* _Parent;
	fn_006dce00_node* _Right;
	char value[0x24];
	char _Color;
	char _Isnil;
};

class fn_006dce00_owner
{
public:
	void fn_006dce00();

	fn_006dce00_node* _Ptr;
};

// FUNCTION: STARFLEETOP 0x006dce00
void fn_006dce00_owner::fn_006dce00()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006dce00_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006dce00_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_006dce50_node
{
	fn_006dce50_node* _Left;
	fn_006dce50_node* _Parent;
	fn_006dce50_node* _Right;
	char value[0x48];
	char _Color;
	char _Isnil;
};

class fn_006dce50_owner
{
public:
	void fn_006dce50();

	fn_006dce50_node* _Ptr;
};

// FUNCTION: STARFLEETOP 0x006dce50
void fn_006dce50_owner::fn_006dce50()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006dce50_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006dce50_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_006dced0_node
{
	fn_006dced0_node* _Left;
	fn_006dced0_node* _Parent;
	fn_006dced0_node* _Right;
	char value[0x28];
	char _Color;
	char _Isnil;
};

class fn_006dced0_owner
{
public:
	void fn_006dced0();

	fn_006dced0_node* _Ptr;
};

// FUNCTION: STARFLEETOP 0x006dced0
void fn_006dced0_owner::fn_006dced0()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006dced0_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006dced0_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}
