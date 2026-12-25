//	nStoredProcedureArguments__tGetFleetDataRequest__tGetFleetDataResponse.h
//
//	Names from the exe's RTTI: the response (base nSwitch::tResponse, vftable 0x007b17dc) and its
//	tFleetIconInfo.
//
#if !defined( nStoredProcedureArguments__tGetFleetDataRequest__tGetFleetDataResponse_h )
#define nStoredProcedureArguments__tGetFleetDataRequest__tGetFleetDataResponse_h

#include <vector>

#include "unsorted/nStoredProcedureArguments__tGetFleetDataRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tHexPoint.h"

namespace nStoredProcedureArguments
{

	class tGetFleetDataRequest::tGetFleetDataResponse : public nSwitch::tResponse
	{
	public:
		class tFleetIconInfo : public nDataStore::tStreamable
		{
		public:
			tFleetIconInfo();
			tFleetIconInfo( const tFleetIconInfo& other );
			virtual ~tFleetIconInfo();
			tFleetIconInfo& operator=( const tFleetIconInfo& other );

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			// HYPOTHESIS: the types of the plain fields; the constructor leaves +0x48 alone. They
			// are public because 0x005629ca fills them in place.
			nDatabase::tID field_0c;
			nDatabase::tID field_1c;
			tHexPoint field_2c;
			int32s field_40;
			bool field_44;
			int field_48;
			int32s field_4c;
		};

		tGetFleetDataResponse();
		// The destructor is the implicit one: 0x00554684 stores no vftable.

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		std::vector< tFleetIconInfo > field_10;
	};

};

#endif
