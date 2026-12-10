//	tESGLancePanel.cpp: tESGLancePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what 0x00491464 needs is declared; the base classes (tArea6Panel among them)
// are not established here.
class tESGLancePanel
{
public:
	virtual void fn_00491464();

	// HYPOTHESIS: the weapon at +4; the type rests on the slot at offset 0x19c returning an int.
	tBaseWeapon* m_pWeapon;
};

// FUNCTION: STARFLEETOP 0x00491464
void tESGLancePanel::fn_00491464()
{
	switch ( m_pWeapon->vfunction104() )
	{
	case 0:
		fn_004d3340( "ESGLancegauge2" );
	case 1:
		fn_004d3340( "ESGLancegauge3" );
	case 2:
		fn_004d3340( "ESGLancegauge4" );
	}
}
