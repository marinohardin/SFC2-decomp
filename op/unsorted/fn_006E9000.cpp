// Unit:      unsorted/fn_006E9000.cpp
// Functions: 0x006e9190 to 0x006e9b60, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include <set>
#include <list>
#include <string>
#include "unsorted/fn_0046de63_Object.h"

// HYPOTHESIS: the class is not known; this is its scalar deleting destructor, written as a member.
class fn_006e9b10_object
{
public:
	void *fn_006e9b10( unsigned int flags );
	void fn_006e9290();
};

// HYPOTHESIS: a tree iterator's increment (_Inc); the nil flag is at +0x29 and the tree's value
// is not known.
struct fn_006e9ac0_node
{
	fn_006e9ac0_node* _Left;
	fn_006e9ac0_node* _Parent;
	fn_006e9ac0_node* _Right;
	char value[0x1d];
	char _Isnil;
};

class fn_006e9ac0_owner
{
public:
	void fn_006e9ac0();
	fn_006e9ac0_node* _Ptr;
};

// HYPOTHESIS: the tree's value type is not known; a stand-in of its size (0x1c bytes), whose
// destructor is 0x006e9290.
class fn_006e96a0_elem
{
public:
	~fn_006e96a0_elem() { ((fn_006e9b10_object*)this)->fn_006e9290(); }
	bool operator<( const fn_006e96a0_elem & other ) const { return m_0 < other.m_0; }

	int	m_0;
	char	m_4[0x18];
};

// MATCH-ONLY: the iterator's increment is claimed at 0x006e9ac0 under another name; this only
// passes the call in 0x006e96a0 on to it.
template<> inline void std::_Tree<fn_006e96a0_elem, fn_006e96a0_elem, std::set<fn_006e96a0_elem>::_Kfn, std::less<fn_006e96a0_elem>, std::allocator<fn_006e96a0_elem> >::iterator::_Inc()
{
	((fn_006e9ac0_owner*)this)->fn_006e9ac0();
}

// HYPOTHESIS: a std::map tree's _Erase(node): the links are at +0 and +8, the value at +0xc and the
// nil node at +8 of the tree. Its class is not known.
struct fn_006e9a80_Node
{
	fn_006e9a80_Node* left;
	fn_006e9a80_Node* parent;
	fn_006e9a80_Node* right;
	char value[4];
};

class fn_006e9a80_Tree
{
public:
	int field_0;
	int field_4;
	fn_006e9a80_Node* field_8;
	void fn_006e9a80(fn_006e9a80_Node* node);
};

template<> std::_Tree<fn_006e96a0_elem, fn_006e96a0_elem, std::set<fn_006e96a0_elem>::_Kfn, std::less<fn_006e96a0_elem>, std::allocator<fn_006e96a0_elem> >::iterator std::_Tree<fn_006e96a0_elem, fn_006e96a0_elem, std::set<fn_006e96a0_elem>::_Kfn, std::less<fn_006e96a0_elem>, std::allocator<fn_006e96a0_elem> >::erase( iterator _P );

// HYPOTHESIS: a counted pointer held in a list; its classes are not known.
class fn_006e9530_element
{
public:
	~fn_006e9530_element() { if( m_00 ) m_00->fn_0046de63(); }

	fn_0046de63_Object* m_00;
};

// HYPOTHESIS: the destructor of that list, written as a member of a class derived from it.
class fn_006e9530_list : public std::list<fn_006e9530_element>
{
public:
	void fn_006e9530();
};

// HYPOTHESIS: a counted object with its count at +4, released through its virtual destructor.
class fn_006e9640_counted
{
public:
	virtual ~fn_006e9640_counted();

	LONG mRefCount;
};

class fn_006e9640_element
{
public:
	static void release( fn_006e9640_counted* object )
	{
		if( InterlockedDecrement( &object->mRefCount ) <= 0 )
			delete object;
	}
	~fn_006e9640_element() { if( m_00 ) release( m_00 ); }

	fn_006e9640_counted* m_00;
};

// HYPOTHESIS: the library's single-element list erase, for a list of those pointers.
class fn_006e9640_list : public std::list<fn_006e9640_element>
{
public:
	iterator fn_006e9640( iterator _P );
};

