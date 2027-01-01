// Unit:      unsorted/fn_005EF000.cpp
// Functions: 0x005ef01b to 0x005efb0d, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/logic_error.h"	// MATCH-ONLY: the exception classes' members are called, never emitted here
#include <string>
extern "C" int atexit(void (*func)(void));

#include "unsorted/fn_005edda5_object.h"
// The declaration that stood here is in that header; the blank lines keep this unit's
// line numbers.




// HYPOTHESIS: the layout and body are those of std::auto_ptr, so this may be its destructor.
class fn_005ef80b_holder
{
public:
	fn_005ef80b_holder& fn_005ef7c1(const fn_005ef80b_holder& other);
	void fn_005ef80b();

	// HYPOTHESIS: std::auto_ptr's release, expanded in the assignment at 0x005ef7c1.
	fn_005edda5_object* release() const
	{
		((fn_005ef80b_holder*)this)->m_owns = false;
		return m_ptr;
	}

	bool m_owns;
	fn_005edda5_object* m_ptr;
};

#include "unsorted/fn_005ef938_object.h"

#include <vector>

#include "unsorted/fn_005ef78c_elem.h"
// The declaration that stood here is in that header, too.









#include "Tiger/tstring.h"
#include "unsorted/tVisObject.h"
#include "unsorted/fn_005ee1f6_owner.h"

void fn_004d353e( long arg1, long arg2 );
#include "unsorted/g_00c394a0_Owner.h" // HYPOTHESIS: the timer group name, defined in fn_005ED8E5.cpp
#include "unsorted/g_00c39480_Owner.h" // HYPOTHESIS: the timer name, defined in fn_005ED8E5.cpp

// MATCH-ONLY: inline in the SDK, as in unsorted/fn_005EE000.cpp.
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
				::SetEvent( fEvent );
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

// FUNCTION: STARFLEETOP 0x005ef01b
void fn_005ee1f6_owner::fn_005ef01b()
{
	tOptex::tGuard guard( &f_19c );
	// MATCH-ONLY: the claim at 0x004d353e is declared void; its result is reached through a cast.
	tVisObject* object = ( (tVisObject* (*)( long, long )) fn_004d353e )( (long) g_00c394a0_Owner::g_00c394a0.c_str(), (long) g_00c39480_Owner::g_00c39480.c_str() );
	if ( object )
	{
		object->vfunction24( tString( f_16c ) );
	}
}

// FUNCTION: STARFLEETOP 0x005ef0ad
void fn_005ee1f6_owner::fn_005ef0ad( long milliseconds )
{
	tOptex::tGuard guard( &f_19c );
	f_180 = milliseconds / 1000 + 5;
}

// FUNCTION: STARFLEETOP 0x005ef0df
void fn_005ee1f6_owner::fn_005ef0df( long milliseconds )
{
	tOptex::tGuard guard( &f_19c );
	f_184 = milliseconds / 1000 + 5;
}

#include "unsorted/fn_005eccbb_Object.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tWinClock.h"

// HYPOTHESIS: enters a state of the briefing and, while the object at 0x0090b730 is in its state 5,
// puts up the text and the two countdowns of states 1 and 2, or ends the pre-briefing in state 3.
// FUNCTION: STARFLEETOP 0x005ef111
void fn_005ee1f6_owner::fn_005ef111( int state )
{
	tOptex::tGuard guard( &f_19c );
	f_194 = f_190->GetCurrentSystemTime();
	f_17c = state;
	if ( gObject_0090b730.fn_0060ca4f() != 5 )
		return;

	fn_005eccbb_Object briefing;
	std::string scanners( "          Long range scanners at maximum strength. . ." );
	std::string analyzing( "          Analyzing warp signatures. . ." );
	std::string standby( "           Standby for mission briefing. . ." );
	switch ( f_17c )
	{
	case 1:
		briefing.fn_005ecd58();
		fn_005eed93();
		fn_005eecbd( "" );
		fn_005eecbd( scanners );
		fn_005eecbd( "" );
		fn_005eecbd( analyzing );
		fn_005eecbd( "" );
		fn_005eeda7();
		f_188 = f_180;
		fn_005eee39( f_188 );
		fn_005eef89();
		fn_005eeee1( 0 );
		fn_005ef01b();
		break;
	case 2:
		briefing.fn_005ecd58();
		fn_005eecbd( "" );
		fn_005eecbd( standby );
		fn_005eecbd( "" );
		fn_005eeda7();
		fn_005eee39( 0 );
		fn_005eef89();
		f_18c = f_184;
		fn_005eeee1( f_18c );
		fn_005ef01b();
		break;
	case 3:
		briefing.fn_005ecde8();
		break;
	}
}

