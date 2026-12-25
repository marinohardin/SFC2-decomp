// Unit:      unsorted/fn_005AA70D.cpp
// Functions: 0x005aa70d to 0x005aaeae, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

#include "unsorted/nAsyncMapProcedures__tCreateBaseAIs.h"
#include "unsorted/fn_005bc938_elem.h"
#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tCorrectBaseAIBug.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapDescRequest__tResponse.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapDescStore.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapDescRequest.h"
#include <vector>

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

// The callback for message 0x1d: asks for every character (an empty list of identifiers).
// MATCH-ONLY: the cast to tThreadPool; see 0x005aaca2.
// FUNCTION: STARFLEETOP 0x005aa70d
void nAsyncMapProcedures::tCorrectBaseAIBug::fn_005aa70d( const nDataStore::tBuffer* buffer )
{
	fn_00719050();
	nLog::info << "Fix BaseAIBug: Requesting all characters" << nLog::report;

	std::vector<nDatabase::tID> ids;
	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x1e ), ids, false );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x12, &request );
}

// HYPOTHESIS: the callback for message 0x1f; the buffer is not read.
// FUNCTION: STARFLEETOP 0x005aabeb
void nAsyncMapProcedures::tCorrectBaseAIBug::fn_005aabeb( const nDataStore::tBuffer* buffer )
{
	nLog::info << "Fix BaseAIBug: Extra Base AIs deleted" << nLog::report;
	fn_00719050();
	fn_005aac18();
}

// Asks for the map's description; 0x005aaca2 takes the answer.
// MATCH-ONLY: the cast to tThreadPool; see 0x005aaca2.
// FUNCTION: STARFLEETOP 0x005aac18
void nAsyncMapProcedures::tCorrectBaseAIBug::fn_005aac18()
{
	nStoredProcedureArguments::tMetaMapDescRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x20 ), true );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x26, &request );
}

// Reads the map's description, sets its CorrectedBaseAIs column and stores it again.
// MATCH-ONLY: the linker folded tAsyncProcedure::fn_00719490 (0x00719490) with
// tThreadPool::GetThreadCount, the name the SDK library gives that address; the cast reaches
// the body under it.
// FUNCTION: STARFLEETOP 0x005aaca2
void nAsyncMapProcedures::tCorrectBaseAIBug::fn_005aaca2( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapDescRequest::tResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	nLog::info << "Fix BaseAIBug: Noting correction in database" << nLog::report;

	fn_00719050();

	response.m_0c.m_50 = true;
	nStoredProcedureArguments::tMetaMapDescStore request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x21 ), response.m_0c );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x28, &request );
}

// FUNCTION: STARFLEETOP 0x005aadda
void nAsyncMapProcedures::tCorrectBaseAIBug::fn_005aadda( const nDataStore::tBuffer* buffer )
{
	nLog::info << "Fix BaseAIBug: Done!" << nLog::report;
	nLog::info << "Fix BaseAIBug: NOTE: This should only occur ONCE!" << nLog::report;
	fn_00719050();
}

// HYPOTHESIS: the vector's members: an allocator byte, then first, last and end.
struct fn_005aae14_layout
{
	char allocator[4];
	fn_005bc938_elem* first;
	fn_005bc938_elem* last;
	fn_005bc938_elem* end;
};

// MATCH-ONLY: stands for the library's inline _Destroy; 0x005aae47 is the element's destructor.
inline void fn_005aae14_destroy(fn_005bc938_elem* f, fn_005bc938_elem* l)
{
	for (; f != l; ++f)
		f->FUN_005aae47();
}

// FUNCTION: STARFLEETOP 0x005aae14
fn_005aae14_vector::~fn_005aae14_vector()
{
	fn_005aae14_layout* v = (fn_005aae14_layout*)this;
	fn_005aae14_destroy(v->first, v->last);
	operator delete(v->first);
	v->first = 0, v->last = 0, v->end = 0;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005aae8a
void fn_005aae8a()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005aae96
void fn_005aae96()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005aaea2
void fn_005aaea2()
{
	atexit(fn_004bd431);
}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005aaeae
nAsyncMapProcedures::tCreateBaseAIs::tCreateBaseAIs( void* arg ) :
	field_44( arg )
{
	fn_00718f10( 0x18, new tMemberCallback<nAsyncMapProcedures::tCreateBaseAIs,const nDataStore::tBuffer*>( this, fn_005aafca ) );
	fn_00718f10( 0x19, new tMemberCallback<nAsyncMapProcedures::tCreateBaseAIs,const nDataStore::tBuffer*>( this, fn_005ab2df ) );
	fn_00719050();
}