// The library's destructor of that list, with its range erase expanded.
// MATCH-ONLY: written out, so that it calls the single-element erase claimed at 0x006e9640.
template<> inline std::list<fn_006e9640_element>::~list()
{
	iterator _F = begin(), _L = end();
	while ( _F != _L )
		( (fn_006e9640_list *)this )->fn_006e9640( _F++ );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

// HYPOTHESIS: the members of the tree's value (0x1c bytes); the class's name is not known.
class fn_006e9290_value
{
public:
	std::wstring m_00;
	std::list<fn_006e9640_element> m_10;
};

// MATCH-ONLY: destroys the value's string at the end of its scope, or when the list's destructor
// throws, as the compiler does for a member in a destructor.
class fn_006e9290_string_scope
{
public:
	fn_006e9290_string_scope( fn_006e9290_value* value ) : m_value( value ) {}
	~fn_006e9290_string_scope() { m_value->m_00.~basic_string(); }

	fn_006e9290_value* m_value;
};

// MATCH-ONLY: the destructor of the value, written as a member because its callers name it so; VC6
// does not expand the value's own destructor here.
// FUNCTION: STARFLEETOP 0x006e9290
void fn_006e9b10_object::fn_006e9290()
{
	fn_006e9290_string_scope scope( (fn_006e9290_value *)this );
	( (fn_006e9290_value *)this )->m_10.~list();
}

// FUNCTION: STARFLEETOP 0x006e9530
void fn_006e9530_list::fn_006e9530()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

// HYPOTHESIS: as 0x006dcc50, the library's range erase for the same tree.
class fn_006e9590_Tree : public std::set<fn_006e96a0_elem>::_Imp
{
public:
	iterator fn_006e9590( iterator _F, iterator _L );
};

// FUNCTION: STARFLEETOP 0x006e9590
fn_006e9590_Tree::iterator fn_006e9590_Tree::fn_006e9590( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_006e9a80_Tree *)this )->fn_006e9a80( (fn_006e9a80_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006e9b10_object *)&_Value( _X ) )->fn_006e9290();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// FUNCTION: STARFLEETOP 0x006e9640
fn_006e9640_list::iterator fn_006e9640_list::fn_006e9640( iterator _P )
{
	_Nodeptr _S = ( _P++ )._Mynode();
	_Acc::_Next( _Acc::_Prev( _S ) ) = _Acc::_Next( _S );
	_Acc::_Prev( _Acc::_Next( _S ) ) = _Acc::_Prev( _S );
	allocator.destroy( &_Acc::_Value( _S ) );
	_Freenode( _S );
	--_Size;
	return ( _P );
}

// HYPOTHESIS: the library's single-element tree erase (<xtree>), for the tree of that value.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// HYPOTHESIS: not exact in the rebalancing loop only: after the test of the right sibling's two
// children the original falls into the rotation (0x006e9871) and jumps to the recolouring it shares
// with the other side (0x006e991c); VC6 places the rotation after the loop's end here. The same
// source is exact at 0x00712f90.
// FUNCTION: STARFLEETOP 0x006e96a0
template<> std::_Tree<fn_006e96a0_elem, fn_006e96a0_elem, std::set<fn_006e96a0_elem>::_Kfn, std::less<fn_006e96a0_elem>, std::allocator<fn_006e96a0_elem> >::iterator std::_Tree<fn_006e96a0_elem, fn_006e96a0_elem, std::set<fn_006e96a0_elem>::_Kfn, std::less<fn_006e96a0_elem>, std::allocator<fn_006e96a0_elem> >::erase( iterator _P )
{
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == _Nil )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == _Nil )
		_X = _Left( _Y );
	else
		_Y = _Min( _Right( _Y ) ), _X = _Right( _Y );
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
		std::swap( _Color( _Y ), _Color( _Z ) );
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
		else if ( _Right( _Z ) == _Nil )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = _Min( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == _Nil )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = _Max( _X );
	}
	if ( _Color( _Y ) == _Black )
	{
		while ( _X != _Root() && _Color( _X ) == _Black )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( _Color( _Left( _W ) ) == _Black && _Color( _Right( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Right( _W ) ) == _Black )
					{
						_Color( _Left( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Rrotate( _W );
						_W = _Right( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Right( _W ) ) = _Black;
					_Lrotate( _Parent( _X ) );
					break;
				}
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( _Color( _Right( _W ) ) == _Black && _Color( _Left( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Left( _W ) ) == _Black )
					{
						_Color( _Right( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Lrotate( _W );
						_W = _Left( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Left( _W ) ) = _Black;
					_Rrotate( _Parent( _X ) );
					break;
				}
			}
		_Color( _X ) = _Black;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--_Size;
	return ( _P );
}

// FUNCTION: STARFLEETOP 0x006e9a80
void fn_006e9a80_Tree::fn_006e9a80(fn_006e9a80_Node* node)
{
	for (fn_006e9a80_Node* y = node; y != field_8; node = y) {
		fn_006e9a80(y->right);
		y = y->left;
		((fn_006e9b10_object*)node->value)->fn_006e9290();
		operator delete(node);
	}
}

// FUNCTION: STARFLEETOP 0x006e9ac0
void fn_006e9ac0_owner::fn_006e9ac0()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006e9ac0_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006e9ac0_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// FUNCTION: STARFLEETOP 0x006e9b10
void *fn_006e9b10_object::fn_006e9b10( unsigned int flags )
{
	fn_006e9290();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
