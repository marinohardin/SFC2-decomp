// Unit:      Source/MetaClient/MetaClientMission/MissionRelayC.cpp
// Functions: 0x005efd2a to 0x005f04b2, 15 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tRelay.h"
class fn_005efe60_object;

// The class tRelay is in unsorted/tRelay.h; empty lines keep the line numbers.













#include "unsorted/tMissionRelayC.h"


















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
