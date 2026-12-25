//	nStoredProcedureArguments__tKillNewsRequest.h
//
//	The request to remove old news. Its constructors and destructor are in
//	unsorted/nStoredProcedureArguments__tKillNewsRequest.cpp.
//
#if !defined( nStoredProcedureArguments__tKillNewsRequest_h )
#define nStoredProcedureArguments__tKillNewsRequest_h

#include "Common/DataStore/Streamable.h"
#include "unsorted/tNewsStory.h"

// HYPOTHESIS: only what its users need is declared: the member at +0x0c and the stream functions
// every tStreamable has.
namespace nStoredProcedureArguments { class tKillNewsRequest : public nDataStore::tStreamable
	{
	public:
		tKillNewsRequest();
		tKillNewsRequest( const tNewsStory::tDetailTime& time );
		virtual ~tKillNewsRequest();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		tNewsStory::tDetailTime field_0c;
	};
}

#endif
