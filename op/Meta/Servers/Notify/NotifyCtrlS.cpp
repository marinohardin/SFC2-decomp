#include <vector>

#include "Common/Exceptions/Validate.h"
#include "Switch/Switch.h"
#include "unsorted/tNotify.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tNotifyCtrlS.h"

#include "unsorted/fn_005ccab3_entry.h"
#include "unsorted/fn_005ccc03_owner.h"
#include "unsorted/fn_005ccdef_owner.h"
#include "unsorted/nStoredProcedureArguments__tNotifyEvent.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: the original inlines the smart pointer's copy constructor (SmartPtr.h only
// declares it).
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

// The getters of unsorted/tNotify.cpp, claimed there as free functions.
byte __fastcall fn_00547a20(const void *pObject);
void *__fastcall fn_00547a24(void *pObject);
unsigned long __fastcall fn_00547a28(const void *pObject);

bool __stdcall fn_005cc8a2(long param_1);

// The first of the entries that equals the value, as the library's find gives it.
// MATCH-ONLY: the comparison (0x005cc8a2) ignores the object the original loads into ecx for it,
// and is claimed as a free __stdcall function; the union calls it under that name.
inline fn_005ccab3_entry* fn_005cc942_find( fn_005ccab3_entry* first, fn_005ccab3_entry* last, const fn_005ccab3_entry& value )
{
	union { bool ( __stdcall *plain )( long ); bool ( fn_005ccab3_entry::*member )( const fn_005ccab3_entry& ); } equal;
	equal.plain = fn_005cc8a2;
	for( ; first != last; ++first )
	{
		if( ( first->*equal.member )( value ) )
			break;
	}
	return first;
}

// Registers the address of the notification's name for the notification; false when it already is.
// HYPOTHESIS: the vector 0x005ccc03 returns holds fn_005ccab3_entry, by its 0x8c-byte step.
// MATCH-ONLY: the casts reach the controller's lookup (0x005ccc03) and the vector's push_back
// (0x005ccdef) on the classes they are claimed on.
// FUNCTION: STARFLEETOP 0x005cc942
bool tNotifyCtrlS::fn_005cc942( const tNotify& notify )
{
	tOptex::tGuard guard( &m18 );

	tSmartPtr<nSwitch::tAddress> address = m14->fn_00713fd0( *(const nSwitch::tUniqueName*)::fn_00547a24( (void*)&notify ) );
	fn_005ccab3_entry entry( notify, address );

	std::vector<fn_005ccab3_entry>* records = (std::vector<fn_005ccab3_entry>*)( (fn_005ccc03_owner*)this )->fn_005ccc03(
		notify.fn_00547a1c(), ::fn_00547a20( &notify ), notify.fn_00598b08(), true );
	if( !( records ) )
	{
		nException::tValidationFailed failed(
			"records",
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Notify\\NotifyCtrlS.cpp", 70 );
		failed.ReportException();
	}

	if( fn_005cc942_find( records->begin(), records->end(), entry ) == records->end() )
	{
		( (fn_005ccdef_owner*)records )->fn_005ccdef( (int)&entry );
		return true;
	}
	return false;
}

// MATCH-ONLY: VC6 releases the address before destroying the embedded notification.
// FUNCTION: STARFLEETOP 0x005ccab3
fn_005ccab3_entry::~fn_005ccab3_entry()
{
}

// MATCH-ONLY: inline in the SDK; its out-of-line copy (0x004297fa) is claimed in
// unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's release
// below, so the compiler knew by then that Leave cannot throw; here that takes the throw().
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

// Sends the event to every address registered for it: those registered for its extra ID, then
// those registered for any.
// HYPOTHESIS: kNotifyAnyExtraID is -1, by the comparison; where it is declared is not recovered.
// MATCH-ONLY: the reference cast; the event's constructor (0x0055f1cd) stores its second argument
// as a byte, but is claimed with an int32 there, which would widen the byte before the call.
// FUNCTION: STARFLEETOP 0x005ccaf2
void tNotifyCtrlS::fn_005ccaf2( int32 category, int8u notifyEvent, int32 extraID )
{
	const int32 kNotifyAnyExtraID = -1;
	tOptex::tGuard guard( &m18 );

	if( !( extraID != kNotifyAnyExtraID ) )
	{
		nException::tValidationFailed failed(
			"extraID != kNotifyAnyExtraID",
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Notify\\NotifyCtrlS.cpp", 96 );
		failed.ReportException();
	}

	std::vector<fn_005ccab3_entry>* records[2];
	records[0] = (std::vector<fn_005ccab3_entry>*)( (fn_005ccc03_owner*)this )->fn_005ccc03(
		category, notifyEvent, extraID, false );
	records[1] = (std::vector<fn_005ccab3_entry>*)( (fn_005ccc03_owner*)this )->fn_005ccc03(
		category, notifyEvent, kNotifyAnyExtraID, false );

	nStoredProcedureArguments::tNotifyEvent event( category, (int32&)notifyEvent, extraID );
	for( int32 i = 0; i < 2; ++i )
	{
		if( records[i] )
		{
			for( std::vector<fn_005ccab3_entry>::iterator entry = records[i]->begin(); entry != records[i]->end(); ++entry )
			{
				tSmartPtr<nSwitch::tAddress>& address = entry->address;
				if( !address.Get()->fn_00717950() )
				{
					nSwitch::tSwitch::fn_00713b20()->fn_00714020( address.Get(), ::fn_00547a28( entry ), &event );
				}
			}
		}
	}
}