#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/fn_00607d61_class.h"

// HYPOTHESIS: once a second, counts down state 1 or 2 of the briefing while the object at 0x0090b730
// is in its state 5: puts up the count, says at 2 that some players did not connect, and ends the
// pre-briefing below 0.
// FUNCTION: STARFLEETOP 0x005ef462
void fn_005ee1f6_owner::fn_005ef462()
{
	tOptex::tGuard guard( &f_19c );
	long now = f_190->GetCurrentSystemTime();
	std::string missing( "           Some players did not connect. . ." );
	if ( now - (long) f_194 > 1000 )
	{
		if ( gObject_0090b730.fn_0060ca4f() == 5 )
		{
			switch ( f_17c )
			{
			case 1:
				if ( --f_188 < 0 )
				{
					fn_005eccbb_Object briefing;
					briefing.fn_005ecde8();
					fn_005ef111( 0 );
					( (fn_00607d61_class*) fn_00607d61() )->dc_SelectPanel( 0 );
				}
				else if ( f_188 == 2 )
				{
					fn_005eecbd( "" );
					fn_005eecbd( missing );
					fn_005eecbd( "" );
					fn_005eeda7();
				}
				else
				{
					fn_005eee39( f_188 );
					fn_005eef89();
				}
				break;
			case 2:
				if ( --f_18c < 0 )
				{
					fn_005eccbb_Object briefing;
					briefing.fn_005ecde8();
					fn_005ef111( 0 );
					( (fn_00607d61_class*) fn_00607d61() )->dc_SelectPanel( 0 );
				}
				else if ( f_18c == 2 )
				{
					fn_005eecbd( "" );
					fn_005eecbd( missing );
					fn_005eecbd( "" );
					fn_005eeda7();
				}
				else
				{
					fn_005eeee1( f_18c );
					fn_005ef01b();
				}
				break;
			}
		}
		f_194 = now;
	}
}

#include "unsorted/fn_005ef71a_object.h"

class tMatchedMission;
tMatchedMission* fn_005edc3b();

// FUNCTION: STARFLEETOP 0x005ef71a
void fn_005ef71a_object::fn_005ef71a()
{
	// HYPOTHESIS: the object is the one of fn_005ee1f6_owner; tPanelMgr names it separately.
	fn_005ee1f6_owner* self = reinterpret_cast<fn_005ee1f6_owner*>( this );
	tOptex::tGuard guard( &self->f_19c );
	self->fn_005ef462();
	if ( reinterpret_cast<fn_005ee1f6_owner*>( fn_005edc3b() )->fn_005ee1f6() && self->f_17c == 3 )
	{
		reinterpret_cast<fn_005ee1f6_owner*>( fn_005edc3b() )->fn_005edf1d();
		self->fn_005ef111( 0 );
	}
}

// The library's vector destructor for those elements.
// FUNCTION: STARFLEETOP 0x005ef78c
template<> std::vector<fn_005ef78c_elem>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

template class std::vector<fn_005ef78c_elem>;	// MATCH-ONLY: makes VC6 emit the destructor above out of line

