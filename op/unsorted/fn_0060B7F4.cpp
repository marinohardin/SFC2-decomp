// Unit:      unsorted/fn_0060B7F4.cpp
// Functions: 0x0060b7f4 to 0x0060be49, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include "unsorted/fn_0060b5e6_Object.h"
#include "unsorted/fn_0052aa9b_value.h"

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x0060be49.
struct fn_0060be49_elem
{
	fn_0060be49_elem(const fn_0060be49_elem&);
};

void fn_0060be1c(fn_0060be49_elem* _P, const fn_0060be49_elem& _V);

// HYPOTHESIS: a tree destructor, as 0x005fb0e4, of a tree whose types are not known; its range
// erase is 0x0060b926, so the tree stands alone here with only what this touches.
struct fn_0060b887_node
{
	fn_0060b887_node* m_left;
	fn_0060b887_node* m_parent;
	fn_0060b887_node* m_right;
};

struct fn_0060b887_iterator
{
	fn_0060b887_iterator() {}
	fn_0060b887_iterator(fn_0060b887_node* p) : m_ptr(p) {}
	void fn_0052aad3();
	fn_0060b887_iterator operator++(int) { fn_0060b887_iterator tmp = *this; fn_0052aad3(); return tmp; }
	bool operator!=(const fn_0060b887_iterator& other) const { return m_ptr != other.m_ptr; }
	fn_0060b887_node* m_ptr;
};

class fn_0060b887_tree
{
public:
	~fn_0060b887_tree();
	void fn_0060bca0(fn_0060b887_node* n);
	fn_0060b887_iterator fn_0060b926(fn_0060b887_iterator first, fn_0060b887_iterator last);
	fn_0060b887_iterator fn_0060ba35(fn_0060b887_iterator where);
	fn_0060b887_iterator begin() { return fn_0060b887_iterator(m_head->m_left); }
	fn_0060b887_iterator end() { return fn_0060b887_iterator(m_head); }

	char m_00[4];
	fn_0060b887_node* m_head;
	fn_0060b887_node* m_nil;
	char m_0c[4];
	int m_size;
};

// FUNCTION: STARFLEETOP 0x0060b887
fn_0060b887_tree::~fn_0060b887_tree()
{
	fn_0060b926(begin(), end());
	::operator delete(m_head);
	m_head = 0, m_size = 0;
	::operator delete(m_nil);
	m_nil = 0;
}

// HYPOTHESIS: an unnamed class, the one field_4 points to; only its destructor at 0x0060b661 is used.
class fn_0060b661_object
{
public:
	~fn_0060b661_object();
};

