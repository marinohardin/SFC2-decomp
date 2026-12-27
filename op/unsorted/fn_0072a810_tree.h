//	fn_0072a810_tree.h: the tree of the switch directory's map of addresses, whose insert is 0x0072a810.
// Evidence:  calls (0x007276a0 looks an address up by its switch's number)

#ifndef fn_0072a810_tree_h
#define fn_0072a810_tree_h 1

#include <functional>
#include <map>

#include "unsorted/fn_006724f0_pair.h"
#include "unsorted/fn_0072be30_Iterator.h"
#include "unsorted/nSwitch__tAddress.h"

// The map of addresses. MATCH-ONLY: the library's insert and operator[], which the original
// expanded; the tree's insert (0x0072a810) is a call.
class fn_0072a810_tree
{
public:
	typedef std::map< int32u, nSwitch::tAddress > iAddresses;

	fn_006724f0_pair fn_0072a810( const iAddresses::value_type& _V );
	// HYPOTHESIS: the library's _Insert( x, y, value ) and _Buynode( parent, colour ) for this tree.
	fn_0072be30_Iterator fn_0072b550( fn_0072be30_Node* _X, fn_0072be30_Node* _Y, const iAddresses::value_type& _V );
	fn_0072be30_Node* fn_0072b7a0( fn_0072be30_Node* _Parg, char _Carg );

	fn_006724f0_pair insert( const iAddresses::value_type& _X )
	{
		fn_006724f0_pair _Ans = fn_0072a810( _X );
		return fn_006724f0_pair( _Ans.first, _Ans.second );
	}
	nSwitch::tAddress& operator[]( const int32u& _Kv )
	{
		fn_006dc5c0_tree::iterator _P = insert( iAddresses::value_type( _Kv, nSwitch::tAddress() ) ).first;
		return (*(iAddresses::iterator&)_P).second;
	}

	// The library's accessors. The key is compared signed (0x0072a833), though the callers' map
	// has an unsigned one.
	enum _Redbl { _Red, _Black };
	static fn_0072be30_Node*& _Left( fn_0072be30_Node* _P ) { return _P->left; }
	static fn_0072be30_Node*& _Parent( fn_0072be30_Node* _P ) { return _P->parent; }
	static fn_0072be30_Node*& _Right( fn_0072be30_Node* _P ) { return _P->right; }
	static char& _Color( fn_0072be30_Node* _P ) { return _P->color; }
	static const long& _Key( fn_0072be30_Node* _P ) { return *(const long*)_P->value; }
	static const long& _Key( const iAddresses::value_type& _V ) { return *(const long*)&_V; }
	fn_0072be30_Node*& _Root() const { return _Parent( _Head ); }
	fn_0072be30_Node*& _Lmost() const { return _Left( _Head ); }
	fn_0072be30_Node*& _Rmost() const { return _Right( _Head ); }

	std::less< long >	key_compare;
	fn_0072be30_Node*	_Head;
	fn_0072be30_Node*	_Nil;
	bool				_Multi;
	unsigned int		_Size;
};

// HYPOTHESIS: the library's _Construct( pointer, value ) for that map's pair.
void fn_0072d010( void* _P, const fn_0072a810_tree::iAddresses::value_type& _V );

#endif	// fn_0072a810_tree_h
