//	nStoredProcedureArguments__tSetPreparedMissionsIDRequest.h
//
//	Name from the exe's RTTI (.?AVtSetPreparedMissionsIDRequest@nStoredProcedureArguments@@),
//	whose base is nSwitch::tRequestWithResponse. Vftable 0x007b195c: the scalar deleting
//	destructor 0x00555e0b, StreamOut 0x00555f07, StreamIn 0x00555f4b, then the base's slots.
//	Constructors 0x00555dc8 and 0x00555e6b, destructor 0x00555e27.
//
#if !defined( nStoredProcedureArguments__tSetPreparedMissionsIDRequest_h )
#define nStoredProcedureArguments__tSetPreparedMissionsIDRequest_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// The constructor at 0x00555dc8 installs this RTTI-backed vtable and constructs
// the two tID members at +0x18 and +0x28. Stream input normalizes the byte at +0x38.
namespace nStoredProcedureArguments { class tSetPreparedMissionsIDRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tSetPreparedMissionsIDResponse;

		// HYPOTHESIS: 0x00555dc8 is the default constructor; 0x00555e6b hands its first two
		// arguments to the base's and copies the rest into +0x18, +0x28 and +0x38. Parameter
		// names are not recovered.
		tSetPreparedMissionsIDRequest();
		tSetPreparedMissionsIDRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const nDatabase::tID& param_4, bool param_5 );
		// The destructor is implicit: 0x00555e27 stores no vtable pointer before it destroys
		// +0x28 and +0x18 and calls the base's. The unit claims it by its decorated symbol.

		// 0x00555f07: the base's StreamOut, the two identifiers through the tStreamable
		// operator, then the byte at +0x38 through 0x0042adc1. 0x00555f4b reads them back
		// after the base's slot 2 and turns the byte into a bool.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		bool fn_00555f85() const;

	private:
		nDatabase::tID m_18;
		nDatabase::tID m_28;
		bool m_38;
	};
}

typedef char nStoredProcedureArguments_tSetPreparedMissionsIDRequest_size_is_0x3c[ sizeof( nStoredProcedureArguments::tSetPreparedMissionsIDRequest ) == 0x3c ? 1 : -1 ];

#endif
