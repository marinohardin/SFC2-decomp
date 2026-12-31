// Unit:      unsorted/fn_00598E77.cpp
// Functions: 0x00598e77 to 0x00598f0a, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Object.h"
#include "Common/Thread/Optex.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

#include "unsorted/fn_00598e8d_owner.h"
// The class is in the header above; empty lines keep the line numbers.
#include "unsorted/tMissionMatcherCtlrS.h"
// FUNCTION: STARFLEETOP 0x00598e77
bool tMissionMatcherCtlrS::CheckIntegrity() const
{
	field_08.Enter();
	field_08.Leave();
	return true;
}

// FUNCTION: STARFLEETOP 0x00598e8d
int *fn_00598e8d_owner::fn_00598e8d()
{
	tOptex::tGuard guard( &m_8 );

	return &m_1c;
}

// FUNCTION: STARFLEETOP 0x00598eaa
void fn_00598e8d_owner::fn_00598eaa( void* )
{
	tOptex::tGuard guard( &m_8 );
	// HYPOTHESIS: the class is a tObject; its base is not recovered.
	tIntegrityCheck( (const tObject*)this );
	guard.Leave();
}

#include "Common/Log/LogStream.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_00599c87_tree.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_00715500_Object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tCharacterCtlrS.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_004cf9b3.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tWinClockGlobal.h"

extern std::string g_00c387d8;

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is
// 0x004296c8, claimed in tClientCharacter.cpp); with throw() no unwind state is set before the call.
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

// FUNCTION: STARFLEETOP 0x00598ef8
void tCharacterCtlrS::fn_00598ef8( const tCampaignInfo& info )
{
	field_19c = info;
}

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/tCharacterCtlrS.cpp does.
template<> inline tAccessPointer<std::vector<int>, tSingleAccessWrapper<std::vector<int> > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// MATCH-ONLY: the exe folds the wrapper's Lock (0x0042c709), the pointer's operator* (0x00604259)
// and its Done (0x005f4352) with other instantiations; the casts name each by its one symbol.
// FUNCTION: STARFLEETOP 0x00598f0a
void tCharacterCtlrS::fn_00598f0a( const std::vector<tServCharacter>& characters )
{
	int32u count = 0;
	field_320 = 0;

	for( std::vector<tServCharacter>::const_iterator i = characters.begin(); i != characters.end(); ++i )
	{
		count++;
		if( count % 200 == 0 )
			Sleep( 5000 );

		fn_0059918c_entry entry;
		entry.m04 = ( (const fn_005430ad_owner*)i )->fn_005433a7();
		( (fn_00715500_Object*)&entry.m14 )->fn_00715500( (int32u)&nSwitch::tUniqueName( g_00c387d8, ( (const fn_005430ad_owner*)i )->fn_005433a7() ) );
		entry.m54 = i->fn_005433dd();

		tSmartPtr< nSwitch::tAddress > address = nSwitch::tSwitch::fn_00713b20()->fn_00713fd0( entry.m14 );
		if( address.Get() != NULL && address.Get()->fn_00717a90() )
		{
			tSingleAccessWrapper< std::vector< int > >::iPtr addresses = ( (tSingleAccessWrapper< std::vector< int > >&)field_304 ).Lock();

			tObject_004cf9b3& tree = (tObject_004cf9b3&)*(tAccessPointer< int, int >&)addresses;
			tListIterator_004cf9b3 found = tree.fn_00599af1( (char* const&)address );
			fn_00599c87_tree::iterator& it = (fn_00599c87_tree::iterator&)found;
			if( it != ( (fn_00599c87_tree&)*(tAccessPointer< int, int >&)addresses ).end() )
				address.Get()->fn_00717d90( it._Ptr->_Value.m04.m00 );

			fn_0059918c_entry& stored = ( (fn_00599c87_tree&)*(tAccessPointer< int, int >&)addresses ).fn_00599a04( address );
			( (tAccessPointer_0060422e&)addresses ).Done();
			stored.fn_00599224( entry );
			field_320++;
			stored.m00 = address.Get()->fn_00717bf0( field_31c, 1 );

			tNotifierAgent agent;
			agent.fn_005cbd84( i->GetID() );
		}
	}

	if( tThreadPool::Instance()->GetMaxThreads() > 1 )
	{
		int32u end = tWinClockGlobal::Instance()->GetCurrentSystemTime() + 600000;
		while( field_320 > 0 )
		{
			Sleep( 100 );
			if( tWinClockGlobal::Instance()->GetCurrentSystemTime() > end )
			{
				nLog::error << "CS:CharactersCreated: Took more than 10 minutes to start CS server!" << nLog::report;
				break;
			}
		}
	}
}
