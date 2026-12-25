#include <string>

#include "Common/Settings.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncScoreProcedures__tMissionComplete.h"
#include "unsorted/nStoredProcedureArguments__tProcessBattleRequest.h"
#include "unsorted/nStoredProcedureArguments__tStoreBattleResultRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/fn_005a2b4a_owner.h"
#include "unsorted/fn_005A4173_Owner.h"

namespace std {
// MATCH-ONLY: the definition is the one in unsorted/fn_0057A000.cpp (0x0057aa2e); declared here so
// this unit does not instantiate a second, different copy from the library header's template.
string operator+( const char* _L, const string& _R );
}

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

// FUNCTION: STARFLEETOP 0x0059d9a9
void nAsyncScoreProcedures::tMissionComplete::fn_0059d9a9( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tProcessBattleRequest::tProcessBattleRequestResponse response;
	nDataStore::tInput input( pBuffer );
	input >> response;
#line 468
	validate( response.GetResult() == nSwitch::tResponse::kSuccess );
#line 46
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
