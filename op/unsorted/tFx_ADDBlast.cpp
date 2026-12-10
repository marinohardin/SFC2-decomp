#include "Tiger/tvectormath.h"

// HYPOTHESIS: only the members this unit's function reads are declared. The class is an effect
// whose vtable shares slots with tFx_Base, which has no declaration yet.
class tFx_ADDBlast
{
public:
	virtual void vfunction13();

	char	pad04[0x10 - 0x04];
	float	m10;
	char	pad14[0x28 - 0x14];
	tPoint3	m28;
	char	pad34[0x58 - 0x34];
	tPoint3	m58;
};

// FUNCTION: STARFLEETOP 0x004ec5c3
void tFx_ADDBlast::vfunction13()
{
	tPoint3 delta = m58 - m28;
	m10 = delta.mLength() * 0.5f;
}
