// Unit:      unsorted/fn_005F1000.cpp
// Functions: 0x005f105c to 0x005f1260, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <time.h>

#include "Common/Thread/Optex.h"
#include "unsorted/tCharacterLogOnCtlrC.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release below, so the compiler knew Leave cannot throw; here that takes the throw().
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

// HYPOTHESIS: the owner is unknown; a lock at +0x118 guards the words at +0x104 and +0x108.
class fn_005f105c_owner
{
public:
	long fn_005f105c();
	long fn_005f107f();

	char	pad00[0x104];
	long	m_104;
	long	m_108;
	char	pad10c[0x118 - 0x10c];
	tOptex	m_118;
};

// FUNCTION: STARFLEETOP 0x005f105c
long fn_005f105c_owner::fn_005f105c()
{
	m_118.Enter();
	long result = m_104;
	m_118.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005f107f
long fn_005f105c_owner::fn_005f107f()
{
	m_118.Enter();
	long result = m_108;
	m_118.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005f10a2
double tCharacterLogOnCtlrC::fn_005f10a2()
{
	field_118.Enter();
	double remaining = field_110 - difftime( time( NULL ), field_10c );
	double result = remaining < 0.0 ? 0.0 : remaining;
	field_118.Leave();
	return result;
}

// HYPOTHESIS: the owner is unknown; a lock at +0x118 guards the bytes at +0xc.
class fn_005f10f4_owner
{
public:
	unsigned char* fn_005f10f4();

	char			pad00[0xc];
	unsigned char	m_0c[0x118 - 0xc];
	tOptex			m_118;
};

// FUNCTION: STARFLEETOP 0x005f10f4
unsigned char* fn_005f10f4_owner::fn_005f10f4()
{
	m_118.Enter();
	unsigned char* result = m_0c;
	m_118.Leave();
	// MATCH-ONLY: two returns, as for 0x005ee30a.
	if( result )
		return result;
	return result;
}

// HYPOTHESIS: the owner is unknown; a lock at +0x118 guards the double at +0x110.
class fn_005f1114_owner
{
public:
	void fn_005f1114( double value );

	char	pad00[0x110];
	double	m_110;
	tOptex	m_118;
};

// FUNCTION: STARFLEETOP 0x005f1114
void fn_005f1114_owner::fn_005f1114( double value )
{
	m_118.Enter();
	m_110 = value;
	m_118.Leave();
}

// MATCH-ONLY: the casts below: 0x005f1114 is claimed above on a stand-in for this class.

// FUNCTION: STARFLEETOP 0x005f113b
void tCharacterLogOnCtlrC::fn_005f113b( double a1 )
{
	tOptex::tGuard guard( &field_118 );

	field_104 = 3;
	field_10c = time( NULL );
	( (fn_005f1114_owner*)this )->fn_005f1114( a1 );
}

// FUNCTION: STARFLEETOP 0x005f119f
void tCharacterLogOnCtlrC::fn_005f119f( double a1 )
{
	tOptex::tGuard guard( &field_118 );

	field_108 = 7;
	field_104 = 3;
	field_10c = time( NULL );
	( (fn_005f1114_owner*)this )->fn_005f1114( a1 );
}

// FUNCTION: STARFLEETOP 0x005f120d
void tCharacterLogOnCtlrC::fn_005f120d( const tClientCharacter& character, int32 code )
{
	tOptex::tGuard guard( &field_118 );

	field_c.fn_0042984d( character );
	field_104 = code;
}

// FUNCTION: STARFLEETOP 0x005f1260
void tCharacterLogOnCtlrC::fn_005f1260( const tClientCharacter& character, int32 code )
{
	tOptex::tGuard guard( &field_118 );

	field_c.fn_0042984d( character );
	field_108 = code;
}
