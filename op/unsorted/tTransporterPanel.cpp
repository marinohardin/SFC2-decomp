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
#include "Tiger/tstring.h"
#include "Tiger/tstringtag.h"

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
	// The entity whose transporters field_30 shows; 0x0049333a looks it up by the ID that the
	// player's ship returns from slot 11.
	tObject_0042496f *field_40;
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

// Fills the first eight buttons with the kinds of unit the ship's own transporters hold, and the
// last four with those the transporters of the second ship hold.
// FUNCTION: STARFLEETOP 0x0049333a
void tTransporterPanel::fn_0049333a()
{
	tTransporterSystem *system = (tTransporterSystem *)field_04;
	tString name;
	int i;
	tStringGroupTag *names = new tStringGroupTag( "tTransItems" );
	if ( names )
	{
		names->mGetNumElements();
		for ( i = 0; i < 8; i++ )
		{
			if ( field_10[i] )
			{
				field_10[i]->vfunction48( 0 );
				field_10[i]->fn_inline_setItem( 0, 0 );
				field_10[i]->fn_0045f4c2();
			}
		}
		int count = 0;
		for ( i = 0; i < 29; i++ )
		{
			int held = system->fn_00456a73( i );
			if ( held > 0 )
			{
				if ( field_10[count] )
				{
					name = names->mGetString( i );
					field_10[count]->vfunction48( (int)name.mCharStr( 0 ) );
					field_10[count]->fn_inline_setItem( system, i );
					field_10[count]->fn_0045f4c2();
				}
				count++;
				if ( count >= 8 )
					break;
			}
		}
	}

	tEntity *ship = g_008e1060.mGetPlayersControledEntity();
	if ( !ship )
	{
		if ( names )
			delete names;
		return;
	}
	tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f( ship->vfunction12() );
	tTransporterSystem *other = 0;
	field_40 = target;
	if ( target && target->field_0xad4 )
		other = (tTransporterSystem *)( (tShipSystems *)target->field_0xad4 )->vfunction88();
	for ( i = 0; i < 4; i++ )
	{
		if ( field_30[i] )
		{
			field_30[i]->vfunction48( 0 );
			field_30[i]->fn_inline_setItem( 0, 0 );
			field_30[i]->fn_0045f4c2();
		}
	}
	if ( other )
	{
		int count = 0;
		for ( i = 0; i < 29; i++ )
		{
			int held = other->fn_00456a73( i );
			if ( held > 0 && i != 3 )
			{
				if ( field_30[count] )
				{
					name = names->mGetString( i );
					field_30[count]->vfunction48( (int)name.mCharStr( 0 ) );
					// The original hands over the panel's own system here, not the other ship's.
					field_30[count]->fn_inline_setItem( system, i + 0x80 );
					field_30[count]->fn_0045f4c2();
				}
				count++;
				if ( count >= 4 )
					break;
			}
		}
	}
	if ( names )
		delete names;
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
