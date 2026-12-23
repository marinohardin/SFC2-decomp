// Unit:      unsorted/fn_005C7000.cpp
// Functions: 0x005c7088 to 0x005c75f8, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the tree's key type; 0x00715c00 is its ordering, its members are not recovered.
struct fn_00715c00_key
{
	bool fn_00715c00(const fn_00715c00_key &_X) const;
};

// HYPOTHESIS: the tree insert(_V) of unsorted/fn_005BC000.cpp's fn_005bc5a0_tree, for another
// instance; fn_005c73b9 is its _Insert(_X, _Y, _V).
struct fn_005c72c4_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		fn_00715c00_key _Value;
	};
	class iterator
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		// HYPOTHESIS: the iterator's decrement.
		void fn_005c7503();
		iterator &operator--() { fn_005c7503(); return (*this); }
		bool operator==(const iterator &_X) const { return (_Ptr == _X._Ptr); }
		node *_Ptr;
	};
	struct _Pairib
	{
		_Pairib(const iterator &_V1, const bool &_V2) : first(_V1), second(_V2) {}
		iterator first;
		bool second;
	};

	char m00[0x4];
	node *_Head;
	node *_Nil;
	bool _Multi;
	unsigned int _Size;

	iterator begin() { return (iterator(_Head->_Left)); }
	iterator fn_005c73b9(node *_X, node *_Y, const fn_00715c00_key &_V);
	_Pairib fn_005c72c4(const fn_00715c00_key &_V);
};

// FUNCTION: STARFLEETOP 0x005c72c4
fn_005c72c4_tree::_Pairib fn_005c72c4_tree::fn_005c72c4(const fn_00715c00_key &_V)
{
	node *_X = _Head->_Parent;
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = _V.fn_00715c00(_X->_Value);
		_X = _Ans ? _X->_Left : _X->_Right; }
	if (_Multi)
		return (_Pairib(fn_005c73b9(_X, _Y, _V), true));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(fn_005c73b9(_X, _Y, _V), true));
	else
		--_P;
	if (_P._Ptr->_Value.fn_00715c00(_V))
		return (_Pairib(fn_005c73b9(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}
