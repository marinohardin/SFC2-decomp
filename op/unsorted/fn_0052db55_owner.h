//	fn_0052db55_owner.h: the tree whose operator[] is 0x0052db55, shared with the unit of 0x0052b083.
// Evidence:  its own functions (original class unknown)

#ifndef fn_0052db55_owner_h
#define fn_0052db55_owner_h 1

#include "unsorted/fn_0052e000_tree.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052db55_node
{
public:
	char	pad00[0x10];
	int	m_10;
};

class fn_0052db55_value
{
public:
	int	m_0;
	int	m_4;
};

class fn_0052db55_result
{
public:
	fn_0052db55_result(const fn_0052e144_Iterator & i, bool b) : m_0((fn_0052db55_node *)i.ptr), m_4(b) {}
	fn_0052db55_node *	m_0;
	bool	m_4;
};

class fn_0052db55_owner
{
public:
	int * fn_0052db55(int * a1);
	fn_0052db55_result fn_0052dcde(const fn_0052db55_value &);

	char	pad00[0x4];
	fn_0052e144_Node *	m_4;
	fn_0052e144_Node *	m_8;
	bool	m_c;
};

#endif // fn_0052db55_owner_h
