// Unit:      Source/MetaClient/MetaClientMission/MissionRelayC.cpp
// Functions: 0x005efd2a to 0x005f04b2, 15 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tRelay.h"
class fn_005efe60_object;

// The class tRelay is in unsorted/tRelay.h; empty lines keep the line numbers.













class tMissionRelayC : public tRelay
{
public:
	virtual ~tMissionRelayC();
	// HYPOTHESIS: slot 3 of the vtable (0x007b546c); kept as a new virtual under its old symbol.
	virtual bool vfunction4();
	void fn_005f0306( int32u value );

protected:
	int32u field_d0;
	nSwitch::tAddress field_d4;
	int32u field_11c;
	nSwitch::tAddress field_120;
	int32u field_168;
	// HYPOTHESIS: the pointee; a type of its own, so the wrapper's destructor is not 0x0042c72f's.
	tSingleAccessWrapper<fn_005efe60_object> field_16c;
};

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The SDK's inline tOptex destructor, as in every unit; defined before its first use here so the
// compiler knows it cannot throw and sets no unwind state before the call, as in the original.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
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
