//	tShipSettings.h: tShipSettings, whose functions are in unsorted/tShipSettings.cpp.

#if !defined( tShipSettings_h )
#define tShipSettings_h

#include "Common/Thread/Optex.h"

// Only the members the constructor and destructor show are declared.
class tShipSettings
{
public:
	tShipSettings();
	virtual ~tShipSettings();

	// HYPOTHESIS: a member of this class, since 0x0058d7fa calls it on its tShipSettings.
	void fn_0058f952();

	// HYPOTHESIS: a lock at +0x4, destroyed by the destructor; the member's name is not recovered.
	tOptex m04;
	// HYPOTHESIS: member names and types are not recovered.
	long m18;
	long m1c;
	float m20;
	long m24;
	long m28;
};

#endif