// FUNCTION: STARFLEETOP 0x0060b8bf
fn_0060b5e6_Object &fn_0060b5e6_Object::operator=( const fn_0060b5e6_Object &other ) throw()
{
	if (field_4 != other.field_4)
	{
		if (field_0)
			delete reinterpret_cast<fn_0060b661_object*>(field_4);
		field_0 = other.field_0;
		long value = other.field_4;
		const_cast<fn_0060b5e6_Object&>(other).field_0 = false;
		field_4 = value;
	}
	else if (other.field_0)
	{
		field_0 = true;
		const_cast<fn_0060b5e6_Object&>(other).field_0 = false;
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x0060b909
fn_0060b5e6_Object::~fn_0060b5e6_Object()
{
	if (field_0)
		delete reinterpret_cast<fn_0060b661_object*>(field_4);
}

// HYPOTHESIS: the library's tree range erase for the same tree; 0x0060bca0 erases a subtree and
// 0x0060ba35 one element.
// FUNCTION: STARFLEETOP 0x0060b926
fn_0060b887_iterator fn_0060b887_tree::fn_0060b926(fn_0060b887_iterator first, fn_0060b887_iterator last)
{
	if (m_size == 0 || first != begin() || last != end())
	{
		while (first != last)
			fn_0060ba35(first++);
		return first;
	}
	fn_0060bca0(m_head->m_parent);
	m_head->m_parent = m_nil, m_size = 0;
	m_head->m_left = m_head, m_head->m_right = m_head;
	return begin();
}

// HYPOTHESIS: the unique-key tree of a 4-byte key whose _Insert is 0x0060bcd8.
struct fn_0060bcd8_node
{
	fn_0060bcd8_node* m_0x00;
	fn_0060bcd8_node* m_0x04;
	fn_0060bcd8_node* m_0x08;
	int m_0x0c;
	char m_0x10[0x10];
	bool m_0x20;
	bool m_0x21;
};

struct fn_0060bcd8_iterator
{
	fn_0060bcd8_iterator() {}
	fn_0060bcd8_iterator(fn_0060bcd8_node* p) : m_0x00(p) {}
	void fn_0042dcfb();
	fn_0060bcd8_node* m_0x00;
};

struct fn_0060b99a_result
{
	fn_0060b99a_result(const fn_0060bcd8_iterator& a, bool b) : first(a), second(b) {}
	fn_0060bcd8_iterator first;
	bool second;
};

class fn_0060bcd8_map
{
public:
	fn_0060b99a_result fn_0060b99a(fn_0060be49_elem* value);
	fn_0060bcd8_iterator fn_0060bcd8(fn_0060bcd8_node* x, fn_0060bcd8_node* y, fn_0060be49_elem* value);
	char m_0x00[4];
	fn_0060bcd8_node* m_0x04;
	fn_0060bcd8_node* m_0x08;
	bool m_0x0c;
	int m_0x10;
	void fn_00556fd0(fn_0060bcd8_node* x);
	void fn_00558526(fn_0060bcd8_node* x);
};

// HYPOTHESIS: the single-element insert of that tree, as 0x005f3dfb.
// FUNCTION: STARFLEETOP 0x0060b99a
fn_0060b99a_result fn_0060bcd8_map::fn_0060b99a(fn_0060be49_elem* value)
{
	fn_0060bcd8_node* x = m_0x04->m_0x04;
	fn_0060bcd8_node* y = m_0x04;
	bool comp = true;
	while (x != m_0x08)
	{
		y = x;
		comp = *(const int*)value < x->m_0x0c;
		x = comp ? x->m_0x00 : x->m_0x08;
	}
	if (m_0x0c)
		return fn_0060b99a_result(fn_0060bcd8(x, y, value), true);
	fn_0060bcd8_iterator j(y);
	if (!comp)
		;
	else if (j.m_0x00 == m_0x04->m_0x00)
		return fn_0060b99a_result(fn_0060bcd8(x, y, value), true);
	else
		j.fn_0042dcfb();
	if (j.m_0x00->m_0x0c < *(const int*)value)
		return fn_0060b99a_result(fn_0060bcd8(x, y, value), true);
	return fn_0060b99a_result(j, false);
}

// HYPOTHESIS: that tree's recursive erase; the node's value, at +0xc, is destroyed as an
// nChat::tChannelSeed (0x005c8c2f).
// MATCH-ONLY: fn_0052aa9b_value stands for that class, as in unsorted/fn_0052A000.cpp.
// FUNCTION: STARFLEETOP 0x0060bca0
void fn_0060b887_tree::fn_0060bca0(fn_0060b887_node* n)
{
	for (fn_0060b887_node* p = n; p != m_nil; n = p)
	{
		fn_0060bca0(p->m_right);
		p = p->m_left;
		((fn_0052aa9b_value*)(n + 1))->~fn_0052aa9b_value();
		::operator delete(n);
	}
}

// HYPOTHESIS: the unique-key tree's _Insert, as 0x005d0fb7 and 0x005fb867, for a 4-byte key; the
// value is copied by 0x0060be1c. 0x00556fd0 and 0x00558526 are the rotations.
// FUNCTION: STARFLEETOP 0x0060bcd8
fn_0060bcd8_iterator fn_0060bcd8_map::fn_0060bcd8(fn_0060bcd8_node* x, fn_0060bcd8_node* y, fn_0060be49_elem* value)
{
	fn_0060bcd8_node* z = new fn_0060bcd8_node;
	z->m_0x20 = false;
	z->m_0x21 = false;
	z->m_0x04 = y;
	z->m_0x00 = m_0x08;
	z->m_0x08 = m_0x08;
	fn_0060be1c((fn_0060be49_elem*)&z->m_0x0c, *value);
	++m_0x10;
	if (y == m_0x04 || x != m_0x08 || *(const int*)value < y->m_0x0c)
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
	return fn_0060bcd8_iterator(z);
}

// FUNCTION: STARFLEETOP 0x0060be1c
void fn_0060be1c(fn_0060be49_elem* _P, const fn_0060be49_elem& _V)
{
	new ((void*)_P) fn_0060be49_elem(_V);
}
