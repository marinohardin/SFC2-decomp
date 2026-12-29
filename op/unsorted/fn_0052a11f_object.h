//	fn_0052a11f_object.h: the two trees 0x0052a11f copies, shared with the unit of 0x00529f6c.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0052a11f_object_h
#define fn_0052a11f_object_h 1

#include <functional>
#include <memory>
#ifdef FN_0052A11F_OBJECT_DESTRUCTOR
#include "unsorted/tObject_00529e0f.h"
#endif

// HYPOTHESIS: a tree's copy of a subtree (the library's _Copy) for an 8-byte value; the tree's
// types are not known. The nil node is at +0x8.
struct fn_0052a966_value
{
	int	first;
	int	second;
};

struct fn_0052a966_node
{
	fn_0052a966_node*	left;
	fn_0052a966_node*	parent;
	fn_0052a966_node*	right;
	fn_0052a966_value	value;
	char	color;
	char	isnil;
};

class fn_0052a966_tree
{
public:
	fn_0052a966_node* fn_0052a966( fn_0052a966_node* root, fn_0052a966_node* parent );
	void fn_0052a5e8( const fn_0052a966_tree& other );
	// MATCH-ONLY: the library's inline _Min, _Max and head-node accessors, inlined into the copy.
	static fn_0052a966_node* _Min( fn_0052a966_node* p ) { while( !p->left->isnil ) p = p->left; return p; }
	static fn_0052a966_node* _Max( fn_0052a966_node* p ) { while( !p->right->isnil ) p = p->right; return p; }
	fn_0052a966_node*& _Root() const { return m_head->parent; }
	fn_0052a966_node*& _Lmost() const { return m_head->left; }
	fn_0052a966_node*& _Rmost() const { return m_head->right; }

	char	m_00[4];
	fn_0052a966_node*	m_head;
	fn_0052a966_node*	m_nil;
	char	m_0c[4];
	int	m_size;
};

// HYPOTHESIS: the library's tree _Copy of a subtree; the tree and the value's members are not
// known, only the node's size and the offsets of the value, the colour and the nil flag.
struct fn_0052aa1a_Node
{
	fn_0052aa1a_Node* m00_left;
	fn_0052aa1a_Node* m04_parent;
	fn_0052aa1a_Node* m08_right;
	char m0c_value[0x14];
	char m20_color;
	char m21_isnil;
};

class fn_0052aa1a_Tree
{
public:
	fn_0052aa1a_Node* fn_0052aa1a(fn_0052aa1a_Node* x, fn_0052aa1a_Node* parent);

	char m00_pad[0x8];
	fn_0052aa1a_Node* m08_head;
};

// HYPOTHESIS: the tree whose copy of another's nodes calls 0x0052aa1a; laid out as 0x0052a5e8's.
class fn_0052a6be_tree
{
public:
	void fn_0052a6be( const fn_0052a6be_tree& other );
	// MATCH-ONLY: the library's inline _Min, _Max and head-node accessors, inlined into the copy.
	static fn_0052aa1a_Node* _Min( fn_0052aa1a_Node* p ) { while( !p->m00_left->m21_isnil ) p = p->m00_left; return p; }
	static fn_0052aa1a_Node* _Max( fn_0052aa1a_Node* p ) { while( !p->m08_right->m21_isnil ) p = p->m08_right; return p; }
	fn_0052aa1a_Node*& _Root() const { return m_head->m04_parent; }
	fn_0052aa1a_Node*& _Lmost() const { return m_head->m00_left; }
	fn_0052aa1a_Node*& _Rmost() const { return m_head->m08_right; }

	char	m_00[4];
	fn_0052aa1a_Node*	m_head;
	fn_0052aa1a_Node*	m_nil;
	char	m_0c[4];
	int	m_size;
};

#include "unsorted/fn_00424ea9_map.h"
#include "unsorted/fn_005fb14e_tree.h"

// MATCH-ONLY: opens the string map's protected _Init (0x0055fd14) to the copy below.
struct fn_0052a11f_access : fn_0055dd78_tree
{
	void fn_Init() { _Init(); }
};

// HYPOTHESIS: two trees one after the other, as tObject_00529e0f's two sets; the library's copy
// constructors written out, since their callees are claimed under other classes.
struct fn_0052a11f_first
{
	fn_0052a11f_first( const fn_0052a11f_first& other )
		: fAllocator( other.fAllocator ), fCompare( other.fCompare ), fMulti( other.fMulti )
	{
		((fn_0042511e_tree*)this)->fn_0042511e();
		((fn_0052a966_tree*)this)->fn_0052a5e8( *(const fn_0052a966_tree*)&other );
	}
#ifndef FN_0052A11F_OBJECT_DESTRUCTOR
	~fn_0052a11f_first() { ((fn_00424ea9_map*)this)->fn_00424ea9(); }
#endif

	std::allocator<int>	fAllocator;
	std::less<int>	fCompare;
	char	fPad[0xa];
	bool	fMulti;
	int	fSize;
};

struct fn_0052a11f_second
{
	fn_0052a11f_second( const fn_0052a11f_second& other )
		: fAllocator( other.fAllocator ), fCompare( other.fCompare ), fMulti( other.fMulti )
	{
		((fn_0052a11f_access*)this)->fn_Init();
		((fn_0052a6be_tree*)this)->fn_0052a6be( *(const fn_0052a6be_tree*)&other );
	}

	std::allocator<int>	fAllocator;
	std::less<int>	fCompare;
	char	fPad[0xa];
	bool	fMulti;
	int	fSize;
};

class fn_0052a11f_object
{
public:
	fn_0052a11f_object( const fn_0052a11f_object& other );
	// MATCH-ONLY: 0x005320b3 destroys its by-value argument with 0x00529e0f, claimed as
	// tObject_00529e0f's. Only that unit sets the switch; both trees are then destroyed here.
#ifdef FN_0052A11F_OBJECT_DESTRUCTOR
	~fn_0052a11f_object() { ((tObject_00529e0f*)this)->~tObject_00529e0f(); }
#endif

	fn_0052a11f_first	m_00;
	fn_0052a11f_second	m_14;
};

#endif // fn_0052a11f_object_h
