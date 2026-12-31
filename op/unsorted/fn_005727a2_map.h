//	fn_005727a2_map.h: the tree whose node insertion is 0x005727a2.
// Evidence:  its own functions (original class unknown)

#ifndef fn_005727a2_map_h
#define fn_005727a2_map_h 1

// HYPOTHESIS: the tree _Insert of 0x005fb867, for an int key; 0x005728e6 copies the value.
struct fn_005727a2_key
{
	int m_0x00;
};

struct fn_005727a2_node
{
	fn_005727a2_node* m_0x00;
	fn_005727a2_node* m_0x04;
	fn_005727a2_node* m_0x08;
	fn_005727a2_key m_0x0c;
	char m_0x10[0x10];
	bool m_0x20;
	bool m_0x21;
};

struct fn_005727a2_iterator
{
	fn_005727a2_iterator() {}
	fn_005727a2_iterator(fn_005727a2_node* p) : m_0x00(p) {}
	fn_005727a2_node* m_0x00;
};

class fn_005727a2_map
{
public:
	fn_005727a2_iterator fn_005727a2(fn_005727a2_node* x, fn_005727a2_node* y, fn_005727a2_key* value);
	char m_0x00[4];
	fn_005727a2_node* m_0x04;
	fn_005727a2_node* m_0x08;
	bool m_0x0c;
	int m_0x10;
	void fn_00556fd0(fn_005727a2_node* x);
	void fn_00558526(fn_005727a2_node* x);
};

#endif // fn_005727a2_map_h
