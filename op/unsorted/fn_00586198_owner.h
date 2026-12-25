//	unsorted/fn_00586198_owner.h
//
//	The relay built by 0x00586198 (unsorted/fn_00586198.cpp).

#if !defined( fn_00586198_owner_h )
#define fn_00586198_owner_h

#include "unsorted/tRelay.h"

// HYPOTHESIS: the two parts the constructor builds are unknown; only their constructors (0x00582a19,
// 0x005829e7) and the 0x23c bytes the first one takes are evidence.
class fn_00586198_part
{
public:
	fn_00586198_part();
	char m_00[0x23c];
};

class fn_00586198_other
{
public:
	fn_00586198_other();
	~fn_00586198_other();	// 0x005829f3, called by tMissionMatcherRelayS's destructor (0x0058621a)
	char m_00[4];
};

// HYPOTHESIS: a relay (it builds tRelay and sets its own vftable last); the owner's name is not recovered.
class fn_00586198_owner : public tRelay
{
public:
	fn_00586198_owner();
	virtual ~fn_00586198_owner();

	fn_00586198_part *m_d0;
	int m_d4;
	fn_00586198_other m_d8;
};

#endif
