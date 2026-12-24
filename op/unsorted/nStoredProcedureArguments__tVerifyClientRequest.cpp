// Unit:      unsorted/nStoredProcedureArguments__tVerifyClientRequest.cpp
// Functions: 0x0055f96f to 0x0055f9fe, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tVerifyClientRequest.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055f96f
tVerifyClientRequest::tVerifyClientRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055f9fe
tVerifyClientRequest::tVerifyClientRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const tVerification& param_3, std::string param_4, const tClientCharacter& param_5, const std::string& param_6 )
	: tRequestWithResponse( replyAddress, param_2 ), m18( param_3 ), m43c( param_4 ), m44c( param_5 ), m544( param_6 )
{
}

}
