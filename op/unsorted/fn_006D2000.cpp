//	fn_006D2000.cpp
//
//	Functions at 0x006d2110 to 0x006d2e00 whose original unit is not known yet.
//
#include <list>
#include <set>

#include "Common/SmartPtr.h"
#include "unsorted/sfcstreams.h"
#include "unsorted/tLanguageTag.h"

// FUNCTION: STARFLEETOP 0x006d2800
int tSFCStream::mGetVersionNumber()
{
	return fVersionNumber;
}

// HYPOTHESIS: a std::list and the member of its owner that erases one entry and returns the
// next, as 0x006e3750 does. Only the element's destructor (0x006dbc40) is known.
class tElement_006dbc40
{
public:
	~tElement_006dbc40();

	int	field_0;	// HYPOTHESIS: the set below keeps its colour byte 4 bytes into the value
};

class tObject_006d2b30
{
public:
	std::list<tElement_006dbc40>::iterator fn_006d2b30( std::list<tElement_006dbc40>::iterator where );

	std::list<tElement_006dbc40> mList;
};

// FUNCTION: STARFLEETOP 0x006d2b30
std::list<tElement_006dbc40>::iterator tObject_006d2b30::fn_006d2b30( std::list<tElement_006dbc40>::iterator where )
{
	mList.erase( where++ );
	return where;
}

// The set whose iterator's _Inc (0x006dc680) the original shares between its trees.
typedef std::set< tSmartPtr<tLanguageTag> >::_Imp fn_006dc680_tree;
template<> void fn_006dc680_tree::iterator::_Inc();

// HYPOTHESIS: the library's single-element tree erase, for a set of the element above; the
// original's key and compare are not shown by the erase.
typedef std::set<tElement_006dbc40>::_Imp fn_006d2e00_tree;

// MATCH-ONLY: its iterator's _Inc, by the shared copy the original calls.
template<> inline void fn_006d2e00_tree::iterator::_Inc()
{
	( (fn_006dc680_tree::iterator *)this )->_Inc();
}

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// HYPOTHESIS: not exact in the rebalancing loop only: after the test of the right sibling's two
// children the original falls into the rotation (0x006d2fd1) and jumps to the recolouring it shares
// with the other side (0x006d307c); VC6 places the rotation after the loop here.
// FUNCTION: STARFLEETOP 0x006d2e00
template<> fn_006d2e00_tree::iterator fn_006d2e00_tree::erase( iterator _P )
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
		for ( ; _X != _Root() && _Color( _X ) == _Black; )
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
