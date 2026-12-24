//	fn_004d2636_object.h: the 0x64-byte object 0x0045e574 constructs and 0x004d2636 destroys.
// Evidence:  fn_004D2000.cpp's functions (original name and file unknown)

#ifndef fn_004d2636_object_h
#define fn_004d2636_object_h 1

#include "unsorted/fn_004d2353_holder.h"
#include "unsorted/fn_004d2420_holder.h"

// HYPOTHESIS: the 0x64-byte object at tPanelMgr+0x100 (declared as fn_004d290d_object inside
// tPanelMgr.cpp, which cannot be included); this reduced copy only carries what its destructor
// (0x004d2636) touches: a base part, two 0x14-byte parts, then the 0x004d2353 and 0x004d2420 holders.
// HYPOTHESIS: the three part maps are tree containers; 0x0052aad3 and 0x0052e144 are their
// iterator increments (two node layouts), the 0x1c-node increment shared by two maps.
struct fn_tree_node_1c
{
	fn_tree_node_1c* m_0x00;
	char m_0x04[0x18];
	void* m_0x1c;
};

struct fn_tree_iterator_1c
{
	fn_tree_iterator_1c() {}
	fn_tree_iterator_1c(fn_tree_node_1c* p) : m_0x00(p) {}
	void fn_0052aad3();
	fn_tree_node_1c* m_0x00;
};

struct fn_tree_node_10
{
	fn_tree_node_10* m_0x00;
	char m_0x04[0xc];
	fn_004d2353_holder* m_0x10;
};

struct fn_tree_iterator_10
{
	fn_tree_iterator_10() {}
	fn_tree_iterator_10(fn_tree_node_10* p) : m_0x00(p) {}
	void fn_0052e144();
	fn_tree_node_10* m_0x00;
};

class fn_00460b03_part
{
public:
	~fn_00460b03_part();
	void fn_004d2bf8();
	fn_tree_iterator_10 fn_00460cc7(fn_tree_iterator_10 first, fn_tree_iterator_10 last);
	char m_0x00[4];
	fn_tree_node_10* m_0x04; // head node
	char m_0x08[0xc];
};

class fn_00460b3b_part
{
public:
	~fn_00460b3b_part();
	void fn_004d2c0c();
	fn_tree_iterator_1c fn_00460d3b(fn_tree_iterator_1c first, fn_tree_iterator_1c last);
	char m_0x00[4];
	fn_tree_node_1c* m_0x04; // head node
	char m_0x08[0xc];
};

class fn_00460acb_base
{
public:
	~fn_00460acb_base();
	// HYPOTHESIS: the tree's clear(), erase(begin(), end()); 0x00460c53 is the range erase.
	void fn_004d2be4();
	fn_tree_iterator_1c fn_00460c53(fn_tree_iterator_1c first, fn_tree_iterator_1c last);
	char m_0x00[4];
	fn_tree_node_1c* m_0x04; // head node
	char m_0x08[0xc];
};

class fn_004d2636_object : public fn_00460acb_base
{
public:
	// HYPOTHESIS: 0x0045e574, which the states that hold one call in their constructors.
	fn_004d2636_object();
	~fn_004d2636_object();
	void fn_004d290d();
	fn_00460b03_part m_0x14;
	fn_00460b3b_part m_0x28;
	fn_004d2353_holder m_0x3c;
	fn_004d2420_holder m_0x54;
};

#endif // fn_004d2636_object_h
