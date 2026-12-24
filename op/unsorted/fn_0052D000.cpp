// Unit:      unsorted/fn_0052D000.cpp
// Functions: 0x0052d0f5 to 0x0052dda9, 29 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/fn_004793d2_owner.h"
#include "unsorted/fn_0052e000_tree.h"

extern char* g_0083d2a0[];

// HYPOTHESIS: a __stdcall free function; it could also be a member of a class that is not known, since no object is read.
// FUNCTION: STARFLEETOP 0x0052d203
tString __stdcall fn_0052d203(int index)
{
	return tString(g_0083d2a0[index]);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern int g_0096f0d4;

class fn_0052da17_owner
{
public:
	int fn_0052da17();
};

// FUNCTION: STARFLEETOP 0x0052da17
int fn_0052da17_owner::fn_0052da17()
{
	return g_0096f0d4;
}

#include <string>

// HYPOTHESIS: the owner is unknown; the string at +0x24 is read with c_str() (0x0079564c is std::string's _Nullstr).
class fn_0052da1d_owner
{
public:
	const char * fn_0052da1d();

	char	pad00[0x24];
	std::string	m_24;
};

// FUNCTION: STARFLEETOP 0x0052da1d
const char * fn_0052da1d_owner::fn_0052da1d()
{
	return m_24.c_str();
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern int gValue_0090b670;

class fn_00531322_elem
{
public:
	int fn_00531322(int, int);
};

class fn_0052dab9_owner
{
public:
	int body_0052dab9(int a1, int a2);

	char	pad00[0x48];
	fn_00531322_elem *	m_48;
};

inline int fn_0052dab9_owner::body_0052dab9(int a1, int a2)
{
	if (gValue_0090b670 != 2 && m_48) {
		return m_48->fn_00531322(a1, a2);
	}
	return 0;
}

#include "unsorted/fn_0052dab9.h"
#include "unsorted/tObject_0096ed60.h"

// The code reads its object through ecx; its fields are placed on fn_0052dab9_owner above,
// since tObject_0096ed60.h places none of them.
// FUNCTION: STARFLEETOP 0x0052dab9
int tObject_0096ed60::fn_0052dab9(int param_1, int param_2)
{
	return ((fn_0052dab9_owner *)this)->body_0052dab9(param_1, param_2);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052dadd_owner
{
public:
	bool fn_0052dadd(const fn_0052dadd_owner * a1) const;

	int	m_0;
	int	m_4;
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0052dadd
bool fn_0052dadd_owner::fn_0052dadd(const fn_0052dadd_owner * a1) const
{
	if (m_0 == a1->m_0 && m_4 == a1->m_4 && m_8 == a1->m_8) {
		return true;
	}
	return false;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052db00_elem
{
public:
	int	m_0;
	int	m_4;
	int	m_8;
};

class fn_0052db00_owner
{
public:
	void fn_0052db00(fn_0052db00_elem a1, int a2, int a3);

	char	m_0;
	fn_0052db00_elem	m_4;
	int	m_10;
	int	m_14;
};

// FUNCTION: STARFLEETOP 0x0052db00
void fn_0052db00_owner::fn_0052db00(fn_0052db00_elem a1, int a2, int a3)
{
	m_0 = 1;
	m_4 = a1;
	m_10 = a2;
	m_14 = a3;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052db22_elem
{
public:
	void fn_0052e1cd();
	void fn_0052e176(const fn_0052db22_elem & other);

	char	pad00[0x30];
};

class fn_0052db22_owner
{
public:
	void fn_0052db22();
	fn_0052db22_elem * fn_0052dbd3(fn_0052db22_elem * first, fn_0052db22_elem * last);

	char	pad00[0x4];
	fn_0052db22_elem *	m_4;
	fn_0052db22_elem *	m_8;
	fn_0052db22_elem *	m_c;
};

// FUNCTION: STARFLEETOP 0x0052db22
void fn_0052db22_owner::fn_0052db22()
{
	fn_0052db22_elem * last = m_8;
	for (fn_0052db22_elem * p = m_4; p != last; p++) {
		p->fn_0052e1cd();
	}
	operator delete(m_4);
	m_4 = 0;
	m_8 = 0;
	m_c = 0;
}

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

// FUNCTION: STARFLEETOP 0x0052db55
int * fn_0052db55_owner::fn_0052db55(int * a1)
{
	fn_0052db55_value v;
	v.m_4 = 0;
	v.m_0 = *a1;
	fn_0052db55_result r = fn_0052dcde(v);
	return &r.m_0->m_10;
}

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

// FUNCTION: STARFLEETOP 0x0052db7e
void fn_0052db7e_owner::fn_0052db7e()
{
	fn_0052dc29(iterator(m_4->left), iterator(m_4));
	operator delete(m_4);
	m_4 = 0;
	m_10 = 0;
	operator delete(m_8);
	m_8 = 0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052dbb6_owner
{
public:
	int fn_0052dbb6(int a1);
	int fn_0052dda9(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0052dbb6
int fn_0052dbb6_owner::fn_0052dbb6(int a1)
{
	return fn_0052dda9(m_8, 1, a1);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052dbc7_owner
{
public:
	int fn_0052dbc7();
	int fn_0052dc9d(int, int);

	char	pad00[0x4];
	int	m_4;
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0052dbc7
int fn_0052dbc7_owner::fn_0052dbc7()
{
	return fn_0052dc9d(m_4, m_8);
}

// MATCH-ONLY: the library's copy and _Destroy, inlined by the original in 0x0052dbd3.
inline fn_0052db22_elem * fn_0052dbd3_copy(fn_0052db22_elem * first, fn_0052db22_elem * last, fn_0052db22_elem * dest)
{
	for (; first != last; ++dest, ++first)
		dest->fn_0052e176(*first);
	return dest;
}

inline void fn_0052dbd3_destroy(fn_0052db22_elem * first, fn_0052db22_elem * last)
{
	for (; first != last; ++first)
		first->fn_0052e1cd();
}

// HYPOTHESIS: the range erase of the vector that 0x0052db22 destroys, in the shape of the
// library's; 0x0052e176 is its 0x30-byte element's assignment and 0x0052e1cd the destructor.
// FUNCTION: STARFLEETOP 0x0052dbd3
fn_0052db22_elem * fn_0052db22_owner::fn_0052dbd3(fn_0052db22_elem * first, fn_0052db22_elem * last)
{
	fn_0052db22_elem * s = fn_0052dbd3_copy(last, m_8, first);
	fn_0052dbd3_destroy(s, m_8);
	m_8 = s;
	return first;
}

// HYPOTHESIS: a tree's range erase, in the shape of the library's.
// FUNCTION: STARFLEETOP 0x0052dc29
fn_0052db7e_owner::iterator fn_0052db7e_owner::fn_0052dc29(iterator first, iterator last)
{
	if (m_10 == 0 || first.m_node != m_4->left || last.m_node != m_4) {
		while (first != last) {
			fn_0060ac82(first++);
		}
		return first;
	}
	else {
		fn_0052dd79(m_4->parent);
		m_4->parent = m_8;
		m_10 = 0;
		m_4->left = m_4;
		m_4->right = m_4;
		return iterator(m_4->left);
	}
}

// HYPOTHESIS: the library's unique-key tree insert, as 0x005fb3df, for an 8-byte value with an
// unsigned key; +0xc is its multi flag, 0x004793d2 the iterator's decrement and 0x0052e000 the
// insert step, declared on that function's own reduced tree and value.
// FUNCTION: STARFLEETOP 0x0052dcde
fn_0052db55_result fn_0052db55_owner::fn_0052dcde(const fn_0052db55_value & a1)
{
	const fn_0052e000_value & v = (const fn_0052e000_value &)a1;
	fn_0052e144_Node * x = m_4->parent;
	fn_0052e144_Node * y = m_4;
	bool less = true;
	while (x != m_8) {
		y = x;
		less = v.key < x->value.key;
		x = less ? x->left : x->right;
	}
	if (m_c)
		return fn_0052db55_result(((fn_0052e000_tree *)this)->fn_0052e000(x, y, v), true);
	fn_0052e144_Iterator p = fn_0052e144_Iterator(y);
	if (!less)
		;
	else if (p.ptr == m_4->left)
		return fn_0052db55_result(((fn_0052e000_tree *)this)->fn_0052e000(x, y, v), true);
	else
		((fn_004793d2_owner *)&p)->fn_004793d2();
	if (p.ptr->value.key < v.key)
		return fn_0052db55_result(((fn_0052e000_tree *)this)->fn_0052e000(x, y, v), true);
	return fn_0052db55_result(p, false);
}

// HYPOTHESIS: the _Erase of the same tree; +0x08 is its nil node.
// FUNCTION: STARFLEETOP 0x0052dd79
void fn_0052db7e_owner::fn_0052dd79(node * root)
{
	for (node * y = root; y != m_8; root = y) {
		fn_0052dd79(y->right);
		y = y->left;
		operator delete(root);
	}
}
