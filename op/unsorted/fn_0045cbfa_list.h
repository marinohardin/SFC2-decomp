//	fn_0045cbfa_list.h: the class whose range erase is 0x0045cb86 and whose clear is 0x0045cbfa.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0045cbfa_list_h
#define fn_0045cbfa_list_h 1

// HYPOTHESIS: a list; the head node's first word is the first element and erase() takes a range.
class fn_0045cbfa_list
{
public:
	struct node
	{
		node*	next;
		node*	parent;
		node*	right;
	};

	struct iterator
	{
		// HYPOTHESIS: a declared constructor, so the value returns through a hidden pointer.
		iterator(node* q) : p(q) {}
		void fn_0052e144();
		iterator operator++(int) { iterator tmp = *this; fn_0052e144(); return tmp; }
		bool operator!=(const iterator& other) const { return p != other.p; }

		node*	p;
	};

	iterator fn_0045cb86(iterator first, iterator last);
	void fn_0045cbfa();
	void fn_0045cb07();
	iterator fn_0060ac82(iterator where);
	void fn_0045cc74(node* root);

	char	pad00[0x4];
	node*	m_4;
	node*	m_8;
	char	pad0c[0x4];
	int		m_10;
};

#endif	// fn_0045cbfa_list_h
