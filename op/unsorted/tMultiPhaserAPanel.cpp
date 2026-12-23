//	tMultiPhaserAPanel.cpp: tMultiPhaserAPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: points at "A6_PHASERA", the panel's name.
extern const char *g_0084d1a0;

// HYPOTHESIS: slots as in tMultiPhaserBPanel: 4 0x00494ec8, 6, 7 0x00494df3 and 8 0x00494e8c
// overridden.
class tMultiPhaserAPanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
};

// FUNCTION: STARFLEETOP 0x00494df3
void tMultiPhaserAPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d1a0;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
		mode = pWeapon->vfunction64() ? 2 : 1;
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other =pWeapon->vfunction64() ? 2 : 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_PHASERA", "PhaserARadio", mode );
	static tObject_0040ce21 marker( "A6 multi phaserA" );
}

// FUNCTION: STARFLEETOP 0x00494f96
void tMultiPhaserAPanel::vfunction7()
{
	fn_004d3340( "A6_PhaserA_Gauge_2" );
	fn_004d3340( "A6_PhaserA_Gauge_3" );
	fn_004d3340( "A6_PhaserA_Gauge_4" );
}
