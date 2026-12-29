// Unit:      unsorted/nAsyncMapProcedures__tCreateBaseAIs_005AAFCA.cpp
// Functions: 0x005aafca to 0x005aafca, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMapProcedures__tCreateBaseAIs.h"
#include "unsorted/fn_005bc938_elem.h"
#include "unsorted/nStoredProcedureArguments__tCreateAICharactersRequest__tCreateAICharactersResponse.h"
#include "unsorted/fn_0057a4ab_Ostream.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "Switch/Switch.h"
#include <vector>

// MATCH-ONLY: declared only, so that both are called out of line (0x00552153 and 0x005521be).
template<> std::vector<tAICharacterParameters>::vector( const std::vector<tAICharacterParameters>& );
template<> std::vector<tAICharacterParameters>::~vector();

// The callback for message 0x18: takes the map's list, hands its first 100 entries to 0x005ab111
// and asks for the characters.
// HYPOTHESIS: field_44 is the map controller (the relay's member at +0xd4), and field_58 the
// vector of tAICharacterParameters its copy and its destructor are claimed for.
// MATCH-ONLY: the linker folded tAsyncProcedure::fn_00719490 (0x00719490) with
// tThreadPool::GetThreadCount, and the stream's number inserter is claimed on
// fn_0057a4ab_Ostream; the casts reach the bodies under those names.
// FUNCTION: STARFLEETOP 0x005aafca
void nAsyncMapProcedures::tCreateBaseAIs::fn_005aafca( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	field_48.fn_005ab2e7( ( (tMapCtlrS*)field_44 )->fn_005b9727() );

	int remaining = 100;
	for( fn_005bc938_elem* i = field_48.m_first; i != field_48.m_last; ++i )
	{
		fn_005ab111( i );
		if( --remaining == 0 )
			break;
	}

	std::vector<tAICharacterParameters>& parameters = (std::vector<tAICharacterParameters>&)field_58;
	(std::ostream&)( (fn_0057a4ab_Ostream&)( nLog::info << "tCreateBaseAIs::OnCreateBaseAIs making " ) ).fn_0057a4ab( parameters.size() )
		<< " AI characters." << nLog::report;

	nStoredProcedureArguments::tCreateAICharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x19 ), parameters );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 4, &request );
}
