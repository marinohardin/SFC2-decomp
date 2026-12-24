// Unit:      unsorted/fn_005A8373.cpp
// Functions: 0x005a8373 to 0x005a8cb3, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/Thread/Optex.h"
#include "unsorted/fn_005c427c_Owner.h"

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

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005a8373
void fn_005c427c_Owner::fn_005a8373()
{
	tOptex::tGuard guard(&m04);
	FUN_005c427c();
	fn_005a83bb();
}

// HYPOTHESIS: a class with a tOptex at +0x4 guarding the integer fields at +0x20..+0x30 and the
// float fields at +0x34..+0x68; its name and the fields' meaning are not recovered.
class fn_005a8a34_owner {
public:
	long fn_005a8a34();
	long fn_005a8a51();
	long fn_005a8a6e();
	long fn_005a8a8b();
	long fn_005a8aa8();
	float fn_005a8ac5();
	float fn_005a8aeb();
	float fn_005a8b11();
	float fn_005a8b37();
	float fn_005a8b5d();
	float fn_005a8b83();
	float fn_005a8ba9();
	float fn_005a8bcf();
	float fn_005a8bf5();
	float fn_005a8c1b();
	float fn_005a8c41();
	float fn_005a8c67();
	float fn_005a8c8d();
	float fn_005a8cb3();

	long fVtable;
	tOptex fAccess;
	char fn_005a8a34_pad0[0x20 - 0x4 - sizeof(tOptex)];
	long fValue20;
	long fValue24;
	long fValue28;
	long fValue2c;
	long fValue30;
	float fValue34;
	float fValue38;
	float fValue3c;
	float fValue40;
	float fValue44;
	float fValue48;
	float fValue4c;
	float fValue50;
	float fValue54;
	float fValue58;
	float fValue5c;
	float fValue60;
	float fValue64;
	float fValue68;
};

// FUNCTION: STARFLEETOP 0x005a8a34
long fn_005a8a34_owner::fn_005a8a34()
{
	fAccess.Enter();
	long value = fValue20;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8a51
long fn_005a8a34_owner::fn_005a8a51()
{
	fAccess.Enter();
	long value = fValue24;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8a6e
long fn_005a8a34_owner::fn_005a8a6e()
{
	fAccess.Enter();
	long value = fValue28;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8a8b
long fn_005a8a34_owner::fn_005a8a8b()
{
	fAccess.Enter();
	long value = fValue2c;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8aa8
long fn_005a8a34_owner::fn_005a8aa8()
{
	fAccess.Enter();
	long value = fValue30;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8ac5
float fn_005a8a34_owner::fn_005a8ac5()
{
	fAccess.Enter();
	float value = fValue34;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8aeb
float fn_005a8a34_owner::fn_005a8aeb()
{
	fAccess.Enter();
	float value = fValue38;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8b11
float fn_005a8a34_owner::fn_005a8b11()
{
	fAccess.Enter();
	float value = fValue3c;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8b37
float fn_005a8a34_owner::fn_005a8b37()
{
	fAccess.Enter();
	float value = fValue40;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8b5d
float fn_005a8a34_owner::fn_005a8b5d()
{
	fAccess.Enter();
	float value = fValue44;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8b83
float fn_005a8a34_owner::fn_005a8b83()
{
	fAccess.Enter();
	float value = fValue48;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8ba9
float fn_005a8a34_owner::fn_005a8ba9()
{
	fAccess.Enter();
	float value = fValue4c;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8bcf
float fn_005a8a34_owner::fn_005a8bcf()
{
	fAccess.Enter();
	float value = fValue50;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8bf5
float fn_005a8a34_owner::fn_005a8bf5()
{
	fAccess.Enter();
	float value = fValue54;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8c1b
float fn_005a8a34_owner::fn_005a8c1b()
{
	fAccess.Enter();
	float value = fValue58;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8c41
float fn_005a8a34_owner::fn_005a8c41()
{
	fAccess.Enter();
	float value = fValue5c;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8c67
float fn_005a8a34_owner::fn_005a8c67()
{
	fAccess.Enter();
	float value = fValue60;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8c8d
float fn_005a8a34_owner::fn_005a8c8d()
{
	fAccess.Enter();
	float value = fValue64;
	fAccess.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005a8cb3
float fn_005a8a34_owner::fn_005a8cb3()
{
	fAccess.Enter();
	float value = fValue68;
	fAccess.Leave();
	return value;
}
