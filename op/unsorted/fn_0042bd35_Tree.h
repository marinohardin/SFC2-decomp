//	fn_0042bd35_Tree.h: the tree whose insert is 0x0042bd35.
#ifndef fn_0042bd35_Tree_h
#define fn_0042bd35_Tree_h 1

#include <utility>
#include "unsorted/fn_0042c4e6_Tree.h"

class fn_0042bd35_Tree
{
public:
	struct tValue
	{
		std::pair<int, int> first;
		char m_08[20];
	};
	struct tNode
	{
		tNode* m_left;
		tNode* m_parent;
		tNode* m_right;
		tValue m_value;
	};
	struct iterator
	{
		iterator() {}
		iterator(tNode* node) : m_node(node) {}
		tNode* m_node;
	};
	struct tPairib
	{
		tPairib(const iterator& f, bool s) : first(f), second(s) {}
		iterator first;
		bool second;
	};

	tPairib fn_0042bd35(const tValue& v);
	// MATCH-ONLY: calls the callee under its own class and types.
	iterator Insert(tNode* x, tNode* y, const tValue& v)
	{
		return iterator((tNode*)((fn_0042c4e6_Tree*)this)->fn_0042c4e6((fn_0042c053_Node*)x,
			(fn_0042c053_Node*)y, (const fn_0042c053_Value&)v).m00_node);
	}

	int m_00;
	tNode* m_head;
	tNode* m_nil;
	bool m_multi;
};

#endif // fn_0042bd35_Tree_h
