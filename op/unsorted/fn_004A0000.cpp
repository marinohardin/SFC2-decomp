//	fn_004A0000.cpp: functions of page 0x004a0000 with no unit or class evidence.
// Evidence:  page (original file unknown)

#include "unsorted/tListMember.h"
#include "unsorted/tActualPlayer.h"
#include "unsorted/tNotifiee.h"

// FUNCTION: STARFLEETOP 0x004a0355
tTransporterStat::tTransporterStat()
{
	m18.m00 = -1;
	m18.m04 = 0;
	m18.m0c = 0;
	m18.m08 = 0;
}

// The body is shared through COMDAT folding with other classes' setters of the word at +8.
// FUNCTION: STARFLEETOP 0x004a037a
void tListMember::vfunction7(tListMember *aMember)
{
    mNext = aMember;
}

// FUNCTION: STARFLEETOP 0x004a0384
inline void tNotifiee::fn_004a0384()
{
	if ( field_0x4 )
		field_0x4->fn_00671410( this );
	field_0x4 = 0;
}

// MATCH-ONLY: emits tNotifiee's vftable, and with it the deleting destructor 0x004a039a; a
// tNotifiee on the stack does that. It has no original address and is never called.
void fn_004a039a_emit()
{
	tNotifiee notifiee;
}

// FUNCTION: STARFLEETOP 0x004a039a ??_GtNotifiee@@UAEPAXI@Z

// MATCH-ONLY: never called; the call kept out of line makes VC6 emit 0x004a0384, which is inline here
// as in the units that expand it.
#pragma inline_depth( 0 )
void fn_emit_004a0384( tNotifiee* p )
{
	p->fn_004a0384();
}
#pragma inline_depth()
