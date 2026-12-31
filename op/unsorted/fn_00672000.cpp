// Unit:      unsorted/fn_00672000.cpp
// Functions: 0x00672130 to 0x006729c0, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <mmsystem.h>

#include "unsorted/tScrollBar.h"	// fn_00672870
#include "Tiger/tstring.h"

extern "C" int atexit(void (*func)(void));

extern unsigned long g_00c68b9c;
extern unsigned long g_00c68ba0;
extern unsigned long g_00c68ba4;

#include "unsorted/fn_004832b3_elem.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/tListIterator_004cf9b3.h"

// HYPOTHESIS: a library set's destructor, as 0x0060fe80; the element type is not recovered. Its
// _Erase (0x00450cb5) is the one of the tree of fn_004832b3_elem, so the set is written on that tree.
class fn_00672130_set : public std::set<fn_004832b3_elem>::_Imp
{
public:
	void	fn_00672130();
	iterator	fn_004d1d6f( iterator it );
	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			_Erase( _Right( next ) );
			next = _Left( next );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the iterator's two operator++, nested as in the library.
	static iterator &	preInc( iterator & it )
	{
		( (tListIterator_004cf9b3 *)&it )->fn_00450ce5();
		return it;
	}
	static iterator	postInc( iterator & it )
	{
		iterator tmp = it;
		preInc( it );
		return tmp;
	}
	// MATCH-ONLY: the library's range erase, which ends in the begin() the original shares
	// between its trees (0x006dc5c0); 0x00450ce5 is the iterator's increment.
	fn_006dc5c0_tree::iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				fn_004d1d6f( postInc( first ) );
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
	// MATCH-ONLY: the library's ~_Tree, inline as in the original's destructor.
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

// FUNCTION: STARFLEETOP 0x00672130
void fn_00672130_set::fn_00672130()
{
	destroy();
}

#include "unsorted/fn_004253c2_iterator.h"
#include "unsorted/fn_004cb90a_tree.h"
#include "unsorted/fn_00425066_tree.h"

// HYPOTHESIS: the value the call at 0x00672850 destroys; its class is not known.
struct fn_00672850_type
{
	void* fn_00672850( unsigned int flags );
};

// HYPOTHESIS: a library tree with the erase 0x004cb68b; its _Erase is 0x004cb9f2.
struct fn_006721f0_tree
{
	struct node
	{
		node *left;
		node *parent;
		node *right;
	};
	class iterator
	{
	public:
		iterator( node *n ) : _Ptr( n ) {}
		iterator &operator++() { ( (fn_004253c2_iterator *)this )->fn_004253c2(); return *this; }
		iterator operator++( int ) { iterator tmp = *this; ++*this; return tmp; }
		bool operator==( const iterator &other ) const { return _Ptr == other._Ptr; }
		bool operator!=( const iterator &other ) const { return !( *this == other ); }
		node *_Ptr;
	};

	std::allocator<node> mAllocator;
	node *mHead;
	node *mNil;
	bool mMulti;
	int mSize;

