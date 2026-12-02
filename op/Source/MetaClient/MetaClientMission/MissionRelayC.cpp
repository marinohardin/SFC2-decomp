// Unit:      Source/MetaClient/MetaClientMission/MissionRelayC.cpp
// Functions: 0x005efd2a to 0x005f04b2, 15 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/nSwitch__tAddress.h"

class tObject_005391b0;

// HYPOTHESIS: RTTI names tRelay, the base whose destructor 0x005d3bf7 this class's destructor
// ends in. The lock at +0xb8 is placed in the base because this class does not destroy it; the
// other members are not recovered.
class tRelay
{
public:
	virtual ~tRelay();

protected:
	int8u field_4[0xb8 - 0x4];
	tOptex field_b8;
	int8u field_cc[0xd4 - 0xcc];
};

class tMissionRelayC : public tRelay
{
public:
	virtual ~tMissionRelayC();
	// HYPOTHESIS: bool return; the vtable slots before this one are not recovered, so its
	// position here is not the original's.
	virtual bool vfunction4();
	void fn_005f0306( int32u value );

protected:
	nSwitch::tAddress field_d4;
	int32u field_11c;
	nSwitch::tAddress field_120;
	int32u field_168;
	// HYPOTHESIS: the pointee is the class whose Delete instantiation 0x005ff84a is.
	tSingleAccessWrapper<tObject_005391b0> field_16c;
};

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005efe44
// FUNCTION: STARFLEETOP 0x005efe60
tMissionRelayC::~tMissionRelayC()
{
	tOptex::tGuard guard( &field_b8 );

	field_16c.Delete();
}

// FUNCTION: STARFLEETOP 0x005eff00
bool tMissionRelayC::vfunction4()
{
	field_b8.Enter();
	field_b8.Leave();
	return true;
}

// FUNCTION: STARFLEETOP 0x005f0306
void tMissionRelayC::fn_005f0306( int32u value )
{
	field_b8.Enter();
	field_168 = value;
	field_b8.Leave();
}
