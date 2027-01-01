// Unit:      unsorted/tTransporterSystem.cpp
// Evidence:  class (RTTI .?AVtTransporterSystem@@, vtable 0x0079e448; original file unknown)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tTransporterSystem.h"
#include "unsorted/tBatterySystem.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/tShipSystems.h"

void fn_0040d372(tMinMaxFloat* value, int param_1, int param_3, const char* name);
void fn_0040e9df(long* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eafc(unsigned char* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ec85(int size, void* value, tSFCStream& buf, unsigned char flags, char* name);

// MATCH-ONLY: as in tShuttleBaySystem's unit, the constructor below has tValueBase's constructor
// expanded inline and calls tNotifier's (0x004365cd) out of line; unsorted/tValueBase.h
// declares it out of line, so it is defined inline in this unit.
inline tValueBase::tValueBase()
{
}

// HYPOTHESIS: a global tMatrix at 0x0090b5b8; its name is not known.
// FUNCTION: STARFLEETOP 0x00455b35
// FUNCTION: STARFLEETOP 0x00455b46
tMatrix g_0090b5b8;

// FUNCTION: STARFLEETOP 0x00455b58
tTransporterSystem::tTransporterSystem(int param_1, int param_2, fn_004364b6_param3* param_3, int param_4)
{
	field_28 = param_2;
	// HYPOTHESIS: param_1 is the owning ship.
	field_2c = (fn_owner_type*)param_1;
	field_0c = 0x55;
	field_1c = 20;
	field_78 = 2;
	vfunction94(3, -1);
	// HYPOTHESIS: dispatched through the vftable, as in tCloakSystem's constructor.
	tIndividualShipSystem* system = this;
	system->vfunction49(param_3->field_8 - field_14);
	system->vfunction47(param_3->field_4 - field_10);
	field_c0 = 0;
	field_b0 = 2;
	field_18 = fn_00453c60("Transporters", 10000, 0);
	for (int i = 0; i < 25; i++) {
		tMinMaxFloat* value = &m_d4[i];
		value->vfunction5(0.0f);
		value->vfunction4(1.0f);
		value->vfunction3(0.0f);
		m_458[i] = 2;
	}
	field_b4 = false;
	field_b8 = 0;
	field_bc = 0;
	field_84 = false;
	field_88 = 0.0f;
	field_80 = -1;
	field_90 = true;
	field_8c = 0.0f;
	field_50 = 0.0f;
	field_48 = 0.0;
}

// MATCH-ONLY: the library's range erase claimed at 0x00452794 for points of the same size, by a name
// of its own.
struct fn_00452794_owner : public std::vector<tTransporterHoldItem>
{
	iterator fn_00452794( iterator first, iterator last );
	void clear() { fn_00452794( begin(), end() ); }
};

// FUNCTION: STARFLEETOP 0x00455cfe
// FUNCTION: STARFLEETOP 0x00455d1a
tTransporterSystem::~tTransporterSystem()
{
	((fn_00452794_owner&)m_c4).clear();
}

// FUNCTION: STARFLEETOP 0x00455dac
int tTransporterSystem::dc_GetTransporterCount()
{
	return field_14 >> 7;
}

// FUNCTION: STARFLEETOP 0x00455db8
int tTransporterSystem::dc_GetTransporterStatus(int index)	// streamed as "fTransporterStatus[]"
{
	if (index < 25)
		return m_458[index];
	return 0;
}

// FUNCTION: STARFLEETOP 0x00455dcf
tMinMaxFloat* tTransporterSystem::dc_GetTransporterTimer(int index)	// streamed as "fTransporterTimer[]"
{
	if (index < 25)
		return &m_d4[index];
	return 0;
}

// FUNCTION: STARFLEETOP 0x00455de9
bool tTransporterSystem::dc_HasReadyTransporter()
{
	int i = 0;
	if (field_2c->vfunction44() != true) {
		for (; i < dc_GetTransporterCount(); i++) {
			if (m_d4[i] == 1.0f && m_458[i] == 1)
				return true;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00455e46
int tTransporterSystem::dc_CountReadyTransporters()
{
	int count = 0;
	for (int i = 0; i < dc_GetTransporterCount(); i++) {
		if (m_d4[i] == 1.0f && m_458[i] == 1)
			count++;
	}
	return count;
}

// The status is streamed from the start of m_458 on every pass, as the original does.
// FUNCTION: STARFLEETOP 0x00455e9a
unsigned tTransporterSystem::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	if ((aFlags & 0x08) > 0)
	{
		aFlags = vfunction24((int)&s, aFlags, mode);
		fn_0040ec85(4, &field_b0, s, mode, "fTransporterMissionType");
		fn_0040eafc((unsigned char*)&field_b4, s, mode, "fHitAndRunTargetIsWeapon");
		fn_0040ec85(4, &field_b8, s, mode, "fHitAndRunTarget");
		fn_0040ec85(4, &field_bc, s, mode, "fNumberOfMen");
		fn_0040ec85(4, &field_c0, s, mode, "fTransporterItem");
		for (int i = 0; i < 25; i++)
		{
			fn_0040ec85(4, &m_458, s, mode, "fTransporterStatus[]");
			fn_0040d372(&m_d4[i], (int)&s, mode, "fTransporterTimer[]");
		}
		fn_0040e9df((long*)&field_b0, s, mode, "fTransporterMissionType");
		fn_0040e9df((long*)&field_c0, s, mode, "fTransporterItem");
	}
	else if ((aFlags & 0x20) > 0)
	{
	}
	else if ((aFlags & 0x80) > 0)
	{
		aFlags = vfunction24((int)&s, aFlags, mode);
	}
	else if ((aFlags & 0x40) > 0)
	{
		aFlags = vfunction24((int)&s, aFlags, mode);
	}
	return aFlags;
}

// FUNCTION: STARFLEETOP 0x00455fbf
float tTransporterSystem::vfunction76(float amount, int param_2)
{
	if (field_45) {
		float level = vfunction72();
		if (amount < level) {
			for (int i = 0; i < 25; i++) {
				tMinMaxFloat* value = &m_d4[i];
				value->vfunction3(0.0f);
			}
			return amount;
		} else {
			return amount - level;
		}
	}
	return amount;
}

// FUNCTION: STARFLEETOP 0x0045600f
float tTransporterSystem::vfunction72()
{
	float result = 0.0f;
	if (field_45) {
		int working = fn_00455db3();
		for (int i = 0; i < working; i += 5)
			result += 0.5f;
		return result;
	}
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x0045604d
void tTransporterSystem::vfunction39(float param_1)
{
	field_50 += param_1;
	double now = g_00c7c148;
	if (now - field_48 >= 100000.0) {
		fn_0090be9c_type* source = g_0090be9c;
		field_48 = (double)source->vfunction7() / (double)source->field_20 * 100000.0 + now;
		param_1 = field_50;
		field_50 = 0.0f;
		tRepairableShipSystem::vfunction39(param_1);
		int working = fn_00455db3();
		int damaged = dc_GetTransporterCount() - working;
		for (int i = 0; i < 25; i++) {
			tMinMaxFloat* value = &m_d4[i];
			if (i < damaged) {
				value->vfunction3(0.0f);
				m_458[i] = 3;
			} else if (i < dc_GetTransporterCount()) {
				value->vfunction3(*value + param_1);
				if (m_458[i] == 3)
					m_458[i] = 2;
			} else {
				m_458[i] = 0;
				value->vfunction3(0.0f);
			}
			if (value->m18 == 1.0f && m_458[i] == 2)
				m_458[i] = 1;
		}
		if (field_45) {
			if (field_88 < 0.25f) {
				field_88 += param_1;
			} else {
				bool& ready = field_84;
				if (!ready)
					ready = true;
			}
		} else {
			bool& ready = field_84;
			if (ready)
				ready = false;
		}
		if (field_8c > 0.0f) {
			field_8c -= param_1;
			if (field_8c <= 0.0f) {
				field_90 = true;
				field_8c = 0.0f;
			}
		}
		tEngineeringOfficerSystem* engineer = (tEngineeringOfficerSystem*)((tShipSystems*)field_2c)->vfunction77();
		fn_00456d49(2, engineer->field_b0);
	}
}
