#include "Common/Database/DatabaseID.h"

// The tree and the iterator called below are in unsorted/fn_005584ee_Tree.h; empty lines keep the line numbers.
#include "unsorted/fn_005584ee_Tree.h"
#include "unsorted/fn_00558621_Pair.h"













// HYPOTHESIS: the range erase of a red-black tree laid out like fn_0053a73a_map's; the owning
// class is unknown. 0x0055820c is its single-element erase, 0x005584ee its subtree erase and
// 0x00558569 the iterator's increment.
class fn_00558136_tree
{
public:
	struct node
	{
		node*	left;
		node*	parent;
		node*	right;
		fn_00558621_Pair	value;
		char	color;	// 0 red, 1 black
		char	isnil;
	};

	class iterator : public fn_00558569_Iterator
	{
	public:
		iterator( node* n ) { ptr = (fn_00558569_Node*)n; }
		iterator operator++( int ) { iterator tmp = *this; fn_00558569(); return tmp; }
		bool operator!=( const iterator& other ) const { return ptr != other.ptr; }
	};

	iterator erase( iterator first, iterator last );
	void fn_005581aa();
	iterator fn_0055820c( iterator where );
	// The left and the right rotation.
	void fn_00556fd0( node* x );
	void fn_00558526( node* x );

	// The library's node accessors and _Buynode.
	static node*& _Left( node* p ) { return p->left; }
	static node*& _Parent( node* p ) { return p->parent; }
	static node*& _Right( node* p ) { return p->right; }
	static char& _Color( node* p ) { return p->color; }
	static char& _Isnil( node* p ) { return p->isnil; }
	node*& _Lmost() { return _Left( m_head ); }
	node*& _Rmost() { return _Right( m_head ); }
	node* _Buynode( node* parent, char color )
	{
		node* s = (node*)::operator new( sizeof( node ) );
		_Parent( s ) = parent;
		_Color( s ) = color;
		_Isnil( s ) = false;
		return s;
	}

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

	char	m_00[4];
	node*	m_head;
	node*	m_nil;
	bool	m_multi;
	unsigned int	m_size;
};

// FUNCTION: STARFLEETOP 0x00558136
fn_00558136_tree::iterator fn_00558136_tree::erase( iterator first, iterator last )
{
	if( m_size == 0 || (node*)first.ptr != m_head->left || (node*)last.ptr != m_head )
	{
		while( first != last )
			fn_0055820c( first++ );
		return first;
	}
	else
	{
		((fn_005584ee_Tree*)this)->fn_005584ee( (fn_005584ee_Node*)m_head->parent );
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return iterator( m_head->left );
	}
}

// HYPOTHESIS: the library's tree _Init, as 0x005a1f4a, for another value.
// FUNCTION: STARFLEETOP 0x005581aa
void fn_00558136_tree::fn_005581aa()
{
	m_nil = _Buynode( 0, 1 );
	_Isnil( m_nil ) = true;
	_Left( m_nil ) = 0, _Right( m_nil ) = 0;
	m_head = _Buynode( m_nil, 0 );
	_Lmost() = m_head, _Rmost() = m_head;
	m_size = 0;
}