	// MATCH-ONLY: the library's accessors, _Erase, range erase and ~_Tree, as in 0x0072d270.
	static node *&_Left( node *n ) { return n->left; }
	static node *&_Parent( node *n ) { return n->parent; }
	static node *&_Right( node *n ) { return n->right; }
	node *&_Root() { return _Parent( mHead ); }
	node *&_Lmost() { return _Left( mHead ); }
	node *&_Rmost() { return _Right( mHead ); }
	iterator begin() { return iterator( _Lmost() ); }
	iterator end() { return iterator( mHead ); }
	int size() const { return mSize; }
	void _Freenode( node *n ) { mAllocator.deallocate( n, 1 ); }
	void eraseNodes( node *root )
	{
		for( node *y = root; y != mNil; root = y )
		{
			( (fn_004cb90a_tree *)this )->fn_004cb9f2( (fn_004cb90a_tree::node *)_Right( y ) );
			y = _Left( y );
			( (fn_00672850_type *)( root + 1 ) )->fn_00672850( 0 );
			_Freenode( root );
		}
	}
	fn_006dc5c0_tree::iterator eraseRange( iterator first, iterator last )
	{
		if( size() == 0 || first != begin() || last != end() )
		{
			while( first != last )
				( (fn_004cb90a_tree *)this )->fn_004cb68b( *(fn_004cb90a_tree::iterator *)&( first++ ) );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = mNil;
			mSize = 0;
			_Lmost() = mHead;
			_Rmost() = mHead;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	void destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( mHead );
		mHead = 0;
		mSize = 0;
		_Freenode( mNil );
		mNil = 0;
	}

	void fn_006721f0();
};

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x006721f0
void fn_006721f0_tree::fn_006721f0()
{
	destroy();
}

#include "unsorted/fn_00678ea0_tree.h"
#include "unsorted/fn_00556ae8_tree.h"
#include "unsorted/fn_00558136_tree.h"

// HYPOTHESIS: the value node of a map keyed by tString with a four-byte mapped value, that of the
// map of connectors. A stand-in class, as std::pair<const tString, int>'s _Construct already names
// the copy at 0x0067c4d0.
struct fn_00672800_value
{
	tString	first;
	int		second;
};

class tConnector;

// HYPOTHESIS: the map of the connectors by name (0x00c68b98), which 0x00671d80 fills.
typedef std::map<tString, tConnector *, less_ss> fn_00671d80_map;

// MATCH-ONLY: the library's members that the original calls out of line, declared as specializations,
// so that VC6 calls them and emits no copy of them.
namespace std
{
template<> void _Construct( fn_00672800_value* _P, const fn_00672800_value& _V );	// 0x00672800
}
template<> fn_006373b0_tree::_Nodeptr fn_006373b0_tree::_Buynode( _Nodeptr _Parg, char _Carg );	// 0x006373b0
template<> fn_00671d80_map::_Imp::iterator fn_00671d80_map::_Imp::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );	// 0x00672530
template<> void fn_00684120_tree::iterator::_Dec();	// 0x006847e0

// MATCH-ONLY: the library's _Insert, which the original expands once in 0x006722c0 and calls
// (0x00672530) elsewhere in it, as in 0x00627a80. The rotations are the bodies every tree shares,
// and those, _Buynode and _Construct are called by the names they are claimed under.
struct fn_006722c0_access : public fn_006373b0_tree
{
	void	rotateLeft( _Nodeptr _X ) { ( (fn_00556ae8_tree*)this )->fn_00556fd0( (fn_00556ae8_tree::node*)_X ); }
	void	rotateRight( _Nodeptr _X ) { ( (fn_00558136_tree*)this )->fn_00558526( (fn_00558136_tree::node*)_X ); }
	iterator	insertNode( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
	{
		_Nodeptr _Z = _Buynode( _Y, _Red );
		_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
		std::_Construct( (fn_00672800_value*)&_Value( _Z ), *(const fn_00672800_value*)&_V );
		++_Size;
		if ( _Y == _Head || _X != _Nil || key_compare( _V.first, _Key( _Y ) ) )
		{
			_Left( _Y ) = _Z;
			if ( _Y == _Head )
			{
				_Root() = _Z;
				_Rmost() = _Z;
			}
			else if ( _Y == _Lmost() )
				_Lmost() = _Z;
		}
		else
		{
			_Right( _Y ) = _Z;
			if ( _Y == _Rmost() )
				_Rmost() = _Z;
		}
		for ( _X = _Z; _X != _Root() && _Color( _Parent( _X ) ) == _Red; )
			if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
			{
				_Y = _Right( _Parent( _Parent( _X ) ) );
				if ( _Color( _Y ) == _Red )
				{
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Y ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					_X = _Parent( _Parent( _X ) );
				}
				else
				{
					if ( _X == _Right( _Parent( _X ) ) )
					{
						_X = _Parent( _X );
						rotateLeft( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					rotateRight( _Parent( _Parent( _X ) ) );
				}
			}
			else
			{
				_Y = _Left( _Parent( _Parent( _X ) ) );
				if ( _Color( _Y ) == _Red )
				{
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Y ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					_X = _Parent( _Parent( _X ) );
				}
				else
				{
					if ( _X == _Left( _Parent( _X ) ) )
					{
						_X = _Parent( _X );
						rotateRight( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					rotateLeft( _Parent( _Parent( _X ) ) );
				}
			}
		_Color( _Root() ) = _Black;
		return ( iterator( _Z ) );
	}
};

// The library's insert of the connectors' map, with the first _Insert expanded.
// MATCH-ONLY: written as a specialization, so that the members the original shares between its trees
// are called by the names their addresses have; its own _Insert is 0x00672530.
// HYPOTHESIS: 99.95%; every byte agrees and only the names of the _Construct at 0x00672800 and of the
// _Insert at 0x00672530 differ. The symbol table names both as those of the map of ints, whose own
// are 0x0067c4d0 and 0x00627cb0.
// FUNCTION: STARFLEETOP 0x006722c0
template<> fn_00671d80_map::_Imp::_Pairib fn_00671d80_map::_Imp::insert( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( _Multi )
		return ( _Pairib( *(iterator*)&( (fn_006722c0_access*)this )->insertNode( (fn_006722c0_access::_Nodeptr)_X, (fn_006722c0_access::_Nodeptr)_Y, *(const fn_006722c0_access::value_type*)&_V ), true ) );
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	else
		( (fn_00684120_tree::iterator&)_P )._Dec();
	if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the insert above. Not a function of
// the original.
struct fn_emit_006722c0 : public fn_00671d80_map::_Imp { void use( const value_type& value ); };
#pragma inline_depth( 0 )
void fn_emit_006722c0::use( const value_type& value ) { insert( value ); }
#pragma inline_depth()

// HYPOTHESIS: the _Min of a tree: a node starts with its left pointer and has its nil flag at
// +0x11; the node's value type is not known.
#include "unsorted/fn_006724f0_pair.h"

namespace std
{
// FUNCTION: STARFLEETOP 0x006724f0
pair<fn_006dc5c0_tree::iterator, bool>::pair( const fn_006dc5c0_tree::iterator & _V1, const bool & _V2 ) : first( _V1 ), second( _V2 )
{
}
}

// FUNCTION: STARFLEETOP 0x00672510
char **fn_00672510(char **node)
{
	while (!(*node)[0x11])
		node = (char **)*node;
	return node;
}

// The library's _Insert (<xtree>) of the connectors' map, which the insert above calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; _Construct is called
// by the name it is claimed under.
// HYPOTHESIS: 99.98%; every byte agrees and only the name of the _Construct at 0x00672800 differs. The
// symbol table names it as that of std::pair<const tString, int>; it is claimed on a stand-in below.
// FUNCTION: STARFLEETOP 0x00672530
template<> fn_00671d80_map::_Imp::iterator fn_00671d80_map::_Imp::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	std::_Construct( (fn_00672800_value*)&_Value( _Z ), *(const fn_00672800_value*)&_V );
	++_Size;
	if ( _Y == _Head || _X != _Nil || key_compare( _V.first, _Key( _Y ) ) )
	{
		_Left( _Y ) = _Z;
		if ( _Y == _Head )
		{
			_Root() = _Z;
			_Rmost() = _Z;
		}
		else if ( _Y == _Lmost() )
			_Lmost() = _Z;
	}
	else
	{
		_Right( _Y ) = _Z;
		if ( _Y == _Rmost() )
			_Rmost() = _Z;
	}
	for ( _X = _Z; _X != _Root() && _Color( _Parent( _X ) ) == _Red; )
		if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
		{
			_Y = _Right( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Right( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Lrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Rrotate( _Parent( _Parent( _X ) ) );
			}
		}
		else
		{
			_Y = _Left( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Left( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Rrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Lrotate( _Parent( _Parent( _X ) ) );
			}
		}
	_Color( _Root() ) = _Black;
	return ( iterator( _Z ) );
}

// The tree is in unsorted/fn_00672780_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_00672780_tree.h"















// FUNCTION: STARFLEETOP 0x00672780
fn_00672780_node* fn_00672780_tree::fn_00672780(const unsigned long& key)
{
	fn_00672780_node* x = m04->m04;
	fn_00672780_node* y = m04;
	while (x != m08)
	{
		if (x->m0c < key)
			x = x->m08;
		else
		{
			y = x;
			x = x->m00;
		}
	}
	return y;
}

// FUNCTION: STARFLEETOP 0x006727b0
fn_00672780_node* fn_00672780_tree::fn_006727b0(const unsigned long& key)
{
	fn_00672780_node* x = m04->m04;
	fn_00672780_node* y = m04;
	while (x != m08)
	{
		if (key < x->m0c)
		{
			y = x;
			x = x->m00;
		}
		else
			x = x->m08;
	}
	return y;
}

// HYPOTHESIS: the scalar deleting destructor of the value in the tree of fn_006721f0_tree, a
// tString first (its implicit destructor is 0x004bd853); written as a member, as its caller uses it.
class tCoopThread;

namespace std
{
// FUNCTION: STARFLEETOP 0x006727e0
void _Construct( tCoopThread **_P, tCoopThread *const& _V )
{
	new ((void *)_P) tCoopThread*( _V );
}
}

// The value node is declared above, with the insert that uses it.
namespace std
{
// FUNCTION: STARFLEETOP 0x00672800
template<> void _Construct( fn_00672800_value* _P, const fn_00672800_value& _V )
{
	new ( (void*)_P ) fn_00672800_value( _V );
}
}

// FUNCTION: STARFLEETOP 0x00672850
void* fn_00672850_type::fn_00672850( unsigned int flags )
{
	( (fn_00425066_value*)this )->~fn_00425066_value();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the time of the clock that the three functions below set, stop and restart: the
// stopped time while it is stopped, else the last time plus what has passed since.
// FUNCTION: STARFLEETOP 0x00672870
unsigned long fn_00672870()
{
	unsigned long time = g_00c68ba4;
	if (!time)
	{
		time = timeGetTime();
		unsigned long passed = time - g_00c68ba0;
		g_00c68ba0 = time;
		time = g_00c68b9c + passed;
		g_00c68b9c = time;
	}
	return time;
}

// HYPOTHESIS: notes the time and the value given; the type of the value is not known.
// FUNCTION: STARFLEETOP 0x006728a0
void fn_006728a0(unsigned long value)
{
	g_00c68ba0 = timeGetTime();
	g_00c68b9c = value;
}

// FUNCTION: STARFLEETOP 0x006728c0
void fn_006728c0()
{
	g_00c68ba4 = fn_00672870();
}

// FUNCTION: STARFLEETOP 0x006728d0
void fn_006728d0()
{
	if (g_00c68ba4)
	{
		fn_006728a0(g_00c68ba4);
		g_00c68ba4 = 0;
	}
}

#include "unsorted/tTigerQ3BltPart.h"
// The class is in unsorted/tTigerQ3BltPart.h; empty lines keep the line numbers.







// The class is in unsorted/tQBoxRectListEx.h; empty lines keep the line numbers.
#include "unsorted/tQBoxRectListEx.h"







#include "unsorted/tSysMemSurf.h"
// The class is in unsorted/tSysMemSurf.h; these lines keep the line numbers.
//
//
//
//
//
//

// FUNCTION: STARFLEETOP 0x00672930
tTigerQ3BltPart g_00c68c68;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00672950 is not defined in a unit yet.
void fn_00672950();

// FUNCTION: STARFLEETOP 0x00672940
void fn_00672940()
{
	atexit(fn_00672950);
}

// FUNCTION: STARFLEETOP 0x00672970
tQBoxRectListEx g_00c68c10;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00672990 is not defined in a unit yet.
void fn_00672990();

// FUNCTION: STARFLEETOP 0x00672980
void fn_00672980()
{
	atexit(fn_00672990);
}

// FUNCTION: STARFLEETOP 0x006729b0
tSysMemSurf g_00c68ba8;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006729d0 is not defined in a unit yet.
void fn_006729d0();

// FUNCTION: STARFLEETOP 0x006729c0
void fn_006729c0()
{
	atexit(fn_006729d0);
}
