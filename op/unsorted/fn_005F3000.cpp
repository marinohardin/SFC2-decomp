// Unit:      unsorted/fn_005F3000.cpp
// Functions: 0x005f34de to 0x005f3ea0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <set>

// HYPOTHESIS: the tree's value type is not known; a stand-in whose destructor is at 0x00485d3d
// stands for it. Its size and its order are not shown by this function.
class fn_00485d3d_value
{
public:
	~fn_00485d3d_value();
	bool operator<( const fn_00485d3d_value & other ) const { return m_0 < other.m_0; }

	int	m_0;
};

// MATCH-ONLY: the original's library's _Min and _Max, which stop at a node's nil flag (+0x21);
// the toolchain's compare with a static nil node instead. Left is at +0x0, right at +0x8.
template<class _Np> inline _Np fn_TreeMin( _Np _P )
{
	while ( !*( (char*)*(_Np*)_P + 0x21 ) )
		_P = *(_Np*)_P;
	return ( _P );
}

template<class _Np> inline _Np fn_TreeMax( _Np _P )
{
	while ( !*( (char*)*( (_Np*)_P + 2 ) + 0x21 ) )
		_P = *( (_Np*)_P + 2 );
	return ( _P );
}

#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_00556ae8_tree.h"

// HYPOTHESIS: a reduced declaration of a unique-key tree of database IDs: a node's links and
// key, and the tree's header, nil node and multi flag.
struct fn_005f3dfb_node
{
	fn_005f3dfb_node* left;
	fn_005f3dfb_node* parent;
	fn_005f3dfb_node* right;
	nDatabase::tID value;
};

struct fn_005f3dfb_iterator
{
	fn_005f3dfb_iterator() {}
	fn_005f3dfb_iterator(fn_005f3dfb_node* p) : node(p) {}
	void fn_0042dcfb();
	fn_005f3dfb_node* node;
};

struct fn_005f3dfb_result
{
	fn_005f3dfb_result(const fn_005f3dfb_iterator& a, bool b) : first(a), second(b) {}
	fn_005f3dfb_iterator first;
	bool second;
};

class fn_005f3dfb_tree
{
public:
	fn_005f3dfb_result fn_005f3dfb(const nDatabase::tID& value);
	fn_005f3dfb_iterator fn_005f4143(fn_005f3dfb_node* x, fn_005f3dfb_node* y, const nDatabase::tID& value);
	char m_00[4];
	fn_005f3dfb_node* m_head;
	fn_005f3dfb_node* m_nil;
	bool m_multi;
};

// HYPOTHESIS: a reduced declaration of a tree whose range erase is 0x005f3d32; its types are not
// known. 0x005f3c4f is its destructor, written as a member of the stand-in.
struct fn_005f3c4f_node
{
	fn_005f3c4f_node* left;
	fn_005f3c4f_node* parent;
	fn_005f3c4f_node* right;
};

class fn_005f3c4f_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_005f3c4f_node* n) : m_node(n) {}
		void fn_0052aad3();
		iterator operator++(int) { iterator tmp = *this; fn_0052aad3(); return tmp; }
		bool operator!=(const iterator& other) const { return m_node != other.m_node; }
		fn_005f3c4f_node* m_node;
	};

	iterator fn_005f3d32(iterator first, iterator last);
	void fn_005f3c4f();
	iterator fn_005f3ea0(iterator where);
	void fn_005f410b(fn_005f3c4f_node* root);

	char m_00[4];
	fn_005f3c4f_node* m_head;
	fn_005f3c4f_node* m_nil;
	char m_0c[4];
	long m_size;
};

