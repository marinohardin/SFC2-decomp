//	tStageBase.h
//
//	The base of the stages, the roots of the visual objects. Name and base from the exe's RTTI.
//
#if !defined( tStageBase_h )
#define tStageBase_h

#include <stddef.h>
#include "unsorted/tVisObject.h"

// HYPOTHESIS: the class of the member at +0x464, by its use a list of dirty rectangles;
// 0x00694150 adds a rectangle to it and returns false for an empty one.
class fn_00694150_owner
{
public:
	// Expanded in tStageBase's destructor (0x006935b0), which stores vftable 0x007b89e8.
	virtual ~fn_00694150_owner()
	{
		field_04.mSet( 0, 0, 0, 0 );
		field_0C = 0;
	}
	bool fn_00694150( const tRect *area );

	tRect field_04;
	int field_0C;
};

// HYPOTHESIS: the layout is not recovered past tObjBase; only this member is known. The size is
// the offset of tMainStage's first member (its constructor, 0x004d3b9f, clears a byte at +0x488).
class tStageBase : public tObjBase
{
public:
	tStageBase();	// 0x006934f0
	virtual ~tStageBase();	// 0x006935b0
	// 0x004d3b8d: slot 31, tObjBase's.
	virtual void vfunction32( const tRect *area );

	char field_60[ 0x464 - sizeof( tObjBase ) ];
	fn_00694150_owner m464;
	char field_474[ 0x480 - 0x474 ];
	int field_480;	// HYPOTHESIS: the type; 0x00673aa0 tests it against zero
	int field_484;	// HYPOTHESIS: the type; 0x00673aa0 tests it against zero
};

typedef char tStageBase_m464_is_at_0x464[ offsetof( tStageBase, m464 ) == 0x464 ? 1 : -1 ];
typedef char tStageBase_size_check[ sizeof( tStageBase ) == 0x488 ? 1 : -1 ];

#endif
