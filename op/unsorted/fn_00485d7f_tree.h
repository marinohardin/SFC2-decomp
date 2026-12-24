//	fn_00485d7f_tree.h: the tree whose range erase is 0x00485d7f.

#ifndef fn_00485d7f_tree_h
#define fn_00485d7f_tree_h 1

#include <map>
#include <string>

#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_00486000_value.h"
#include "unsorted/fn_004859f4_tree.h"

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
	void fn_00556fd0(fn_004859f4_node* x);
	void fn_00558526(fn_004859f4_node* x);
	// HYPOTHESIS: the tree's assignment (0x005f6a7b) and its copy of another tree (0x00558f64).
	fn_00485d7f_tree& operator=(const fn_00485d7f_tree& other);
	void fn_00558f64(const fn_00485d7f_tree& other);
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
template<> inline std::_Tree<std::string, std::pair<const std::string, float>, std::map<std::string, float>::_Kfn, std::less<std::string>, std::allocator<float> >::~_Tree()
{
	fn_00485d7f_tree* tree = (fn_00485d7f_tree*)this;
	tree->fn_00485d7f( tree->begin(), fn_00485d7f_tree::iterator(tree->m_head) );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

#endif
