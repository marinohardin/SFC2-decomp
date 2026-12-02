#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the string write is the out-of-line copy in tClientCharacter.cpp (0x0042a116)
#include "Common/DateAndTime.h"
#include "Common/DataStore/DataStoreOutput.h"

namespace nStoredProcedureArguments
{
	class tVerifyClientRequest
	{
	public:
		class tVerifyClientRequestResponse : public tDateAndTime
		{
		public:
			void vfunction2( nDataStore::tOutput& output ) const;
			std::string fn_0055f939() const;

		protected:
			int32u m10;	// HYPOTHESIS: unsigned 32-bit value written by the 0x00535919 write
			std::string m14;
		};
	};
}

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055f8ea
void tVerifyClientRequest::tVerifyClientRequestResponse::vfunction2( nDataStore::tOutput& output ) const
{
	tDateAndTime::StreamOut( output );
	output << m10 << m14;
}

// FUNCTION: STARFLEETOP 0x0055f939
std::string tVerifyClientRequest::tVerifyClientRequestResponse::fn_0055f939() const
{
	return m14;
}

}
