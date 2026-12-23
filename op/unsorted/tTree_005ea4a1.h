//	tTree_005ea4a1.h: the tree 0x005ea4a1 inserts into.
// Evidence:  its own functions (original class unknown)

#ifndef tTree_005ea4a1_h
#define tTree_005ea4a1_h 1

// HYPOTHESIS: the 0x14-byte value copied by 0x005b6973 is tHexPoint (declared only inside
// unsorted/tClientCharacter.cpp, so not redeclared here); its members are not recovered.
class fn_005eaa3f_point {
public:
	fn_005eaa3f_point( const fn_005eaa3f_point& other );
	~fn_005eaa3f_point();
	int m_00[5];
};

// HYPOTHESIS: a second red-black tree with the same layout as tTree_005ea14b, keyed on
// an int; the stored value (an int and a 0x14-byte point) is copied through 0x005eaa3f.
// Its rotations are the shared copies at 0x00556fd0 and 0x00558526.
class tTree_005ea4a1 {
public:
	struct tValue {
		int first;
		fn_005eaa3f_point m_04;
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
		iterator(tNode *node) : m_node(node) {}
		tNode *m_node;
	};

	iterator fn_005ea4a1(tNode *x, tNode *y, const tValue &v);
	void fn_00556fd0(tNode *x);
	void fn_00558526(tNode *x);

	int m_00;
	tNode *m_head;
	tNode *m_nil;
	bool m_multi;
	int m_size;
};

#endif // tTree_005ea4a1_h
