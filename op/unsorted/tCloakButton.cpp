//	tCloakButton.cpp: tCloakButton (original file unknown).

#include "unsorted/tCloakButton.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tCloakSystem.h"

// HYPOTHESIS: the object at 0x008e1060 is the entity manager.
extern tEntityMgr g_008e1060;

// HYPOTHESIS: a flag holding whether the cloak button flashes; 0x004ca839 compares it.
extern bool g_009254f5;

// FUNCTION: STARFLEETOP 0x004ca6ac
void tCloakButton::vfunction2( bool on )
{
	g_009254f5 = on;
	tFlasher::vfunction2( on );
}

// FUNCTION: STARFLEETOP 0x004ca810
void tCloakButton::vfunction8( const tRect *area )
{
	tValueBtn::vfunction8( area );
	// MATCH-ONLY: the cast; RTTI makes tButton a tControl, but tValueBtn.h declares it on
	// tVisObject, so the state is reached through tControl.
	field_198.fn_004cca05( field_14, area, &field_34, ((tControl *)(tVisObject *)this)->field_70 );
}

// FUNCTION: STARFLEETOP 0x004ca839
void tCloakButton::vfunction30()
{
	// MATCH-ONLY: tControl::vfunction30's body written out; the original calls its two callees here.
	field_74.fn_0067f400( (tVisGroup *)this );
	tObjBase::vfunction30();
	int image = 0;
	if ( field_8 != g_009254f5 )
		tFlasher::vfunction2( g_009254f5 );
	if ( fn_004ca1e5( &field_144, &image, field_70, true ) )
		fn_006849d0( image );
}

// FUNCTION: STARFLEETOP 0x004ca899
void tCloakButton::vfunction43( tPoint pt )
{
	g_009254f5 = false;
	vfunction2( false );
	// MATCH-ONLY: the cast to tControl, as in vfunction8.
	if ( ((tControl *)(tVisObject *)this)->field_70 >= 2 )
		return;
	// MATCH-ONLY: the cast; 0x00525081 is declared on tObject_008e1060, the same global.
	int id = ((tObject_008e1060 *)&g_008e1060)->fn_00525081();
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f( id );
	if ( ship == 0 )
		return;
	tCloakSystem *cloak = ship->field_ad4->vfunction95();
	if ( cloak == 0 )
		return;
	if ( ((tControl *)(tVisObject *)this)->field_70 != 0 )
		cloak->vfunction63();
	else
		cloak->vfunction62();
}
