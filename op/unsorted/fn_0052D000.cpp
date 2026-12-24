// Unit:      unsorted/fn_0052D000.cpp
// Functions: 0x0052d0f5 to 0x0052dda9, 29 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"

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

	char	pad00[0x30];
};

class fn_0052db22_owner
{
public:
	void fn_0052db22();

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
	fn_0052db55_node *	m_0;
	bool	m_4;
};

class fn_0052db55_owner
{
public:
	int * fn_0052db55(int * a1);
	fn_0052db55_result fn_0052dcde(const fn_0052db55_value &);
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
