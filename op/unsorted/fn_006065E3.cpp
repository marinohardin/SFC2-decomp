// Unit:      unsorted/fn_006065E3.cpp
// Functions: 0x006065e3 to 0x006069d2, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include "unsorted/fn_00402fe2_sstream.h"
#include <string>
#include <vector>

#include "Common/CommandLineArgs.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005d9b26_object.h"
#include "unsorted/fn_00606f87_owner.h"
#include "unsorted/nAsyncClientSecurityProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tServerChallengeRequest__tServerChallengeResponse.h"
#include "unsorted/nStoredProcedureArguments__tVerifyClientRequest.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tExtractor.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tObject_0092deb4.h"

// Defined in unsorted/fn_00606382.cpp.
#include "unsorted/g_00c3a370_Owner.h"
// HYPOTHESIS: a string like the one above; 0x0060668e builds the registry entry from it.
extern std::string g_00c3a398;

// Defined in unsorted/fn_005D1000.cpp: the text in lower case.
std::string fn_005d11f8( const std::string& text );

// The string inserter (unsorted/fn_00404000.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// Claimed in unsorted/fn_0042D000.cpp (0x0042d292).
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;

// The copies unsorted/fn_00402000.cpp (0x00402d42) and unsorted/fn_005FB000.cpp (0x005fb124) define.
template<> std::vector<std::string>::~vector();
template<> std::vector<std::string>::iterator std::vector<std::string>::insert( iterator _P, const std::string& _X );

// HYPOTHESIS: makes the answer (the last argument) from the key and the server's challenge.
extern "C" void fn_006c2200( const char* key, const char* challenge, char* answer );

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00531000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// MATCH-ONLY: the casts in this unit reach folded functions under the names they are claimed with
// (0x00719490, 0x0058c2e1, 0x00604259, 0x005e8f21, 0x00606efd).

// The callback for message 0: asks the server for a challenge.
// FUNCTION: STARFLEETOP 0x006065e3
void nAsyncClientSecurityProcedures::tInitialize::fn_006065e3( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kInitialize (Security)" << nLog::report;

	fn_00719050();

	nStoredProcedureArguments::tServerChallengeRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ) );
	field_1c->fn_00714020( fn_005d27f1()->fn_005d34d7().Get(), 3, &request );
}

// The callback for message 1: answers the server's challenge.
// HYPOTHESIS: the size of answer; the stack frame gives 73 to 76.
// FUNCTION: STARFLEETOP 0x0060668e
void nAsyncClientSecurityProcedures::tInitialize::fn_0060668e( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tServerChallengeRequest::tServerChallengeResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	fn_005d9b26_object entry( g_00c3a398 );
	entry.fn_005d9ffe( (HKEY)2 );
	std::string key = entry.fn_005d9be5();
	if( tCommandLineArgs::Instance()->ParameterPresent( "testauth" ) )
	{
		key = g_00c3a370_Owner::g_00c3a370;
	}
	key = fn_005d11f8( key );

	char answer[73];
	fn_006c2200( key.c_str(), ( (const std::string&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).c_str(), answer );
	field_46c = answer;

	nStoredProcedureArguments::tVerifyClientRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 2 ), field_48, field_46c,
		(const tClientCharacter&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2(),
		(const std::string&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() );
	field_1c->fn_00714020( fn_005d27f1()->fn_005d34d7().Get(), 2, &request );
}

// The callback for message 2: keeps the server's verdict in the relay (0x00606efd stores at +0xd0,
// 0x00606f0a at +0xd4).
// HYPOTHESIS: field_44 is the tSecurityRelayC.
// FUNCTION: STARFLEETOP 0x0060690e
void nAsyncClientSecurityProcedures::tInitialize::fn_0060690e( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tVerifyClientRequest::tVerifyClientRequestResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	if( ( (const tHexPoint&)response ).fn_005e8f21() == 0 )
	{
		( (tBaseWeapon*)field_44 )->tBaseWeapon::vfunction145( 1 );
	}
	else if( ( (const tHexPoint&)response ).fn_005e8f21() == 1 )
	{
		( (tBaseWeapon*)field_44 )->tBaseWeapon::vfunction145( 2 );
		( (fn_00606f87_owner*)field_44 )->fn_00606f0a( response.fn_0055f939() );
	}
	else
	{
		( (tBaseWeapon*)field_44 )->tBaseWeapon::vfunction145( 2 );
	}
}

// MATCH-ONLY: leaves no code. Its calls below, after the block, change the shares of VC6's inline
// budget, so that both streams' `vbase destructor' (0x00401fd2) is expanded, as in the original;
// what changed that budget there is not recovered.
inline int fn_006069d2_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// Files the CRCs of the executable, the scripts, and the fighter and ship lists.
// FUNCTION: STARFLEETOP 0x006069d2
void nAsyncClientSecurityProcedures::tInitialize::fn_006069d2()
{
	{
		tExtractor extractor;
		std::vector<std::string> files;

		files.push_back( extractor.GetFullyQualifiedExecutablePath() );
		field_48.fn_005d09fb( files );

		std::stringstream scripts;
		fn_00404e8a( scripts, extractor.GetRawPathFromPathAndFilename( extractor.GetFullyQualifiedExecutablePath() ) );
		scripts << "\\Assets\\Scripts";
		field_48.fn_005d0bac( scripts.str(), "*.scr" );

		std::stringstream specs;
		fn_00404e8a( specs, extractor.GetRawPathFromPathAndFilename( extractor.GetFullyQualifiedExecutablePath() ) );
		specs << "\\Assets\\specs";
		field_48.fn_005d0bac( specs.str(), "ftrlist.txt" );
		field_48.fn_005d0bac( specs.str(), "shiplist.txt" );
	}
	fn_006069d2_budget( (const int*)this );
	fn_006069d2_budget( (const int*)this );
	fn_006069d2_budget( (const int*)this );
	fn_006069d2_budget( (const int*)this );
}
