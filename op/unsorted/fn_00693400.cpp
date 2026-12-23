//	fn_00693400.cpp: functions from 0x00693400 to 0x00693490 (original file unknown).
#include "unsorted/tEvtMgr.h"

// MATCH-ONLY: never called; it makes the compiler emit tEvtMgr's vftable and with it the
// deleting destructor, 0x00693490, whose claim is in tEvtMgr.h.
void fn_00693490_emit()
{
	tEvtMgr manager;
}
