// Unit:      unsorted/fn_00723700.cpp
// Functions: 0x00723700 to 0x00723f80, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define SWITCH_ADDRESS_COMPARE	// MATCH-ONLY: 0x00723700 calls the address's 0x00718030
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseObjectUpdate.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/Optex.h"

#include <list>
#include <new>

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

#include "unsorted/fn_00723b90_owner.h"
#include "unsorted/fn_00429a18_guard.h"
#include "unsorted/fn_0042a0e4_guard.h"
#include "unsorted/fn_00727a40_owner.h"
#include "unsorted/fn_0072edd0_owner.h"
#include "unsorted/fn_0072ede0_owner.h"
#include "unsorted/nSwitch__tCentralObjectDirectory.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/nSwitch__tUnPublishUniqueName.h"
#include "unsorted/tJobManager.h"

#include <map>

typedef std::map< nSwitch::tUniqueName, fn_00727a40_owner* > fn_00723b10_map;

// The definition follows 0x00723ac0.
template<> inline fn_00723b10_map::_Imp::iterator fn_00723b10_map::_Imp::find( const nSwitch::tUniqueName& _Kv );

// Declared only: the original calls the game's copy (0x00461164).
namespace std { template<> ostream& operator<<( ostream& _O, const char* _X ); }

// The SDK defines the reader's constructor and Close inline; the handler below expands both.
// The check names the original's file and line.
inline nDataStore::tInput::tInput( const tBuffer* buffer ) :
	fInputFlags( fDefaultInputFlags ),
	fCleanUpBuffer( false ),
	fGetPos( 0 ),
	fBuffer( buffer )
{
	if( !fBuffer )
	{
		nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreInput.cpp", 43 );
		failed.ReportException();
	}
}

inline nDataStore::tBuffer* nDataStore::tInput::Close( bool cleanUpBuffer )
{
	tBuffer* buffer = const_cast<tBuffer*>( fBuffer );
	if( fBuffer != NULL )
	{
		if( cleanUpBuffer )
		{
			delete buffer;
			buffer = NULL;
		}
		fBuffer = NULL;
	}
	return buffer;
}

// MATCH-ONLY: the wrapper whose Lock (0x0071bcf0) the original shares, folded, with the
// directory's own wrappers; the evidence names only this one.
typedef std::list< tJobManager::tJob > fn_0071bcf0_list;
typedef tSingleAccessWrapper< fn_0071bcf0_list > fn_0071bcf0_wrapper;

// The SDK's inline members, which their headers only declare.
template< typename tPtrType >
inline void tSingleAccessWrapper<tPtrType>::Done() const
{
	fPointerOptex.Leave();
}

template< typename tnPtrType, typename tnPtrGuard >
inline tnPtrType* tAccessPointer<tnPtrType,tnPtrGuard>::operator->()
{
	tOptex::tGuard guard( &fAccess );
	return fPointer;
}

template< typename tnPtr >
inline tnPtr* tSmartPtr<tnPtr>::operator->() const
{
	return fObject;
}

// MATCH-ONLY: the destructor's own copy of Done, whose guard's constructor (0x0042a0e4) is a call.
template<> inline tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::~tAccessPointer()
{
	fn_0042a0e4_guard guard( &fAccess );
	if( fPointer != NULL )
	{
		fPointerGuard->Done();
		fPointer = NULL;
	}
}

// HYPOTHESIS: 0x00716040 writes an address to a stream, like an operator<<; not recovered.
std::ostream& __cdecl fn_00716040( std::ostream& stream, int32u* address );
// HYPOTHESIS: 0x00718510 writes the address it is handed to a stream; not recovered.
std::ostream& __cdecl fn_00718510( std::ostream& stream, const nSwitch::tAddress* address );