// FUNCTION: STARFLEETOP 0x005f3bbb
fn_00556ae8_tree& fn_00556ae8_tree::operator=( const fn_00556ae8_tree& other )
{
	if( this != &other )
	{
		erase( iterator( m_head->left ), iterator( m_head ) );
		// HYPOTHESIS: the byte at +1 is the tree's comparison object.
		m_00[1] = other.m_00[1];
		fn_00556b5c( other );
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x005f3c4f
void fn_005f3c4f_tree::fn_005f3c4f()
{
	fn_005f3d32(iterator(m_head->left), iterator(m_head));
	::operator delete(m_head);
	m_head = 0, m_size = 0;
	::operator delete(m_nil);
	m_nil = 0;
}

// HYPOTHESIS: the library's tree range erase; 0x005f410b erases a subtree and 0x005f3ea0 one
// element.
// FUNCTION: STARFLEETOP 0x005f3d32
fn_005f3c4f_tree::iterator fn_005f3c4f_tree::fn_005f3d32(iterator first, iterator last)
{
	if (m_size == 0 || first != iterator(m_head->left) || last != iterator(m_head))
	{
		while (first != last)
			fn_005f3ea0(first++);
		return first;
	}
	fn_005f410b(m_head->parent);
	m_head->parent = m_nil, m_size = 0;
	m_head->left = m_head, m_head->right = m_head;
	return iterator(m_head->left);
}

// HYPOTHESIS: the tree's single-element insert, as 0x005c72c4, for a database ID key.
// FUNCTION: STARFLEETOP 0x005f3dfb
fn_005f3dfb_result fn_005f3dfb_tree::fn_005f3dfb(const nDatabase::tID& value)
{
	fn_005f3dfb_node* x = m_head->parent;
	fn_005f3dfb_node* y = m_head;
	bool comp = true;
	while (x != m_nil)
	{
		y = x;
		comp = value < x->value;
		x = comp ? x->left : x->right;
	}
	if (m_multi)
		return fn_005f3dfb_result(fn_005f4143(x, y, value), true);
	fn_005f3dfb_iterator j(y);
	if (!comp)
		;
	else if (j.node == m_head->left)
		return fn_005f3dfb_result(fn_005f4143(x, y, value), true);
	else
		j.fn_0042dcfb();
	if (j.node->value < value)
		return fn_005f3dfb_result(fn_005f4143(x, y, value), true);
	return fn_005f3dfb_result(j, false);
}

// The game's out-of-line copy of the library's single-element tree erase.
// HYPOTHESIS: the tree is a set of the stand-in above; 0x00556fd0 and 0x00558526 are the rotations,
// 0x0052aad3 the iterator's increment.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005f3ea0
template<> std::_Tree<fn_00485d3d_value, fn_00485d3d_value, std::set<fn_00485d3d_value>::_Kfn, std::less<fn_00485d3d_value>, std::allocator<fn_00485d3d_value> >::iterator std::_Tree<fn_00485d3d_value, fn_00485d3d_value, std::set<fn_00485d3d_value>::_Kfn, std::less<fn_00485d3d_value>, std::allocator<fn_00485d3d_value> >::erase( iterator _P )
{
	// MATCH-ONLY: the nil node is read from the object (+0x8) and a node's nil flag from +0x21,
	// where the original's library kept them; the toolchain's xtree has neither.
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == *(_Nodeptr*)( (char*)this + 8 ) )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == *(_Nodeptr*)( (char*)this + 8 ) )
		_X = _Left( _Y );
	else
		_Y = fn_TreeMin( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( *( (char*)_Y + 0x20 ), *( (char*)_Z + 0x20 ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == *(_Nodeptr*)( (char*)this + 8 ) )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = fn_TreeMin( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == *(_Nodeptr*)( (char*)this + 8 ) )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = fn_TreeMax( _X );
	}
	// MATCH-ONLY: the colour is a byte at +0x20 (red 0, black 1) and the size sits at +0x10 in the
	// original's library.
	if ( *( (char*)_Y + 0x20 ) == 1 )
	{
		for ( ; _X != _Root() && *( (char*)_X + 0x20 ) == 1; _X = _Parent( _X ) )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( *( (char*)_W + 0x20 ) == 0 )
				{
					*( (char*)_W + 0x20 ) = 1;
					*( (char*)_Parent( _X ) + 0x20 ) = 0;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( *( (char*)_Left( _W ) + 0x20 ) == 1 && *( (char*)_Right( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_W + 0x20 ) = 0;
					continue;
				}
				else if ( *( (char*)_Right( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_Left( _W ) + 0x20 ) = 1;
					*( (char*)_W + 0x20 ) = 0;
					_Rrotate( _W );
					_W = _Right( _Parent( _X ) );
				}
				*( (char*)_W + 0x20 ) = *( (char*)_Parent( _X ) + 0x20 );
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Right( _W ) + 0x20 ) = 1;
				_Lrotate( _Parent( _X ) );
				break;
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( *( (char*)_W + 0x20 ) == 0 )
				{
					*( (char*)_W + 0x20 ) = 1;
					*( (char*)_Parent( _X ) + 0x20 ) = 0;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( *( (char*)_Right( _W ) + 0x20 ) == 1 && *( (char*)_Left( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_W + 0x20 ) = 0;
					continue;
				}
				else if ( *( (char*)_Left( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_Right( _W ) + 0x20 ) = 1;
					*( (char*)_W + 0x20 ) = 0;
					_Lrotate( _W );
					_W = _Left( _Parent( _X ) );
				}
				*( (char*)_W + 0x20 ) = *( (char*)_Parent( _X ) + 0x20 );
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Left( _W ) + 0x20 ) = 1;
				_Rrotate( _Parent( _X ) );
				break;
			}
		*( (char*)_X + 0x20 ) = 1;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--*(size_type*)( (char*)this + 0x10 );
	return ( _P );
}
