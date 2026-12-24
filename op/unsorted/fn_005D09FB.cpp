// Unit:      unsorted/fn_005D09FB.cpp
// Functions: 0x005d09fb to 0x005d0fb7, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "unsorted/fn_0055fe12_value.h"
#include "unsorted/fn_005f762d_object.h"
#include "unsorted/fn_005fb14e_tree.h"

void fn_0055fde5(fn_0055fe12_value* _P, const fn_0055fe12_value& _V);

// HYPOTHESIS: the operator[] of a map from string to a 4-byte value, whose insert is 0x005d0ed5;
// the map's types beyond that are not known.
struct fn_005d0d65_pair
{
	fn_005d0d65_pair(const std::string& a, int b) : first(a), second(b) {}

	std::string first;
	int second;
};

struct fn_005d0d65_node
{
	char m_0x00[0xc];
	fn_005d0d65_pair m_0x0c;
};

struct fn_005d0fb7_iterator;

struct fn_005d0d65_iterator
{
	fn_005d0d65_iterator(const fn_005d0fb7_iterator& a);
	fn_005d0d65_node* m_0x00;
};

struct fn_005d0d65_result
{
	fn_005d0d65_result(const fn_005d0fb7_iterator& a, bool b);
	fn_005d0d65_iterator first;
	bool second;
};

class fn_005d0d65_map
{
public:
	int& fn_005d0d65(const std::string& key);
	fn_005d0d65_result fn_005d0ed5(const fn_005d0d65_pair& value);
};

// FUNCTION: STARFLEETOP 0x005d0d65
int& fn_005d0d65_map::fn_005d0d65(const std::string& key)
{
	fn_005d0d65_result r = fn_005d0ed5(fn_005d0d65_pair(key, 0));
	return r.first.m_0x00->m_0x0c.second;
}

// HYPOTHESIS: a reduced declaration of a tree: a node's three links.
struct fn_005d0e0c_node
{
	fn_005d0e0c_node* left;
	fn_005d0e0c_node* parent;
	fn_005d0e0c_node* right;
};

// HYPOTHESIS: the unique-key tree's _Insert of 0x004d2ebe, for a string key; the value is copied
// by 0x0055fde5.
struct fn_005d0fb7_key
{
	int m_0x00;
	int fn_0040651e(const fn_005d0fb7_key& other) const;
};

struct fn_005d0fb7_node
{
	fn_005d0fb7_node* m_0x00;
	fn_005d0fb7_node* m_0x04;
	fn_005d0fb7_node* m_0x08;
	fn_005d0fb7_key m_0x0c;
	char m_0x10[0x10];
	bool m_0x20;
	bool m_0x21;
};

struct fn_005d0fb7_iterator
{
	fn_005d0fb7_iterator() {}
	fn_005d0fb7_iterator(fn_005d0fb7_node* p) : m_0x00(p) {}
	void fn_0042dcfb();
	fn_005d0fb7_node* m_0x00;
};

class fn_005d0fb7_map
{
public:
	fn_005d0fb7_iterator fn_005d0fb7(fn_005d0fb7_node* x, fn_005d0fb7_node* y, fn_005d0fb7_key* value);
	char m_0x00[4];
	fn_005d0fb7_node* m_0x04;
	fn_005d0fb7_node* m_0x08;
	bool m_0x0c;
	int m_0x10;
	void fn_00556fd0(fn_005d0fb7_node* x);
	void fn_00558526(fn_005d0fb7_node* x);
};

// HYPOTHESIS: the range erase of the tree whose single-node erase is 0x0055dd78.
class fn_005d0e0c_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_005d0e0c_node* n) : m_node(n) {}
		void fn_0052aad3();
		iterator operator++(int) { iterator tmp = *this; fn_0052aad3(); return tmp; }
		bool operator!=(const iterator& other) const { return m_node != other.m_node; }
		fn_005d0e0c_node* m_node;
	};

	iterator fn_005d0e0c(iterator first, iterator last);
	iterator fn_0055dd78(iterator where);
	void fn_005d0f7f(fn_005d0e0c_node* n);
	iterator begin() { return iterator(m_head->left); }

	char m_00[4];
	fn_005d0e0c_node* m_head;
	fn_005d0e0c_node* m_nil;
	char m_0c[4];
	long m_size;
};

// That tree's destructor, which ~tVerification (0x005d098d) calls on its map.
// MATCH-ONLY: the range erase is called by the name of its stand-in class above.
// FUNCTION: STARFLEETOP 0x005d0dd4
template<> fn_0055dd78_tree::~_Tree()
{
	fn_005d0e0c_tree* tree = (fn_005d0e0c_tree*)this;
	tree->fn_005d0e0c(tree->begin(), fn_005d0e0c_tree::iterator(tree->m_head));
	::operator delete(tree->m_head);
	tree->m_head = 0, tree->m_size = 0;
	::operator delete(tree->m_nil);
	tree->m_nil = 0;
}

// MATCH-ONLY: never called; it makes the compiler emit the destructor above out of line.
void fn_005d0dd4_use(fn_0055dd78_tree* tree)
{
	tree->~_Tree();
}

