// unsorted/tShieldBtn.cpp

#include "unsorted/tControl.h"

class fn_004a7639_Object;
void fn_0048f689( fn_004a7639_Object *aObject );

// HYPOTHESIS: RTTI gives tShieldBtn : tSystemButton : tVarImageBtn : tValueBtn : tButton :
// tControl. tSystemButton has no shared declaration, so the class sits on tControl here and the
// members between +0xe4 and +0x180 are padding.
class tShieldBtn : public tControl
{
public:
	virtual void vfunction43( tPoint pt );
	// HYPOTHESIS: slots 48 to 52 hold the place of slot 53; their signatures are not known.
	virtual void vfunction48();
	virtual void vfunction49();
	virtual void vfunction50();
	virtual void vfunction51();
	virtual void vfunction52();
	virtual void vfunction53();

	unsigned char field_e4[ 0x180 - 0xe4 ];
	fn_004a7639_Object *field_180;	// HYPOTHESIS: type from the callee's symbol
};

// FUNCTION: STARFLEETOP 0x004d6937
void tShieldBtn::vfunction43( tPoint pt )
{
	field_74.fn_0067f090( (tVisGroup *)this, 2, 0 );
	vfunction42();
	if ( field_180 != 0 )
	{
		fn_0048f689( field_180 );
	}
}

// FUNCTION: STARFLEETOP 0x004d6966
void tShieldBtn::vfunction53()
{
	if ( field_180 != 0 )
	{
		fn_0048f689( field_180 );
	}
}
