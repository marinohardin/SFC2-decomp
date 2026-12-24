#pragma once

#include <windows.h>

#include "Tiger/tFSCookiePart.h"
#include "Tiger/tstring.h"
#include "unsorted/twIORequest.h"
#include "unsorted/fn_006dc5c0_tree.h"

typedef std::map<twQueueName, twIORequestQueue *>::_Imp fn_00684120_tree;

// MATCH-ONLY: declared as specializations, so that VC6 calls them and emits no copy of them.
template<> void fn_00684120_tree::iterator::_Inc();
template<> fn_00684120_tree::iterator fn_00684120_tree::erase( iterator _P );
template<> void fn_00684120_tree::_Erase( _Nodeptr _X );

// HYPOTHESIS: the SDK library match names 0x006353f0 ~map of the map of request queues, so this is
// written on that map's tree.
// fn_00636ef0 is the tree's _Erase, which the range erase calls by the library's name.
class fn_006353f0_tree : public fn_00684120_tree
{
public:
	void	fn_006353f0();
	void	fn_00636ef0( _Nodeptr root );

	// MATCH-ONLY: the library's _Erase and range erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			_Erase( _Right( next ) );
			next = _Left( next );
			std::_Destroy( &_Value( root ) );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase, which ends in the begin() the original shares
	// between its trees (0x006dc5c0).
	fn_006dc5c0_tree::iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				erase( first++ );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	// MATCH-ONLY: the library's ~_Tree.
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};