namespace nSwitch
{
// Closes a unique name, if the address in the message is the one the directory keeps for it.
// The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x00723700
void tCentralObjectDirectory::fn_00723700( const nDataStore::tBuffer* buffer )
{
	typedef tSingleAccessWrapper< fn_00723b10_map >::iPtr iNamesPtr;

	tUnPublishUniqueName message;
	nDataStore::tInput input( buffer );
	input >> message;

	fn_0071bcf0_wrapper::iPtr pObjectIDCache = ( (fn_0071bcf0_wrapper&)f_e4 ).Lock();
	fn_00716040( nLog::debug << "UnPublishing ", (int32u*)&( (const nDatabase::tDatabaseObjectUpdate&)message ).GetUpdateID() ) << nLog::report;

	fn_00723b10_map::iterator object = ( (iNamesPtr&)pObjectIDCache )->find( (const tUniqueName&)( (const nDatabase::tDatabaseObjectUpdate&)message ).GetUpdateID() );
	if( !( object != ( (iNamesPtr&)pObjectIDCache )->end() ) )
	{
		nException::tValidationFailed failed( "object != pObjectIDCache->end()", "F:\\Projects\\Taldren\\Projects\\Switch\\CentralObjectDirectory.cpp", 189 );
		failed.ReportException();
	}

	fn_00727a40_owner* pNameInfo = object->second;
	if( pNameInfo->fn_00727a40()->fn_00718030( *(const tAddress*)( (fn_0072edd0_owner&)message ).fn_0072edd0() ) )
	{
		fn_slot27( object->second );
		pNameInfo->fn_007276a0( (int32u)( (fn_0072ede0_owner&)message ).fn_0072ede0() );
	}
	else
	{
		fn_00718510( fn_00718510( fn_00716040( nLog::warning, (int32u*)&( (const nDatabase::tDatabaseObjectUpdate&)message ).GetUpdateID() ) << "(", (const tAddress*)( (fn_0072edd0_owner&)message ).fn_0072edd0() ) << ") can not be closed, because the address did not match the current address, which was ", pNameInfo->fn_00727a40().Get() ) << nLog::report;
	}
}

// FUNCTION: STARFLEETOP 0x00723ac0
void tCentralObjectDirectory::fn_slot5( int32u arg1, int32u arg2 )
{
	switch( arg1 )
	{
	default:
		tObjectDirectory::fn_slot5( arg1, arg2 );
		break;
	case 2:
		fn_007232f0( (const nDataStore::tBuffer*)arg2 );
		break;
	case 1:
		fn_00723700( (const nDataStore::tBuffer*)arg2 );
		break;
	case 0:
		fn_007230b0( (const nDataStore::tBuffer*)arg2 );
		break;
	}
}
}

// The library's find of the directory's map of names.
// MATCH-ONLY: written as an inline specialization so that the claim has a definition in this unit,
// and taking its address makes the unit emit it.
// FUNCTION: STARFLEETOP 0x00723b10
template<> inline fn_00723b10_map::_Imp::iterator fn_00723b10_map::_Imp::find( const nSwitch::tUniqueName& _Kv )
{
	iterator _P = lower_bound( _Kv );
	return ( _P == end() || key_compare( _Kv, _Key( _P._Mynode() ) ) ? end() : _P );
}

void* fn_00723b10_use()
{
	static fn_00723b10_map::_Imp::iterator (fn_00723b10_map::_Imp::*address)( const nSwitch::tUniqueName& ) = &fn_00723b10_map::_Imp::find;
	return &address;
}

// FUNCTION: STARFLEETOP 0x00723b90
void fn_00723b90_owner::fn_00723b90()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_00723b90_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_00723b90_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdbd; its name is not known.
// FUNCTION: STARFLEETOP 0x00723bf0
fn_0074d41f_Object g_00c7fdbd;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00723c10 is not defined in a unit yet.
void fn_00723c10();

// FUNCTION: STARFLEETOP 0x00723c00
void fn_00723c00()
{
	atexit(fn_00723c10);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdbc; its name is not known.
// FUNCTION: STARFLEETOP 0x00723c40
// FUNCTION: STARFLEETOP 0x00723c30
fn_0074d8ad_Object g_00c7fdbc;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// HYPOTHESIS: the SDK defines tOptex's destructor and Leave inline; the two destructors below
// expand both.
// MATCH-ONLY: under names of their own, because 0x00723700 calls the game's copies (0x004296c8,
// 0x004297fa), which this unit may not emit again.
class fn_00723c60_access : public tOptex
{
public:
	void LeaveInline()
	{
		if (fUse != tThreadState::kIgnoreThreadObject) {
			if (fUseCriticalSections) {
				::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
			} else {
				--fpSharedInfo->fRecurseCount;
				if (fpSharedInfo->fRecurseCount > 0) {
					::InterlockedDecrement(&fpSharedInfo->fLockCount);
				} else {
					fpSharedInfo->fThreadId = 0;
					if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
						::SetEvent(fEvent);
				}
			}
		}
	}
};

class fn_00723c60_optex : public fn_004296c8_optex
{
public:
	void Enter() { ( (tOptex*)this )->Enter(); }
	void Leave() { ( (fn_00723c60_access*)this )->LeaveInline(); }
};

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_00723c60_node
{
public:
	int f00;
	fn_00723c60_optex fOptex;
};

class fn_00723c60_owner
{
public:
	~fn_00723c60_owner();

	fn_00723c60_optex fOptex;
	int f14;
	fn_00723c60_node* f18;
};

// FUNCTION: STARFLEETOP 0x00723c60
fn_00723c60_owner::~fn_00723c60_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_00723db0_node
{
public:
	int f00;
	fn_00723c60_optex fOptex;
};

class fn_00723db0_owner
{
public:
	~fn_00723db0_owner();

	fn_00723c60_optex fOptex;
	int f14;
	fn_00723db0_node* f18;
};

// FUNCTION: STARFLEETOP 0x00723db0
fn_00723db0_owner::~fn_00723db0_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// FUNCTION: STARFLEETOP 0x00723f50
void fn_00723f50()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00723f60
void fn_00723f60()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00723f70
void fn_00723f70()
{
	atexit(fn_004bd431);
}
