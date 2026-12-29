//	fn_0072a580_tree.h: the tree whose clear() is 0x0072a580.
// Evidence:  its own code and its call in 0x00727d20

#pragma once

#include "unsorted/fn_0072b7c0_tree.h"

// The tree of the directory's map of names, whose single-element erase is 0x0072b7c0.
class fn_0072a580_tree : public fn_0072b7c0_tree
{
public:
	void fn_0072a580();

private:
	// MATCH-ONLY: the library's _Erase and range erase, which the original expanded here; the
	// calls go to the copies by the names they are claimed with.
	void eraseNodes( _Nodeptr _X )
	{
		for( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_0072bba0_Tree*)this )->fn_0072bba0( (fn_0072bba0_Node*)_Right( _Y ) );
			_Y = _Left( _Y );
			_Value( _X ).fn_0072a340();
			_Freenode( _X );
		}
	}
	iterator eraseRange( iterator _F, iterator _L )
	{
		if( size() == 0 || _F != begin() || _L != end() )
		{
			while( _F != _L )
				( (fn_0072b7c0_owner*)this )->fn_0072b7c0( _F++ );
			return _F;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return begin();
		}
	}
};
