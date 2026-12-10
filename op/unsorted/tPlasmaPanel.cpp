//	tPlasmaPanel.cpp: tPlasmaPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what 0x00491770 needs is declared; the base classes (tArea6Panel among them)
// are not established here.
class tPlasmaPanel
{
public:
	virtual void fn_00491770();

	// HYPOTHESIS: the weapon at +4; the type rests on the slot at offset 0x19c returning an int.
	tBaseWeapon* m_pWeapon;
};

// FUNCTION: STARFLEETOP 0x00491770
void tPlasmaPanel::fn_00491770()
{
	switch ( m_pWeapon->vfunction104() )
	{
	case 0:
		fn_004d3340( "plasmagauge2" );
	case 1:
		fn_004d3340( "plasmagauge3" );
	case 2:
		fn_004d3340( "plasmagauge4" );
	}
}