// FUNCTION: STARFLEETOP 0x005ef7c1
fn_005ef80b_holder& fn_005ef80b_holder::fn_005ef7c1(const fn_005ef80b_holder& other)
{
	if (m_ptr != other.m_ptr)
	{
		if (m_owns)
			delete m_ptr;
		m_owns = other.m_owns;
		m_ptr = other.release();
	}
	else if (other.m_owns)
	{
		m_owns = true;
		other.release();
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x005ef80b
void fn_005ef80b_holder::fn_005ef80b()
{
	if (m_owns)
		delete m_ptr;
}

#include "unsorted/tAccessPointer_0060422e.h"

// MATCH-ONLY: the SDK's inline tOptex destructor restated with throw(), as in unsorted/fn_005EA000.cpp;
// without it the build stores an unwind state the original does not.
inline tOptex::~tOptex() throw() { if (fUse != tThreadState::kIgnoreThreadObject) { if (fUseCriticalSections && fpSharedInfo != NULL) ::DeleteCriticalSection(&fpSharedInfo->fCriticalSection); if (fEvent != NULL) ::CloseHandle(fEvent); if (fFileMapping == NULL) { delete fpSharedInfo; } else { ::UnmapViewOfFile(fpSharedInfo); ::CloseHandle(fFileMapping); } } }

// HYPOTHESIS: the body of 0x005ea9a3 (Done at 0x005f4352, then the tOptex at +0), so a
// tAccessPointer instantiation; which one is not identified. Done is folded, hence the cast.
class tObject_005ef828
{
public:
	tOptex field_00;
	~tObject_005ef828();
};

// FUNCTION: STARFLEETOP 0x005ef828
tObject_005ef828::~tObject_005ef828()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ef891
void fn_005ef891()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ef89d
void fn_005ef89d()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ef8a9
void fn_005ef8a9()
{
	atexit(fn_004bd431);
}

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global tMatrix at 0x00c39550; its name is not known.
// FUNCTION: STARFLEETOP 0x005ef8ba
tMatrix g_00c39550;

// FUNCTION: STARFLEETOP 0x005ef8cc
fn_005ef938_object::fn_005ef938_object()
{
	m_0 = true;
	for (int i = 0; i < 7; i++)
	{
		m_names[i] = "";
		m_flags[i] = false;
	}
}

// FUNCTION: STARFLEETOP 0x005ef938
void fn_005ef938_object::fn_005ef938(std::string& name, int index)
{
	name = m_names[index];
}

// FUNCTION: STARFLEETOP 0x005ef958
void fn_005ef938_object::fn_005ef958(bool& flag, int index)
{
	flag = m_flags[index];
}

// FUNCTION: STARFLEETOP 0x005ef969
void fn_005ef938_object::fn_005ef969()
{
	m_0 = true;
	for (int i = 0; i < 7; i++)
	{
		m_names[i] = "";
		m_flags[i] = false;
	}
}

// HYPOTHESIS: true when all seven names are empty.
// FUNCTION: STARFLEETOP 0x005ef99f
bool fn_005ef938_object::fn_005ef99f()
{
	int i;
	for (i = 0; i < 7; i++)
	{
		if (std::string(m_names[i]) != std::string(""))
			break;
	}
	return i == 7 ? true : false;
}

// FUNCTION: STARFLEETOP 0x005efa59
bool fn_005ef938_object::fn_005efa59()
{
	for (int i = 0; i < 7; i++)
	{
		if (m_flags[i])
			return true;
	}
	return false;
}

char fn_0040503b( const std::string& param_1, char* param_2 );

// HYPOTHESIS: puts the name and its flag in the first empty place but the last, and returns the
// place, or -1.
// FUNCTION: STARFLEETOP 0x005efa6e
int fn_005ef938_object::fn_005efa6e( std::string name, bool flag )
{
	m_0 = true;
	for (int i = 0; i < 7; i++)
	{
		if (fn_0040503b(m_names[i], "") && i + 1 < 7)
		{
			m_names[i] = name;
			m_flags[i] = flag;
			return i;
		}
	}
	return -1;
}

#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/tPanelMgr.h"

// FUNCTION: STARFLEETOP 0x005efaf1
void fn_005ef938_object::fn_005efaf1( int index )
{
	((tPanelMgr*)fn_00607d61())->dc_GetMissionPanel()->fn_005ed50e( index, 1 );
}

#include "unsorted/tMessageDialog.h"
#include "unsorted/tPanelMgr.h"

extern char g_00c38458;		// "ASCIICharacterSet"
tMessageDialogGlobal* fn_00600ab8();

// HYPOTHESIS: forfeits the mission of that place: tells the player what it cost, in English or in
// German, and answers the missions offered with it, not accepted.
// FUNCTION: STARFLEETOP 0x005efb0d
void fn_005ef938_object::fn_005efb0d( int index )
{
	fn_00600ab8()->dc_ShowMessage( 5, 1 );
	if ( !g_00c38458 )
	{
		fn_00600ab8()->dc_SetTitle( &std::string( "Forfeit Mission" ) );
		fn_00600ab8()->dc_SetMessage( &std::string( "In forfeiting, you have lost your most powerful ship and suffered a loss of prestige." ) );
	}
	else
	{
		fn_00600ab8()->dc_SetTitle( &std::string( "Forfeit Mission" ) );
		fn_00600ab8()->dc_SetMessage( &std::string( "Indem Sie aufgeben, verlieren Sie Ihr m\344chtigstes Schiff und Sie haben auch an Prestige verloren." ) );
	}
	( (fn_00607d61_class*) fn_00607d61() )->dc_SelectPanel( 0 );
	fn_00600ab8()->dc_ShowMessage( 0, 0 );
	( (tPanelMgr*) fn_00607d61() )->dc_GetMissionPanel()->fn_005ed50e( index, false );
}
