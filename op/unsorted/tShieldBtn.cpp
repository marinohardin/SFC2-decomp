// unsorted/tShieldBtn.cpp

#include "unsorted/tVarImageBtn.h"

class fn_004a7639_Object;
void fn_0048f689( fn_004a7639_Object *aObject );

// RTTI gives tShieldBtn : tSystemButton : tVarImageBtn : tValueBtn : tButton : tControl.
// HYPOTHESIS: tSystemButton's +0x180 points to the object passed on (the callee's symbol names
// its type).
// HYPOTHESIS: vfunction49 to vfunction52 hold the place of vfunction53; their signatures are not
// known. vfunction48 (slot 47) is tVarImageBtn's.
class tShieldBtn : public tSystemButton
{
public:
	virtual void vfunction43( tPoint pt );
	virtual void vfunction49();
	virtual void vfunction50();
	virtual void vfunction51();
	virtual void vfunction52();
	virtual void vfunction53();
};




// FUNCTION: STARFLEETOP 0x004d6937
void tShieldBtn::vfunction43( tPoint pt )
{
	field_74.fn_0067f090( (tVisGroup *)this, 2, 0 );
	vfunction42();
	if ( field_180 != 0 )
	{
		fn_0048f689( (fn_004a7639_Object *)field_180 );
	}
}

// FUNCTION: STARFLEETOP 0x004d6966
void tShieldBtn::vfunction53()
{
	if ( field_180 != 0 )
	{
		fn_0048f689( (fn_004a7639_Object *)field_180 );
	}
}
