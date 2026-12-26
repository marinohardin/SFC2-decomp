//	nStoredProcedureArguments__tKillNewsRequest.h
//
//	Name from the exe's RTTI. The request to remove news stories by their time.
//
#if !defined( nStoredProcedureArguments__tKillNewsRequest_h )
#define nStoredProcedureArguments__tKillNewsRequest_h

#include "Common/DataStore/Streamable.h"
#include "unsorted/tNewsStory.h"

// HYPOTHESIS: only what the rebuilt functions need is declared: the member at +0x0c, and the two
// virtual functions tStreamable leaves pure, since 0x00573737 makes one.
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
