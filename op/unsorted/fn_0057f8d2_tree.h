//	fn_0057f8d2_tree.h
//
//	The functions of this class are in unsorted/fn_0057F000.cpp.
//
#if !defined( fn_0057f8d2_tree_h )
#define fn_0057f8d2_tree_h

#include <map>

#include "unsorted/fn_0042511e_tree.h"

// HYPOTHESIS: a balanced tree laid out like fn_005bc161_tree (unsorted/fn_005BC000.cpp): a head
// node at +0x04, the nil node at +0x08 and the size at +0x10; this is its erase(first, last).
struct fn_0057f8d2_tree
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
		// HYPOTHESIS: the iterator's increment.
		iterator &fn_0052e144();
		iterator operator++(int) { iterator _Tmp = *this; fn_0052e144(); return (_Tmp); }
		bool operator==(const iterator &_X) const { return (_Ptr == _X._Ptr); }
		bool operator!=(const iterator &_X) const { return (!(*this == _X)); }
		node *_Ptr;
	};

	// MATCH-ONLY: the map's constructor, inline in 0x0057efe0; the set-up of the tree is claimed as
	// fn_0042511e_tree's.
	explicit fn_0057f8d2_tree( const std::less<int>& _P = std::less<int>(), const std::allocator<float>& _Al = std::allocator<float>() )
		: m00_alloc( _Al ), m01_comp( _P ), m0c_multi( false ) { ( (fn_0042511e_tree*)this )->fn_0042511e(); }

	std::allocator<float> m00_alloc;
	std::less<int> m01_comp;
	node *_Head;
	node *_Nil;
	bool m0c_multi;
	unsigned int _Size;

	iterator begin() { return (iterator(_Head->_Left)); }
	iterator end() { return (iterator(_Head)); }
	unsigned int size() const { return (_Size); }
	// HYPOTHESIS: erase(iterator).
	iterator fn_0060ac82(iterator _P);
	// HYPOTHESIS: _Erase(node).
	void fn_0057f9e1(node *_X);
	iterator fn_0057f8d2(iterator _F, iterator _L);
	// HYPOTHESIS: the destructor, as std::_Tree's.
	~fn_0057f8d2_tree();
};

#endif
