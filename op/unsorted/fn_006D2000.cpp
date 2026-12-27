//	fn_006D2000.cpp
//
//	Functions at 0x006d2110 to 0x006d2e00 whose original unit is not known yet.
//
#include <list>
#include <set>
#include <windows.h>

#include "Common/Callback.h"
#include "Common/SmartPtr.h"
#include "unsorted/fn_0060ac82_tree.h"
#include "unsorted/fn_006d3290_tree.h"
#include "unsorted/fn_006d3b10_tree.h"
#include "unsorted/sfcstreams.h"
#include "unsorted/tLanguageTag.h"

// HYPOTHESIS: a scoped critical-section lock that counts how often it holds the section, as
// 0x006e3000 has it.
class fn_006d2360_lock
{
public:
	fn_006d2360_lock( CRITICAL_SECTION *section )
	{
		field_0 = section;
		::EnterCriticalSection( field_0 );
		field_4 = 1;
	}
	~fn_006d2360_lock()
	{
		while ( field_4 != 0 )
		{
			::LeaveCriticalSection( field_0 );
			--field_4;
		}
	}

	CRITICAL_SECTION *field_0;
	int field_4;
};

// HYPOTHESIS: the reference-counted object the thread watches (a socket, perhaps); up to three
// handles of it are in the thread's arrays.
class fn_006d2360_object
{
public:
	virtual ~fn_006d2360_object();

	long field_4;	// the reference count
	char field_8[ 0x3c - 0x08 ];
	bool field_3c;
	int field_40[ 3 ];	// its place in each of the thread's arrays, or -1
	int field_4c;
	bool field_50[ 3 ];	// whether it uses that array
};

// HYPOTHESIS: the smart pointer that holds one.
class fn_006d2360_pointer
{
public:
	fn_006d2360_pointer( fn_006d2360_object *p )
		: field_0( p ? ( ::InterlockedIncrement( &p->field_4 ), p ) : 0 ) {}
	~fn_006d2360_pointer()
	{
		if ( field_0 && ::InterlockedDecrement( &field_0->field_4 ) <= 0 )
			delete field_0;
	}

	fn_006d2360_object *field_0;
};

// HYPOTHESIS: 0x14 bytes; what it holds is not known. 0x006d3930 takes the address of a handle.
class fn_006d3930_object
{
public:
	void fn_006d3930( void **handle );

	char field_0[ 0x14 ];
};

// HYPOTHESIS: growable arrays, laid out as the one of 0x006d2a30.
struct fn_006d2360_handles
{
	void *&at( int index ) { return field_0[ index ]; }
	void remove( int index, int count ) { std::swap( at( index ), at( count - 1 ) ); }
	void drop() { field_4--; }

	void **field_0;
	int field_4;
	int field_8;
};

struct fn_006d2360_objects
{
	fn_006d2360_object *&at( int index ) { return field_0[ index ]; }
	void remove( int index, int count ) { std::swap( at( index ), at( count - 1 ) ); }
	void drop() { field_4--; }

	fn_006d2360_object **field_0;
	int field_4;
	int field_8;
};

// Name from the exe's RTTI, vftable 0x007b9db0. HYPOTHESIS: 0x006d2360 is a member (it calls slot
// 2 of its object and lies between the class's virtuals). The bases (WONAPI::SocketThread,
// WONAPI::Thread) are kept in the unnamed bytes.
namespace WONAPI { class SocketThreadEx
	{
	public:
		virtual void vfunction1();	// 0x006d27e0
		virtual ~SocketThreadEx();	// 0x006d1fa0
		virtual void vfunction3();	// 0x006d24d0

		void fn_006d2360( fn_006d2360_object *object, int which );

		char field_4[ 0x18 - 0x04 ];
		CRITICAL_SECTION field_18;
		fn_006d3930_object field_30[ 3 ];
		fn_006d2360_handles field_6c[ 3 ];
		fn_006d2360_objects field_90[ 3 ];
	};
}

