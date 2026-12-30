//	tractor.h: the tractor clump list (tObject_00455897) and its element (tObject_0045565f),
//	defined in Source/shipsys/tractor.cpp, its only includer so far (tEntityShip's units also use the items).

#ifndef tractor_h
#define tractor_h 1

#include "Tiger/tvectormath.h"

// HYPOTHESIS: the list's element class; its destructor is reached through the thunk at
// 0x004555f9.
class tObject_0045565f
{
public:
	// HYPOTHESIS: 0x004555d4 builds an item for its slot number.
	// MATCH-ONLY: throw(); the original's new-expression has no unwind frame.
	tObject_0045565f(int aIndex) throw();
	~tObject_0045565f();
	void dc_RemoveAllEntities();
	// HYPOTHESIS: says whether the ID is among the item's entities.
	bool dc_ContainsEntity(int aID);
	// HYPOTHESIS: 0x004589a0 passes the frame's time to every item that has entities.
	void dc_ComputeMovement(float aElapsed);

	// HYPOTHESIS: laid out like tObject_004557ee (array, count, ...); 0x1c bytes.
	int *field_0x0;
	int field_0x4;
	int field_0x8;
	int field_0xc;
	// HYPOTHESIS: a point, set to zero by the constructor.
	tPoint3 field_0x10;
};

typedef char tObject_0045565f_size_is_0x1c[ sizeof( tObject_0045565f ) == 0x1c ? 1 : -1 ];

// HYPOTHESIS: an owner of a list of heap objects (array, count).
class tObject_00455897
{
public:
	void dc_DeleteClumps();
	// HYPOTHESIS: looks up the list's item for an ID (0 when absent).
	tObject_0045565f *dc_GetClump(int aIndex);
	void dc_EmptyClump(int aClump);
	void dc_CreateClumpForEntity(int aID);
	void dc_AddTractorLinkedEntities(tObject_0045565f *aClump, int aID);
	void dc_MergeClumps(int aID1, int aID2);
	// HYPOTHESIS: a member taking an entity ID (called with this and the first ID).
	void dc_EmptyClumpsWithEntity(int aID);
	void dc_SplitClump(int aID1, int aID2, int aUnused);
	// HYPOTHESIS: makes a new list item (an entity not yet in a clump gets one).
	tObject_0045565f *dc_GetEmptyClump();

	tObject_0045565f **field_0x0;
	int field_0x4;
};

// HYPOTHESIS: 8 bytes; only the members at 0x0 and 0x4 are known (tractor.cpp's functions).
typedef char tObject_00455897_size_is_0x8[ sizeof( tObject_00455897 ) == 0x8 ? 1 : -1 ];

#endif	// tractor_h
