//	fn_004d2636_object.h: the 0x64-byte object 0x004d2636 destroys, and its parts.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004d2636_object_h
#define fn_004d2636_object_h 1

// The includer declares std::basic_string first: <string>, or the reduced one in fn_004D2000.cpp.
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > fn_004d2238_string;

// HYPOTHESIS: a sibling of fn_004d2265_holder: a destructor body (0x004d23db) followed by the
// inlined destruction of a string member at +8.
class fn_004d2353_holder
{
public:
	~fn_004d2353_holder();
	void fn_004d23db();
	void fn_004d2388(int a, const char* text, int b);
	int m_a;
	int m_b;
	fn_004d2238_string m_str;
};

// HYPOTHESIS: a sibling of fn_004d2265_holder: a destructor body (0x004d24dc) followed by the
// inlined destruction of a string member at +0.
class fn_004d2420_holder
{
public:
	fn_004d2420_holder(); // HYPOTHESIS: out of line at 0x004d2238, as for fn_004d2265_holder
	~fn_004d2420_holder();
	void fn_004d24dc();
	void fn_004d2451(const char* text);
	void fn_004d2521(const char* text);
	void fn_004d2573(fn_004d2238_string s);
	void fn_004d25af(int value);
	fn_004d2238_string m_str;
};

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
	fn_004d2636_object();	// 0x0045e574
	~fn_004d2636_object();
	void fn_004d290d();
	fn_00460b03_part m_0x14;
	fn_00460b3b_part m_0x28;
	fn_004d2353_holder m_0x3c;
	fn_004d2420_holder m_0x54;
};

#endif	// fn_004d2636_object_h
