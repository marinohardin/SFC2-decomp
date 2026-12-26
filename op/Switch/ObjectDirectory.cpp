// Unit:      Switch/ObjectDirectory.cpp
// Functions: 0x00728120 to 0x0072a2f0, 22 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#include "Switch/ObjectDirectory.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/OSVersion.h"
#include "Switch/Switch.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_00717300_owner.h"
#include "unsorted/fn_00725570_owner.h"
#include "unsorted/fn_00727680_owner.h"
#include "unsorted/fn_00727690_objm30.h"
#include "unsorted/fn_00727690_owner.h"
#include "unsorted/fn_00727a30_owner.h"
#include "unsorted/fn_00727a40_owner.h"
#include "unsorted/nSwitch__tMessageCache.h"
#include "unsorted/nSwitch__tPacket.h"
#include "unsorted/tJobManager.h"
#include "unsorted/tLanguageTag.h"

#include <list>

// MATCH-ONLY: the SDK's smart pointer copy constructor, defined here because SmartPtr.h only
// declares it; the original inlines it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

// MATCH-ONLY: the same for the constructor from a plain pointer.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

// MATCH-ONLY: tInterlockedType<long>'s conversion to long, by address: the original calls its copy
// at 0x007226f0, and VC6 expands the header's here, even when it is declared as a specialization.
class fn_007226f0_owner
{
public:
	long fn_007226f0() const;
};

// MATCH-ONLY: the smart pointer assignment from a plain pointer, which the original inlines;
// SmartPtr.h only declares it.
template<>
inline nSwitch::tAddress* tSmartPtr<nSwitch::tAddress>::operator=( nSwitch::tAddress* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject )
			fObject->Release();
		if( pPtr )
		{
			fObject = pPtr;
			fObject->AddRef();
		}
		else
			fObject = NULL;
	}
	return fObject;
}

// The assignment 0x007296c0 calls, defined in unsorted/fn_0072D000.cpp.
template<> tLanguageTag* tConstSmartPtr<tLanguageTag>::operator=( const tLanguageTag* pPtr );

// MATCH-ONLY: the SDK's smart pointer assignment, which the original inlines; SmartPtr.h only
// declares it.
template<>
inline tConstSmartPtr<tLanguageTag>& tConstSmartPtr<tLanguageTag>::operator=( const tConstSmartPtr<tLanguageTag>& copy )
{
	operator=( copy.Get() );
	return *this;
}
template<>
inline tSmartPtr<tLanguageTag>& tSmartPtr<tLanguageTag>::operator=( const tSmartPtr<tLanguageTag>& copy )
{
	tConstSmartPtr<tLanguageTag>::operator=( copy );
	return *this;
}

// MATCH-ONLY: the library's vector::erase for the packets' vector, with _Destroy (0x0072a7e0) called
// through a pointer: VC6 expands a plain call of it in 0x007296c0, where the original does not.
typedef std::vector< tSmartPtr<tLanguageTag> > fn_0072a7e0_vector;
typedef void (fn_0072a7e0_vector::*fn_0072a7e0_member)( tSmartPtr<tLanguageTag>*, tSmartPtr<tLanguageTag>* );
template<>
inline fn_0072a7e0_vector::iterator fn_0072a7e0_vector::erase( iterator _P )
{
	fn_0072a7e0_member destroy = &fn_0072a7e0_vector::_Destroy;
	copy( _P + 1, end(), _P );
	( this->*destroy )( _Last - 1, _Last );
	--_Last;
	return _P;
}

// The SDK's inline tOptex members, which Optex.h only declares.
inline bool tOptex::TryEnter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return false;
	}

	if( fUseCriticalSections )
	{
		return false;
	}

	int32u threadId = ::GetCurrentThreadId();

	bool thisThreadOwnsTheOptex = false;
	int32u spinCount = fpSharedInfo->fSpinCount;

	do
	{
		thisThreadOwnsTheOptex = ( 0 == ( *( OSSPECIFIC::OS_InterlockedCompareExchange ) )( &fpSharedInfo->fLockCount, 1, 0 ) );

		if( thisThreadOwnsTheOptex )
		{
			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
		else
		{
			if( fpSharedInfo->fThreadId == threadId )
			{
				::InterlockedIncrement( &fpSharedInfo->fLockCount );
				fpSharedInfo->fRecurseCount++;
				thisThreadOwnsTheOptex = TRUE;
			}
		}
	} while( !thisThreadOwnsTheOptex && ( spinCount-- > 0 ) );

	return( thisThreadOwnsTheOptex );
}

