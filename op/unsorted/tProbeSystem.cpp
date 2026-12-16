#include "unsorted/tProbeSystem.h"

// MATCH-ONLY: as in tBatterySystem's unit, the constructor below has tValueBase's constructor
// expanded inline and calls tNotifier's (0x004365cd) out of line; unsorted/tValueBase.h
// declares it out of line, so it is defined inline in this unit.
inline tValueBase::tValueBase()
{
}

// FUNCTION: STARFLEETOP 0x00449714
tProbeSystem::tProbeSystem(int param_1, int param_2, fn_004364b6_param3 *param_3, int param_4)
{
	field_78 = 0;
	field_28 = param_2;
	// HYPOTHESIS: param_1 is the owning ship.
	field_2c = (fn_owner_type*)param_1;
	field_0c = 0x3e;
	field_1c = 20;
	vfunction94(3, -1);
	tIndividualShipSystem* system = this;
	system->vfunction49(param_3->field_8 - field_14);
	system->vfunction47(param_3->field_4 - field_10);
	m_80 = 0;
	m_84 = (field_14 >> 7) * 5;
	tMinMaxFloat* value = &m_a0;
	value->vfunction4(1.0f);
	value->vfunction3(0.0f);
}

// FUNCTION: STARFLEETOP 0x004497fa
// FUNCTION: STARFLEETOP 0x00449816
tProbeSystem::~tProbeSystem()
{
	// MATCH-ONLY: the body is empty on purpose; both addresses are exact (97 and 28 bytes), the
	// original's work being the compiler's destruction of m_a0, m_84 and the base class.
}
