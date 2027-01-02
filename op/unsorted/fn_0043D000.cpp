// Unit:      unsorted/fn_0043D000.cpp
// Functions: 0x0043d192 to 0x0043d35f, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kLayMine.h"
#include "unsorted/tWeaponsOfficerSystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/fn_00510a85_object.h"
#include "unsorted/tValueI.h"
#include "unsorted/tShuttleConversionBase.h"

extern tEntityMgr g_008e1060;
extern long g_0083bb28;	// what a tObfuscatedNumber adds to its value

// HYPOTHESIS: the system is the weapons officer; takes one mine off its count and the
// obfuscated copy.
// FUNCTION: STARFLEETOP 0x0043d192
void __fastcall fn_0043d192(tObject_0044715d_system *system)
{
    tWeaponsOfficerSystem *officer = (tWeaponsOfficerSystem *)system;
    officer->field_d8 = officer->field_d8 - 1;
    officer->field_f4.m00--;
}

// HYPOTHESIS: as 0x0043d192, adding one.
// FUNCTION: STARFLEETOP 0x0043d1b6
void __fastcall fn_0043d1b6(tObject_0044715d_system *system)
{
    tWeaponsOfficerSystem *officer = (tWeaponsOfficerSystem *)system;
    officer->field_d8 = officer->field_d8 + 1;
    officer->field_f4.m00++;
}

// HYPOTHESIS: lays a mine where the ship is, by telling every machine to. It first passes the
// owner's ID to the entity manager when the supply does not agree with its obfuscated copy.
// FUNCTION: STARFLEETOP 0x0043d1da
void tWeaponsOfficerSystem::fn_0043d1da(bool param_1)
{
    tNetMsg_kLayMine msg;
    tEntity* ship = (tEntity*)vfunction33();
    if (ship && !g_00967af4->vfunction4())
    {
        if (field_f4.m00 - g_0083bb28 != field_d8.m18)
            g_008e1060.fn_00423598(vfunction33()->field_1c);
        static tObject_0040ce21 marker("Bthhhht!");
        msg.field_4 = ship->fCurrPos;
        msg.field_14 = param_1 ? 2 : 0;
        msg.field_10 = g_008e1060.mGetNextPlayerID();
        msg.field_15 = 0;
        gNetControl.mQueueMsg(&msg, 0x17, vfunction37(), 0.0);
        if (param_1)
            field_104 = false;
        if (vfunction35())
            g_p0096d5d8->fn_00510a85(6);
    }
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0043d2e7 _$E3

#include "unsorted/fn_0043d2e8_owner.h"









// FUNCTION: STARFLEETOP 0x0043d2e8
char fn_0043d2e8_owner::fn_0043d2e8()
{
	return m_104;
}

// The implicit constructor.
// FUNCTION: STARFLEETOP 0x0043d2ef ??0?$tValueI@VtString@@@@QAE@XZ


// MATCH-ONLY: never called; the implicit destructor is generated here, with inlining on, as in the
// unit that claims it (0x0043ac79).
void fn_0043ac79_use( tValueI<tString> *value )
{
	value->tValueI<tString>::~tValueI<tString>();
}

// MATCH-ONLY: never called; a new with inlining off makes the compiler emit the constructor above
// and the scalar deleting destructor claimed below. Not a function of the original.
#pragma inline_depth(0)
tValueI<tString> *fn_emit_tValueI_tString()
{
	return new tValueI<tString>;
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0043d344
template<>
tValueI<tString>::operator tString()
{
	return m18;
}

// Emitted with the vftable the array above stores.
// FUNCTION: STARFLEETOP 0x0043d35f ??_G?$tValueI@VtString@@@@UAEPAXI@Z
