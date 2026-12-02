#include "Common/DateAndTime.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"

#include <string>

// HYPOTHESIS: the callee takes the stream and the second string-sized field.
nDataStore::tOutput& fn_0055e09c( nDataStore::tOutput& output, const std::string* value );

namespace nStoredProcedureArguments
{
namespace tRequestChatServerInfo
{

class tRequestChatServerInfoResponse : public tDateAndTime
{
public:
	virtual void vfunction2( nDataStore::tOutput& output ) const;

protected:
	// HYPOTHESIS: a streamable sub-object of 0x50 bytes; its class is not known yet.
	char f10[0x50];
	std::string f60;
	std::string f70;
};

// FUNCTION: STARFLEETOP 0x0055dac5
void tRequestChatServerInfoResponse::vfunction2( nDataStore::tOutput& output ) const
{
	tDateAndTime::StreamOut( output );
	fn_0055e09c( output << *(const nDataStore::tStreamable*)f10 << f60, &f70 );
}

}
}
