#include <sstream>
#include <string>
#include <time.h>
#include <vector>

#include "Common/Settings.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncScoreProcedures__tMissionComplete.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tProcessBattleRequest.h"
#include "unsorted/nStoredProcedureArguments__tReadyToPlayRequest__tResponse.h"
#include "unsorted/nStoredProcedureArguments__tStoreBattleResultRequest.h"
#include "unsorted/nStoredProcedureArguments__tToggleTimeRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/fn_005a2b4a_owner.h"
#include "unsorted/fn_005A4173_Owner.h"
#include "unsorted/fn_005d2b0b_Object.h"

namespace std {
// MATCH-ONLY: the definition is the one in unsorted/fn_0057A000.cpp (0x0057aa2e); declared here so
// this unit does not instantiate a second, different copy from the library header's template.
string operator+( const char* _L, const string& _R );
}

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector< nDatabase::tID >::~vector();

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// HYPOTHESIS: 0x00739f20 takes and returns a double (an exponential, from its use here).
double fn_00739f20(double x);

// HYPOTHESIS: 0x0059e496 turns a rank into the last part of a settings key (from the key it is
// appended to); its argument type is not known.
std::string __stdcall fn_0059e496(long rank);

// MATCH-ONLY: the exe folds this getter with nException::tBaseException::GetFile (0x006fd600); the
// cast calls it under that name.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for the mission's results: keeps them, sends the clock its request and asks for the
// characters of the teams that took part.
// MATCH-ONLY: the check is validate() written out, because its text names the response's members
// (fWasHost, fMissionCompleteResults, fTeamMissionCompleteResults), which the shared headers
// still call m_2c, m_30 and m_20.
// MATCH-ONLY: tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount (0x00719490)
// and tID::GetObjectID with nException::tBaseException::GetFile (0x006fd600); the casts call them
// under those names.
// HYPOTHESIS: each team's result holds a tID at 0x10 (fPad_04[3]), as in 0x00551605.
// FUNCTION: STARFLEETOP 0x0059cb25
void nAsyncScoreProcedures::tMissionComplete::fn_0059cb25( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tReadyToPlayRequest::tResponse missionComplete;
	nDataStore::tInput input( pBuffer );
	input >> missionComplete;
	if( !missionComplete.m_2c && missionComplete.m_30.m_20.size() > 1 )
	{
#line 100
		nException::tValidationFailed failed( "! ( ( ! missionComplete.fWasHost ) && ( missionComplete.fMissionCompleteResults.fTeamMissionCompleteResults.size() > 1 ) )", __FILE__, __LINE__ );
#line 72
		failed.ReportException();
	}
	if( !missionComplete.m_2c && missionComplete.m_30.m_20.size() > 1 )
		missionComplete.fn_00551605();

	field_58 = missionComplete.m_30;
	field_88 = missionComplete.m_0c;
	field_98 = missionComplete.m_1c;
	field_a8 = missionComplete.m_2c;

	std::stringstream stream;
	fn_00404e8a( stream << "MC (" << (int32u)( (nException::tBaseException&)field_88 ).tBaseException::GetFile() << ":", field_98 )
		<< ( field_a8 ? ") hosted" : ") reports" ) << " battle at hex(" << field_58.m_0c.fn_0055f269() << "," << field_58.m_0c.fn_005e8f21() << ") ";
	field_44 = stream.str();
	fn_00404e8a( nLog::info, field_44 ) << "Processing..." << nLog::report;

	if( ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A41a9() )
	{
		nStoredProcedureArguments::tToggleTimeRequest request( true );
		field_1c->fn_00714020( ( (fn_005d2b0b_Object*)fn_005d27f1() )->fn_005d2b0b().Get(), 3, &request );
	}

	if( field_a8 )
	{
		field_228.fn_0054815d( 0 );
		field_228.fn_00548167( time( NULL ) );
		field_228.fn_00548171( field_88 );
		field_228.fn_00548192( field_58.m_20.size() );
		field_228.fn_005481ab( field_58 );
	}

	fn_00719050();
	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ), false );
	for( std::vector< tObject_0053d20b >::iterator i = field_58.m_20.begin(); i != field_58.m_20.end(); ++i )
		const_cast< std::vector< nDatabase::tID >& >( request.fn_0055e877() ).push_back( *reinterpret_cast< const nDatabase::tID* >( &i->fPad_04[3] ) );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 9, &request );
}

// FUNCTION: STARFLEETOP 0x0059d9a9
void nAsyncScoreProcedures::tMissionComplete::fn_0059d9a9( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tProcessBattleRequest::tProcessBattleRequestResponse response;
	nDataStore::tInput input( pBuffer );
	input >> response;
#line 468
	validate( response.GetResult() == nSwitch::tResponse::kSuccess );
#line 119
	vfunction3();
	fn_0059ec64();
	if( field_a8 )
	{
		nStoredProcedureArguments::tStoreBattleResultRequest request( field_228 );
		field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x41, &request );
	}
}

// FUNCTION: STARFLEETOP 0x0059e71f
long __stdcall fn_0059e71f(long rank)
{
    long value;
    std::string key = "Score/RankBonusPrestige/" + fn_0059e496(rank);
    fn_005d481f()->GetValue(key, &value);
    return value;
}

// HYPOTHESIS: the getters 0x005a4208 and 0x005a4220 return vectors; only the first's size and
// element size (0x10) are used, so its element type is a guess.
// FUNCTION: STARFLEETOP 0x0059e793
int nAsyncScoreProcedures::tMissionComplete::fn_0059e793( unsigned int value )
{
	int result = -1;
	unsigned int count = ( (std::vector<std::string>*)( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A4208() )->size();
	for( unsigned int i = 0; i < count; i++ )
	{
		if( value >= (*(std::vector<unsigned int>*)( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A4220())[i] )
			result++;
	}
	if( result > 7 )
		result = 7;
	return result;
}

// HYPOTHESIS: parameter names and meaning; the shape is a logistic curve of x / scale.
// FUNCTION: STARFLEETOP 0x0059e7f6
double __stdcall fn_0059e7f6(double x, double scale)
{
    return 1.0 / (fn_00739f20(-(x / scale)) + 1.0);
}
