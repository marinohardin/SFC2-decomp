// Unit:      unsorted/fn_005D5000.cpp
// Functions: 0x005d5377 to 0x005d5a0f, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define WONAPI_REFCOUNT_COUNT	// MATCH-ONLY: see unsorted/tWONMemberCallback.h
#include <memory>
#include "unsorted/WONAPI__ServerContext.h"
#include "Common/Settings.h"
#include "Common/Thread/Optex.h"
#include "unsorted/tShip.h"
#include "unsorted/tObject_0042772f.h"
#include "unsorted/fn_00460b73_class.h"
#include "unsorted/fn_005d6617_owner.h"
#include "unsorted/fn_005da821_owner.h"

// The SDK's inline destructor, which Optex.h declares only; the calls go to the game's copy
// (0x004296c8). MATCH-ONLY: throw() keeps the unwind state that 0x005d5482 does not store.
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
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

// HYPOTHESIS: the 0x1b4-byte object 0x005d4ee3 constructs; its name is not settled.
#include "unsorted/fn_005d4ee3_class.h"

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the
// tInterlockedType destructor in 0x005d5482 is expanded for field_144 and field_124 and stays a
// call for the other six statuses, as in the original; what used that budget is not recovered.
inline int fn_005d5482_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// The first function here to release a guard: the compiler has not compiled Leave yet and stores
// the unwind state ahead of the release, which the functions below do not.
// This is 0x005d5482, byte for byte, left unclaimed: 0x005d6ad5 and 0x005d6b1f
// (unsorted/fn_005D6000.cpp) call that address as the destructor of
// tInterlockedType<WONAPI::WONStatus>, and the claim needs those calls to name this class first.
// The six status calls here give that same name to 0x005d6ee6, which is claimed as
// tInterlockedScalar<WONAPI::WONStatus>'s.
fn_005d4ee3_class::~fn_005d4ee3_class()
{
	tOptex::tGuard guard( this );
	fn_005d5870();
	fn_005d5482_budget( (const int*)this );
	fn_005d5482_budget( (const int*)this );
	fn_005d5482_budget( (const int*)this );
	fn_005d5482_budget( (const int*)this );
	fn_005d5482_budget( (const int*)this );
	fn_005d5482_budget( (const int*)this );
}

// Inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is claimed in
// unsorted/tClientCharacter.cpp. Compiled for the destructor above, it is known not to throw, so
// the guards below are released with no unwind state set first, as in the original.
inline void tOptex::Leave()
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

// The class is in unsorted/fn_005d580b_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_005d580b_owner.h"









// MATCH-ONLY: the library member claimed at 0x005d6ad5, by a name of its own: named as the library's, VC6 would emit a second copy here.
struct fn_005d6ad5_owner { std::auto_ptr<fn_005d4ee3_class>& fn_005d6ad5(
	const std::auto_ptr<fn_005d4ee3_class>& _Y ) throw(); };

#include "unsorted/fn_005d6b1f_object.h"
// MATCH-ONLY: the pointer's destructor is called by the name its address is claimed with (0x005d6b1f).
template<> inline std::auto_ptr<fn_005d4ee3_class>::~auto_ptr() { ( (fn_005d6b1f_object*)this )->fn_005d6b1f_object::~fn_005d6b1f_object(); }

// HYPOTHESIS: the std::auto_ptr at 0x00c38958 that owns it.
extern std::auto_ptr<fn_005d4ee3_class> g_00c38958;

// FUNCTION: STARFLEETOP 0x005d5377
WONAPI::ServerContext::ServerContext()
	: field_08( true )
{
}

// FUNCTION: STARFLEETOP 0x005d53f3 ??_GRefCount@WONAPI@@UAEPAXI@Z

// HYPOTHESIS: a member of a critical section's wrapper, which deletes the section; neither the
// class nor its callers are known.
class fn_005d5410_section
{
public:
	void fn_005d5410();

	CRITICAL_SECTION field_00;
};

// FUNCTION: STARFLEETOP 0x005d5410
void fn_005d5410_section::fn_005d5410()
{
	::DeleteCriticalSection( &field_00 );
}

// The class declares no destructor: both of these are the compiler's.
// FUNCTION: STARFLEETOP 0x005d5418 ??_GServerContext@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x005d5439 ??1ServerContext@WONAPI@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005d5643
fn_005d4ee3_class *fn_005d5643()
{
	if ( g_00c38958.get() == 0 )
		( (fn_005d6ad5_owner*)&g_00c38958 )->fn_005d6ad5( std::auto_ptr<fn_005d4ee3_class>( new fn_005d4ee3_class ) );
	return g_00c38958.get();
}

tSettings *fn_005d481f();

// HYPOTHESIS: the text at 0x00874244, the name of a setting.
extern const char g_00874244[];

// FUNCTION: STARFLEETOP 0x005d56b0
void fn_005d4ee3_class::fn_005d56b0( bool a1, bool a2 )
{
	tOptex::tGuard guard( this );
	if( ( (fn_005d6ef7_object*)( (fn_005d580b_owner*)(tOptex*)this )->fn_005d580b() )->fn_005d479b() != 0 )
	{
		( (fn_005d6ef7_object*)&field_064 )->fn_005d6ef7( 100000 );
		*(int*)field_024 = 0;
		if( a2 )
		{
			if( fn_005d481f()->CheckSectionName( g_00874244 ) )
			{
				long port;
				fn_005d481f()->GetValue( g_00874244, &port );
				( (tObject_0042772f*)&field_028 )->fn_0042772f( *(int*)&port);
			}
		}
		else
		{
			for( int i = 0; i < 10; i++ )
				( (tObject_0042772f*)&field_028 )->fn_0042772f( i + 2300 );
			( (tObject_0042772f*)&field_028 )->fn_0042772f( 47624 );
		}
		fn_005d5fb4();
		fn_005d5a0f();
		if( a1 )
			fn_005d5d47();
	}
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

// The statuses are viewed as fn_005d6ef7_object for the store, as in 0x005d5a0f below.
// FUNCTION: STARFLEETOP 0x005d58ee
int fn_005d4ee3_class::fn_005d58ee( const std::string& a1, const std::string& a2, const std::string& a3,
	std::wstring a4, fn_0046de28_object& a5, int a6 )
{
	tOptex::tGuard guard( this );
	field_1a8 = new fn_005da821_owner;
	field_1a8->fn_005da825( a1, a2, a3 );
	( (fn_005d6ef7_object*)&field_084 )->fn_005d6ef7( 100000 );
	return (int)&field_084;
}

// FUNCTION: STARFLEETOP 0x005d5984
int fn_005d4ee3_class::fn_005d5984()
{
	tOptex::tGuard guard( this );
	( (fn_005d6ef7_object*)&field_0c4 )->fn_005d6ef7( 0 );
	( (fn_005d6ef7_object*)&field_084 )->fn_005d6ef7( 100004 );
	( (fn_005d6ef7_object*)&field_0a4 )->fn_005d6ef7( 100004 );
	if( field_1a8 )
		field_1a8->fn_005da96b();
	delete field_1a8;
	field_1a8 = 0;
	return (int)&field_0c4;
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
