#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the original calls the out-of-line operator<<( const std::string& ) (0x0042a116)
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#include "unsorted/nStoredProcedureArguments__tGetChatChannelsRequest.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

// The original's stream operators for this vector (0x0055d51c, 0x0055d575) write and read each
// channel as a streamable object, which tChatChannel.h does not declare yet; only declared here.
namespace nDataStore
{
template<>
tOutput& operator<<( tOutput& output, const std::vector< tChatChannel >& value );
template<>
tInput& operator>>( tInput& input, std::vector< tChatChannel >& value );
};

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055d253
void tGetChatChannelsRequest::tResponse::StreamOut( nDataStore::tOutput& output ) const
{
	output << m_10 << m_20;
}

// FUNCTION: STARFLEETOP 0x0055d270
void tGetChatChannelsRequest::tResponse::StreamIn( nDataStore::tInput& input )
{
	input >> m_10 >> m_20;
}

};

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0055d28d_objm10
{
public:
	int fn_0055d344(int);
};

class fn_0055d28d_owner
{
public:
	int fn_0055d28d(int a1);

	char	pad00[0x10];
	fn_0055d28d_objm10	m_10;
};

// FUNCTION: STARFLEETOP 0x0055d28d
int fn_0055d28d_owner::fn_0055d28d(int a1)
{
	return m_10.fn_0055d344(a1);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0055d29c_owner
{
public:
	void fn_0055d29c(const std::string & a1);

	char	pad00[0x20];
	std::string	m_20;
};

// FUNCTION: STARFLEETOP 0x0055d29c
void fn_0055d29c_owner::fn_0055d29c(const std::string & a1)
{
	m_20 = a1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0055d2b3_owner
{
public:
	int * fn_0055d2b3();

	char	pad00[0x20];
	int	m_20;
};

// FUNCTION: STARFLEETOP 0x0055d2b3
int * fn_0055d2b3_owner::fn_0055d2b3()
{
	return &m_20;
}
