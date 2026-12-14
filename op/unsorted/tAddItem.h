//	tAddItem.h
//
//	The symbol table names 0x00553f6d ??1tAddItem@@QAE@XZ; tGetClientCharacter's destructors
//	(0x00595cda, 0x00595cf6) reach it. RTTI nests a tAddItem in tMetaClientPlayerListPanel
//	(vftable 0x007b5f38, destructor 0x00603a5f); whether they are one class is not yet shown.
//
#if !defined( tAddItem_h )
#define tAddItem_h

#pragma once

class tClientCharacter;

// HYPOTHESIS: nested member of tMetaClientPlayerListPanel (destructor 0x00603a5f); 0x10 bytes
// from the response that holds one at +0x10 in fn_00601CA9.cpp. The destructor 0x00553f6d
// destroys 0xf8-byte elements through their virtual destructor, frees the block and clears
// three pointers: the layout and teardown of a std::vector<tClientCharacter>.
class tAddItem
{
public:
	~tAddItem();

	int8u				field_00;
	tClientCharacter*	field_04;
	tClientCharacter*	field_08;
	tClientCharacter*	field_0c;
};

typedef char tAddItem_size_is_0x10[ sizeof( tAddItem ) == 0x10 ? 1 : -1 ];

#endif
