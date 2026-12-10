#include "Tiger/tvectormath.h"

// HYPOTHESIS: only the members and virtual slots this unit's function uses are declared. The RTTI
// base tFx_Base has no header, so its point at +0x14 is declared here; member names are offsets and
// the parameter types are guesses from the copies.
class tFx_ESG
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
	virtual void vfunction12(const tPoint3 &p, int a, int b);

	char	pad04[0x14 - 0x04];
	tPoint3	m14;
	char	pad20[0x24 - 0x20];
	tPoint3	m24;
	int		m30;
};

// FUNCTION: STARFLEETOP 0x004f09d3
void tFx_ESG::vfunction12(const tPoint3 &p, int a, int b)
{
	vfunction5();
	m24 = p;
	m14 = m24;
	m30 = b;
}
