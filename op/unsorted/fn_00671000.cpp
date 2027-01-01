//	fn_00671000.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#define XSTRING_OUT_OF_LINE_ERASE	// MATCH-ONLY: this unit emits none of std::string's members
#define XSTRING_OUT_OF_LINE_FREEZE
#define XSTRING_OUT_OF_LINE_GROW
#include "unsorted/fn_00671900_tree.h"
#include "unsorted/tNotifiee.h"
#include "unsorted/tValueBase.h"
#include "unsorted/fn_004832b3_elem.h"
#include "unsorted/fn_004d1fcf_owner.h"
#include "unsorted/fn_00672780_tree.h"
#include "unsorted/tListIterator_004cf9b3.h"
#include "Common/DataStore/Streamable.h"
namespace std { template<> void _Construct( pair<const type_info* const, nDataStore::tStreamable::tObjectIDInfo>* _P, const pair<const type_info* const, nDataStore::tStreamable::tObjectIDInfo>& _V ); }	// MATCH-ONLY: called (0x006fa1b0), never emitted here

// HYPOTHESIS: tNotifier's set, on the tree of fn_004832b3_elem, whose _Erase (0x00450cb5) the
// original shares with it.
class fn_00671410_tree : public std::set<fn_004832b3_elem>::_Imp
{
public:
	// MATCH-ONLY: the library's _Erase by its address: called by its own name here, VC6 emits a copy of it.
	void	fn_00450cb5( _Nodeptr root );
	// MATCH-ONLY: the library's _Inc, with the _Min (0x00672510) the original calls.
	static __forceinline void	inc( _Nodeptr & _Ptr )
	{
		if ( !( (fn_004d1fcf_node *)_Right( _Ptr ) )->isnil )
			_Ptr = (_Nodeptr)fn_00672510( (char **)_Right( _Ptr ) );
		else
		{
			_Nodeptr _P;
			while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
				_Ptr = _P;
			if ( _Right( _Ptr ) != _P )
				_Ptr = _P;
		}
	}
	// MATCH-ONLY: the library's std::_Distance over the two iterators.
	static __forceinline void	distance( iterator _F, iterator _L, size_type & _N )
	{
		for ( ; _F != _L; inc( (_Nodeptr &)_F ) )
			++_N;
	}
	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			fn_00450cb5( _Right( next ) );
			next = _Left( next );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase, with the single-element erase the original shares
	// between its trees (0x004d1d6f).
	iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				( (fn_004d1fcf_owner *)this )->fn_004d1d6f( ( (fn_004d1fcf_owner::iterator &)first )++ );
			return first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return begin();
		}
	}
	// MATCH-ONLY: the library's erase of a key; the bounds are 0x00672780 and 0x006727b0.
	size_type	eraseKey( const unsigned long & key )
	{
		iterator last( (_Nodeptr)( (fn_00672780_tree *)this )->fn_006727b0( key ) );
		iterator first( (_Nodeptr)( (fn_00672780_tree *)this )->fn_00672780( key ) );
		size_type _N = 0;
		distance( first, last, _N );
		eraseRange( first, last );
		return _N;
	}
	// MATCH-ONLY: the library's clear.
	void	eraseAll()
	{
		eraseRange( begin(), end() );
	}
	// MATCH-ONLY: one inline level more, at which VC6 leaves _Erase a call.
	void	eraseRoot( _Nodeptr root )
	{
		fn_00450cb5( root );
	}
	// MATCH-ONLY: the library's range erase again, with _Erase called as in ~tNotifier.
	void	eraseRangeCall( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				( (fn_004d1fcf_owner *)this )->fn_004d1d6f( ( (fn_004d1fcf_owner::iterator &)first )++ );
		}
		else
		{
			eraseRoot( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
		}
	}
	// MATCH-ONLY: the library's ~_Tree.
	void	destroy()
	{
		eraseRangeCall( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

// MATCH-ONLY: the destructor of tNotifier's set, on the tree above.
template<> inline std::_Tree<tNotifiee *, tNotifiee *, std::set<tNotifiee *>::_Kfn, std::less<tNotifiee *>, std::allocator<tNotifiee *> >::~_Tree()
{
	( (fn_00671410_tree *)this )->destroy();
}

#define TNOTIFIER_DESTRUCTOR_IN_UNIT 1
#include "unsorted/tNotifier_dtor.h"	// 0x006711c0

// HYPOTHESIS: the second argument is not used; the body passes only the first to each tNotifiee.
// FUNCTION: STARFLEETOP 0x006712c0
void tNotifier::fn_006712c0( long arg1, long arg2 )
{
	for( std::set<tNotifiee *>::iterator it = m04.begin(); it != m04.end(); ++it )
		(*it)->vfunction1( arg1 );
}

// Adds the notifiee to the set and tells it at once.
// MATCH-ONLY: the set is reached through the tree whose _Insert (0x00671ee0) the original shares.
// FUNCTION: STARFLEETOP 0x00671300
void tNotifier::fn_00671300( tNotifiee *aNotifiee )
{
	aNotifiee->field_0x4 = this;
	( (fn_00671900_tree *)&m04 )->insertValue( *(const fn_00671900_tree::value_type *)&aNotifiee );
	aNotifiee->vfunction1( 1 );
}

// Tells the notifiee, then drops it from the set.
// FUNCTION: STARFLEETOP 0x00671410
void tNotifier::fn_00671410( tNotifiee *aNotifiee )
{
	aNotifiee->vfunction1( 2 );
	( (fn_00671410_tree *)&m04 )->eraseKey( *(const unsigned long *)&aNotifiee );
	aNotifiee->field_0x4 = 0;
}

// Tells every notifiee, then empties the set.
// FUNCTION: STARFLEETOP 0x00671520
void tNotifier::fn_00671520()
{
	for( std::set<tNotifiee *>::iterator it = m04.begin(); it != m04.end(); ( (tListIterator_004cf9b3 *)&it )->fn_00450ce5() )
	{
		tNotifiee *notifiee = *it;
		notifiee->vfunction1( 2 );
		notifiee->field_0x4 = 0;
	}
	( (fn_00671410_tree *)&m04 )->eraseAll();
}
