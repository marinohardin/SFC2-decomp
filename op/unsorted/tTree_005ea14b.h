//	tTree_005ea14b.h: the tree 0x005ea14b inserts into.
// Evidence:  its own functions (original class unknown)

#ifndef tTree_005ea14b_h
#define tTree_005ea14b_h 1

#include <utility>
#include <vector>
#include "unsorted/fn_005eaa12_elem.h"

// HYPOTHESIS: a red-black tree keyed on std::pair<int, int>. Its layout differs from the
// compiler's own std::map (head at +4, nil node per instance at +8, multi flag at +0xc),
// so it is written as its own class; the element type past the key is not recovered.
class tTree_005ea14b {
public:
	// HYPOTHESIS: the stored value is the key pair followed by 16 bytes not yet recovered;
	// erase destroys it in place through 0x005e93fa.
	struct tValue {
		~tValue();
		std::pair<int, int> first;
		int m_08[4];
	};
	struct tNode {
		tNode *m_left;
		tNode *m_parent;
		tNode *m_right;
		tValue m_value;
		char m_color;
		char m_isnil;
	};
	class iterator {
	public:
		iterator() {}
		iterator(tNode *node) : m_node(node) {}
		void fn_005ea78b();
		iterator operator++(int)
			{iterator tmp = *this; fn_005ea7c6(); return tmp; }
		void fn_005ea7c6();
		bool operator!=(const iterator &other) const { return m_node != other.m_node; }
		tNode *m_node;
	};
	struct tPairib {
		tPairib(const iterator &f, bool s) : first(f), second(s) {}
		iterator first;
		bool second;
	};

	std::vector< fn_005eaa12_elem >& fn_005e9343(const std::pair<int, int> &kv);
	tPairib fn_005ea14b(const std::pair<int, int> &v);
	iterator fn_005ea63f(tNode *x, tNode *y, const std::pair<int, int> &v);
	iterator fn_005e9797(iterator first, iterator last);
	iterator fn_005ea1fe(iterator p);
	void fn_005ea469(tNode *x);
	void fn_005e93c2();
	void fn_00556fd0(tNode *x);
	void fn_00558526(tNode *x);
	iterator begin() { return iterator(m_head->m_left); }
	// HYPOTHESIS: leftmost and rightmost helpers inlined into erase; their own form (a
	// returned value, not a loop on a local) decides which node stays in a register.
	static tNode *Min(tNode *p)
		{while (!p->m_left->m_isnil)
			p = p->m_left;
		return p; }
	static tNode *Max(tNode *p)
		{while (!p->m_right->m_isnil)
			p = p->m_right;
		return p; }

	int m_00;
	tNode *m_head;
	tNode *m_nil;
	bool m_multi;
	int m_size;
};

#endif // tTree_005ea14b_h
