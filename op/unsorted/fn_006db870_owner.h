//	fn_006db870_owner.h: shared by fn_006DB000.cpp and fn_006DA000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006db870_owner_h
#define fn_006db870_owner_h 1

#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006d0110_owner.h"

// HYPOTHESIS: the class; only the offsets and the calls on this are recovered.
class fn_006db870_owner
{
public:
	void fn_006db870();

	char	pad00[0x80];
	fn_006d0110_owner*	m_80;
	char	pad84[0x88 - 0x84];
	int	m_88;
	char	pad8c[0x2230 - 0x8c];
	WONAPI::SmartPtr< fn_0046de63_Object >	m_2230;
};

#endif	// fn_006db870_owner_h
