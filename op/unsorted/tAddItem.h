//	tAddItem.h
//
//	The symbol table names 0x00553f6d ??1tAddItem@@QAE@XZ; tGetClientCharacter's destructors
//	(0x00595cda, 0x00595cf6) reach it. RTTI nests a tAddItem in tMetaClientPlayerListPanel
//	(vftable 0x007b5f38, destructor 0x00603a5f); whether they are one class is not yet shown.
//
#if !defined( tAddItem_h )
#define tAddItem_h

#pragma once

#include <vector>
#include "unsorted/fn_00553f02_vector.h"

class tClientCharacter;

// HYPOTHESIS: nested member of tMetaClientPlayerListPanel (destructor 0x00603a5f); 0x10 bytes
// from the response that holds one at +0x10 in fn_00601CA9.cpp. The destructor 0x00553f6d
// destroys 0xf8-byte elements through their virtual destructor, frees the block and clears
// three pointers: the layout and teardown of a std::vector<tClientCharacter>.
class tAddItem
{
public:
	// HYPOTHESIS: the library vector's default constructor, which tGetClientCharacter's
	// constructor (0x00595b91) inlines: it copies the empty allocator and clears the pointers.
	tAddItem( const std::allocator<tClientCharacter>& allocator = std::allocator<tClientCharacter>() ) :
		field_00( allocator ), field_04( 0 ), field_08( 0 ), field_0c( 0 ) {}
	// MATCH-ONLY: the copy is the vector's copy constructor (0x00553f02), called on this object;
	// 0x00553c9e calls it.
	tAddItem( const tAddItem& other )
	{
		((fn_00553f02_vector*)this)->fn_00553f02_vector::fn_00553f02_vector( *(const fn_00553f02_vector*)&other );
	}
	~tAddItem();

	std::allocator<tClientCharacter>	field_00;
	tClientCharacter*	field_04;
	tClientCharacter*	field_08;
	tClientCharacter*	field_0c;
};

typedef char tAddItem_size_is_0x10[ sizeof( tAddItem ) == 0x10 ? 1 : -1 ];

#endif
