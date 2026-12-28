//	tStageBase.h
//
//	The base of the stages, the roots of the visual objects. Name and base from the exe's RTTI.
//
#if !defined( tStageBase_h )
#define tStageBase_h

#include <stddef.h>
#include "unsorted/fn_006942d0_owner.h"
#include "unsorted/tVisObject.h"

// HYPOTHESIS: the class of the member at +0x464, by its use a list of dirty rectangles;
// 0x00694150 adds a rectangle to it and returns false for an empty one.
class fn_00694150_owner
{
public:
	// Expanded in tStageBase's constructor (0x006934f0).
	fn_00694150_owner() { ( (fn_006942d0_owner *)this )->fn_006942d0(); }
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

// HYPOTHESIS: the members' types; the offsets are the constructor's (0x006934f0). The size is
// the offset of tMainStage's first member (its constructor, 0x004d3b9f, clears a byte at +0x488).
class tStageBase : public tObjBase
{
public:
	tStageBase();	// 0x006934f0
	virtual ~tStageBase();	// 0x006935b0
	// 0x004d3b8d: slot 31, tObjBase's.
	virtual void vfunction32( const tRect *area );
	// 0x00694030: slot 1, tObjBase's.
	virtual bool vfunction2( tObjBase *a );
	void fn_00693640();	// 0x00693640: makes the stage's surface over the blit part's bits
	// HYPOTHESIS: two further virtuals of the stages, declared non-virtual here: each takes the
	// queued events off tEvtMgr; 0x006939b0 hands each to slot 30 first.
	void fn_00693950();
	void fn_006939b0();
	void fn_004d3c51();	// 0x004d3c51
	bool fn_00693990();	// 0x00693990
	// HYPOTHESIS: a further virtual of the stages (slot 43), declared non-virtual here: draws what
	// lies in the dirty rectangles, or everything, and has the blit part show it.
	void fn_00693a00( bool all );	// 0x00693a00
	bool fn_00693fb0();	// 0x00693fb0
	void fn_00694130();	// 0x00694130: slot 46 of the vftable 0x007b8924

	char field_60[ 4 ];	// HYPOTHESIS: a pointer to an object the stage owns (0x006935b0)
	int field_64[ 0x100 ];
	fn_00694150_owner m464;
	int field_474;
	int field_478;
	bool field_47c;
	int field_480;	// HYPOTHESIS: the type; 0x00673aa0 tests it against zero
	int field_484;	// HYPOTHESIS: the type; 0x00673aa0 tests it against zero
};

typedef char tStageBase_m464_is_at_0x464[ offsetof( tStageBase, m464 ) == 0x464 ? 1 : -1 ];
typedef char tStageBase_size_check[ sizeof( tStageBase ) == 0x488 ? 1 : -1 ];

#endif
