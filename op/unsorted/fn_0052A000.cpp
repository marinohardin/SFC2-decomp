// Unit:      unsorted/fn_0052A000.cpp
// Functions: 0x0052a11f to 0x0052af73, 35 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <set>
#include <vector>
#include <string>

#include "unsorted/tChatChannel.h"

#include "unsorted/fn_0052a2a7_owner.h"
// The declaration that stood here is in that header; the blank lines keep this unit's
// line numbers.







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
	~fn_0052a11f_first() { ((fn_00424ea9_map*)this)->fn_00424ea9(); }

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

	fn_0052a11f_first	m_00;
	fn_0052a11f_second	m_14;
};

// FUNCTION: STARFLEETOP 0x0052a11f
fn_0052a11f_object::fn_0052a11f_object( const fn_0052a11f_object& other )
	: m_00( other.m_00 ), m_14( other.m_14 )
{
}

// FUNCTION: STARFLEETOP 0x0052a2a7
int fn_0052a2a7_owner::fn_0052a2a7()
{
	return m_128;
}

#include "unsorted/fn_0052a2ae_owner.h"
// The declaration that stood here is in that header; the blank lines keep this unit's
// line numbers.







// FUNCTION: STARFLEETOP 0x0052a2ae
int fn_0052a2ae_owner::fn_0052a2ae()
{
	return m_12c;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052a2b5_owner
{
public:
	int body_0052a2b5(int a1);

	char	pad00[0xd8];
	int	m_d8[1];
	char	paddc[0x128 - 0xdc];
	int	m_128;
};

inline int fn_0052a2b5_owner::body_0052a2b5(int a1)
{
	return a1 >= m_128 ? m_d8[0] : m_d8[a1];
}

#include "unsorted/C_0060e11e.h"

// FUNCTION: STARFLEETOP 0x0052a2b5
C_0052a2b5 *C_0060e11e::fn_0052a2b5(int team)
{
	return (C_0052a2b5 *)((fn_0052a2b5_owner *)this)->body_0052a2b5(team);
}

#include "unsorted/fn_0052a2d3_elem.h"
#include "unsorted/fn_00424ea9_map.h"






template<> std::_Tree<fn_0052a2d3_elem, fn_0052a2d3_elem, std::set<fn_0052a2d3_elem>::_Kfn, std::less<fn_0052a2d3_elem>, std::allocator<fn_0052a2d3_elem> >::iterator std::_Tree<fn_0052a2d3_elem, fn_0052a2d3_elem, std::set<fn_0052a2d3_elem>::_Kfn, std::less<fn_0052a2d3_elem>, std::allocator<fn_0052a2d3_elem> >::erase( iterator _F, iterator _L );

// FUNCTION: STARFLEETOP 0x0052a2d3
template<> std::_Tree<fn_0052a2d3_elem, fn_0052a2d3_elem, std::set<fn_0052a2d3_elem>::_Kfn, std::less<fn_0052a2d3_elem>, std::allocator<fn_0052a2d3_elem> >::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

#include "unsorted/fn_0052a30b_elem.h"







template<> std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::iterator std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::erase( iterator _F, iterator _L );

// FUNCTION: STARFLEETOP 0x0052a30b
template<> std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

// HYPOTHESIS: the element type is not known; a stand-in of 0x2c bytes with an out-of-line destructor (0x0052ad19) stands for it.
// Its destructor destroys a string at +0x18 and, through 0x005bd3db (which steps by 0x2c, as
// tChatChannel's vector does), a vector at +0x08; the other bytes are not known.
class fn_0052a343_elem
{
public:
	fn_0052a343_elem( const fn_0052a343_elem & other );
	// HYPOTHESIS: declared throw(); the original's destructor has no unwind frame.
	~fn_0052a343_elem() throw();
	fn_0052a343_elem & operator=( const fn_0052a343_elem & other );
	bool operator<( const fn_0052a343_elem & other ) const;
	bool operator==( const fn_0052a343_elem & other ) const;

	char	pad00[0x8];
	std::vector< tChatChannel >	m_08;
	std::string	m_18;
	char	pad28[0x2c - 0x28];
};

// FUNCTION: STARFLEETOP 0x0052a343
template<> std::vector<fn_0052a343_elem>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// FUNCTION: STARFLEETOP 0x0052a376
template<> std::vector<fn_0052a343_elem> & std::vector<fn_0052a343_elem>::operator=( const std::vector<fn_0052a343_elem> & _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = copy( _X.begin(), _X.end(), _First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const_iterator _S = _X.begin() + size();
		copy( _X.begin(), _S, _First );
		_Ucopy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void *)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

template class std::vector<fn_0052a343_elem>;	// MATCH-ONLY: makes VC6 emit the destructor above out of line


int fn_0052ab64(int, int, int);

// HYPOTHESIS: the 0xc-byte element 0x0052a93d's vector holds; its members are not known.
struct fn_0052a93d_elem
{
	int	field_00[3];
};

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052a550_owner
{
public:
	int fn_0052a550(int a1, int a2);
	int fn_0052a93d(int, int);
	int fn_0052a720(int, int, int);
	// MATCH-ONLY: the library vector's inline end(), which loads the end before the push.
	int end() const { return m_8; }

	char	pad00[0x4];
	int	m_4;
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0052a550
int fn_0052a550_owner::fn_0052a550(int a1, int a2)
{
	fn_0052a93d(m_4, m_8);
	return fn_0052a720(m_4, a1, a2);
}

template<> void std::_Tree<fn_0052a2d3_elem, fn_0052a2d3_elem, std::set<fn_0052a2d3_elem>::_Kfn, std::less<fn_0052a2d3_elem>, std::allocator<fn_0052a2d3_elem> >::_Erase( _Nodeptr _X );

// The game's out-of-line copy of the library's tree range erase; 0x0052a9ea is that tree's _Erase.
// It is defined and claimed in unsorted/fn_0052a2d3_elem.h.

















// HYPOTHESIS: the copy of another tree's nodes, as 0x0053a981.
// FUNCTION: STARFLEETOP 0x0052a5e8
void fn_0052a966_tree::fn_0052a5e8( const fn_0052a966_tree& other )
{
	_Root() = fn_0052a966( other._Root(), m_head );
	m_size = other.m_size;
	if( _Root() != m_nil )
	{
		_Lmost() = _Min( _Root() );
		_Rmost() = _Max( _Root() );
	}
	else
	{
		_Lmost() = m_head, _Rmost() = m_head;
	}
}



// The game's out-of-line copy of the library's tree range erase; 0x0052aa9b is that tree's _Erase.
// FUNCTION: STARFLEETOP 0x0052a64a
template<> std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::iterator std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Erase( _Root() );
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

template class std::set<fn_0052a30b_elem>;	// MATCH-ONLY: makes VC6 emit the destructor above out of line

template class std::set<fn_0052a2d3_elem>;	// MATCH-ONLY: makes VC6 emit the destructor above out of line

// HYPOTHESIS: the copy of another tree's nodes, as 0x0053a981.
// FUNCTION: STARFLEETOP 0x0052a6be
void fn_0052a6be_tree::fn_0052a6be( const fn_0052a6be_tree& other )
{
	_Root() = ((fn_0052aa1a_Tree*)this)->fn_0052aa1a( other._Root(), m_head );
	m_size = other.m_size;
	if( _Root() != m_nil )
	{
		_Lmost() = _Min( _Root() );
		_Rmost() = _Max( _Root() );
	}
	else
	{
		_Lmost() = m_head, _Rmost() = m_head;
	}
}

// HYPOTHESIS: the library vector's range erase for a plain element: the tail is copied down
// (0x0052ab64) and the empty destroy loop leaves the old end behind.
// FUNCTION: STARFLEETOP 0x0052a93d
int fn_0052a550_owner::fn_0052a93d(int a1, int a2)
{
	fn_0052a93d_elem* s = (fn_0052a93d_elem*)fn_0052ab64(a2, end(), a1);
	fn_0052a93d_elem* last = (fn_0052a93d_elem*)m_8;
	for (fn_0052a93d_elem* f = s; f != last; ++f)
		;
	m_8 = (int)s;
	return a1;
}

// FUNCTION: STARFLEETOP 0x0052a966
fn_0052a966_node* fn_0052a966_tree::fn_0052a966( fn_0052a966_node* root, fn_0052a966_node* parent )
{
	fn_0052a966_node* result = m_nil;
	if( !root->isnil )
	{
		char color = root->color;
		fn_0052a966_node* y = (fn_0052a966_node*)operator new( sizeof( fn_0052a966_node ) );
		y->isnil = 0;
		y->parent = parent;
		y->color = color;
		new( (void*)&y->value ) fn_0052a966_value( root->value );
		y->left = m_nil;
		y->right = m_nil;
		if( result == m_nil )
			result = y;
		y->left = fn_0052a966( root->left, y );
		y->right = fn_0052a966( root->right, y );
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x0052a9ea
template<> void std::_Tree<fn_0052a2d3_elem, fn_0052a2d3_elem, std::set<fn_0052a2d3_elem>::_Kfn, std::less<fn_0052a2d3_elem>, std::allocator<fn_0052a2d3_elem> >::_Erase( _Nodeptr _X )
{
	for( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		::operator delete( _X );
	}
}

struct fn_0052ace1_elem;
void fn_0052abbf(fn_0052ace1_elem* _P, const fn_0052ace1_elem& _V);

// FUNCTION: STARFLEETOP 0x0052aa1a
fn_0052aa1a_Node* fn_0052aa1a_Tree::fn_0052aa1a(fn_0052aa1a_Node* x, fn_0052aa1a_Node* parent)
{
	fn_0052aa1a_Node* root = m08_head;
	if (!x->m21_isnil)
	{
		char color = x->m20_color;
		fn_0052aa1a_Node* y = (fn_0052aa1a_Node*)operator new(sizeof(fn_0052aa1a_Node));
		y->m04_parent = parent;
		y->m21_isnil = 0;
		y->m20_color = color;
		fn_0052abbf((fn_0052ace1_elem*)&y->m0c_value, *(const fn_0052ace1_elem*)&x->m0c_value);
		y->m00_left = m08_head;
		y->m08_right = m08_head;
		if (root == m08_head)
			root = y;
		y->m00_left = fn_0052aa1a(x->m00_left, y);
		y->m08_right = fn_0052aa1a(x->m08_right, y);
	}
	return root;
}













































// HYPOTHESIS: owning class unknown; an in-order iterator over a red-black tree node.
struct fn_0052aad3_Node
{
	fn_0052aad3_Node*	left;
	fn_0052aad3_Node*	parent;
	fn_0052aad3_Node*	right;
	char	pad0c[0x21 - 0x0c];
	char	isnil;
};

class fn_0052aad3_Iterator
{
public:
	fn_0052aad3_Node*	ptr;
	void fn_0052aad3();
};

// FUNCTION: STARFLEETOP 0x0052aad3
void fn_0052aad3_Iterator::fn_0052aad3()
{
	if (!ptr->right->isnil) {
		fn_0052aad3_Node* r = ptr->right;
		while (!r->left->isnil)
			r = r->left;
		ptr = r;
	} else {
		fn_0052aad3_Node* node;
		while (ptr == (node = ptr->parent)->right)
			ptr = node;
		if (ptr->right != node)
			ptr = node;
	}
}

#include "unsorted/fn_00533b23_elem.h"

// HYPOTHESIS: the library's copy of a range, for the element of 0x00533b23.
// FUNCTION: STARFLEETOP 0x0052ab05
fn_00533b23_elem* fn_0052ab05(fn_00533b23_elem* _F, fn_00533b23_elem* _L, fn_00533b23_elem* _X)
{
	for (; _F != _L; ++_X, ++_F)
		_X->fn_00533b3c(*_F);
	return _X;
}

// HYPOTHESIS: the library's _Construct for that element.
namespace std {
// FUNCTION: STARFLEETOP 0x0052ab92
void _Construct(fn_0052a343_elem* _P, const fn_0052a343_elem& _V)
{
	new ((void*)_P) fn_0052a343_elem(_V);
}
}

// HYPOTHESIS: the library's _Construct for an element whose copy constructor is at 0x0052ace1.
struct fn_0052ace1_elem
{
	fn_0052ace1_elem(const fn_0052ace1_elem&);
};

// FUNCTION: STARFLEETOP 0x0052abbf
void fn_0052abbf(fn_0052ace1_elem* _P, const fn_0052ace1_elem& _V)
{
	new ((void*)_P) fn_0052ace1_elem(_V);
}

// HYPOTHESIS: the same for an element whose copy constructor is at 0x00533b23.
#include "unsorted/fn_00533b23_elem.h"




// FUNCTION: STARFLEETOP 0x0052abec
void fn_0052abec(fn_00533b23_elem* _P, const fn_00533b23_elem& _V)
{
	new ((void*)_P) fn_00533b23_elem(_V);
}

// FUNCTION: STARFLEETOP 0x0052ad19
fn_0052a343_elem::~fn_0052a343_elem() throw()
{
}

#include "unsorted/fn_0052afe4_Object.h"

// HYPOTHESIS: the element of the vector below; 0x2c bytes, with a virtual destructor, assigned by
// 0x0052afe4 and copy-constructed by 0x0052af73. Its name is not known.
struct fn_0052ad9b_elem
{
	virtual ~fn_0052ad9b_elem();
	// MATCH-ONLY: the assignment, called as the claim of its body declares it.
	fn_0052ad9b_elem& operator=( const fn_0052ad9b_elem& other )
	{
		((fn_0052afe4_Object*)this)->operator=( *(const fn_0052afe4_Object*)&other );
		return *this;
	}
	char pad04[0x28];
};

void fn_0052af73( fn_0052ad9b_elem* _P, const fn_0052ad9b_elem& _V );

namespace std
{
template<> inline void _Construct( fn_0052ad9b_elem* _P, const fn_0052ad9b_elem& _V )
{
	fn_0052af73( _P, _V );
}
}

// HYPOTHESIS: the library's vector copy constructor for that element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0052ad30
template<> std::vector< fn_0052ad9b_elem >::vector( const std::vector< fn_0052ad9b_elem >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void*)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_0052ad30_use( void* p, const std::vector< fn_0052ad9b_elem >& other )
{
	new ( p ) std::vector< fn_0052ad9b_elem >( other );
}

// HYPOTHESIS: the STL vector's assignment for that element, written out as a specialization.
// FUNCTION: STARFLEETOP 0x0052ad9b
template<> std::vector< fn_0052ad9b_elem >& std::vector< fn_0052ad9b_elem >::operator=( const std::vector< fn_0052ad9b_elem >& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = std::copy( _X.begin(), _X.end(), _First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const_iterator _S = _X.begin() + size();
		std::copy( _X.begin(), _S, _First );
		_Ucopy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_0052ad9b_use( std::vector< fn_0052ad9b_elem >& v, const std::vector< fn_0052ad9b_elem >& other )
{
	v = other;
}
