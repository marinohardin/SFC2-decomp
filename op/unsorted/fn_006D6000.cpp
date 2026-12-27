// Unit:      unsorted/fn_006D6000.cpp
// Functions: 0x006d6200 to 0x006d6fc0, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/MapObject.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_006d6200_Value.h"
#include "unsorted/fn_006d4b60_owner.h"

// HYPOTHESIS: the counted object the value holds, which deletes itself at its last release.
class fn_006d6200_counted
{
public:
	virtual ~fn_006d6200_counted();
	void release()
	{
		if( ::InterlockedDecrement( &m_04 ) <= 0 )
			delete this;
	}

	LONG m_04;
};

// Lets go of the counted object in the value's second field.
// FUNCTION: STARFLEETOP 0x006d6200
void fn_006d6200_Value::fn_006d6200()
{
	if( field_4 )
		reinterpret_cast< fn_006d6200_counted* >( field_4 )->release();
}

#include <stdio.h>

#include "unsorted/fn_006d5c50_owner.h"
#include "unsorted/tObject_006e3240.h"

// HYPOTHESIS: the block's bytes and their number, none without a block.
inline const void* fn_006d6230_data( const tObject_006e15b0* block ) { return block ? block->m08 : 0; }
inline unsigned long fn_006d6230_size( const tObject_006e15b0* block ) { return block ? block->m0c : 0; }

// Writes the list to its file: the number of entries in a byte, then for each its number and the
// bytes of its block.
// FUNCTION: STARFLEETOP 0x006d6230
bool fn_006d5c50_owner::fn_006d6230()
{
	fn_006e0530_lock lock( &field_08 );
	FILE* file = fopen( field_80.c_str(), "wb" );
	if( !file )
		return false;
	unsigned char count = blocks().mList.size();
	fwrite( &count, 1, 1, file );
	for( std::list< tElement_006d6200 >::iterator i = blocks().mList.begin(); i != blocks().mList.end(); ++i )
	{
		fwrite( &(*i).field_0, 4, 1, file );
		fwrite( fn_006d6230_data( (*i).field_4 ), 1, fn_006d6230_size( (*i).field_4 ), file );
	}
	fclose( file );
	return true;
}

// Writes the blocks of the list, no more than 256, with their number in a byte in front.
// FUNCTION: STARFLEETOP 0x006d6320
void fn_006d5c50_owner::fn_006d6320( tObject_006e3240& buffer )
{
	fn_006e0530_lock lock( &field_08 );
	std::list< tElement_006d6200 >::iterator i = blocks().mList.begin();
	int where = buffer.m0c;
	unsigned char count = 0;
	buffer.FUN_006e3390( 1 );
	while( i != blocks().mList.end() && count < 256 )
	{
		buffer.FUN_006e33b0( fn_006d6230_data( (*i).field_4 ), fn_006d6230_size( (*i).field_4 ) );
		++i;
		count++;
	}
	buffer.FUN_006e3530( where, count );
}

// HYPOTHESIS: a counted pointer at +0x5c, read under the lock at +8; the class is not known.
class fn_006d6780_owner
{
public:
	fn_006d4b60_ref< fn_0046de63_Object > fn_006d6780();

	char m_00[ 0x8 ];
	CRITICAL_SECTION field_08;
	char m_20[ 0x5c - 0x20 ];
	fn_006d4b60_ref< fn_0046de63_Object > field_5c;
};

// FUNCTION: STARFLEETOP 0x006d6780
fn_006d4b60_ref< fn_0046de63_Object > fn_006d6780_owner::fn_006d6780()
{
	fn_006e0530_lock lock( &field_08 );
	return field_5c;
}

// HYPOTHESIS: the SDK library match names 0x006d6b60 ~map of map<char, eMapObjectType>. Its erase
// and _Erase are copies of their own, so the original's map differs in type; the key and value
// types are not recovered, and it is written on that map's tree.
class fn_006d6b60_tree : public std::map<char, eMapObjectType>::_Imp
{
public:
	void		fn_006d6b60();
	iterator	fn_006dcfd0( iterator where );
	void		fn_006dd3e0( _Nodeptr root );

	// MATCH-ONLY: the library's _Erase, which the original expanded here, on fn_006dd3e0.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			fn_006dd3e0( _Right( next ) );
			next = _Left( next );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase, on fn_006dcfd0; it ends in the begin() the original
	// shares between its trees (0x006dc5c0).
	fn_006dc5c0_tree::iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				fn_006dcfd0( first++ );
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
	// MATCH-ONLY: the library's ~_Tree, inline as in the original's ~map: one level of nesting
	// less and VC6 expands the last begin().
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

// The map's destructor.
// FUNCTION: STARFLEETOP 0x006d6b60
void fn_006d6b60_tree::fn_006d6b60()
{
	destroy();
}

#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_006dd840_Tree.h"

// HYPOTHESIS: the value the call at 0x006de350 destroys; its class is not known.
#include "unsorted/fn_006de350_type.h"




// HYPOTHESIS: a library tree with the erase 0x006d34a0; its _Erase is 0x006dd840.
class fn_006d6c20_tree : public fn_006d34a0_tree
{
public:
	void	fn_006d6c20();

	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			((fn_006dd840_Tree *)this)->fn_006dd840( (fn_006dd840_Node *)_Right( next ) );
			next = _Left( next );
			((fn_006de350_type *)&_Value( root ))->fn_006de350( 0 );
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
				((fn_006d34a0_Tree *)this)->fn_006d34a0( first++ );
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

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x006d6c20
void fn_006d6c20_tree::fn_006d6c20()
{
	destroy();
}
