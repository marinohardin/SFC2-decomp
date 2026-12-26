// Unit:      unsorted/fn_005AB700.cpp
// Functions: 0x005ab700 to 0x005aba0c, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/fn_005C8700.cpp).
// HYPOTHESIS: it belongs in Common/Thread/Optex.h, shared by the units, once they can move.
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

#include "unsorted/tAccessPointer_005ab93f.h"
// The class is in the header above; empty lines keep the line numbers.

















#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncMapProcedures__tEconomicStatusRequest.h"
#include "unsorted/nStoredProcedureArguments__tEconomicStatusRequest.h"
#include "unsorted/tDistanceToEmpireBase.h"

// MATCH-ONLY: never called; VC6 emits the library string's _Tidy here, so that it is known not to
// throw when this unit's copy of num_put's do_put( bool ) (0x0041a8b2) is compiled.
void fn_005ab700_tidy_use( std::string* text )
{
	text->~basic_string();
}

// HYPOTHESIS: the request's own getter of the empire, folded with others; claimed as a free function.
long __fastcall fn_005c7fb3( char* param_1 );

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the pointer tMapCtlrS::fn_005b9f5c returns. That function is claimed for the vector of
// int, whose pointer has another destructor (0x0042c75e); this one builds the result in place,
// passing the hidden result pointer by hand, and expands the destructor 0x005ab93f inline: the
// release, then the tOptex at +0.
class fn_005ab700_pointer
{
public:
	fn_005ab700_pointer( tMapCtlrS* ctlr ) : field_00( ctlr ) {}
	__forceinline ~fn_005ab700_pointer()
	{
		( (tAccessPointer_005ab93f*)this )->fn_005ab96a();
	}

	// The tOptex, which the called function constructs with the rest of the pointer.
	struct tAccess
	{
		tAccess( tMapCtlrS* ctlr )
		{
			( ctlr->*reinterpret_cast<void (tMapCtlrS::*)( tAccess* )>( &tMapCtlrS::fn_005b9f5c ) )( this );
		}
		~tAccess() { ( (tOptex*)this )->~tOptex(); }
		long pad00[5];
	} field_00;
	long pad14[2];
};

// The callback for a request for an empire's economic status: answers with the status, the sum of
// all empires' second value and their number.
// HYPOTHESIS: the controller's vector holds tEmpireEconomicStatus, by the element's size and the
// response's constructor.
// MATCH-ONLY: the casts name the folded callees each by its one symbol.
// FUNCTION: STARFLEETOP 0x005ab700
void nAsyncMapProcedures::tEconomicStatusRequest::fn_005ab700( const nDataStore::tBuffer* buffer )
{
	typedef std::vector< tEmpireEconomicStatus > tStatuses;

	nStoredProcedureArguments::tEconomicStatusRequest request;
	nDataStore::tInput input( buffer );
	input >> request;

	fn_00719050();

	fn_005ab700_pointer locked( (tMapCtlrS*)field_44 );
	tAccessPointer_005ab93f& statuses = (tAccessPointer_005ab93f&)locked;
	tStatuses::iterator found = ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).end();
	long total = 0;
	long count = 0;
	for( tStatuses::iterator it = ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).begin();
		it != ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).end(); ++it )
	{
		total += ( (tDistanceToEmpireBase*)it )->fn_005b64dc();
		++count;
		if( ( (tDistanceToEmpireBase*)it )->fn_005b649e() == fn_005c7fb3( (char*)&request ) )
			found = it;
	}

	if( found == ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).end() )
	{
		statuses.fn_005ab96a();
		nLog::info << "Could not find the appropriate empire economic status for " << (int)fn_005c7fb3( (char*)&request ) << nLog::report;

		nStoredProcedureArguments::tEconomicStatusRequest::tEconomicStatusResponse response;
		response.fn_00716310( 1 );
		field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
	}
	else
	{
		nStoredProcedureArguments::tEconomicStatusRequest::tEconomicStatusResponse response( *found, total, count );
		statuses.fn_005ab96a();
		response.fn_00716310( 0 );
		field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
	}
}

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets an unwind state before calling it in 0x005ab700 and none in
// 0x005ab93f: the compiler learns that it cannot throw once it has compiled it, which the first
// use, in 0x005ab700, makes it do. So it needs no throw() here, unlike unsorted/fn_005C8700.cpp.
// HYPOTHESIS: it belongs in Common/Thread/Optex.h, shared by the units, once they can move.
inline tOptex::~tOptex()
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

// FUNCTION: STARFLEETOP 0x005ab93f
tAccessPointer_005ab93f::~tAccessPointer_005ab93f()
{
	fn_005ab96a();
}

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005ab96a
void tAccessPointer_005ab93f::fn_005ab96a()
{
	tOptex::tGuard guard(&field_00);
	if (field_14 != 0) {
		field_18->Leave();
		field_14 = 0;
	}
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ab9f4
void fn_005ab9f4()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005aba00
void fn_005aba00()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005aba0c
void fn_005aba0c()
{
	atexit(fn_004bd431);
}
