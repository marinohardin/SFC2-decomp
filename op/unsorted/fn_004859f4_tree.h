//	fn_004859f4_tree.h: the trees of std::map<std::string, double> and std::map<std::string, float>,
//	whose destructors call range erases that other trees share.
// Evidence:  shape (original file unknown)

#ifndef fn_004859f4_tree_h
#define fn_004859f4_tree_h 1

#include <map>
#include <string>

// HYPOTHESIS: a reduced declaration of the tree's node: the three links.
struct fn_004859f4_node
{
	fn_004859f4_node* left;
	fn_004859f4_node* parent;
	fn_004859f4_node* right;
};

// HYPOTHESIS: the range erase of the tree of std::map<std::pair<int, int>, tHexPoint>; 0x00485cd3 erases a subtree and 0x00485a68 one node.
class fn_004859f4_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_004859f4_node* n) : m_node(n) {}
		iterator operator++(int);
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

// HYPOTHESIS: the range erase of the tree of std::map<nDatabase::tID, fn_00486000_value>;
// 0x00485df3 erases one node.
class fn_00485d7f_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_004859f4_node* n) : m_node(n) {}
		iterator operator++(int);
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

// The game's out-of-line copy of the library's tree destructor for std::map<std::string, double>.
// MATCH-ONLY: the range erase is called by the name of its stand-in class above.
// FUNCTION: STARFLEETOP 0x004859bc
template<> inline std::_Tree<std::string, std::pair<const std::string, double>, std::map<std::string, double>::_Kfn, std::less<std::string>, std::allocator<double> >::~_Tree()
{
	fn_004859f4_tree* tree = (fn_004859f4_tree*)this;
	tree->fn_004859f4( tree->begin(), fn_004859f4_tree::iterator(tree->m_head) );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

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

#endif	// fn_004859f4_tree_h
