#include "unsorted/tBaseWeapon.h"

// FUNCTION: STARFLEETOP 0x00606efd
void tBaseWeapon::vfunction145(int param_1)
{
    field_d0 = param_1;
}


#include <string>
#include "Common/Thread/Optex.h"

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

class fn_00606f87_owner;

// HYPOTHESIS: the 0x47c-byte object built by fn_00606f87 is unnamed; its constructor takes the owner.
class fn_00606f87_object
{
public:
	fn_00606f87_object( fn_00606f87_owner *owner );

	char	m_pad[0x47c];
};

// HYPOTHESIS: the owner is unknown; it holds an optex at +0xb8 and a string at +0xd4.
class fn_00606f87_owner
{
public:
	void fn_00606f0a( std::string value );
	std::string fn_00606f4b() const;
	void fn_00606f87( fn_00606f87_object **out );

	char	pad00[0xb8];
	tOptex	m_b8;
	char	pad_cc[0xd4 - 0xb8 - 0x14];
	std::string	m_d4;
};

// FUNCTION: STARFLEETOP 0x00606f0a
void fn_00606f87_owner::fn_00606f0a( std::string value )
{
	m_d4 = value;
}

// FUNCTION: STARFLEETOP 0x00606f4b
std::string fn_00606f87_owner::fn_00606f4b() const
{
	return m_d4;
}

// FUNCTION: STARFLEETOP 0x00606f87
void fn_00606f87_owner::fn_00606f87( fn_00606f87_object **out )
{
	tOptex::tGuard guard( &m_b8 );

	*out = new fn_00606f87_object( this );
}
