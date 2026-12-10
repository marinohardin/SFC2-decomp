//	tHellborePanel.cpp: tHellborePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what 0x004905bc needs is declared; the base classes (tArea6Panel among them)
// are not established here.
class tHellborePanel
{
public:
	virtual void fn_004905bc();

	// HYPOTHESIS: the weapon at +4; the type rests on the slot at offset 0x19c returning an int.
	tBaseWeapon* m_pWeapon;
};

// FUNCTION: STARFLEETOP 0x004905bc
void tHellborePanel::fn_004905bc()
{
	switch ( m_pWeapon->vfunction104() )
	{
	case 0:
		fn_004d3340( "hellgauge2" );
	case 1:
		fn_004d3340( "hellgauge3" );
	case 2:
		fn_004d3340( "hellgauge4" );
	}
}
