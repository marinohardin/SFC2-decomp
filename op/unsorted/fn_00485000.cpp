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
#include <string>
#include <utility>

#include "unsorted/fn_00486000_value.h"
#include "unsorted/tHexPoint.h"

#include "Common/Thread/SingleAccessWrapper.h"

// The game's out-of-line copies of the SDK's Delete, for a wrapped std::map<std::string, double> and
// std::map<std::string, float> (their _Tree destructors are 0x004859bc and 0x00485d47).
// MATCH-ONLY: written as specializations so the bodies sit in this unit; with inline expansion off,
// the map's destructor is called, as the original calls it. Depth 1 expands delete itself but not
// the destructor under it.
#pragma inline_depth(1)
// FUNCTION: STARFLEETOP 0x004858f3
template<> void tSingleAccessWrapper<std::map<std::string, double> >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer )
	{
		delete fpPointer;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

// FUNCTION: STARFLEETOP 0x00485924
template<> void tSingleAccessWrapper<std::map<std::string, float> >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer )
	{
		delete fpPointer;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}
#pragma inline_depth()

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

// The game's out-of-line copy of the library's tree destructor for std::map<std::string, double>.
// MATCH-ONLY: the range erase is called by the name of its stand-in class above.
// FUNCTION: STARFLEETOP 0x004859bc
template<> std::_Tree<std::string, std::pair<const std::string, double>, std::map<std::string, double>::_Kfn, std::less<std::string>, std::allocator<double> >::~_Tree()
{
	fn_004859f4_tree* tree = (fn_004859f4_tree*)this;
	tree->fn_004859f4( tree->begin(), fn_004859f4_tree::iterator(tree->m_head) );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line.
typedef std::map<std::string, double>::_Imp fn_004859bc_type;
#pragma inline_depth(0)
void fn_004859bc_use( fn_004859bc_type* tree )
{
	tree->fn_004859bc_type::~fn_004859bc_type();
}
#pragma inline_depth()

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

// The game's out-of-line copy of the library's tree destructor for std::map<std::string, float>.
// MATCH-ONLY: the range erase is called by the name of its stand-in class above.
// FUNCTION: STARFLEETOP 0x00485d47
template<> std::_Tree<std::string, std::pair<const std::string, float>, std::map<std::string, float>::_Kfn, std::less<std::string>, std::allocator<float> >::~_Tree()
{
	fn_00485d7f_tree* tree = (fn_00485d7f_tree*)this;
	tree->fn_00485d7f( tree->begin(), fn_00485d7f_tree::iterator(tree->m_head) );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line.
typedef std::map<std::string, float>::_Imp fn_00485d47_type;
#pragma inline_depth(0)
void fn_00485d47_use( fn_00485d47_type* tree )
{
	tree->fn_00485d47_type::~fn_00485d47_type();
}
#pragma inline_depth()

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
