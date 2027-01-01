// Unit:      unsorted/fn_00436000.cpp
// Functions: 0x00436006 to 0x004364b6, 37 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/BaseTypes.h"
#include "unsorted/tSafeArray.h"
#include "Tiger/taudiopriority.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tValueBase.h"

class tPath;
class twPath;
class tSession;
class tFSSession;
class tVolIterator;
class tVolIterParent;
class tDirIterator;
class tDirIterParent;
class tPathIterator;
class tPathIterParent;
class tVolume;
class twVolume;
class tDir;
class twDir;

#include "Tiger/tFSSession.h"
#include "Tiger/tCountMap.h"

// tCountMap, tValueCountMap and tCookieManager are declared in Tiger/tCountMap.h, as
// Tiger/tgfsys.cpp uses them too; the pair the maps hold needs the cookie and object types
// complete, which Tiger/tFSSession.h declares. These lines keep the line numbers.

// MATCH-ONLY: tBatterySystem's constructor (STARFLEETOP 0x004364b6) has tValueBase's
// constructor expanded inline and calls tNotifier's (0x004365cd) out of line, where
// tSupplyDockShipInfo's calls tValueBase's out-of-line copy (0x00436633). The constructor is
// declared out of line in unsorted/tValueBase.h and defined inline in this unit only.
inline tValueBase::tValueBase()
{
}

// MATCH-ONLY: the original's destructor body is empty; it only destroys the 256 maps.
// FUNCTION: STARFLEETOP 0x00436006
// FUNCTION: STARFLEETOP 0x00436022
template <> inline
tValueCountMap<tDirIterator,tDirIterParent,std::less<tDirIterator> >::~tValueCountMap()
{
}

// FUNCTION: STARFLEETOP 0x0043603e
// FUNCTION: STARFLEETOP 0x00435fe6
template <>
tCountMap<tDirIterator,tDirIterParent,std::less<tDirIterator> >::~tCountMap()
{
	while (fHead != 0)
	{
		tMapPair *pair = fHead;
		fHead = pair->fNext;
		delete pair;
	}
}

// The cookie manager's destructor is the compiler's own, with the count maps' expanded in it.
// FUNCTION: STARFLEETOP 0x0043605a ??1?$tCookieManager@VtPathIterator@@VtPathIterParent@@@@QAE@XZ

// MATCH-ONLY: the original's destructor body is empty; it only destroys the 256 maps.
// FUNCTION: STARFLEETOP 0x00436097
// FUNCTION: STARFLEETOP 0x004360b3
template <> inline
tValueCountMap<tPathIterator,tPathIterParent,std::less<tPathIterator> >::~tValueCountMap()
{
}

