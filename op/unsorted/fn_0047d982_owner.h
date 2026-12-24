//	fn_0047d982_owner.h: the object 0x0047d982 works on, and its map.
// Evidence:  its own functions in fn_0047D000.cpp (original class unknown)

#ifndef fn_0047d982_owner_h
#define fn_0047d982_owner_h 1

#include "unsorted/tValueBase.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0047936e_map
{
public:
	struct node
	{
		node * left;
		node * parent;
		node * right;
	};
	class iterator
	{
	public:
		iterator(node * n) : m_node(n) {}
		node * m_node;
	};
	iterator fn_0047936e(const int & key);

	char	pad00[0x4];
	node *	m_4;
};

class fn_0047d982_owner
{
public:
	int fn_0047d982(int a1);
	void fn_0047da06(int);

	char	pad00[0xd24];
	tValue<int>	m_d24;
	int	m_d40;
	char	padd44[0xd9c - 0xd44];
	fn_0047936e_map	m_d9c;
};

#endif // fn_0047d982_owner_h
