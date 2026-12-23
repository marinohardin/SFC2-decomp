// Unit:      unsorted/tTransporterSystem.cpp
// Evidence:  class (RTTI .?AVtTransporterSystem@@, vtable 0x0079e448; original file unknown)

#include "unsorted/tTransporterSystem.h"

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
