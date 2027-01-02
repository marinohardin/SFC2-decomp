// Unit:      Switch/AsyncProcedure.cpp
// Functions: 0x00718910 to 0x00719580, 11 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#define ASYNC_PROCEDURE_MEMBERS	// MATCH-ONLY: this unit uses the lock and state vector
#include "Common/Thread/Optex.h"
// MATCH-ONLY: the Enter that 0x00719580 expands stands on a class that adds nothing to tOptex; 0x00719200 calls the copy at 0x00429717.
class fn_00719580_optex : public tOptex { public: void Enter(); };
#define GUARD_ENTER_OPTEX fn_00719580_optex
#include "unsorted/fn_00429a18_guard.h"
#include "Switch/AsyncProcedure.h"
#include "Common/Exceptions/Validate.h"

// The SDK expands these two members here, as in Common/Thread/ResourceGuard.cpp.
inline void fn_00719580_optex::Enter()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections) {
			::EnterCriticalSection(&fpSharedInfo->fCriticalSection);
		} else if (!TryEnter()) {
			int32u threadId = ::GetCurrentThreadId();
			if (::InterlockedIncrement(&fpSharedInfo->fLockCount) == 1) {
				fpSharedInfo->fThreadId = threadId;
				fpSharedInfo->fRecurseCount = 1;
			} else if (fpSharedInfo->fThreadId == threadId) {
				++fpSharedInfo->fRecurseCount;
			} else {
				::WaitForSingleObject(fEvent, INFINITE);
				fpSharedInfo->fThreadId = threadId;
				fpSharedInfo->fRecurseCount = 1;
			}
		}
	}
}

inline void tOptex::Leave()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections) {
			::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
		} else {
			--fpSharedInfo->fRecurseCount;
			if (fpSharedInfo->fRecurseCount > 0) {
				::InterlockedDecrement(&fpSharedInfo->fLockCount);
			} else {
				fpSharedInfo->fThreadId = 0;
				if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
					::SetEvent(fEvent);
			}
		}
	}
}

using namespace nSwitch;

// MATCH-ONLY: spell out validate so its expression, file and line agree with
// the original checks even where the member names are still provisional.

// MATCH-ONLY: fn_00429a18_guard for the function that calls tOptex::Enter instead of expanding it.
class fn_00719200_guard
{
public:
	fn_00719200_guard( tOptex* optex ) : fOptex( optex ) { Enter(); }
	~fn_00719200_guard() { if( fNeedToLeave ) fOptex->Leave(); }
	void Enter() { fNeedToLeave = true; fOptex->Enter(); }

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// FUNCTION: STARFLEETOP 0x00719200
void tAsyncProcedure::fn_00719200( int32 param_1 )
{
	fn_00719200_guard guard( &field_08 );
	if ( (int8u)vfunction6() )
	{
		nException::tValidationFailed failed( "!IsDead()",
			"F:\\Projects\\Taldren\\Projects\\Switch\\AsyncProcedure.cpp", 194 );
		failed.ReportException();
	}
	int8u stateID = (int8u)param_1;
	if ( stateID >= field_24.size() )
	{
		nException::tValidationFailed failed( "stateID < fStateInfos.size()",
			"F:\\Projects\\Taldren\\Projects\\Switch\\AsyncProcedure.cpp", 196 );
		failed.ReportException();
	}
	field_20 = (int32)field_24[stateID];
}

// FUNCTION: STARFLEETOP 0x00719580
int32 tAsyncProcedure::fn_00719580( int32 param_1 )
{
	fn_00429a18_guard guard( &field_08 );
	if ( field_40 == 0 )
	{
		nException::tValidationFailed failed( "fProcedureID != tAsyncDataHandler::kInvalidProcedureID",
			"F:\\Projects\\Taldren\\Projects\\Switch\\AsyncProcedure.cpp", 233 );
		failed.ReportException();
	}
	return ( (int32u)field_40 << 16 ) | (int16)param_1;
}
