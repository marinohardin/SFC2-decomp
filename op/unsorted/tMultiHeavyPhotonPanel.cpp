//	tMultiHeavyPhotonPanel.cpp: tMultiHeavyPhotonPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"

// vtable 0x007a048c: slots 4 0x00494a1d, 6, 7 0x00494913 and 8 0x004949c7 overridden.
class tMultiHeavyPhotonPanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
};

// HYPOTHESIS: points at "A6_PHOTONH", the panel's name.
extern const char *g_0084d1ac;

// FUNCTION: STARFLEETOP 0x00494913
void tMultiHeavyPhotonPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d1ac;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
	{
		if ( pWeapon->vfunction64() )
		{
			char type = pWeapon->vfunction66();
			mode = type == 1 ? 3 : type == 3 ? 4 : 2;
		}
		else
			mode = 1;
	}
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other;
		if ( pWeapon->vfunction64() )
		{
			char type = pWeapon->vfunction66();
			other = type == 1 ? 3 : type == 3 ? 4 : 2;
		}
		else
			other = 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_PHOTONH", "PhotonHRadio", mode );
}

// FUNCTION: STARFLEETOP 0x004949f9
void tMultiHeavyPhotonPanel::vfunction7()
{
	fn_004d3340( "A6_PhotonH_Gauge_2" );
	fn_004d3340( "A6_PhotonH_Gauge_3" );
	fn_004d3340( "A6_PhotonH_Gauge_4" );
}