// MATCH-ONLY: never called; the file system's cookie manager, which destroys this member, is in
// unsorted/fn_00435C0F.cpp, and this makes VC6 emit the destructor (0x0043605a) in this unit. An
// array, as its destruction takes the destructor's address where a single object's expands it.
void fn_0043605a_use()
{
	tCookieManager<tPathIterator,tPathIterParent> managers[2];
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//

// FUNCTION: STARFLEETOP 0x004360cf
// FUNCTION: STARFLEETOP 0x00436077
template <>
tCountMap<tPathIterator,tPathIterParent,std::less<tPathIterator> >::~tCountMap()
{
	while (fHead != 0)
	{
		tMapPair *pair = fHead;
		fHead = pair->fNext;
		delete pair;
	}
}

// MATCH-ONLY: the original's destructor body is empty; it only destroys the 256 maps.
// FUNCTION: STARFLEETOP 0x004360eb
// FUNCTION: STARFLEETOP 0x00436107
template <> inline
tValueCountMap<tVolume,twVolume,std::less<tVolume> >::~tValueCountMap()
{
}

// MATCH-ONLY: the original's destructor body is empty; it only destroys the 256 maps.
// FUNCTION: STARFLEETOP 0x0043613f
// FUNCTION: STARFLEETOP 0x0043615b
template <> inline
tValueCountMap<tDir,twDir,std::less<tDir> >::~tValueCountMap()
{
}

// MATCH-ONLY: the original's destructor body is empty; it only destroys the 256 maps.
// FUNCTION: STARFLEETOP 0x00436193
// FUNCTION: STARFLEETOP 0x004361af
template <> inline
tValueCountMap<tPath,twPath,std::less<tPath> >::~tValueCountMap()
{
}

// FUNCTION: STARFLEETOP 0x004361e7
template <>
tCookieManager<tSession,tFSSession>::tCookieManager()
{
	f_00 = 0;
}

// FUNCTION: STARFLEETOP 0x00436212
template <>
tCookieManager<tVolIterator,tVolIterParent>::tCookieManager()
{
	f_00 = 0;
}

// FUNCTION: STARFLEETOP 0x0043623d
template <>
tCookieManager<tDirIterator,tDirIterParent>::tCookieManager()
{
	f_00 = 0;
}

// FUNCTION: STARFLEETOP 0x00436268
template <>
tCookieManager<tPathIterator,tPathIterParent>::tCookieManager()
{
	f_00 = 0;
}

#include "unsorted/tList_00436293.h"
// The list is declared in that header; empty lines keep the line numbers.



















// FUNCTION: STARFLEETOP 0x00436293
void tList_00436293::FUN_00436293()
{
	tNode_00436293	*node = fHead;

	fHead = node->fNext;
	if ( fHead == 0 )
		fTail = 0;
	delete node;
}

// FUNCTION: STARFLEETOP 0x004362b0
template <>
tCookieManager<tVolume,twVolume>::tCookieManager()
{
	f_00 = 0;
}

// FUNCTION: STARFLEETOP 0x004362db
template <>
tCookieManager<tDir,twDir>::tCookieManager()
{
	f_00 = 0;
}

// FUNCTION: STARFLEETOP 0x00436306
template <>
tCookieManager<tPath,twPath>::tCookieManager()
{
	f_00 = 0;
}

// FUNCTION: STARFLEETOP 0x00436331
template <>
tCountMap<tSession,tFSSession,std::less<tSession> >::tCountMap()
{
	fHead = 0;
	fTail = 0;
}

// FUNCTION: STARFLEETOP 0x00436342
template <>
tCountMap<tVolIterator,tVolIterParent,std::less<tVolIterator> >::tCountMap()
{
	fHead = 0;
	fTail = 0;
}

// FUNCTION: STARFLEETOP 0x00436353
template <>
tCountMap<tDirIterator,tDirIterParent,std::less<tDirIterator> >::tCountMap()
{
	fHead = 0;
	fTail = 0;
}

// FUNCTION: STARFLEETOP 0x00436364
template <>
tCountMap<tPathIterator,tPathIterParent,std::less<tPathIterator> >::tCountMap()
{
	fHead = 0;
	fTail = 0;
}

// FUNCTION: STARFLEETOP 0x00436375
template <>
tCountMap<tVolume,twVolume,std::less<tVolume> >::tCountMap()
{
	fHead = 0;
	fTail = 0;
}

// FUNCTION: STARFLEETOP 0x00436386
template <>
tCountMap<tDir,twDir,std::less<tDir> >::tCountMap()
{
	fHead = 0;
	fTail = 0;
}

// FUNCTION: STARFLEETOP 0x00436397
template <>
tCountMap<tPath,twPath,std::less<tPath> >::tCountMap()
{
	fHead = 0;
	fTail = 0;
}

// The destructor (0x004363a8) and its deleting form (0x004363b3) are claimed in this header, which
// unsorted/tAudioPriorityManagerPart.cpp needs too; empty lines keep the line numbers.
#include "unsorted/tSafeArray_tClassTrackingInfo.h"








// MATCH-ONLY: never called; the destructor is inline, so the deleting form expands it, and this
// makes VC6 emit the out-of-line copy (0x004363a8).
#pragma inline_depth(0)
void fn_004363a8_use( tSafeArray<tClassTrackingInfo>* array )
{
	array->tSafeArray<tClassTrackingInfo>::~tSafeArray();
}
#pragma inline_depth()

// HYPOTHESIS: the handle check of the same array, out of line after mDeleteAll; the layout and
// the signed 16-bit use-count compare match tSafeArray's other inlined checks. No symbol names it.
// FUNCTION: STARFLEETOP 0x00436449
template <>
unsigned char tSafeArray<tClassTrackingInfo>::mIsThisIndexValid( unsigned long index )
{
	unsigned long realIndex = index & 0xffff;
	if ( realIndex >= f10 )
		return false;
	return (short)( index >> 16 ) == (short)f08[realIndex] && f04[realIndex] != NULL;
}

#include "unsorted/tBatterySystem.h"
// tBatterySystem and its constructor's third argument are declared in
// unsorted/tBatterySystem.h; empty lines keep the line numbers.

#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration of a static with an empty destructor (0x004bd431); it
// stands before the next object's initializer, so it is written as a function.
// FUNCTION: STARFLEETOP 0x00436493
void fn_00436493()
{
    atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x0090af50; its name is not known.
// FUNCTION: STARFLEETOP 0x004364a4
tMatrix g_0090af50;



















// FUNCTION: STARFLEETOP 0x004364b6
tBatterySystem::tBatterySystem( int param_1, int param_2, fn_004364b6_param3 *param_3, int param_4 )
{
	field_78 = 0;
	field_28 = param_2;
	// HYPOTHESIS: param_1 is the owning ship.
	field_2c = (fn_owner_type*)param_1;
	field_0c = 0x4e;
	field_1c = 10;
	vfunction94( 0, -1 );
	// HYPOTHESIS: dispatched through the vftable, as in tCloakSystem's constructor.
	tIndividualShipSystem* system = this;
	system->vfunction49( param_3->field_8 - field_14 );
	system->vfunction47( param_3->field_4 - field_10 );
	field_80 = 3;
	tMinMaxFloat* charge = &field_9c;
	charge->vfunction3( 0.0f );
	charge->vfunction5( 0.0f );
	charge->vfunction4( (float)( field_14 >> 7 ) );
	field_c0 = 1;
	field_c4 = false;
	field_18 = fn_00453c60( "Battery", 10000, 0 );
}
