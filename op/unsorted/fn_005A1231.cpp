//	unsorted/fn_005A1231.cpp
//
//	Functions of the page at 0x005a1000, original file unknown.

#include <map>

#include "unsorted/tShip.h"

// HYPOTHESIS: the map is std::map<long, tShip>, whose operator[] is 0x005a1a01 (two
// temporaries to unwind, as that function has two funclets). The key type is not recovered.
typedef std::map<long, tShip>::_Imp fn_005a1a83_tree;

// MATCH-ONLY: the destructor below calls the range erase specialized after it.
template<> fn_005a1a83_tree::iterator fn_005a1a83_tree::erase( iterator _F, iterator _L );

// The game's out-of-line copies of the tree's members.
// MATCH-ONLY: written as specializations so the copies' bodies sit in this unit.
// FUNCTION: STARFLEETOP 0x005a1a83
template<> fn_005a1a83_tree::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

// The destructor of the map's value, a key of 4 bytes and a tShip; the compiler generates it.
// FUNCTION: STARFLEETOP 0x005a1abb ??1?$pair@$$CBJVtShip@@@std@@QAE@XZ

// FUNCTION: STARFLEETOP 0x005a1ac3
template<> fn_005a1a83_tree::_Tree( const std::less<long>& _Parg, bool _Marg, const std::allocator<tShip>& _Al )
	: allocator( _Al ), key_compare( _Parg ), _Multi( _Marg )
{
	_Init();
}

// MATCH-ONLY: the range erase calls the increment specialized below.
template<> void fn_005a1a83_tree::iterator::_Inc();

// MATCH-ONLY: the library's range erase, written as a specialization so the copy's body sits here.
// FUNCTION: STARFLEETOP 0x005a1ae9
template<> fn_005a1a83_tree::iterator fn_005a1a83_tree::erase( iterator _F, iterator _L )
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

// FUNCTION: STARFLEETOP 0x005a1b5d
template<> void fn_005a1a83_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}

// FUNCTION: STARFLEETOP 0x005a1f12
template<> void fn_005a1a83_tree::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		_Destval( &_Value( _X ) );
		_Freenode( _X );
	}
}

template class std::map<long, tShip>;
// MATCH-ONLY: instantiating the tree too keeps an out-of-line copy of its constructor, which
// the map's constructor otherwise absorbs.
template class std::_Tree<long, std::pair<const long, tShip>, std::map<long, tShip>::_Kfn, std::less<long>, std::allocator<tShip> >;
