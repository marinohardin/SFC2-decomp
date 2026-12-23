// Unit:      unsorted/tTransporterSystem.cpp
// Evidence:  class (RTTI .?AVtTransporterSystem@@, vtable 0x0079e448; original file unknown)

#include "unsorted/tTransporterSystem.h"

void fn_0040d372(tMinMaxFloat* value, int param_1, int param_3, const char* name);
void fn_0040e9df(long* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eafc(unsigned char* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ec85(int size, void* value, tSFCStream& buf, unsigned char flags, char* name);

// FUNCTION: STARFLEETOP 0x00455cfe
// FUNCTION: STARFLEETOP 0x00455d1a
tTransporterSystem::~tTransporterSystem()
{
	m_c4.clear();
}

// FUNCTION: STARFLEETOP 0x00455dac
int tTransporterSystem::fn_00455dac()
{
	return field_14 >> 7;
}

// FUNCTION: STARFLEETOP 0x00455db8
int tTransporterSystem::fn_00455db8(int index)
{
	if (index < 25)
		return m_458[index];
	return 0;
}

// FUNCTION: STARFLEETOP 0x00455dcf
tMinMaxFloat* tTransporterSystem::fn_00455dcf(int index)
{
	if (index < 25)
		return &m_d4[index];
	return 0;
}

// FUNCTION: STARFLEETOP 0x00455de9
bool tTransporterSystem::fn_00455de9()
{
	int i = 0;
	if (field_2c->vfunction44() != true) {
		for (; i < fn_00455dac(); i++) {
			if (m_d4[i] == 1.0f && m_458[i] == 1)
				return true;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00455e46
int tTransporterSystem::fn_00455e46()
{
	int count = 0;
	for (int i = 0; i < fn_00455dac(); i++) {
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
