//	fn_00556ab0_Member.h: the container 0x00556ab0 destroys.
// Evidence:  its owners' constructors and destructors (original name and file unknown)

#ifndef fn_00556ab0_Member_h
#define fn_00556ab0_Member_h 1

#include "unsorted/fn_00556ae8_tree.h"

void __fastcall fn_00556ab0(void *object);

// HYPOTHESIS: a container that 0x00556ab0 destroys; its type is not known. The constructor of
// tGetAuctionShipsResponse (0x00556797) writes the byte at +0xc and leaves the rest to 0x00556bc4,
// as the constructor of a library tree does, whose size follows at +0x10.
struct fn_00556ab0_Member
{
	// HYPOTHESIS: the tree's empty allocator and comparison objects.
	struct tAllocator {};
	struct tCompare {};

	// MATCH-ONLY: the library tree's constructor, inline.
	explicit fn_00556ab0_Member( const tCompare& compare = tCompare(), bool multi = false, const tAllocator& allocator = tAllocator() )
		: field_00( allocator ), field_01( compare ), field_0c( multi )
	{
		( (fn_00556ae8_tree*)this )->fn_00556bc4();
	}
	~fn_00556ab0_Member() { fn_00556ab0( this ); }
	// MATCH-ONLY: the library map's assignment, inline, which hands the tree to its own (0x005f3bbb).
	fn_00556ab0_Member& operator=( const fn_00556ab0_Member& other )
	{
		(fn_00556ae8_tree&)*this = (const fn_00556ae8_tree&)other;
		return *this;
	}

	tAllocator field_00;
	tCompare field_01;
	void* field_04;
	void* field_08;
	bool field_0c;
	unsigned int field_10;
};

#endif