// HYPOTHESIS: the library's single-element tree erase, as 0x005a1c30, for another value.
// FUNCTION: STARFLEETOP 0x0055820c
fn_00558136_tree::iterator fn_00558136_tree::fn_0055820c( iterator where )
{
	node* x;
	node* y = (node*)( where++ ).ptr;
	node* z = y;
	if( y->left == m_nil )
		x = y->right;
	else if( y->right == m_nil )
		x = y->left;
	else
		y = _Min( y->right ), x = y->right;
	if( y != z )
	{
		z->left->parent = y;
		y->left = z->left;
		if( y == z->right )
			x->parent = y;
		else
		{
			x->parent = y->parent;
			y->parent->left = x;
			y->right = z->right;
			z->right->parent = y;
		}
		if( m_head->parent == z )
			m_head->parent = y;
		else if( z->parent->left == z )
			z->parent->left = y;
		else
			z->parent->right = y;
		y->parent = z->parent;
		std::swap( y->color, z->color );
		y = z;
	}
	else
	{
		x->parent = y->parent;
		if( m_head->parent == z )
			m_head->parent = x;
		else if( z->parent->left == z )
			z->parent->left = x;
		else
			z->parent->right = x;
		if( m_head->left != z )
			;
		else if( z->right == m_nil )
			m_head->left = z->parent;
		else
			m_head->left = _Min( x );
		if( m_head->right != z )
			;
		else if( z->left == m_nil )
			m_head->right = z->parent;
		else
			m_head->right = _Max( x );
	}
	if( y->color == 1 )
	{
		for( ; x != m_head->parent && x->color == 1; x = x->parent )
			if( x == x->parent->left )
			{
				node* w = x->parent->right;
				if( w->color == 0 )
				{
					w->color = 1;
					x->parent->color = 0;
					fn_00556fd0( x->parent );
					w = x->parent->right;
				}
				if( w->left->color == 1 && w->right->color == 1 )
				{
					w->color = 0;
					continue;
				}
				else if( w->right->color == 1 )
				{
					w->left->color = 1;
					w->color = 0;
					fn_00558526( w );
					w = x->parent->right;
				}
				w->color = x->parent->color;
				x->parent->color = 1;
				w->right->color = 1;
				fn_00556fd0( x->parent );
				break;
			}
			else
			{
				node* w = x->parent->left;
				if( w->color == 0 )
				{
					w->color = 1;
					x->parent->color = 0;
					fn_00558526( x->parent );
					w = x->parent->left;
				}
				if( w->right->color == 1 && w->left->color == 1 )
				{
					w->color = 0;
					continue;
				}
				else if( w->left->color == 1 )
				{
					w->right->color = 1;
					w->color = 0;
					fn_00556fd0( w );
					w = x->parent->left;
				}
				w->color = x->parent->color;
				x->parent->color = 1;
				w->left->color = 1;
				fn_00558526( x->parent );
				break;
			}
		x->color = 1;
	}
	y->value.~fn_00558621_Pair();
	::operator delete( y );
	--m_size;
	return where;
}

// HYPOTHESIS: the library's right tree rotation; the trees of other values call this one body.
// FUNCTION: STARFLEETOP 0x00558526
void fn_00558136_tree::fn_00558526( node* x )
{
	node* y = _Left( x );
	_Left( x ) = _Right( y );
	if( _Right( y ) != m_nil )
		_Parent( _Right( y ) ) = x;
	_Parent( y ) = _Parent( x );
	if( x == _Parent( m_head ) )
		_Parent( m_head ) = y;
	else if( x == _Right( _Parent( x ) ) )
		_Right( _Parent( x ) ) = y;
	else
		_Left( _Parent( x ) ) = y;
	_Right( y ) = x;
	_Parent( x ) = y;
}

// HYPOTHESIS: the implicit memberwise copy constructor of the tree's value, written out.
// FUNCTION: STARFLEETOP 0x005585ce
fn_00558621_Pair::fn_00558621_Pair(const fn_00558621_Pair& other)
	: first(other.first), second(other.second)
{
}

// HYPOTHESIS: an iterator of a red-black tree (node: left +0, parent +4, right +8,
// colour +0x450, is-nil +0x451); the owning class is unknown.
// HYPOTHESIS: the same iterator and node as fn_00558569_Iterator, fn_00558569_Node in
// unsorted/fn_005584ee_Tree.h (its increment); to be merged once they share a header.
struct fn_0055895c_Node
{
	fn_0055895c_Node* left;
	fn_0055895c_Node* parent;
	fn_0055895c_Node* right;
	char pad[0x450 - 0x0c];
	char color;
	char isnil;
};

class fn_0055895c_Iterator
{
public:
	void fn_0055895c();

	fn_0055895c_Node* ptr;
};

// HYPOTHESIS: the tree insert(_V) of unsorted/fn_005BC000.cpp's fn_005bc5a0_tree, for another
// instance; fn_005587e4 is its _Insert(_X, _Y, _V).
struct fn_0055873f_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		nDatabase::tID _Value;
		// HYPOTHESIS: the rest of the value, up to the colour and is-nil bytes.
		char _Rest[0x450 - 0x0c - sizeof(nDatabase::tID)];
		char _Color;
		char _Isnil;
	};
	class iterator : public fn_0055895c_Iterator
	{
	public:
		iterator() {}
		iterator(node *_P) { ptr = (fn_0055895c_Node *)_P; }
		iterator &operator--() { fn_0055895c(); return (*this); }
		bool operator==(const iterator &_X) const { return (ptr == _X.ptr); }
		node *_Node() const { return ((node *)ptr); }
	};
	struct _Pairib
	{
		_Pairib(const iterator &_V1, const bool &_V2) : first(_V1), second(_V2) {}
		iterator first;
		bool second;
	};

	char m00[0x4];
	node *_Head;
	node *_Nil;
	bool _Multi;
	unsigned int _Size;

	iterator begin() { return (iterator(_Head->_Left)); }
	// The left and the right rotation.
	void fn_00556fd0(node *_X);
	void fn_00558526(node *_X);
	iterator fn_005587e4(node *_X, node *_Y, const nDatabase::tID &_V);
	_Pairib fn_0055873f(const nDatabase::tID &_V);
};

