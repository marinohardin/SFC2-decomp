//	tTransporterPanel.cpp: tTransporterPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea6Panel.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tSFCRadio.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tTransporterSystem.h"
#include "unsorted/tTransporterButton.h"

class fn_004d3ef7_object;
bool fn_004d31b2( long arg1, long arg2 );
fn_004d3ef7_object *fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
void fn_004d3340( const char *arg1 );
void fn_004d3306( long arg1 );

// vtable 0x007a07c4: tArea6Panel's slots 4 to 6 overridden (slot 6 by a folded body).
class tTransporterPanel : public tArea6Panel
{
public:
	// HYPOTHESIS: the argument's type; the panel keeps it in the base's weapon pointer, as
	// tTractorPanel does with its system.
	tTransporterPanel( tTransporterSystem *system );	// 0x004931c2
	virtual ~tTransporterPanel();
	virtual void vfunction5( int *p );					// 0x004935d6
	virtual void vfunction6();							// 0x00493318
	virtual void vfunction7();							// 0x005d80e0 (folded)

	// HYPOTHESIS: not virtual: slot 5 is a separate function that only jumps here.
	void fn_0049333a();

	tSFCRadio *field_0c;	// the panel's buttons; slot 4 clears their selection
	tTransporterButton *field_10[8];
	tTransporterButton *field_30[4];
};

// HYPOTHESIS: the panel's name, a pointer to a string (as tTractorPanel's g_0084d194).
extern const char *g_0084d198;
// HYPOTHESIS: the names of the buttons in field_10 and field_30.
extern const char *g_0084d260[8];
extern const char *g_0084d280[4];
// HYPOTHESIS: a global handed to fn_004d3232 as its third argument (as tShieldsPanel's g_00917098).
extern long g_009170a0;

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004931c2
tTransporterPanel::tTransporterPanel( tTransporterSystem *system )
{
	field_08 = g_0084d198;
	field_04 = (tBaseWeapon *)system;
	static fn_0040ce21_type marker( "A6 transporter" );
	field_0c = dynamic_cast<tSFCRadio *>(
		(tVisObject *)fn_004d3232( (long)"mTransporterObjSlots", (long)"A6_TEMPLATE", g_009170a0, 0, 0 ) );
	fn_004d3340( "mTransporterObjSlots" );
	if ( field_0c )
	{
		int i;
		for ( i = 0; i < 8; i++ )
			field_10[i] = dynamic_cast<tTransporterButton *>( field_0c->fn_004bf152( (long)g_0084d260[i] ) );
		for ( i = 0; i < 4; i++ )
			field_30[i] = dynamic_cast<tTransporterButton *>( field_0c->fn_004bf152( (long)g_0084d280[i] ) );
		fn_004d31b2( (long)"mTransporterObjects", 0 );
		fn_004d3340( "mTransporterObjects" );
		fn_0049333a();
	}
}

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
