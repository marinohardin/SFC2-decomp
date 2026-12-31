#include "Common/Thread/Optex.h"
#include <string>
#include "unsorted/fn_005c5062_Holder.h"
// The class is in the header; empty lines keep the line numbers.



































// MATCH-ONLY: inline in the SDK; Optex.h declares it only. The out-of-line copy is claimed in
// unsorted/tClientCharacter.cpp. The throw() tells the first function below that it cannot throw.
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

// FUNCTION: STARFLEETOP 0x005c5062
std::string fn_005c5062_Holder::FUN_005c5062()
{
	tOptex::tGuard guard(&m04);
	return m3b4;
}

// FUNCTION: STARFLEETOP 0x005c50d0
std::string fn_005c5062_Holder::fn_005c50d0()
{
	tOptex::tGuard guard(&m04);
	return m3c4;
}

// FUNCTION: STARFLEETOP 0x005c513e
std::string fn_005c5062_Holder::fn_005c513e()
{
	tOptex::tGuard guard(&m04);
	return m3d4;
}

// FUNCTION: STARFLEETOP 0x005c51ac
std::string fn_005c5062_Holder::fn_005c51ac()
{
	tOptex::tGuard guard(&m04);
	return m3e4;
}

// FUNCTION: STARFLEETOP 0x005c521a
std::string fn_005c5062_Holder::fn_005c521a()
{
	tOptex::tGuard guard(&m04);
	return m3f4;
}

// FUNCTION: STARFLEETOP 0x005c5288
std::string fn_005c5062_Holder::fn_005c5288()
{
	tOptex::tGuard guard(&m04);
	return m404;
}

// FUNCTION: STARFLEETOP 0x005c52f6
std::string fn_005c5062_Holder::fn_005c52f6()
{
	tOptex::tGuard guard(&m04);
	return m414;
}

// FUNCTION: STARFLEETOP 0x005c5364
std::string fn_005c5062_Holder::fn_005c5364()
{
	tOptex::tGuard guard(&m04);
	return m424;
}

// FUNCTION: STARFLEETOP 0x005c53d2
std::string fn_005c5062_Holder::fn_005c53d2()
{
	tOptex::tGuard guard(&m04);
	return m434;
}

// FUNCTION: STARFLEETOP 0x005c5440
std::string fn_005c5062_Holder::fn_005c5440()
{
	tOptex::tGuard guard(&m04);
	return m444;
}

// FUNCTION: STARFLEETOP 0x005c54ae
std::string fn_005c5062_Holder::fn_005c54ae()
{
	tOptex::tGuard guard(&m04);
	return m454;
}

// FUNCTION: STARFLEETOP 0x005c551c
std::string fn_005c5062_Holder::fn_005c551c()
{
	tOptex::tGuard guard(&m04);
	return m464;
}

// FUNCTION: STARFLEETOP 0x005c558a
std::string fn_005c5062_Holder::fn_005c558a()
{
	tOptex::tGuard guard(&m04);
	return m474;
}

#include "unsorted/fn_005c55f8_owner.h"











// FUNCTION: STARFLEETOP 0x005c55f8
int fn_005c55f8_owner::fn_005c55f8()
{
	tOptex::tGuard guard( &m_4 );

	return m_48c;
}

#include "unsorted/fn_005c5618_owner.h"











// FUNCTION: STARFLEETOP 0x005c5618
int fn_005c5618_owner::fn_005c5618()
{
	tOptex::tGuard guard( &m_4 );

	return m_490;
}

#include "unsorted/fn_005c5638_owner.h"











// FUNCTION: STARFLEETOP 0x005c5638
int fn_005c5638_owner::fn_005c5638()
{
	tOptex::tGuard guard( &m_4 );

	return m_494;
}
