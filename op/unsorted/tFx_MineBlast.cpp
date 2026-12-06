// Unit:      unsorted/tFx_MineBlast.cpp

#include "Tiger/tvectormath.h"

// HYPOTHESIS: the RTTI base tFx_Base is declared only inside another unit, so it is left out here
// and its members are folded into this class.  Member types and names are guesses.
class tFx_MineBlast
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

	virtual void vfunction13();

	char m04[0x0c];
	float m10;
	tPoint3 m14;
	char m20[0x44];
	float m64;
	tPoint3 m68;
	long m74;
};

extern float g_0092f61c;

// FUNCTION: STARFLEETOP 0x004fe2f1
void tFx_MineBlast::vfunction12( const tPoint3 &aPoint, long a, long b )
{
	vfunction5();
	m68 = aPoint;
	m74 = b;
	m14 = m68;
}

// FUNCTION: STARFLEETOP 0x004fe32b
void tFx_MineBlast::vfunction13()
{
	m10 = ( g_0092f61c - m64 ) * 10.0f;
}
