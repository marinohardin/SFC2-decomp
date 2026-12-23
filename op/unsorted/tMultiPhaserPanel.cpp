//	tMultiPhaserPanel.cpp: tMultiPhaserPanel, the area 6 panel of several phasers.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: points at "A6_PHASER", the panel's name.
extern const char *g_0084d15c;

class tMultiPhaserPanel : public tMultiplePanel
{
public:
	virtual void vfunction8();							// slot 7
};

// FUNCTION: STARFLEETOP 0x004945e4
void tMultiPhaserPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d15c;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
		mode = pWeapon->vfunction64() ? 2 : 1;
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other = pWeapon->vfunction64() ? 2 : 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_PHASER", "PhaserRadio", mode );
	static tObject_0040ce21 marker( "A6 multi phaser" );
}
