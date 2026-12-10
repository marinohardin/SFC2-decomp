//	tTractorPanel.cpp: tTractorPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tIndividualShipSystem.h"

long fn_004d33a8( long arg1, long arg2 );

// HYPOTHESIS: only what 0x0049300d needs is declared; the base classes are not established here.
class tTractorPanel
{
public:
	virtual void fn_0049300d();

	// HYPOTHESIS: the system shown; 0x0049300d calls its slot 63, a bool test.
	tIndividualShipSystem *m_pSystem;
};

// FUNCTION: STARFLEETOP 0x0049300d
void tTractorPanel::fn_0049300d()
{
	if ( !m_pSystem->vfunction64() )
	{
		fn_004d33a8( 0x100ce, 0 );
	}
	else
	{
		fn_004d33a8( 0x100ce, 1 );
	}
}
