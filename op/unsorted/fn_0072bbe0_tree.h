//	fn_0072bbe0_tree.h: the tree of the directory's map of names, whose _Insert is 0x0072bbe0.
// Evidence:  calls (0x0072d060 constructs the map's pair, 0x00715c00 orders its names)

#ifndef fn_0072bbe0_tree_h
#define fn_0072bbe0_tree_h 1

#include <functional>
#include <map>

#include "unsorted/fn_005c72c4_tree.h"
#include "unsorted/nSwitch__tUniqueName.h"

class fn_00727a40_owner;

// HYPOTHESIS: the library's tree with a nil node per tree; only the members its _Insert needs.
class fn_0072bbe0_tree
{
public:
	typedef std::pair< const nSwitch::tUniqueName, fn_00727a40_owner* > value_type;

	struct node
	{
		node*	left;
		node*	parent;
		node*	right;
		char	value[ sizeof( value_type ) ];
		char	color;
		bool	isnil;
	};
	class iterator
	{
	public:
		iterator( node* _P ) : _Ptr( _P ) {}
		node* _Ptr;
	};

	// The library's _Insert( x, y, value ).
	iterator fn_0072bbe0( node* _X, node* _Y, const value_type& _V );

protected:
	enum _Redbl { _Red, _Black };
	static node*& _Left( node* _P ) { return _P->left; }
	static node*& _Parent( node* _P ) { return _P->parent; }
	static node*& _Right( node* _P ) { return _P->right; }
	static char& _Color( node* _P ) { return _P->color; }
	// The ordering, by the class its other callers use.
	static const fn_00715c00_key& _Key( node* _P ) { return *(const fn_00715c00_key*)_P->value; }
	static const fn_00715c00_key& _Key( const value_type& _V ) { return *(const fn_00715c00_key*)&_V; }
	node*& _Root() { return _Parent( _Head ); }
	node*& _Lmost() { return _Left( _Head ); }
	node*& _Rmost() { return _Right( _Head ); }

	// MATCH-ONLY: the library's rotations, which the original expanded in the insert.
	void _Lrotate( node* _X )
	{
		node* _Y = _Right( _X );
		_Right( _X ) = _Left( _Y );
		if ( _Left( _Y ) != _Nil )
			_Parent( _Left( _Y ) ) = _X;
		_Parent( _Y ) = _Parent( _X );
		if ( _X == _Root() )
			_Root() = _Y;
		else if ( _X == _Left( _Parent( _X ) ) )
			_Left( _Parent( _X ) ) = _Y;
		else
			_Right( _Parent( _X ) ) = _Y;
		_Left( _Y ) = _X;
		_Parent( _X ) = _Y;
	}
	void _Rrotate( node* _X )
	{
		node* _Y = _Left( _X );
		_Left( _X ) = _Right( _Y );
		if ( _Right( _Y ) != _Nil )
			_Parent( _Right( _Y ) ) = _X;
		_Parent( _Y ) = _Parent( _X );
		if ( _X == _Root() )
			_Root() = _Y;
		else if ( _X == _Right( _Parent( _X ) ) )
			_Right( _Parent( _X ) ) = _Y;
		else
			_Left( _Parent( _X ) ) = _Y;
		_Right( _Y ) = _X;
		_Parent( _X ) = _Y;
	}

	int				field_0;
	node*			_Head;
	node*			_Nil;
	bool			_Multi;
	unsigned int	_Size;
};

// The library's _Construct for that pair, claimed in unsorted/fn_0072D000.cpp.
namespace std
{
template<> void _Construct( fn_0072bbe0_tree::value_type* _P, const fn_0072bbe0_tree::value_type& _V );
}

#endif	// fn_0072bbe0_tree_h
