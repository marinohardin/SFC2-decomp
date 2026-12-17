// t2DMapControl: a button showing a map.
// Evidence:  class (RTTI: t2DMapControl is a tButton, a tControl; size 0x548; original file unknown)

#include "Tiger/tstring.h"
#include "unsorted/tControl.h"
#include "unsorted/tSpriteCntl.h"









extern int g_00916f74;	// HYPOTHESIS: the type; the destructor clears it

// HYPOTHESIS: the base is written as tControl because tButton (tValueBtn.h) does not yet derive
// from it. Only the members the functions written so far need are declared.
class t2DMapControl : public tControl
{
public:
	virtual ~t2DMapControl();
	virtual void vfunction42();

	// HYPOTHESIS: tButton's string; it moves to tButton once that derives from tControl.
	tString field_e4;
	unsigned char field_10c[ 0x114 - 0x10c ];	// tButton's part ends at +0x110
	// 0x004c1919 destroys it: a tSpriteCntl.
	tSpriteCntl field_114;
};

// FUNCTION: STARFLEETOP 0x004ce6bf
void t2DMapControl::vfunction42()
{
	tControl::vfunction42();

	field_114.fn_00685fc0( this );
}

// FUNCTION: STARFLEETOP 0x004ce6d5
// FUNCTION: STARFLEETOP 0x004ce6f1
t2DMapControl::~t2DMapControl()
{
	g_00916f74 = 0;
}
