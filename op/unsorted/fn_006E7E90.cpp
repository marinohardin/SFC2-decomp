// Unit:      unsorted/fn_006E7E90.cpp
// Functions: 0x006e7e90 to 0x006e7fa0, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006e4ef0_tree.h"
#include "unsorted/fn_006e7f40_ref.h"

// MATCH-ONLY: never called; VC6 compiles the library string's _Tidy here, before 0x006e7e90 calls it,
// as the original's unit had by then: with _Tidy still unknown it orders the call's argument otherwise.
void fn_006e7e90_tidy_use( std::string* text )
{
	text->~basic_string();
}

// The library's range erase for the tree of 0x006e4ef0.
// FUNCTION: STARFLEETOP 0x006e7e90
fn_006e4ef0_tree::iterator fn_006e4ef0_tree::fn_006e7e90( iterator first, iterator last )
{
	if( size() == 0 || first != begin() || last != end() )
	{
		while( first != last )
			fn_006e8090( first++ );
		return first;
	}
	else
	{
		_Erase( _Root() );
		_Root() = mNil;
		mSize = 0;
		_Lmost() = mHead;
		_Rmost() = mHead;
		return begin();
	}
}

inline fn_006e0520_owner* fn_006e7f40_addref( fn_006e0520_owner* object )
{
	InterlockedIncrement( &object->mRefCount );
	return object;
}

inline void fn_006e7f40_release( fn_006e0520_owner* object )
{
	if( InterlockedDecrement( &object->mRefCount ) <= 0 )
		delete object;
}

// FUNCTION: STARFLEETOP 0x006e7f40
fn_006e0520_owner* fn_006e7f40_ref::fn_006e7f40( fn_006e0520_owner* object )
{
	if( mPtr != object )
	{
		if( mPtr )
			fn_006e7f40_release( mPtr );
		mPtr = object ? fn_006e7f40_addref( object ) : 0;
	}
	return object;
}
