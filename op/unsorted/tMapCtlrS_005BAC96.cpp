// Unit:      unsorted/tMapCtlrS_005BAC96.cpp
// Functions: 0x005bac96 to 0x005bac96, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Common/Log/LogStream.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "unsorted/fn_005c478f_Holder.h"
#include "unsorted/fn_005c5062_Holder.h"

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. The out-of-line copy is claimed in
// unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's release
// below, so the compiler knew Leave cannot throw; here that takes the throw().
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The settings' name of an empire.
// MATCH-ONLY: the casts reach the settings' getters under the names they are claimed with.
// FUNCTION: STARFLEETOP 0x005bac96
std::string tMapCtlrS::fn_005bac96( int32 param_1 )
{
	tOptex::tGuard guard( &m_18 );
	std::string name;

	switch( param_1 )
	{
		case 0:
			name = ( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4e3c();
			break;
		case 1:
			name = ( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4eaa();
			break;
		case 2:
			name = ( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4f18();
			break;
		case 3:
			name = ( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4f86();
			break;
		case 4:
			name = ( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4ff4();
			break;
		case 5:
			name = ( (fn_005c5062_Holder*)&m_d0 )->FUN_005c5062();
			break;
		case 6:
			name = ( (fn_005c5062_Holder*)&m_d0 )->fn_005c50d0();
			break;
		case 7:
			name = ( (fn_005c5062_Holder*)&m_d0 )->fn_005c513e();
			break;
		case 16:
			name = ( (fn_005c5062_Holder*)&m_d0 )->fn_005c51ac();
			break;
		case 8:
			name = ( (fn_005c5062_Holder*)&m_d0 )->fn_005c521a();
			break;
		case 9:
			name = ( (fn_005c5062_Holder*)&m_d0 )->fn_005c5288();
			break;
		case 10:
			name = ( (fn_005c5062_Holder*)&m_d0 )->fn_005c52f6();
			break;
		case 11:
			name = ( (fn_005c5062_Holder*)&m_d0 )->fn_005c5364();
			break;
		case 12:
			name = ( (fn_005c5062_Holder*)&m_d0 )->fn_005c53d2();
			break;
		case 13:
			name = ( (fn_005c5062_Holder*)&m_d0 )->fn_005c5440();
			break;
		case 14:
			name = ( (fn_005c5062_Holder*)&m_d0 )->fn_005c54ae();
			break;
		case 15:
			name = ( (fn_005c5062_Holder*)&m_d0 )->fn_005c551c();
			break;
		case 17:
			name = "Space Monster";
			break;
		case 23:
			name = ( (fn_005c5062_Holder*)&m_d0 )->fn_005c558a();
			break;
		default:
			nLog::error << "Could not find the full empire name for empire #: " << param_1 << nLog::report;
			name = "Mystery Empire";
			break;
	}

	return name;
}
