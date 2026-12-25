// Unit:      unsorted/nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest__tGetNearbyLoggedOnCharactersRequestResponse.cpp

#include "unsorted/nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_0054340c_owner.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"
#include <vector>

namespace nDataStore
{
	// The body is 0x0053ffd7, in unsorted/fn_0053F000.cpp.
	template<> tInput& operator>>( tInput& input, std::vector< fn_0054340c_owner >& value );
	// The body is in unsorted/fn_0053F000.cpp.
	template<> tOutput& operator<<( tOutput& output, const std::vector< fn_0054340c_owner >& value );
}

namespace nStoredProcedureArguments { class tGetNearbyLoggedOnCharactersRequest::tGetNearbyLoggedOnCharactersRequestResponse : public nSwitch::tResponse
	{
	public:
		tGetNearbyLoggedOnCharactersRequestResponse();
		// The destructor is the implicit one: 0x00554f66 stores no vftable.

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		std::vector< tServCharacter > m_10;
		// HYPOTHESIS: the type and meaning; 0x00554f1e zeroes +0x20.
		int32 m_20;
	};

}

// FUNCTION: STARFLEETOP 0x00554f1e
nStoredProcedureArguments::tGetNearbyLoggedOnCharactersRequest::tGetNearbyLoggedOnCharactersRequestResponse::tGetNearbyLoggedOnCharactersRequestResponse()
	: tResponse( 0 ),
	  m_20( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00554f4a ??_GtGetNearbyLoggedOnCharactersRequestResponse@tGetNearbyLoggedOnCharactersRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00554f66 ??1tGetNearbyLoggedOnCharactersRequestResponse@tGetNearbyLoggedOnCharactersRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00554f9b
void nStoredProcedureArguments::tGetNearbyLoggedOnCharactersRequest::tGetNearbyLoggedOnCharactersRequestResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the linker shares tDateAndTime::StreamOut with nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	output << reinterpret_cast< const std::vector< fn_0054340c_owner >& >( m_10 ) << m_20;
}

// FUNCTION: STARFLEETOP 0x00554fc4
void nStoredProcedureArguments::tGetNearbyLoggedOnCharactersRequest::tGetNearbyLoggedOnCharactersRequestResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	// HYPOTHESIS: fn_0054340c_owner is the placeholder for tServCharacter that 0x0053ffd7 is
	// claimed with, hence the cast.
	input >> reinterpret_cast< std::vector< fn_0054340c_owner >& >( m_10 ) >> m_20;
}
