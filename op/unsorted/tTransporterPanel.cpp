//	tTransporterPanel.cpp: tTransporterPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea6Panel.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tSFCRadio.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tTransporterSystem.h"

void fn_004d3306( long arg1 );

// vtable 0x007a07c4: tArea6Panel's slots 4 to 6 overridden (slot 6 by a folded body).
class tTransporterPanel : public tArea6Panel
{
public:
	virtual ~tTransporterPanel();
	virtual void vfunction5( int *p );					// 0x004935d6
	virtual void vfunction6();							// 0x00493318
	virtual void vfunction7();							// 0x005d80e0 (folded)

	tSFCRadio *field_0c;	// HYPOTHESIS: the panel's buttons; slot 4 clears their selection
};

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x0049331e
// FUNCTION: STARFLEETOP 0x00493598
tTransporterPanel::~tTransporterPanel()
{
	fn_004d3306( (long) "mTransporterObjects" );
}

// HYPOTHESIS: a click on the control 0x100d6 sends the transporters off.
// FUNCTION: STARFLEETOP 0x004935d6
void tTransporterPanel::vfunction5( int *p )
{
	if ( g_008e1060.mGetPlayersControledEntity() && *p == 0x100d6 )
	{
		tEntity *ship = g_008e1060.mGetPlayersControledEntity();
		if ( ship )
		{
			// HYPOTHESIS: the ship's systems sit at +0xad4, as in tEntityShip.
			tTransporterSystem *system = (tTransporterSystem *)( *(tShipSystems **)( (char *)ship + 0xad4 ) )->vfunction88();
			if ( system )
			{
				if ( system->field_c0 > 0x80 )
					system->field_b0 = 5;
				else
					system->field_b0 = 6;
				field_0c->fn_004bf1d1();
				system->fn_00456276();
				static fn_0040ce21_type marker( "Whir.. Click click clik." );
			}
		}
	}
}
