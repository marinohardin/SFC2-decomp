//	tEvtMgr_00693400.cpp: functions from 0x00693400 to 0x00693490 (original file unknown).
#include "unsorted/tEvtMgr.h"
#include "unsorted/tVisObject.h"

// FUNCTION: STARFLEETOP 0x00693400
bool tEvtMgr::fn_00693400(int arg1, int arg2, int arg3, tObjBase *target, int kind, int *data)
{
	c_tListBox_Base_Event event;
	event.field_00 = 0x15;
	event.field_04 = arg3;
	event.field_08 = kind;
	switch ( kind )
	{
	case 7:
		event.field_0C = (int)data;
		break;
	case 1:
		event.field_0C = *data;
		break;
	}
	event.field_10 = target;
	event.field_14 = arg1;
	if ( target )
	{
		target->vfunction31( &event );
		vfunction4( (fn_006932f0_Event *)&event );
	}
	else
		g_00c69828.fn_006932f0( (fn_006932f0_Event *)&event );
	return true;
}

// HYPOTHESIS: a global with an empty destructor and no constructor; the original code shows
// only its exit registration, so neither its class nor its name is known.
struct g_006934e0_Type
{
	~g_006934e0_Type() {}
};

// FUNCTION: STARFLEETOP 0x006934e0 _$E3
g_006934e0_Type g_006934e0;

// MATCH-ONLY: never called; it makes the compiler emit tEvtMgr's vftable and with it the
// deleting destructor, 0x00693490, whose claim is in tEvtMgr.h.
void fn_00693490_emit()
{
	tEvtMgr manager;
}