// HYPOTHESIS: takes the object out of the arrays, moving the last entry of each to its place.
// Not exact by one reload: the original reloads this once, where the two ways of index >= 0 meet
// (0x006d244b); VC6 here reloads it early in the block that lowers the counts as well and jumps over
// the other reload. Tried: continue, an inline member for the loop's body, index outside the loop,
// references to the two arrays (they move the base of the loop's pointer from +0x94 to +0x70).
// FUNCTION: STARFLEETOP 0x006d2360
void WONAPI::SocketThreadEx::fn_006d2360( fn_006d2360_object *object, int which )
{
	fn_006d2360_lock lock( &field_18 );
	fn_006d2360_pointer hold( object );
	for ( int i = 0; i < 3; i++ )
	{
		if ( object->field_50[ i ] )
		{
			int index =object->field_40[ i ];
			if ( index >= 0 )
			{
				if ( which != i )
					field_30[ i ].fn_006d3930( &field_6c[ i ].at( index ) );
				int count = field_6c[ i ].field_4;
				if ( index != count - 1 )
				{
					field_6c[ i ].remove( index, count );
					field_90[ i ].remove( index, count );
					field_90[ i ].at( index )->field_40[ i ] = index;
				}
				field_6c[ i ].drop();
				field_90[ i ].drop();
				object->field_40[ i ] = -1;
			}
		}
	}
	object->field_3c = false;
	vfunction3();
}

// FUNCTION: STARFLEETOP 0x006d2800
int tSFCStream::mGetVersionNumber()
{
	return fVersionNumber;
}

