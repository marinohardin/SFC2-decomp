// Unit:      unsorted/fn_0055A000.cpp
// Functions: 0x0055a236 to 0x0055a821, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a tree iterator and its node (value up to +0x78, colour +0x78, is-nil +0x79); the
// owning tree is unknown.
struct fn_0055a821_Node
{
	fn_0055a821_Node* _Left;
	fn_0055a821_Node* _Parent;
	fn_0055a821_Node* _Right;
	char pad[0x78 - 0x0c];
	char _Color;
	char _Isnil;
};

class fn_0055a821_Iterator
{
public:
	void fn_0055a821();

	fn_0055a821_Node* _Ptr;
};

// HYPOTHESIS: the iterator's decrement.
// FUNCTION: STARFLEETOP 0x0055a821
void fn_0055a821_Iterator::fn_0055a821()
{
	if (_Ptr->_Color == 0 && _Ptr->_Parent->_Parent == _Ptr)
		_Ptr = _Ptr->_Right;
	else if (!_Ptr->_Left->_Isnil)
	{
		fn_0055a821_Node* p = _Ptr->_Left;
		while (!p->_Right->_Isnil)
			p = p->_Right;
		_Ptr = p;
	}
	else
	{
		fn_0055a821_Node* p;
		while (_Ptr == (p = _Ptr->_Parent)->_Left)
			_Ptr = p;
		_Ptr = p;
	}
}
