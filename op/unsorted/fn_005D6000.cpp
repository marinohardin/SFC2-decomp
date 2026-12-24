#include "unsorted/tEntity.h"

// The tree of unsorted/fn_005EA000.cpp, whose iterator this tree shares, is in unsorted/tTree_005ea14b.h; empty lines keep the line numbers.
#include "unsorted/tTree_005ea14b.h"








// HYPOTHESIS: a reduced declaration of a tree: a node's three links.
struct fn_005d6b60_node
{
	fn_005d6b60_node* left;
	fn_005d6b60_node* parent;
	fn_005d6b60_node* right;
};

// HYPOTHESIS: the range erase of the tree whose single-node erase is 0x005d6c06.
class fn_005d6b60_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_005d6b60_node* n) : m_node(n) {}
		iterator operator++(int)
			{iterator tmp = *this; ((tTree_005ea14b::iterator*)this)->fn_005ea7c6(); return tmp; }
		bool operator!=(const iterator& other) const { return m_node != other.m_node; }
		fn_005d6b60_node* m_node;
	};

	~fn_005d6b60_tree();
	iterator fn_005d6b60(iterator first, iterator last);
	iterator fn_005d6c06(iterator where);
	void fn_005d6e66(fn_005d6b60_node* n);
	iterator begin() { return iterator(m_head->left); }

	char m_00[4];
	fn_005d6b60_node* m_head;
	fn_005d6b60_node* m_nil;
	char m_0c[4];
	long m_size;
};

// FUNCTION: STARFLEETOP 0x005d6a9d
fn_005d6b60_tree::~fn_005d6b60_tree()
{
	fn_005d6b60(begin(), iterator(m_head));
	operator delete(m_head);
	m_head = 0, m_size = 0;
	operator delete(m_nil);
	m_nil = 0;
}

// The destructor 0x005d5482 is named for this instance of the template by the exe's RTTI.
#include "Common/Thread/Thread.h"

namespace WONAPI { enum WONStatus {}; }

// HYPOTHESIS: an owning pointer behind a flag, as 0x005d978b's object.
class fn_005d6b1f_object
{
public:
	~fn_005d6b1f_object();

	char m_flag;
	tInterlockedType< WONAPI::WONStatus >* m_value;
};

// MATCH-ONLY: with inlining off the template's inline destructor is called, not expanded.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x005d6b1f
fn_005d6b1f_object::~fn_005d6b1f_object()
{
	if( m_flag )
	{
		tInterlockedType< WONAPI::WONStatus >* value = m_value;
		if( value )
		{
			// MATCH-ONLY: a direct call, then the delete; `delete` would go through the vtable.
			value->tInterlockedType< WONAPI::WONStatus >::~tInterlockedType();
			operator delete( value );
		}
	}
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x005d6b60
fn_005d6b60_tree::iterator fn_005d6b60_tree::fn_005d6b60(iterator first, iterator last)
{
	if (m_size == 0 || first.m_node != m_head->left || last.m_node != m_head)
	{
		while (first != last)
			fn_005d6c06(first++);
		return first;
	}
	else
	{
		fn_005d6e66(m_head->parent);
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return begin();
	}
}

// FUNCTION: STARFLEETOP 0x005d6e66
void fn_005d6b60_tree::fn_005d6e66(fn_005d6b60_node* n)
{
	for (fn_005d6b60_node* p = n; p != m_nil; n = p)
	{
		fn_005d6e66(p->right);
		p = p->left;
		operator delete(n);
	}
}

// FUNCTION: STARFLEETOP 0x005d6ef4
void tEntity::vfunction22(unsigned aIndex, void *aRecord)
{
}

// HYPOTHESIS: a string class laid out as the library's basic_string (pointer at +4, length at +8),
// with its own empty string; its compare(const string&), which calls the four-argument compare.
extern const char g_007b1d14;

class fn_005d6fea_String
{
public:
	const char* c_str() const { return m_ptr == 0 ? &g_007b1d14 : m_ptr; }
	unsigned int size() const { return m_len; }
	int fn_005d700c(unsigned int pos, unsigned int n, const char* s, unsigned int count) const;
	int fn_005d6fea(const fn_005d6fea_String& other) const;
	char m_00[4];
	const char* m_ptr;
	unsigned int m_len;
};

// FUNCTION: STARFLEETOP 0x005d6fea
int fn_005d6fea_String::fn_005d6fea(const fn_005d6fea_String& other) const
{
	return fn_005d700c(0, m_len, other.c_str(), other.size());
}
