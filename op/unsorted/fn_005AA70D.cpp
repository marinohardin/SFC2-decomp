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
#include "Common/Thread/AccessPointer.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "unsorted/fn_00555541_owner.h"
#include "unsorted/fn_0057a4ab_Ostream.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005b69e9_element.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest.h"
#include "unsorted/SharedEnums.h"
#include <vector>

// MATCH-ONLY: never called; VC6 emits the library string's _Tidy here, so that it is known not to
// throw when this unit's copy of num_put's do_put( bool ) (0x0041a8b2) is compiled.
void fn_005aa70d_tidy_use( std::string* text ) { text->~basic_string(); }

// MATCH-ONLY: declared only, so that they are called out of line (0x0053d691, 0x0053e07f, 0x0053f4ea).
template<> std::vector<nDatabase::tID>::~vector();
template<> std::vector<nDatabase::tID>::vector( const std::vector<nDatabase::tID>& x );
template<> std::vector<tServCharacter>::~vector();

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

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

// HYPOTHESIS: the 32-byte element of the map controller's vector (fn_005bc938_elem): a hex, the
// flags of the bases on it, a number that is above zero for a planet, and the race.
struct fn_005aa7e8_base
{
	int field_00[5];
	int field_14;
	int field_18;
	int field_1c;
};

// The callback for message 0x1e: for each base on the map keeps one character that stands on its
// hex with one ship of the base's class, by clearing its identifier; the others are deleted.
// HYPOTHESIS: field_48 is the map controller (the relay's member at +0xd4).
// MATCH-ONLY: the casts reach the folded bodies under the names the symbol table has (0x0058c2e1,
// 0x00604259, 0x005e8f29, 0x005b69e9, 0x0057a4ab, 0x00719490).
// FUNCTION: STARFLEETOP 0x005aa7e8
void nAsyncMapProcedures::tCorrectBaseAIBug::fn_005aa7e8( const nDataStore::tBuffer* buffer )
{
	typedef nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse tFolded;

	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	nLog::info << "Fix BaseAIBug: Now figuring out which ones to keep" << nLog::report;

	fn_005aae14_vector bases = ( (tMapCtlrS*)field_48 )->fn_005b9727();
	long keeping = 0;
	for( fn_005aa7e8_base* base = (fn_005aa7e8_base*)bases.m_first; base != (fn_005aa7e8_base*)bases.m_last; ++base )
	{
		nDatabase::tID noID;
		for( std::vector<tServCharacter>::iterator it = ( (std::vector<tServCharacter>*)( (tFolded&)response ).fn_0058c2e1() )->begin();
			it != ( (std::vector<tServCharacter>*)( (tFolded&)response ).fn_0058c2e1() )->end(); ++it )
		{
			if( it->GetID().IsValid() && ( (fn_005b69e9_element&)( (fn_005430ad_owner*)it )->fn_005434b1() ).fn_005b69e9( (int)base ) && it->fn_005433f4() )
			{
				fn_0042c709_ptr shipCaches = ( (fn_005430ad_owner*)it )->fn_005434f7();
				if( &*(tAccessPointer< int, int >&)shipCaches != 0
					&& ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)shipCaches ).size() == 1 )
				{
					bool found = false;
					switch( ( (fn_005e89fd_layout*)( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)shipCaches ).begin() )->fn_005e8f29() )
					{
						case kClassPlanets:
							found = base->field_18 > 0;
							break;
						case kClassStarBase:
							found = ( base->field_14 & 1 ) != 0;
							break;
						case kClassBattleStation:
							found = ( base->field_14 & 2 ) != 0;
							break;
						case kClassBaseStation:
							found = ( base->field_14 & 4 ) != 0;
							break;
						case kClassListeningPost:
						case kClassSpecial:
							if( base->field_14 & 0x18 )
								found = true;
							break;
					}
					if( found )
					{
						++keeping;
						it->SetID( noID );
						break;
					}
				}
			}
		}
	}

	std::vector<nDatabase::tID> ids;
	for( std::vector<tServCharacter>::iterator it = ( (std::vector<tServCharacter>*)( (tFolded&)response ).fn_0058c2e1() )->begin();
		it != ( (std::vector<tServCharacter>*)( (tFolded&)response ).fn_0058c2e1() )->end(); ++it )
	{
		if( it->GetID().IsValid() && it->fn_005433f4() )
			ids.push_back( it->GetID() );
	}

	(std::ostream&)( (fn_0057a4ab_Ostream&)( nLog::info << "Fix BaseAIBug: Keeping " << keeping << " and removing " ) ).fn_0057a4ab( ids.size() )
		<< " Base AIs" << nLog::report;

	if( ids.empty() )
	{
		fn_00719360( 0x20 );
		fn_005aac18();
		return;
	}

	fn_00719050();
	nStoredProcedureArguments::tKillCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x1f ) );
	( (fn_00555541_owner&)request ).fn_00555541( ids );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x19, &request );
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
