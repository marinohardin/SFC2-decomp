// Unit:      unsorted/tFx_Explosion.cpp

#include "Tiger/tvectormath.h"

// HYPOTHESIS: the RTTI base tFx_Base is declared only inside another unit, so it is left out here
// and its members up to +0x20 are folded into this class.  Member types and names are guesses.
class tFx_Explosion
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
	virtual void vfunction12( const tPoint3 &aPoint, long a, long b );

	char m04[0x10];
	tPoint3 m14;
	tPoint3 m20;
	long m2c;
};

// FUNCTION: STARFLEETOP 0x004f2a10
void tFx_Explosion::vfunction12( const tPoint3 &aPoint, long a, long b )
{
	vfunction5();
	m20 = aPoint;
	m2c = b;
	m14 = m20;
}
