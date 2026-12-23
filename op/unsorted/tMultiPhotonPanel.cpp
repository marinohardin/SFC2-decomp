//	tMultiPhotonPanel.cpp: tMultiPhotonPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: points at "A6_PHOTON", the panel's name.
extern const char *g_0084d164;

// vtable 0x007a0464: slots 4 0x0049565d, 6, 7 0x00495548 and 8 0x004955fc overridden.
class tMultiPhotonPanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
};

// FUNCTION: STARFLEETOP 0x00495548
void tMultiPhotonPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d164;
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
	fn_004d3564( "A6_PHOTON", "PhotonRadio", mode );
}

// FUNCTION: STARFLEETOP 0x0049562d
void tMultiPhotonPanel::vfunction7()
{
	fn_004d3340( "A6_Photon_Gauge_1" );
	fn_004d3340( "A6_Photon_Gauge_2" );
	fn_004d3340( "A6_Photon_Gauge_3" );
	fn_004d3340( "A6_Photon_Gauge_4" );
}
