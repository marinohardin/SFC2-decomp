//	fn_005bc161_tree.h: a balanced tree, and three more of the same shape.
// Evidence:  shape (original name and file unknown)

#ifndef fn_005bc161_tree_h
#define fn_005bc161_tree_h 1

// HYPOTHESIS: a balanced tree laid out like the container at tPanelMgr+0x1f0
// (declared in that unit only): a head node at +0x04, the nil node at
// +0x08 and the size at +0x10; this is its erase(first, last).
struct fn_005bc161_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
	};
	class iterator
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		// HYPOTHESIS: the iterator's increment, shared by every tree.
		iterator &FUN_0052e144();
		iterator operator++(int) { iterator _Tmp = *this; FUN_0052e144(); return (_Tmp); }
		bool operator==(const iterator &_X) const { return (_Ptr == _X._Ptr); }
		bool operator!=(const iterator &_X) const { return (!(*this == _X)); }
		node *_Ptr;
	};

	char m00[0x4];
	node *_Head;
	node *_Nil;
	char m0c[0x4];
	unsigned int _Size;

	iterator begin() { return (iterator(_Head->_Left)); }
	iterator end() { return (iterator(_Head)); }
	unsigned int size() const { return (_Size); }
	// HYPOTHESIS: erase(iterator).
	iterator FUN_0060ac82(iterator _P);
	// HYPOTHESIS: _Erase(node).
	void FUN_005bc570(node *_X);
	iterator FUN_005bc161(iterator _F, iterator _L);
	// The destructor of the tree 0x005bc161 belongs to; the next three are the other trees'.
	void FUN_005bbccb();
	void FUN_005bbf18();
	void FUN_005bbf79();
	void FUN_005bbfda();
	// HYPOTHESIS: the _Erase(node) of a second tree that shares this one's
	// iterator and erase(iterator); 0x005bc347 is its erase(first, last).
	void FUN_005bcd91(node *_X);
	iterator FUN_005bc347(iterator _F, iterator _L);
	// HYPOTHESIS: the _Erase(node) of a third such tree; 0x005bc404 is its
	// erase(first, last).
	void FUN_005bcdc1(node *_X);
	iterator FUN_005bc404(iterator _F, iterator _L);
	// HYPOTHESIS: the _Erase(node) of a fourth such tree; 0x005bc49b is its
	// erase(first, last).
	void FUN_005bcdf1(node *_X);
	iterator FUN_005bc49b(iterator _F, iterator _L);
};

#endif	// fn_005bc161_tree_h
