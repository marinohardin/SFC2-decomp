//	tMinMaxInt.h: tMinMaxInt, the whole-number counterpart of tMinMaxFloat.
// Evidence:  class (RTTI; original file unknown)

#ifndef tMinMaxInt_h
#define tMinMaxInt_h 1

#include "unsorted/tValueBase.h"

// RTTI: tMinMaxInt : tValue<long> (vtable 0x0079c788). HYPOTHESIS: slots 1 to 3 each take one
// integer; tShadowMinMaxRadio passes the value, the minimum and the maximum of another
// tMinMaxInt to them, as tShadowFloat does with tMinMaxFloat's.
class tMinMaxInt : public tValue<long>
{
public:
	// body at 0x0043dfb3
	tMinMaxInt();
	virtual void vfunction2( long param_1 );
	virtual void vfunction3( long param_1 );
	virtual void vfunction4( long param_1 );
	// HYPOTHESIS: slot 4 takes the minimum and the maximum, as tMinMaxFloat's slot 5 does.
	virtual void fn_006716a0( long aMin, long aMax );

	long m1c;
	long m20;
};

#endif	// tMinMaxInt_h