// FUNCTION: STARFLEETOP 0x005d0e0c
fn_005d0e0c_tree::iterator fn_005d0e0c_tree::fn_005d0e0c(iterator first, iterator last)
{
	if (m_size == 0 || first.m_node != m_head->left || last.m_node != m_head)
	{
		while (first != last)
			fn_0055dd78(first++);
		return first;
	}
	else
	{
		fn_005d0f7f(m_head->parent);
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return begin();
	}
}

inline fn_005d0d65_iterator::fn_005d0d65_iterator(const fn_005d0fb7_iterator& a)
	: m_0x00((fn_005d0d65_node*)a.m_0x00)
{
}

inline fn_005d0d65_result::fn_005d0d65_result(const fn_005d0fb7_iterator& a, bool b)
	: first(a), second(b)
{
}

// HYPOTHESIS: the unique-key tree's insert, as 0x004d2c20, for a string key.
// FUNCTION: STARFLEETOP 0x005d0ed5
fn_005d0d65_result fn_005d0d65_map::fn_005d0ed5(const fn_005d0d65_pair& value)
{
	fn_005d0fb7_map* tree = (fn_005d0fb7_map*)this;
	fn_005d0fb7_key* key = (fn_005d0fb7_key*)&value;
	fn_005d0fb7_node* x = tree->m_0x04->m_0x04;
	fn_005d0fb7_node* y = tree->m_0x04;
	bool comp = true;
	while (x != tree->m_0x08)
	{
		y = x;
		comp = key->fn_0040651e(x->m_0x0c) < 0;
		x = comp ? x->m_0x00 : x->m_0x08;
	}
	if (tree->m_0x0c)
		return fn_005d0d65_result(tree->fn_005d0fb7(x, y, key), true);
	fn_005d0fb7_iterator j(y);
	if (!comp)
		;
	else if (j.m_0x00 == tree->m_0x04->m_0x00)
		return fn_005d0d65_result(tree->fn_005d0fb7(x, y, key), true);
	else
		j.fn_0042dcfb();
	if (j.m_0x00->m_0x0c.fn_0040651e(*key) < 0)
		return fn_005d0d65_result(tree->fn_005d0fb7(x, y, key), true);
	return fn_005d0d65_result(j, false);
}

// HYPOTHESIS: the tree's recursive erase; the node's value, at +0xc, is destroyed as a pair of a
// string and an int (0x005f762d).
// MATCH-ONLY: fn_005f762d_object stands for that pair, whose implicit destructor VC6 would
// otherwise expand or call in another form.
// FUNCTION: STARFLEETOP 0x005d0f7f
void fn_005d0e0c_tree::fn_005d0f7f(fn_005d0e0c_node* n)
{
	for (fn_005d0e0c_node* p = n; p != m_nil; n = p)
	{
		fn_005d0f7f(p->right);
		p = p->left;
		((fn_005f762d_object*)(n + 1))->~fn_005f762d_object();
		::operator delete(n);
	}
}

// FUNCTION: STARFLEETOP 0x005d0fb7
fn_005d0fb7_iterator fn_005d0fb7_map::fn_005d0fb7(fn_005d0fb7_node* x, fn_005d0fb7_node* y, fn_005d0fb7_key* value)
{
	fn_005d0fb7_node* z = new fn_005d0fb7_node;
	z->m_0x20 = false;
	z->m_0x21 = false;
	z->m_0x04 = y;
	z->m_0x00 = m_0x08;
	z->m_0x08 = m_0x08;
	fn_0055fde5((fn_0055fe12_value*)&z->m_0x0c, *(const fn_0055fe12_value*)value);
	++m_0x10;
	if (y == m_0x04 || x != m_0x08 || value->fn_0040651e(y->m_0x0c) < 0)
	{
		y->m_0x00 = z;
		if (y == m_0x04)
		{
			m_0x04->m_0x04 = z;
			m_0x04->m_0x08 = z;
		}
		else if (y == m_0x04->m_0x00)
			m_0x04->m_0x00 = z;
	}
	else
	{
		y->m_0x08 = z;
		if (y == m_0x04->m_0x08)
			m_0x04->m_0x08 = z;
	}
	for (x = z; x != m_0x04->m_0x04 && !x->m_0x04->m_0x20; )
	{
		if (x->m_0x04 == x->m_0x04->m_0x04->m_0x00)
		{
			y = x->m_0x04->m_0x04->m_0x08;
			if (!y->m_0x20)
			{
				x->m_0x04->m_0x20 = true;
				y->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				x = x->m_0x04->m_0x04;
			}
			else
			{
				if (x == x->m_0x04->m_0x08)
				{
					x = x->m_0x04;
					fn_00556fd0(x);
				}
				x->m_0x04->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				fn_00558526(x->m_0x04->m_0x04);
			}
		}
		else
		{
			y = x->m_0x04->m_0x04->m_0x00;
			if (!y->m_0x20)
			{
				x->m_0x04->m_0x20 = true;
				y->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				x = x->m_0x04->m_0x04;
			}
			else
			{
				if (x == x->m_0x04->m_0x00)
				{
					x = x->m_0x04;
					fn_00558526(x);
				}
				x->m_0x04->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				fn_00556fd0(x->m_0x04->m_0x04);
			}
		}
	}
	m_0x04->m_0x04->m_0x20 = true;
	return fn_005d0fb7_iterator(z);
}
