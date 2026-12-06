// Unit:      unsorted/tFx_FusionCannon.cpp

#include "Tiger/tvectormath.h"

// HYPOTHESIS: the RTTI base tFx_Base is declared only inside another unit, so it is left out here
// and its members up to +0x23 are folded into this class.  Member types and names are guesses.
class tFx_FusionCannon
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12( const tPoint3 &aPoint, const tPoint3 &anotherPoint, long a );

	char m04[0x20];
	tPoint3 m24;
	tPoint3 m30;
	long m3c;
};

// FUNCTION: STARFLEETOP 0x004f46dc
void tFx_FusionCannon::vfunction12( const tPoint3 &aPoint, const tPoint3 &anotherPoint, long a )
{
	vfunction5();
	m24 = aPoint;
	m30 = anotherPoint;
	m3c = a;
}
