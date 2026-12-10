//	tAMDPanel.cpp: tAMDPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what 0x0048fde8 needs is declared; the base classes (tArea6Panel among them)
// are not established here.
class tAMDPanel
{
public:
	virtual void fn_0048fde8();

	// HYPOTHESIS: the weapon at +4, as in the other area panels; the type rests on the slot at
	// offset 0x19c.
	tBaseWeapon* m_pWeapon;
};

// FUNCTION: STARFLEETOP 0x0048fde8
void tAMDPanel::fn_0048fde8()
{
	m_pWeapon->vfunction104();
}
