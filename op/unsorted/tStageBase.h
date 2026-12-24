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
	bool fn_00694150( const tRect *area );
};

// HYPOTHESIS: the layout is not recovered past tObjBase; only this member is known, and the size
// is not (at least 0x488).
class tStageBase : public tObjBase
{
public:
	virtual ~tStageBase();	// 0x006935b0
	// 0x004d3b8d: slot 31, tObjBase's.
	virtual void vfunction32( const tRect *area );

	char field_60[ 0x464 - sizeof( tObjBase ) ];
	fn_00694150_owner m464;
};

typedef char tStageBase_m464_is_at_0x464[ offsetof( tStageBase, m464 ) == 0x464 ? 1 : -1 ];

#endif
