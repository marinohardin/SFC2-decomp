// t2DMapControl: a button showing a map.
// Evidence:  class (RTTI: t2DMapControl is a tButton, a tControl; size 0x548; original file unknown)

#include "unsorted/tControl.h"

// HYPOTHESIS: the class of the member at +0x114 has no name in the exe; 0x00685fc0 is called on it
// with the control, and the control's type as the parameter is a guess.
class fn_00685fc0_Object
{
public:
	void fn_00685fc0( tControl *control );
};

// HYPOTHESIS: the base is written as tControl because tButton (tValueBtn.h) does not yet derive
// from it. Only the members the functions written so far need are declared.
class t2DMapControl : public tControl
{
public:
	virtual void vfunction42();

	unsigned char field_e4[ 0x114 - 0xe4 ];	// tButton's part ends at +0x110
	fn_00685fc0_Object field_114;
};

// FUNCTION: STARFLEETOP 0x004ce6bf
void t2DMapControl::vfunction42()
{
	tControl::vfunction42();
	field_114.fn_00685fc0( this );
}