// HYPOTHESIS: the owner of that tree, a map from tID to tShip.
class fn_00558656_map
{
public:
	tShip& fn_00558656(const nDatabase::tID& key);

	fn_0055873f_tree m_0x00;
};

// HYPOTHESIS: the map's operator[], as unsorted/fn_00557000.cpp's 0x00557334.
// FUNCTION: STARFLEETOP 0x00558656
tShip& fn_00558656_map::fn_00558656(const nDatabase::tID& key)
{
	fn_0055873f_tree::_Pairib r = m_0x00.fn_0055873f(fn_00558621_Pair(key, tShip()).first);
	return ((fn_00558621_Pair*)&r.first._Node()->_Value)->second;
}

// FUNCTION: STARFLEETOP 0x005586ed
fn_00558621_Pair::fn_00558621_Pair(const nDatabase::tID& a, const tShip& b)
	: first(a), second(b)
{
}

// FUNCTION: STARFLEETOP 0x0055873f
fn_0055873f_tree::_Pairib fn_0055873f_tree::fn_0055873f(const nDatabase::tID &_V)
{
	node *_X = _Head->_Parent;
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = _V < _X->_Value;
		_X = _Ans ? _X->_Left : _X->_Right; }
	if (_Multi)
		return (_Pairib(fn_005587e4(_X, _Y, _V), true));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(fn_005587e4(_X, _Y, _V), true));
	else
		--_P;
	if (_P._Node()->_Value < _V)
		return (_Pairib(fn_005587e4(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// HYPOTHESIS: the library's _Construct for this tree's node value (unsorted/fn_00558000.cpp);
// value is the address of the pair to copy.
void fn_005585a1(void* where, int32u value);

// HYPOTHESIS: the tree's _Insert.
// FUNCTION: STARFLEETOP 0x005587e4
fn_0055873f_tree::iterator fn_0055873f_tree::fn_005587e4(node *_X, node *_Y, const nDatabase::tID &_V)
{
	node *_Z = (node *)operator new(sizeof(node));
	_Z->_Color = 0;
	_Z->_Isnil = 0;
	_Z->_Parent = _Y;
	_Z->_Left = _Nil;
	_Z->_Right = _Nil;
	fn_005585a1(&_Z->_Value, (int32u)&_V);
	++_Size;
	if (_Y == _Head || _X != _Nil || _V < _Y->_Value)
	{
		_Y->_Left = _Z;
		if (_Y == _Head)
		{
			_Head->_Parent = _Z;
			_Head->_Right = _Z;
		}
		else if (_Y == _Head->_Left)
			_Head->_Left = _Z;
	}
	else
	{
		_Y->_Right = _Z;
		if (_Y == _Head->_Right)
			_Head->_Right = _Z;
	}
	for (_X = _Z; _X != _Head->_Parent && _X->_Parent->_Color == 0; )
		if (_X->_Parent == _X->_Parent->_Parent->_Left)
		{
			_Y = _X->_Parent->_Parent->_Right;
			if (_Y->_Color == 0)
			{
				_X->_Parent->_Color = 1;
				_Y->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				_X = _X->_Parent->_Parent;
			}
			else
			{
				if (_X == _X->_Parent->_Right)
				{
					_X = _X->_Parent;
					fn_00556fd0(_X);
				}
				_X->_Parent->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				fn_00558526(_X->_Parent->_Parent);
			}
		}
		else
		{
			_Y = _X->_Parent->_Parent->_Left;
			if (_Y->_Color == 0)
			{
				_X->_Parent->_Color = 1;
				_Y->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				_X = _X->_Parent->_Parent;
			}
			else
			{
				if (_X == _X->_Parent->_Left)
				{
					_X = _X->_Parent;
					fn_00558526(_X);
				}
				_X->_Parent->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				fn_00556fd0(_X->_Parent->_Parent);
			}
		}
	_Head->_Parent->_Color = 1;
	return (iterator(_Z));
}

// HYPOTHESIS: the iterator's decrement (_Dec).
// FUNCTION: STARFLEETOP 0x0055895c
void fn_0055895c_Iterator::fn_0055895c()
{
	if (ptr->color == 0 && ptr->parent->parent == ptr)
		ptr = ptr->right;
	else if (!ptr->left->isnil)
	{
		fn_0055895c_Node* p = ptr->left;
		while (!p->right->isnil)
			p = p->right;
		ptr = p;
	}
	else
	{
		fn_0055895c_Node* p;
		while (ptr == (p = ptr->parent)->left)
			ptr = p;
		ptr = p;
	}
}
