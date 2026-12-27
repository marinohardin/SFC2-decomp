//	tCloakButton.cpp: tCloakButton (original file unknown).

#include "unsorted/tCloakButton.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tCloakSystem.h"
#include "unsorted/tButtonAsset.h"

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

// MATCH-ONLY: a helper with no original address, never called. The constructor is not identified;
// this makes VC6 emit the vftables, and with them the implicit destructor (0x004ca6da), the
// deleting destructor (0x004ca6be) and its adjustor thunks (0x004cad1d, 0x004cad28).
tCloakButton *mEmitCloakButton()
{
	return new tCloakButton;
}

// FUNCTION: STARFLEETOP 0x004ca6be ??_GtCloakButton@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004ca6da ??1tCloakButton@@UAE@XZ

// FUNCTION: STARFLEETOP 0x004ca729
void tCloakButton::vfunction37( tAsset *asset )
{
	tValueBtnAsset *btn = dynamic_cast< tValueBtnAsset * >( asset );
	if ( btn == 0 )
		return;

	tString text;
	// HYPOTHESIS: the asset's text, word and short as tDisableToggle::vfunction37 reads them.
	tString &name = *(tString *)&btn->field_B0[ 0 ];
	// The text is taken out of the asset while tValueBtn loads it, and put back after.
	if ( name.mStrLen() )
	{
		text = name;
		name = "";
	}
	tValueBtn::vfunction37( btn );
	if ( text.mStrLen() )
	{
		int count = (*(std::vector<void*> *)&btn->field_11C.field_08).size();
		unsigned short id = *(unsigned short *)&btn->field_B0[ 0xdc - 0xb0 ];
		field_198.fn_004cc85e( id, *(int *)&btn->field_B0[ 0xd8 - 0xb0 ], text.mCharStr(), count );
		name = text;
	}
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

// The adjustor thunks of the deleting destructor, in the other bases' vftables.
// FUNCTION: STARFLEETOP 0x004cad1d ??_EtCloakButton@@WBBA@AEPAXI@Z

// FUNCTION: STARFLEETOP 0x004cad28 ??_EtCloakButton@@WBIA@AEPAXI@Z
