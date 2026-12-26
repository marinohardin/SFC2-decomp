//	tPlayerInfoPanel.h
//
//	Name from the exe's RTTI (.?AVtPlayerInfoPanel@@).
//
#if !defined( tPlayerInfoPanel_h )
#define tPlayerInfoPanel_h

#include <string>
#include <vector>

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tMetaClientPanel.h"
#ifdef TPLAYERINFOPANEL_LOCKED_POINTER
#include "unsorted/tObject_00583828.h"
#endif

class tObject_005391b0;
class c_004280f1;
class tCurrentTime;

namespace nSwitch
{
	class tAsyncProcedure;
};

class tPlayerInfoPanel : public tMetaClientPanel
{
public:
	// 0x005fe8b2; 0x005ff967 allocates 0x120 bytes for it.
	tPlayerInfoPanel();
	virtual ~tPlayerInfoPanel();
	virtual bool fn_slot3();
	virtual void fn_slot4();
	// The members fn_slot4 binds its two callbacks to.
	void fn_005ff6e1( nSwitch::tAsyncProcedure** result );
	void fn_005ff745( nSwitch::tAsyncProcedure** result );
	// HYPOTHESIS: eight unused argument words (the original pops 0x20 bytes); their types are not
	// recovered.
	virtual void fn_slot14( long, long, long, long, long, long, long, long );
	// The vtable at 0x007b5b7c holds 0x005fec24 at +0x38 and this at +0x3c.
	virtual void fn_slot15();
	// The vtable at 0x007b5b7c holds 0x005feaf3 at +0x48 (slot 18) and 0x005febd1 at +0x4c
	// (slot 19); the first passes the results of slots 17 and 16 as the last two arguments of
	// fn_004d3278.

	virtual void fn_slot18();
	virtual void fn_slot19();
	// HYPOTHESIS: takes an element of field_d8 and returns the pointer kept in field_f8.
	void* fn_005ff67b( void* param_1 );
	// HYPOTHESIS: the members 0x005fec3d calls in turn; results, if any, are unused there.
	void fn_005fed98();
	void fn_005fee7f();
	void fn_005fef88();
	void fn_005ff141();
	void fn_005ff35b();
	void fn_005ff451();
	// HYPOTHESIS: the turn-break procedure passes it what 0x0055e60f answers; a result, if any, is unused.
	void fn_005fed42( c_004280f1* param_1 );
	// HYPOTHESIS: answers a copy of the time field_108 guards, so that member wraps a tCurrentTime.
	tCurrentTime fn_005fecdf();
	// HYPOTHESIS: hand the name at this index of field_e8 to fn_004d3331 and fn_004d3340.
	void fn_005ff5bb( long index );
	void fn_005ff61b( long index );
	// HYPOTHESIS: 0x005ff35b passes it such an index and what a ship cache answers. The function
	// pops four words, so its real form is the second one: the 100.0 and 0.0 that 0x005ff35b's text
	// hands to 0x00541a1a are its last two arguments. The first form is only for that call.
	void fn_005ff505( long index, float value );
	void fn_005ff505( long index, float value, float param_3, float param_4 );

protected:
	fn_005717f7_vector field_d8;
	std::vector< std::string > field_e8;
	fn_005717f7_vector field_f8;
	// HYPOTHESIS: the pointee is the class whose Delete instantiation 0x005ff84a is.
#ifndef TPLAYERINFOPANEL_LOCKED_POINTER
	tSingleAccessWrapper< tObject_005391b0 > field_108;
#else	// MATCH-ONLY: for the constructor's unit, which calls the wrapper's constructor under this name.
	tObject_00583828 field_108;
#endif
};

#endif
