// Unit:      unsorted/fn_00485000.cpp
// Functions: 0x0048565e to 0x00485df3, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the type of this global is unknown.
extern char g_00915668;

// HYPOTHESIS: the owner is unknown; the function answers the address of the global g_00915668.
// FUNCTION: STARFLEETOP 0x004857c2
char *fn_004857c2()
{
	return &g_00915668;
}

// HYPOTHESIS: a locked value; no name for the class is recovered. tState_SupplyDock holds two
// members with a tOptex at +0x4.
class fn_0048589c_Lock
{
public:
	fn_0048589c_Lock();

	// HYPOTHESIS: the member's type and meaning are not recovered.
	long m00;
	tOptex m04;
};

// FUNCTION: STARFLEETOP 0x0048589c
fn_0048589c_Lock::fn_0048589c_Lock()
	: m00( 0 ), m04( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
{
}

#include <map>
#include <utility>

#include "unsorted/fn_00486000_value.h"
#include "unsorted/tHexPoint.h"

// The increment of the tree of std::map<std::pair<int, int>, tHexPoint> (0x00485d0b).
typedef std::map<std::pair<int, int>, tHexPoint>::_Imp fn_00485d0b_tree;
template<> void fn_00485d0b_tree::iterator::_Inc();

// HYPOTHESIS: a reduced declaration of the tree's node: the three links.
struct fn_004859f4_node
{
	fn_004859f4_node* left;
	fn_004859f4_node* parent;
	fn_004859f4_node* right;
};

// HYPOTHESIS: the range erase of that tree; 0x00485cd3 erases a subtree and 0x00485a68 one node.
class fn_004859f4_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_004859f4_node* n) : m_node(n) {}
		iterator operator++(int)
			{iterator tmp = *this; ((fn_00485d0b_tree::iterator*)this)->_Inc(); return tmp; }
		bool operator!=(const iterator& other) const { return m_node != other.m_node; }
		fn_004859f4_node* m_node;
	};

	iterator fn_004859f4(iterator first, iterator last);
	iterator fn_00485a68(iterator where);
	void fn_00485cd3(fn_004859f4_node* n);
	iterator begin() { return iterator(m_head->left); }

	char m_00[4];
	fn_004859f4_node* m_head;
	fn_004859f4_node* m_nil;
	char m_0c[4];
	long m_size;
};

// FUNCTION: STARFLEETOP 0x004859f4
fn_004859f4_tree::iterator fn_004859f4_tree::fn_004859f4(iterator first, iterator last)
{
	if (m_size == 0 || first.m_node != m_head->left || last.m_node != m_head)
	{
		while (first != last)
			fn_00485a68(first++);
		return first;
	}
	else
	{
		fn_00485cd3(m_head->parent);
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return begin();
	}
}

// The tree of unsorted/fn_00486000.cpp's map: its _Erase and increment are that unit's.
typedef std::map<nDatabase::tID, fn_00486000_value>::_Imp fn_0048605e_tree;
template<> void fn_0048605e_tree::_Erase( _Nodeptr _X );
template<> void fn_0048605e_tree::iterator::_Inc();

// MATCH-ONLY: opens the tree's protected _Erase to the range erase below.
struct fn_00485d7f_open : public fn_0048605e_tree
{
	void fn_Erase(void* n) { _Erase((_Nodeptr)n); }
};

// HYPOTHESIS: the range erase of the tree of std::map<nDatabase::tID, fn_00486000_value>;
// 0x00485df3 erases one node.
class fn_00485d7f_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_004859f4_node* n) : m_node(n) {}
		iterator operator++(int)
			{iterator tmp = *this; ((fn_0048605e_tree::iterator*)this)->_Inc(); return tmp; }
		bool operator!=(const iterator& other) const { return m_node != other.m_node; }
		fn_004859f4_node* m_node;
	};

	iterator fn_00485d7f(iterator first, iterator last);
	iterator fn_00485df3(iterator where);
	iterator begin() { return iterator(m_head->left); }

	char m_00[4];
	fn_004859f4_node* m_head;
	fn_004859f4_node* m_nil;
	char m_0c[4];
	long m_size;
};

// FUNCTION: STARFLEETOP 0x00485d7f
fn_00485d7f_tree::iterator fn_00485d7f_tree::fn_00485d7f(iterator first, iterator last)
{
	if (m_size == 0 || first.m_node != m_head->left || last.m_node != m_head)
	{
		while (first != last)
			fn_00485df3(first++);
		return first;
	}
	else
	{
		((fn_00485d7f_open*)this)->fn_Erase(m_head->parent);
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return begin();
	}
}
