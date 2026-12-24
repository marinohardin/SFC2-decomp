//	fn_0052db7e_owner.h: the tree 0x0052db7e destroys, shared with the unit of 0x0052b1f2.
// Evidence:  its own functions (original name and file unknown)

#ifndef fn_0052db7e_owner_h
#define fn_0052db7e_owner_h 1

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052db7e_owner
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
		void fn_0052e144();
		iterator operator++(int) { iterator tmp = *this; fn_0052e144(); return tmp; }
		bool operator!=(const iterator & other) const { return m_node != other.m_node; }
		node * m_node;
	};
	void fn_0052db7e();
	// HYPOTHESIS: the tree's single-node erase (0x0060ac82) and its _Erase (0x0052dd79).
	iterator fn_0060ac82(iterator where);
	void fn_0052dd79(node * root);
	iterator fn_0052dc29(iterator first, iterator last);

	char	pad00[0x4];
	node *	m_4;
	node *	m_8;
	char	padc[0x4];
	int	m_10;
};

#endif // fn_0052db7e_owner_h
