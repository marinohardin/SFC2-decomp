// Unit:      unsorted/fn_005D5000.cpp
// Functions: 0x005d5377 to 0x005d5a0f, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include "Common/Thread/Optex.h"
#include "unsorted/tShip.h"
#include "unsorted/fn_00460b73_class.h"
#include "unsorted/fn_005d6617_owner.h"

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release, so the compiler knew Leave cannot throw; here that takes the throw().
inline void tOptex::Leave() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections)
			::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
		else if (--fpSharedInfo->fRecurseCount > 0)
			::InterlockedDecrement(&fpSharedInfo->fLockCount);
		else {
			fpSharedInfo->fThreadId = 0;
			if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
				::SetEvent(fEvent);
		}
	}
}

// HYPOTHESIS: class and member names are not recovered; the object is a tOptex with a member at
// +0x64 whose address is taken under the lock.
class fn_005d580b_owner : public tOptex
{
public:
	int*		fn_005d580b();

	char		pad0[0x64 - sizeof(tOptex)];
	int			field_64;
};

// HYPOTHESIS: the 0x1b4-byte object 0x005d4ee3 constructs; its name is not settled.
#include "unsorted/fn_005d4ee3_class.h"








// HYPOTHESIS: the std::auto_ptr at 0x00c38958 that owns it.
extern std::auto_ptr<fn_005d4ee3_class> g_00c38958;

// FUNCTION: STARFLEETOP 0x005d5643
fn_005d4ee3_class *fn_005d5643()
{
	if ( g_00c38958.get() == 0 )
		g_00c38958 = std::auto_ptr<fn_005d4ee3_class>( new fn_005d4ee3_class );
	return g_00c38958.get();
}

// FUNCTION: STARFLEETOP 0x005d580b
int* fn_005d580b_owner::fn_005d580b()
{
	tGuard guard(this);
	return &field_64;
}

// MATCH-ONLY: the object 0x005d4ee3 constructs is the logon object of unsorted/fn_005D6000.cpp
// (a tOptex first), so it is viewed as that class for the lock and the members.
// FUNCTION: STARFLEETOP 0x005d5823
int fn_005d4ee3_class::fn_005d5823()
{
	fn_005d6617_owner* logon = (fn_005d6617_owner*)this;
	tOptex::tGuard guard(logon);
	logon->fn_005d60f0();
	return logon->m_64.fn_005d479b();
}

// HYPOTHESIS: only the slots used are known: the destructor at 0 and a call at +0x14.
class fn_005d5870_session
{
public:
	virtual ~fn_005d5870_session();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
};

class fn_005d5870_listener
{
public:
	virtual ~fn_005d5870_listener();
};

// FUNCTION: STARFLEETOP 0x005d5870
void fn_005d4ee3_class::fn_005d5870()
{
	tOptex::tGuard guard((fn_005d6617_owner*)this);
	if (field_1ac)
		field_1ac->vfunction5();
	if (field_1b0) {
		delete field_1b0;
		field_1b0 = 0;
	}
	if (field_1ac) {
		delete field_1ac;
		field_1ac = 0;
	}
}

// FUNCTION: STARFLEETOP 0x005d58e4
void tShip::fn_005d58e4( int a1 )
{
	field_0x5c = a1;
}

// FUNCTION: STARFLEETOP 0x005d5a0f
int fn_005d4ee3_class::fn_005d5a0f()
{
	fn_005d6617_owner* logon = (fn_005d6617_owner*)this;
	tOptex::tGuard guard(logon);
	((fn_00460b73_class*)&logon->m_4c)->clear();
	logon->m_e4.fn_005d6ef7(100000);
	logon->fn_005d5d88();
	return (int)&logon->m_e4;
}
