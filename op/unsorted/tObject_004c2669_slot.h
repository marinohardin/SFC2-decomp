//	tObject_004c2669_slot.h: the record tFleetEntry keeps six of.
//	Moved from unsorted/tFleetEntry.cpp so unsorted/fn_004BE773.cpp can define its members.

#ifndef tObject_004c2669_slot_h
#define tObject_004c2669_slot_h 1

#include "unsorted/tVisObject.h"

// HYPOTHESIS: a 0x30-byte record tFleetEntry creates six of; its inline constructor clears
// the fields at +0x18, +0x1c, +0x28 and +0x29.
class tObject_004c2669_slot
{
public:
	// HYPOTHESIS: its destructor is the one at 0x005d80e0, which tFleetEntry's calls.
	~tObject_004c2669_slot();
	tObject_004c2669_slot()
	{
		m_n18 = 0;
		m_b1c = 0;
		m_b28 = 0;
		m_b29 = 0;
	}
	// HYPOTHESIS: names the slot's control and passes it the float and two values, as
	// 0x004c38cc calls it for each slot.
	void fn_004be8ae(const char *pszName, float f, int param_3, int param_4);
	// HYPOTHESIS: starts a move of the named control by an offset; false when there is none.
	bool fn_004be86a( const char *name, float time, int dx, int dy );
	// HYPOTHESIS: updates the slot and says whether it still needs updating, as 0x004c3a36
	// gathers the answers into m_b1b4.
	bool fn_004be8f0();
	// HYPOTHESIS: ends the move when the slot has reached or has no target.
	void fn_004be969();
	// HYPOTHESIS: finds the slot's control by name and says whether there is one.
	bool fn_004be9e7(const char *pszName);	// HYPOTHESIS: a position, a velocity and a target of the move, each x then y; the double
	// at +0x20 is the time of the last step.
	float m_f00;
	float m_f04;
	float m_f08;
	float m_f0c;
	float m_f10;
	float m_f14;
	tObjBase *m_n18;
	bool m_b1c;
	char m_pad1d[0x3];
	double m_d20;
	bool m_b28;
	bool m_b29;
	char m_pad2a[0x6];
};

#endif	// tObject_004c2669_slot_h
