//	fn_00678ea0_tree.h: the tree whose range erase is STARFLEETOP 0x00678ea0, shared by the
//	control assets' destructors.

#ifndef fn_00678ea0_tree_h
#define fn_00678ea0_tree_h 1

#include <windows.h>

#include "Tiger/tstring.h"
#include "unsorted/twIORequest.h"
#include <map>

// HYPOTHESIS: the library's red-black tree of a map keyed by tString, the tree inside
// field_60 that ~tControlAsset clears through 0x00678ea0. The SDK libraries name this shape
// std::map< tString, int, less_ss >; its pair destructor (0x006358d0), _Inc (0x00684840) and
// single erase (0x00684120) are folded with the other maps of the same shape. The mapped
// type is not known. Written out because the toolchain's xtree keeps a static nil node,
// where the original's library kept one per instance at +0x8 and the size at +0x10.
// HYPOTHESIS: its _Construct (0x0067c4d0) is not that of the pair with an int (0x00627f00): a stand-in.
struct fn_0067c4d0_value { tString first; int second; };
namespace std {
template<> inline void _Construct( std::pair< const tString, int >* _P, const std::pair< const tString, int >& _V );	// 0x00627f00
template<> void _Construct( fn_0067c4d0_value* _P, const fn_0067c4d0_value& _V ); }	// 0x0067c4d0

// The map of request queues, whose names the folded _Inc and single erase have.
typedef std::map<twQueueName, twIORequestQueue *>::_Imp fn_00684120_tree;
template<> void fn_00684120_tree::iterator::_Inc();
template<> fn_00684120_tree::iterator fn_00684120_tree::erase( iterator _P );

// The map the SDK's names give this shape; its _Buynode (0x006373b0) is out of line in the exe.
typedef std::map< tString, int, less_ss >::_Imp fn_006373b0_tree;

// MATCH-ONLY: the library tree's _Init, with the node's members written directly. The two steps
// put _Buynode past VC6's inline depth in 0x006980b0, so that it stays a call, as in the original;
// _P and _L stand for the library's _Left( _Nil ), which would be a call there too.
struct fn_006373b0_access : public fn_006373b0_tree
{
	void fn_Init() { fn_Init_nodes(); }
	void fn_Init_nodes()
	{
		_Nil = _Buynode( 0, _Black );
		_Nil->_Isnil = true;
		_Nodeptr _P = _Nil;
		_Nodeptr& _L = _P->_Left;
		_L = 0;
		_Nil->_Right = 0;
		_Head = _Buynode( _Nil, _Red );
		_Head->_Left = _Head, _Head->_Right = _Head;
		_Size = 0;
	}
};

struct fn_00678ea0_tree
{
	typedef std::pair< const tString, int > value_type;

	struct node
	{
		node*	left;
		node*	parent;
		node*	right;
		value_type	value;
		char	color;
		char	isnil;
	};

	class iterator
	{
	public:
		iterator( node* n ) : m_node( n ) {}
		// MATCH-ONLY: the folded _Inc, by the library map's name.
		void fn_00684840() { ( (fn_00684120_tree::iterator*)this )->_Inc(); }
		iterator operator++( int ) { iterator tmp = *this; fn_00684840(); return tmp; }
		bool operator!=( const iterator& other ) const { return m_node != other.m_node; }
		node* m_node;
	};

	// The library's inline constructor and _Init, with a nil node per tree.
	fn_00678ea0_tree( const std::less< tString >& less, bool multi, const std::allocator< int >& al )
		: m_allocator( al ), m_less( less ), m_multi( multi )
	{
		_Init();
	}
	static node*& _Left( node* p ) { return p->left; }
	static node*& _Right( node* p ) { return p->right; }
	static char& _Isnil( node* p ) { return p->isnil; }
	node*& _Lmost() { return _Left( m_head ); }
	node*& _Rmost() { return _Right( m_head ); }
	iterator begin() { return iterator( _Lmost() ); }
	iterator end() { return iterator( m_head ); }
#ifdef fn_00678ea0_tree_calls_buynode	// MATCH-ONLY: seen by tTextEditAsset's unit alone (0x006980b0)
	void _Init() { ( (fn_006373b0_access*)this )->fn_Init(); }
#else
	void _Init()
	{
		m_nil = _Buynode( 0, 1 );
		_Isnil( m_nil ) = 1;
		_Left( m_nil ) = 0;
		_Right( m_nil ) = 0;
		m_head = _Buynode( m_nil, 0 );
		_Lmost() = m_head;
		_Rmost() = m_head;
		m_size = 0;
	}
#endif

	iterator erase( iterator first, iterator last );
	// MATCH-ONLY: the folded single erase, by the library map's name.
	void erase( iterator where ) { ( (fn_00684120_tree*)this )->erase( (const fn_00684120_tree::iterator&)where ); }
	void fn_00679210( const fn_00678ea0_tree& x );
	// MATCH-ONLY: the library's inline _Buynode, _Copy, _Min and _Max; the out-of-line copy of
	// _Copy is 0x00679310.
	node* _Buynode( node* parent, char color )
	{
		node* n = (node*)operator new( sizeof( node ) );
		n->parent = parent;
		n->color = color;
		n->isnil = 0;
		return n;
	}
	node* fn_00679310( node* root, node* where );
	static node* _Min( node* p )
	{
		while( !p->left->isnil )
			p = p->left;
		return p;
	}
	static node* _Max( node* p )
	{
		while( !p->right->isnil )
			p = p->right;
		return p;
	}
	// The library's inline _Destval and _Erase (c_00678500_inline.h); the out-of-line copy of _Erase
	// is 0x00678aa0.
	void fn_destroy( value_type* p );
	void fn_00678aa0( node* root );

	std::allocator< int >	m_allocator;
	std::less< tString >	m_less;
	node*	m_head;
	node*	m_nil;
	bool	m_multi;
	unsigned int	m_size;
};

#endif	// fn_00678ea0_tree_h