inline void tOptex::Wait()
{
	::WaitForSingleObject( fEvent, INFINITE );
}

inline void tOptex::Enter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	if( fUseCriticalSections )
	{
		::EnterCriticalSection( &( fpSharedInfo->fCriticalSection ) );
		return;
	}

	if( TryEnter() )
	{
		return;
	}

	int32u threadId = ::GetCurrentThreadId();

	if( ::InterlockedIncrement( &fpSharedInfo->fLockCount ) == 1 )
	{
		fpSharedInfo->fThreadId = threadId;
		fpSharedInfo->fRecurseCount = 1;
	}
	else
	{
		if( fpSharedInfo->fThreadId == threadId )
		{
			fpSharedInfo->fRecurseCount++;
		}
		else
		{
			Wait();

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

// MATCH-ONLY: the SDK's inline tAccessPointer and tSingleAccessWrapper members,
// which their headers only declare; the original expands some of their calls.
template< typename tPtrType >
inline void tSingleAccessWrapper<tPtrType>::Done() const
{
	fPointerOptex.Leave();
}

template< typename tnPtrType, typename tnPtrGuard >
inline tAccessPointer<tnPtrType,tnPtrGuard>::tAccessPointer( tnPtrType* pointer, const tnPtrGuard* pointerGuard ) :
	fAccess( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() ),
	fPointer( pointer ),
	fPointerGuard( pointerGuard )
{
}

template< typename tPtrType >
inline tSingleAccessWrapper<tPtrType>::iPtr tSingleAccessWrapper<tPtrType>::Lock()
{
	fPointerOptex.Enter();
	return iPtr( fpPointer, this );
}

template< typename tnPtr >
inline tnPtr* tSmartPtr<tnPtr>::operator->() const
{
	return fObject;
}

template< typename tnPtrType, typename tnPtrGuard >
inline void tAccessPointer<tnPtrType,tnPtrGuard>::Done()
{
	tOptex::tGuard lock( &fAccess );
	if( fPointer != NULL )
	{
		fPointerGuard->Done();
		fPointer = NULL;
	}
}

template< typename tnPtrType, typename tnPtrGuard >
inline tnPtrType* tAccessPointer<tnPtrType,tnPtrGuard>::operator->()
{
	tOptex::tGuard lock( &fAccess );
	return fPointer;
}

// MATCH-ONLY: the wrapper whose Lock (0x0071bcf0) and Done (0x0072cae0) the original shares,
// folded, with the directory's own wrappers; the evidence names only this one.
typedef tSingleAccessWrapper< std::list< tJobManager::tJob > > iJobs;
// MATCH-ONLY: the map around fn_006dc5c0_tree, whose begin() the original shares (0x006dc5c0).
typedef std::map< nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock > iSharedMap;

// MATCH-ONLY: the map's iterator step, by the copy the original calls.
template<> inline void std::map< nSwitch::tUniqueName, fn_00727a40_owner* >::_Imp::iterator::_Inc()
{
	( (fn_00725570_owner*)this )->fn_00725570();
}

// MATCH-ONLY: names the folded Done (0x0072cae0) by the symbol the evidence has for it.
typedef std::vector< fn_0072dd20_entry > iMessages;
template<> inline tAccessPointer< iMessages, tSingleAccessWrapper< iMessages > >::~tAccessPointer()
{
	reinterpret_cast<iJobs::iPtr*>(this)->Done();
}

// HYPOTHESIS: 0x00716040 writes an address to a stream, like an operator<<; not recovered.
std::ostream& __cdecl fn_00716040( std::ostream& stream, int32u* address );
// HYPOTHESIS: 0x00718510 writes the address it is handed to a stream; not recovered.
std::ostream& __cdecl fn_00718510( std::ostream& stream, const nSwitch::tAddress* address );

namespace nSwitch
{
// The casts name the callees by the classes that claim them.
// HYPOTHESIS: what differs is what VC6 expands: the original calls the conversion of f_c0 to long
// (0x007226f0) and the Done of names, and expands the Done of addresses; this build does the
// reverse of each. That f_fc holds smart pointers is a guess from the inlining it brings.
// FUNCTION: STARFLEETOP 0x00728120
void tObjectDirectory::fn_slot11( int32u arg )
{
	typedef std::map< tUniqueName, fn_00727a40_owner* > iNames;
	typedef std::vector< tSmartPtr<tAddress> > iAddresses;
	typedef tSingleAccessWrapper< iNames >::iPtr iNamesPtr;
	typedef tSingleAccessWrapper< iAddresses >::iPtr iAddressesPtr;

	f_c0 = arg;

	iJobs::iPtr names = ( (iJobs&)f_e4 ).Lock();
	for( iSharedMap::iterator it = ( (iSharedMap*)( (iNamesPtr&)names ).operator->() )->begin(); (iNames::iterator&)it != ( (iNamesPtr&)names )->end(); ( (iNames::iterator&)it )++ )
	{
		fn_00727a40_owner* pNameInfo = ( (iNames::iterator&)it )->second;
		if( !pNameInfo )
		{
			nException::tValidationFailed failed( "pNameInfo", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 169 );
			failed.ReportException();
		}

		tSmartPtr<tAddress> address = pNameInfo->fn_00727a40();
		if( ( (const fn_00717300_owner*)address.operator->() )->fn_00717300() == f_c0 )
			address->fn_00717ec0( arg );
	}

	iJobs::iPtr addresses = ( (iJobs&)f_fc ).Lock();
	for( iAddresses::iterator i = ( (iAddressesPtr&)addresses )->begin(); i != ( (iAddressesPtr&)addresses )->end(); i++ )
	{
		(*i)->fn_00717ec0( arg );
	}
	addresses.Done();
}

// FUNCTION: STARFLEETOP 0x00728430
void tObjectDirectory::fn_slot12( tSmartPtr<tAddress> arg )
{
	if( !arg.Get() )
	{
		nException::tValidationFailed failed( "pCentralID.IsValid()", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 192 );
		failed.ReportException();
	}

	f_e0 = arg.Get();
}

// FUNCTION: STARFLEETOP 0x007284f0
void tObjectDirectory::fn_slot13( void )
{
	f_e0 = (tAddress*)NULL;
	fn_slot11( -1 );
}

// The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x00728520
int32u tObjectDirectory::fn_slot25( int32u arg )
{
	typedef tSingleAccessWrapper< std::vector< int32u > >::iPtr iHandlersPtr;

	iJobs::iPtr pLocalObjectHandlers = ( (iJobs&)f_114 ).Lock();

	int32 newObjectID = 0;
	while( newObjectID < ( (iHandlersPtr&)pLocalObjectHandlers )->size() && ( *( (iHandlersPtr&)pLocalObjectHandlers ).operator->() )[newObjectID] != 0 )
		newObjectID++;

	if( newObjectID >= ( (iHandlersPtr&)pLocalObjectHandlers )->size() )
		( (iHandlersPtr&)pLocalObjectHandlers )->push_back( arg );
	else
		( *( (iHandlersPtr&)pLocalObjectHandlers ).operator->() )[newObjectID] = arg;

	if( !( newObjectID > -1 && newObjectID < ( (iHandlersPtr&)pLocalObjectHandlers )->size() ) )
	{
		nException::tValidationFailed failed( "newObjectID > tAddress::kInvalidObject && newObjectID < pLocalObjectHandlers->size()", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 231 );
		failed.ReportException();
	}

	( (iHandlersPtr&)pLocalObjectHandlers ).Done();
	return newObjectID;
}

// FUNCTION: STARFLEETOP 0x00728730
tSmartPtr<nSwitch::tAddress> tObjectDirectory::fn_slot15( const tUniqueName& name, int32u arg2, bool arg3,
							const tAddress* arg4 )
{
	tAddress address;
	if( arg4 )
		( (fn_00727690_objm30*)&address )->fn_00716ff0( (int)arg4 );
	else
		( (fn_00727690_objm30*)&address )->fn_00716ff0( (int)&(const tAddress&)tAddress( f_c0, fn_slot25( arg2 ), arg3 ) );

	tSmartPtr<tAddress> result = fn_slot26( name, address );
	if( !arg3 )
		fn_00718510( fn_00716040( nLog::info, (int32u*)&name ) << " assigned under ", result.Get() ) << nLog::report;
	else
		fn_00718510( fn_00716040( nLog::info, (int32u*)&name ) << " is temporarily under ", result.Get() ) << nLog::report;
	return result;
}

// FUNCTION: STARFLEETOP 0x00728a90
void tObjectDirectory::fn_slot16( const tUniqueName& name, tDataHandler *handler )
{
	fn_slot30( (int32u)handler->fn_slot9().Get() );
	tSmartPtr<tAddress> result = fn_slot15( name, (int32u)handler, false, handler->fn_slot9().Get() );
	fn_00718510( fn_00716040( nLog::info, (int32u*)&name ) << " is made public under ", result.Get() ) << nLog::report;
}

// The casts name the callees by the classes that claim them. The first address is built and never
// used, as in the original.
// HYPOTHESIS: every instruction agrees. Two callees' names keep it short of exact: the evidence
// lists tOptex::tGuard's destructor (0x00429a18) under a library name too, and the map's insert
// (0x0072a490) under the name of another map, whose copy the original shares, folded.
// FUNCTION: STARFLEETOP 0x00728b90
tSmartPtr<nSwitch::tAddress> tObjectDirectory::fn_slot26( const tUniqueName& name, const tAddress& address )
{
	typedef std::map< tUniqueName, fn_00727a40_owner* > iNames;
	typedef tSingleAccessWrapper< iNames >::iPtr iNamesPtr;
	typedef tSingleAccessWrapper< std::vector< tDataHandler* > >::iPtr iHandlersPtr;

	bool isNew = false;
	tAddress unused;

	iJobs::iPtr names = ( (iJobs&)f_e4 ).Lock();
	fn_00727a40_owner*& entry = ( *( (iNamesPtr&)names ).operator->() )[name];
	if( !entry )
	{
		isNew = true;
		entry = new fn_00727a40_owner;
	}
	fn_00727a40_owner* pNameInfo = entry;

	if( ( (const fn_00717300_owner&)address ).fn_00717300() == ( (const fn_007226f0_owner&)f_c0 ).fn_007226f0() || ( (const fn_00717300_owner&)address ).fn_00717300() == -1 )
	{
		iJobs::iPtr handlers = ( (iJobs&)f_114 ).Lock();
		tDataHandler* object = ( (iHandlersPtr&)handlers )->begin()[( (const fn_00717300_owner&)address ).fn_00717440()];
		( (iHandlersPtr&)handlers ).Done();
		if( !object )
		{
			nException::tValidationFailed failed( "object", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 320 );
			failed.ReportException();
		}
		object->fn_0071d0a0( pNameInfo->fn_00727a40() );
	}

	tAddress oldAddress( *pNameInfo->fn_00727a40() );
	( (fn_00727680_owner*)pNameInfo )->fn_00727680( (int)&name );
	( (fn_00727690_owner*)pNameInfo )->fn_00727690( (int)&address );
	( (iNamesPtr&)names ).Done();

	if( !isNew )
		fn_slot28( oldAddress, pNameInfo );
	return static_cast<tAddress*>( pNameInfo->fn_00727a40() );
}

// The casts name the callees by the classes that claim them.
// HYPOTHESIS: every instruction agrees. The six calls of tOptex::tGuard's destructor (0x00429a18)
// alone keep it short of exact: the evidence lists that address under a library name too.
// FUNCTION: STARFLEETOP 0x00728f60
void tObjectDirectory::fn_slot28( const tAddress& address, fn_00727a40_owner* entry )
{
	typedef tSingleAccessWrapper< std::vector< tDataHandler* > >::iPtr iHandlersPtr;

	if( const_cast<tAddress&>( address ).fn_00717950() )
	{
		tConstSmartPtr<tAddress> current = entry->fn_00727a40();
		if( const_cast<tAddress*>( current.Get() )->fn_00717950() )
			fn_00718510( fn_00718510( nLog::warning, &address ) << " was replaced by ", current.Get() ) << " and it is temp? " <<nLog::report;

		iJobs::iPtr handlers = ( (iJobs&)f_114 ).Lock();
		tMessageCache* messageCache = dynamic_cast<tMessageCache*>( ( (iHandlersPtr&)handlers )->begin()[( (const fn_00717300_owner&)address ).fn_00717440()] );
		if( !messageCache )
		{
			nException::tValidationFailed failed( "messageCache", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 356 );
			failed.ReportException();
		}
		messageCache->fn_slot11( current );
		( (iHandlersPtr&)handlers ).Done();

		tSingleAccessWrapper< iMessages >::iPtr messages = messageCache->fn_0072dd20();
		for( iMessages::iterator it = messages->begin(); it != messages->end(); it++ )
		{
			const nDataStore::tStreamable* object = NULL;
			if( it->field_00 )
				object = (const nDataStore::tStreamable*)it->field_08;
			tSwitch::fn_00713b20()->fn_00714000( const_cast<tAddress*>( current.Get() ), it->field_04, object );
		}
		messages.Done();
	}
}

// The casts name the callees by the classes that claim them.
// HYPOTHESIS: every instruction agrees. The call of tOptex::tGuard's destructor (0x00429a18) alone
// keeps it short of exact: the evidence lists that address under a library name too.
// FUNCTION: STARFLEETOP 0x00729260
void tObjectDirectory::fn_slot18( const tAddress& dest, int32 arg2, const nDataStore::tBuffer* arg3 )
{
	typedef tSingleAccessWrapper< std::vector< tSmartPtr<tPacket> > >::iPtr iPacketsPtr;

	if( !( ( (const fn_00717300_owner&)dest ).fn_00717300() == f_c0 || ( (const fn_00717300_owner&)dest ).fn_00717300() == -1 ) )
	{
		nException::tValidationFailed failed( "dest.GetSwitchID() == fLocalSwitchID || dest.GetSwitchID() == tAddress::kLocalSwitch", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 383 );
		failed.ReportException();
	}

	tSmartPtr<tPacket> packet( new tPacket( dest, arg2, arg3 ) );
	if( f_144 && ( (const fn_00717300_owner&)dest ).fn_00717440() != 0 )
	{
		iJobs::iPtr packets = ( (iJobs&)f_164 ).Lock();
		( (iPacketsPtr&)packets )->push_back( packet );
		( (iPacketsPtr&)packets ).Done();
	}
	else
		fn_slot17( packet.Get() );
}

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that tOptex's
// destructor at the end of 0x00729480 stays a call, as in the original; what used that budget is
// not recovered.
inline int fn_00729480_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x00729480
void tObjectDirectory::fn_slot17( tPacket* packet )
{
	typedef tSingleAccessWrapper< std::vector< tDataHandler* > >::iPtr iHandlersPtr;

	fn_00729480_budget( (const int*)packet );
	fn_00729480_budget( (const int*)packet );
	if( !( ( (const fn_00717300_owner&)packet->field_8 ).fn_00717300() == f_c0 || ( (const fn_00717300_owner&)packet->field_8 ).fn_00717300() == -1 ) )
	{
		nException::tValidationFailed failed( "packet->fAddress.GetSwitchID() == fLocalSwitchID || packet->fAddress.GetSwitchID() == tAddress::kLocalSwitch", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 405 );
		failed.ReportException();
	}

	iJobs::iPtr handlers = ( (iJobs&)f_114 ).Lock();
	if( !( ( (const fn_00717300_owner&)packet->field_8 ).fn_00717440() < ( (iHandlersPtr&)handlers )->size() ) )
	{
		nException::tValidationFailed failed( "packet->fAddress.GetObjectID() < pLocalObjectHandlers->size()", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 411 );
		failed.ReportException();
	}

	tDataHandler* dataHandler = ( *( (iHandlersPtr&)handlers ).operator->() )[( (const fn_00717300_owner&)packet->field_8 ).fn_00717440()];
	( (iHandlersPtr&)handlers ).Done();
	if( !dataHandler )
	{
		nException::tValidationFailed failed( "dataHandler", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 415 );
		failed.ReportException();
	}
	dataHandler->fn_slot6( (int32u)packet );
}

// FUNCTION: STARFLEETOP 0x007296a0
void tObjectDirectory::fn_slot20( void )
{
	fn_slot31();
	f_144 = false;
	fn_slot31();
}

// The casts name the callees by the classes that claim them.
// HYPOTHESIS: every instruction agrees. The call of tOptex::tGuard's destructor (0x00429a18) alone
// keeps it short of exact: the evidence lists that address under a library name too.
// FUNCTION: STARFLEETOP 0x007296c0
void tObjectDirectory::fn_slot31( void )
{
	typedef std::vector< tSmartPtr<tLanguageTag> > iPackets;
	typedef tSingleAccessWrapper< iPackets >::iPtr iPacketsPtr;

	fn_00729480_budget( (const int*)this );
	iJobs::iPtr packets = ( (iJobs&)f_164 ).Lock();
	iPackets::iterator it = ( (iPacketsPtr&)packets )->begin();
	while( it != ( (iPacketsPtr&)packets )->end() )
	{
		fn_slot17( (tPacket*)it->Get() );
		( (iPacketsPtr&)packets )->erase( it );
	}
	( (iPacketsPtr&)packets ).Done();
}

// The casts name the callees by the classes that claim them.
// HYPOTHESIS: every instruction agrees. The two calls of tOptex::tGuard's destructor (0x00429a18)
// alone keep it short of exact: the evidence lists that address under a library name too.
// FUNCTION: STARFLEETOP 0x00729840
fn_00727a40_owner* tObjectDirectory::fn_slot29( const tUniqueName& name )
{
	typedef std::map< tUniqueName, fn_00727a40_owner* > iNames;
	typedef tSingleAccessWrapper< iNames >::iPtr iNamesPtr;

	fn_00729480_budget( (const int*)this );
	iJobs::iPtr names =( (iJobs&)f_e4 ).Lock();
	iNames::iterator it = ( (iNamesPtr&)names )->find( name );
	if( it != ( (iNamesPtr&)names )->end() )
	{
		return it->second;
	}
	else
	{
		return NULL;
	}
}

// The casts name the callees by the classes that claim them.
// HYPOTHESIS: every instruction agrees. The four calls of tOptex::tGuard's destructor (0x00429a18)
// alone keep it short of exact: the evidence lists that address under a library name too.
// FUNCTION: STARFLEETOP 0x007299b0
void tObjectDirectory::fn_slot22( int32u arg )
{
	typedef std::map< tUniqueName, fn_00727a40_owner* > iNames;
	typedef tSingleAccessWrapper< iNames >::iPtr iNamesPtr;

	std::vector< int32u > closed;
	iJobs::iPtr names = ( (iJobs&)f_e4 ).Lock();
	for( iNames::iterator it = ( (iNamesPtr&)names )->begin(); it != ( (iNamesPtr&)names )->end(); it++ )
	{
		fn_00727a40_owner* pNameInfo = it->second;
		if( !pNameInfo )
		{
			nException::tValidationFailed failed( "pNameInfo", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 500 );
			failed.ReportException();
		}

		if( ( (const fn_00717300_owner*)pNameInfo->fn_00727a40().operator->() )->fn_00717300() == arg )
			closed.push_back( (const int32u&)it );
		else
			pNameInfo->fn_00727890( arg );
	}

	for( std::vector< int32u >::iterator i = closed.begin(); i != closed.end(); i++ )
	{
		fn_slot27( ( (iNames::iterator&)*i )->second );
	}
	( (iNamesPtr&)names ).Done();
}

// FUNCTION: STARFLEETOP 0x00729c00
void tObjectDirectory::fn_slot27( fn_00727a40_owner* entry )
{
	tMessageCache* messageCache = new tMessageCache;
	fn_slot15( *(const tUniqueName*)( (fn_00727a30_owner*)entry )->fn_00727a30(), (int32u)messageCache, true, NULL );
	fn_00716040( nLog::info, (int32u*)( (fn_00727a30_owner*)entry )->fn_00727a30() ) << " closed" << nLog::report;
}

// FUNCTION: STARFLEETOP 0x0072a2c0
tSmartPtr<nSwitch::tAddress> tObjectDirectory::fn_slot24( void )
{
	return f_e0;
}

// MATCH-ONLY: validate( false ) written out with the original's path and line, as other units do.
// FUNCTION: STARFLEETOP 0x0072a2f0
void tObjectDirectory::fn_slot5( int32u arg1, int32u arg2 )
{
	nException::tValidationFailed failed( "false", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 635 );
	failed.ReportException();
}
}

// MATCH-ONLY: the SDK's inline tOptex::tGuard destructor, defined after its uses: the original
// restores the exception state before its call (0x007286ee, 0x007291ee), as for one that may throw.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: the SDK's inline tOptex destructor, defined after its uses: the original keeps the
// exception state current for its call (0x00728f1d), as for one that may throw.
inline tOptex::~tOptex()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		if( fEvent != NULL )
			::CloseHandle( fEvent );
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

// MATCH-ONLY: the SDK's inline tOptex::Leave, defined after its uses: the original calls it and
// keeps the exception state of the guard around the call (0x007286ce).
inline void tOptex::Leave()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else
		{
			--fpSharedInfo->fRecurseCount;
			if( fpSharedInfo->fRecurseCount > 0 )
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
}
