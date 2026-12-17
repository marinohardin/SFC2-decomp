//	nStoredProcedureArguments__tGetFleetDataRequest__tGetFleetDataResponse__tFleetIconInfo.cpp
//
//	Name from the exe's RTTI
//	(.?AVtFleetIconInfo@tGetFleetDataResponse@tGetFleetDataRequest@nStoredProcedureArguments@@).

// MATCH-ONLY: the original calls the out-of-line tInput::Get (0x0042a309).
#define DATASTORE_OUT_OF_LINE_GET

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tGetFleetDataRequest.h"
#include "unsorted/tHexPoint.h"

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: the response declares only what this unit needs.
	class tGetFleetDataRequest::tGetFleetDataResponse
	{
	public:
		class tFleetIconInfo : public nDataStore::tStreamable
		{
		public:
			tFleetIconInfo();
			virtual ~tFleetIconInfo();

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

		protected:
			// HYPOTHESIS: the types of the plain fields; the constructor leaves +0x48 alone.
			nDatabase::tID field_0c;
			nDatabase::tID field_1c;
			tHexPoint field_2c;
			int32s field_40;
			bool field_44;
			int field_48;
			int32s field_4c;
		};
	};

	// FUNCTION: STARFLEETOP 0x005544bb
	tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo::tFleetIconInfo()
		: field_40( -1 ),
		  field_44( false ),
		  field_4c( 0 )
	{
	}

	// FUNCTION: STARFLEETOP 0x00554518
	// FUNCTION: STARFLEETOP 0x00554534
	tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo::~tFleetIconInfo()
	{
	}

	// FUNCTION: STARFLEETOP 0x0055458a
	void tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo::StreamOut( nDataStore::tOutput& output ) const
	{
		output << field_0c << field_1c << field_2c << (int32u)field_40 << field_44 << (int32u)field_4c;
	}

	// FUNCTION: STARFLEETOP 0x005545e8
	void tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo::StreamIn( nDataStore::tInput& input )
	{
		input >> field_0c >> field_1c >> field_2c >> field_40 >> field_44 >> field_4c;
	}

};
