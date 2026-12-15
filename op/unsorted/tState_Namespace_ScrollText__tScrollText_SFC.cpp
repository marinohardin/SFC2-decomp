#include "unsorted/tState_Namespace_ScrollText__tScrollText_SFC.h"

// FUNCTION: STARFLEETOP 0x0050b3dc
void tState_Namespace_ScrollText::tScrollText_SFC::vfunction11( float param_1 )
{
	field_2c = param_1 * 0.04;
	vfunction12();
}

extern float g_008586d4;

// FUNCTION: STARFLEETOP 0x0050b3f1
void tState_Namespace_ScrollText::tScrollText_SFC::vfunction12()
{
	field_28 = ( 50.0 - g_008586d4 ) * field_2c;
}

// FUNCTION: STARFLEETOP 0x0050b404
// FUNCTION: STARFLEETOP 0x0050b420
tState_Namespace_ScrollText::tScrollText_SFC::~tScrollText_SFC()
{
	vfunction2();
}