inline fn_006d3290_tree::_Pairib fn_006d3290_tree::insert(const value_type& _V)
{
	node *_X = _Root();
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
	{
		_Y = _X;
		_Ans = key_compare(_Kfn()(_V), _Key(_X));
		_X = _Ans ? _Left(_X) : _Right(_X);
	}
	if (_Multi)
		return (_Pairib(fn_006d3e00(_X, _Y, _V), true));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(fn_006d3e00(_X, _Y, _V), true));
	else
		--_P;
	if (key_compare(_Key(_P._Mynode()), _Kfn()(_V)))
		return (_Pairib(fn_006d3e00(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// HYPOTHESIS: the map's insert(const value_type&) (<map>), with the tree's expanded.
// Not exact, as 0x006e3bc0: the original's first return of _Insert (_Multi) jumps to the block of
// the last one, VC6 here repeats that block; the rest is the same. One shared block in the source (a
// goto, a joined test, a loop left by break) changes the registers of the whole function.
// FUNCTION: STARFLEETOP 0x006d2920
fn_006d3290_tree::_Pairib fn_006d3290_tree::fn_006d2920(const value_type& _V)
{
	_Pairib _Ans = insert(_V);
	return (_Pairib(_Ans.first, _Ans.second));
}

// HYPOTHESIS: a 4-byte value beside a counted pointer whose count is at +4; the original names of
// neither are known.
struct fn_006d29e0_counted
{
	void *field_0;
	long field_4;
};

struct fn_006d29e0_pointer
{
	fn_006d29e0_pointer( fn_006d29e0_counted *p )
		: field_0( p ? ( ::InterlockedIncrement( &p->field_4 ), p ) : 0 ) {}
	fn_006d29e0_pointer( const fn_006d29e0_pointer &other )
		: field_0( fn_006d29e0_pointer( other.field_0 ).field_0 ) {}

	fn_006d29e0_counted *field_0;
};

class fn_006d29e0_object
{
public:
	fn_006d29e0_object( const int &value, const fn_006d29e0_pointer &pointer );

	int field_0;
	fn_006d29e0_pointer field_4;
};

// FUNCTION: STARFLEETOP 0x006d29e0
fn_006d29e0_object::fn_006d29e0_object( const int &value, const fn_006d29e0_pointer &pointer )
	: field_0( value ), field_4( pointer )
{
}

// HYPOTHESIS: a growable array of 4-byte values; the third member is what it can hold.
class fn_006d2a30_object
{
public:
	void fn_006d2a30( int capacity );

	int *field_0;
	unsigned int field_4;
	int field_8;
};

// FUNCTION: STARFLEETOP 0x006d2a30
void fn_006d2a30_object::fn_006d2a30( int capacity )
{
	if ( capacity > field_8 )
	{
		int *old = field_0;
		field_0 = new int[capacity];
		if ( field_4 )
			memcpy( field_0, old, field_4 * sizeof( int ) );
		delete[] old;
		field_8 = capacity;
	}
}

// HYPOTHESIS: a std::list and the member of its owner that erases one entry and returns the
// next, as 0x006e3750 does. Only the element's destructor (0x006dbc40) is known.
#include "unsorted/tElement_006dbc40.h"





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

// HYPOTHESIS: the range erase of the list above. Not exact: the original leaves the loop into the one
// return; VC6 here repeats that return after the loop.
// FUNCTION: STARFLEETOP 0x006d2b70
template<> std::list<tElement_006dbc40>::iterator std::list<tElement_006dbc40>::erase( iterator _F, iterator _L )
{
	while ( _F != _L )
		erase( _F++ );
	return ( _F );
}

// The library's list::_Buynode (<list>), under the list of callbacks the symbol table has for it
// (nSwitch::tSwitchDirectory holds one).
// FUNCTION: STARFLEETOP 0x006d2bc0
template<> inline std::list< tCallback<long>* >::_Nodeptr std::list< tCallback<long>* >::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
	_Acc::_Next( _S ) = _Narg != 0 ? _Narg : _S;
	_Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
	return ( _S );
}

// MATCH-ONLY: never called; makes VC6 emit the two members above.
#pragma inline_depth( 0 )
struct fn_006d2bc0_use : public std::list< tCallback<long>* >
{
	void fn_006d2bc0_call() { _Buynode( 0, 0 ); }
};

void fn_006d2bc0_emit( fn_006d2bc0_use &list, std::list<tElement_006dbc40> &elements )
{
	elements.erase( elements.begin(), elements.end() );
	list.fn_006d2bc0_call();
}
#pragma inline_depth()

// The set whose iterator's _Inc (0x006dc680) the original shares between its trees.
typedef std::set< tSmartPtr<tLanguageTag> >::_Imp fn_006dc680_tree;
template<> void fn_006dc680_tree::iterator::_Inc();

// The members the linker shares between the trees with 4-byte values (_Buynode, the iterator's
// _Dec) and between all trees (the two rotations), by the names the symbol table has.
template<> fn_006dc680_tree::_Nodeptr fn_006dc680_tree::_Buynode( _Nodeptr _Parg, char _Carg );
template<> void fn_006dc680_tree::iterator::_Dec();
template<> void tTree_00613bc0::_Lrotate( _Nodeptr _X );
template<> void tTree_00613bc0::_Rrotate( _Nodeptr _X );

// MATCH-ONLY: these reach the library trees' protected members.
struct fn_00687790_access : public fn_006dc680_tree
{
	void *fn_00687790( void *_Parg, char _Carg ) { return ( _Buynode( (_Nodeptr)_Parg, _Carg ) ); }
};

struct fn_00613b70_access : public tTree_00613bc0
{
	void fn_00613b70( void *_X ) { _Lrotate( (_Nodeptr)_X ); }
	void fn_006d3d60( void *_X ) { _Rrotate( (_Nodeptr)_X ); }
};

struct fn_006d2bf0_access : public fn_006d3b10_tree
{
	node *_Buynode( node *_Parg, char _Carg )
		{ return ( (node *)( (fn_00687790_access *)this )->fn_00687790( _Parg, _Carg ) ); }
	void _Lrotate( node *_X ) { ( (fn_00613b70_access *)this )->fn_00613b70( _X ); }
	void _Rrotate( node *_X ) { ( (fn_00613b70_access *)this )->fn_006d3d60( _X ); }
};

// HYPOTHESIS: the library's insert(const value_type&) (<xtree>), with the first _Insert expanded.
// Not exact, as 0x006d3290: the original's two later returns of _Insert share one whole block, VC6
// here repeats it; and the last two returns store the pair's bool before its iterator, here after.
// One shared return in the source (a goto or a joined test) changes the registers of the whole
// function; the results held in locals for one return at the end put the bool in a register.
// The library's own std::set<unsigned long> tree, its insert emitted out of line, differs in the
// same two places. A pair that takes its iterator by value and stores its bool first gives the
// store order of all three returns, but the repeated block stays.
// FUNCTION: STARFLEETOP 0x006d2bf0
fn_006d3b10_tree::_Pairib fn_006d3b10_tree::fn_006d2bf0(const value_type& _V)
{
	node *_X = _Root();
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
	{
		_Y = _X;
		_Ans = key_compare(_Kfn()(_V), _Key(_X));
		_X = _Ans ? _Left(_X) : _Right(_X);
	}
	if (_Multi)
	{
		// MATCH-ONLY: _Insert(_X, _Y, _V) written out; the original expanded this call alone.
		node *_Z = ((fn_006d2bf0_access *)this)->_Buynode(_Y, _Red);
		_Left(_Z) = _Nil, _Right(_Z) = _Nil;
		fn_006d4130(&_Value(_Z), _V);
		++_Size;
		if (_Y == _Head || _X != _Nil || key_compare(_Kfn()(_V), _Key(_Y)))
		{
			_Left(_Y) = _Z;
			if (_Y == _Head)
			{
				_Root() = _Z;
				_Rmost() = _Z;
			}
			else if (_Y == _Lmost())
				_Lmost() = _Z;
		}
		else
		{
			_Right(_Y) = _Z;
			if (_Y == _Rmost())
				_Rmost() = _Z;
		}
		for (_X = _Z; _X != _Root() && _Color(_Parent(_X)) == _Red; )
			if (_Parent(_X) == _Left(_Parent(_Parent(_X))))
			{
				_Y = _Right(_Parent(_Parent(_X)));
				if (_Color(_Y) == _Red)
				{
					_Color(_Parent(_X)) = _Black;
					_Color(_Y) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					_X = _Parent(_Parent(_X));
				}
				else
				{
					if (_X == _Right(_Parent(_X)))
					{
						_X = _Parent(_X);
						((fn_006d2bf0_access *)this)->_Lrotate(_X);
					}
					_Color(_Parent(_X)) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					((fn_006d2bf0_access *)this)->_Rrotate(_Parent(_Parent(_X)));
				}
			}
			else
			{
				_Y = _Left(_Parent(_Parent(_X)));
				if (_Color(_Y) == _Red)
				{
					_Color(_Parent(_X)) = _Black;
					_Color(_Y) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					_X = _Parent(_Parent(_X));
				}
				else
				{
					if (_X == _Left(_Parent(_X)))
					{
						_X = _Parent(_X);
						((fn_006d2bf0_access *)this)->_Rrotate(_X);
					}
					_Color(_Parent(_X)) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					((fn_006d2bf0_access *)this)->_Lrotate(_Parent(_Parent(_X)));
				}
			}
		_Color(_Root()) = _Black;
		return (_Pairib(iterator(_Z), true));
	}
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(fn_006d3b10(_X, _Y, _V), true));
	else
		((fn_006dc680_tree::iterator *)&_P)->_Dec();
	if (key_compare(_Key(_P._Mynode()), _Kfn()(_V)))
		return (_Pairib(fn_006d3b10(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// HYPOTHESIS: the library's single-element tree erase, for a set of the element above; the
// original's key and compare are not shown by the erase.
#include "unsorted/fn_006d2e00_tree.h"







// HYPOTHESIS: not exact in the rebalancing loop only: after the test of the right sibling's two
// children the original falls into the rotation (0x006d2fd1) and jumps to the recolouring it shares
// with the other side (0x006d307c); VC6 places the rotation after the loop here. The same source is
// exact at 0x007064b0, 0x00712f90 and 0x0072b7c0; 0x006e96a0 differs as this one does. Tried, none
// gives the original's order: for and while loops with each half's test plain, negated, with continue
// or nested; one recolouring after both halves; a do loop, an endless loop, a goto loop and a flag
// for the loop's end; the sides tested in the other order; the breaks as a goto.
// FUNCTION: STARFLEETOP 0x006d2e00
fn_006d2e00_Tree::iterator fn_006d2e00_Tree::fn_006d2e00( iterator _P )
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
