//	tState_Namespace_Tactical__tCameraMgrEx.cpp: tCameraMgrEx, the tactical camera manager.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tState_Tactical.h"

// HYPOTHESIS: a double global of unknown name, the divisor in slot 2.
extern double g_00918a80;

namespace tState_Namespace_Tactical
{

// HYPOTHESIS: the class of 0x004af1c3 is not named by the exe or the SDK; it holds two points at
// +0 and +0xc, and 0x004af1f4, called on it after they are set, is another of its members.
class fn_004af1c3_Object
{
public:
	void fn_004af1c3( const tPoint3 &arg1, const tPoint3 &arg2 );
	void fn_004af1f4();
	tPoint3 field_00;
	tPoint3 field_0c;
};

// FUNCTION: STARFLEETOP 0x004af1c3
void fn_004af1c3_Object::fn_004af1c3( const tPoint3 &arg1, const tPoint3 &arg2 )
{
	field_00 = arg1;
	field_0c = arg2;
	fn_004af1f4();
}

// FUNCTION: STARFLEETOP 0x004af2f0
void tCameraMgrEx::vfunction2( int arg1 )
{
	for ( int i = 0; i < 6; i++ )
	{
		if ( field_30[i] )
		{
			field_30[i]->vfunction2();
		}
	}
	vfunction8( arg1 );
	field_1d8 = 0;
	field_1dc = 0;
	field_1e0 = -1;
	field_1e4 = -1;
	field_1e8 = -1;
	field_1cc = true;
}

// FUNCTION: STARFLEETOP 0x004af347
void tCameraMgrEx::vfunction15( int arg1 )
{
	field_1e8 = arg1;
}

// FUNCTION: STARFLEETOP 0x004af354
int tCameraMgrEx::vfunction16()
{
	return field_1e8;
}

// FUNCTION: STARFLEETOP 0x004af35b
void tCameraMgrEx::vfunction3( int arg1, int arg2 )
{
	field_1d4 = 1.0 / g_00918a80;
	field_1d0 = (float)arg2 / (float)arg1 * ( 1.0 / g_00918a80 );
}

// FUNCTION: STARFLEETOP 0x004af618
int tCameraMgrEx::vfunction5()
{
	// HYPOTHESIS: the address of a member at +0x10c, type not recovered.
	return (int)&field_104[0x10c - 0x104];
}

// FUNCTION: STARFLEETOP 0x004af61f
int tCameraMgrEx::vfunction6()
{
	// HYPOTHESIS: the address of a member at +0x150, type not recovered.
	return (int)&field_104[0x150 - 0x104];
}

// FUNCTION: STARFLEETOP 0x004af626
bool tCameraMgrEx::vfunction7( tPoint3 *arg1 )
{
	*arg1 = field_15c;
	return field_168;
}

// FUNCTION: STARFLEETOP 0x004af64f
void tCameraMgrEx::vfunction8( int arg1 )
{
	if ( arg1 >= 0 && arg1 < 6 && arg1 != field_48 )
	{
		field_48 = arg1;
		field_2c = field_30[arg1];
		field_16c.Reset();
		field_18c.Reset();
		field_1ac.Reset();
	}
}

// FUNCTION: STARFLEETOP 0x004af6b8
void tCameraMgrEx::vfunction10( bool arg1 )
{
	field_1cc = arg1 != false;
}

// FUNCTION: STARFLEETOP 0x004af6c9
bool tCameraMgrEx::vfunction11()
{
	return field_1cc;
}

// FUNCTION: STARFLEETOP 0x004af6d0
void tCameraMgrEx::vfunction12( int arg1 )
{
	field_16c.fn_004adde5( arg1 );
}

// FUNCTION: STARFLEETOP 0x004af6e2
void tCameraMgrEx::vfunction13( int arg1 )
{
	field_18c.fn_004adde5( arg1 );
}

// FUNCTION: STARFLEETOP 0x004af6f4
void tCameraMgrEx::vfunction14( int arg1 )
{
	field_1ac.fn_004adde5( arg1 );
}

}	// namespace tState_Namespace_Tactical
