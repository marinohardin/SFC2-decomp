//	fn_006e87b0_object.h: an entry of a directory reply.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e87b0_object_h
#define fn_006e87b0_object_h 1

#include <list>
#include "unsorted/fn_006cf2d0_object.h"
#include "unsorted/fn_005d913f_object.h"

// HYPOTHESIS: an entry of a directory reply: its kind ('S' for a service), a time, the named data
// blocks it carries, and its address, which 0x006e87b0 returns.
class fn_006e87b0_object
{
public:
	fn_006cf2d0_object fn_006e87b0() const;

	char m_00[0x8];
	char m_08;
	char m_09[0x37];
	long m_40;
	char m_44[0x10];	// HYPOTHESIS: a block of bytes is held at +0x50; see fn_006E8000.cpp
	std::list<fn_005d913f_object> m_54;
};

#endif
