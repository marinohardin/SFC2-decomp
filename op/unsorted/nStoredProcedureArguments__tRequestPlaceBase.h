//	nStoredProcedureArguments__tRequestPlaceBase.h
//
//	Name from the exe's RTTI (.?AVtRequestPlaceBase@nStoredProcedureArguments@@), whose only
//	base is nDataStore::tStreamable. Vftable 0x007b1d7c has three slots: the scalar deleting
//	destructor 0x0055e4f7, StreamOut 0x0055e5be and StreamIn 0x0055e5e6. Constructors
//	0x0055e4b2 and 0x0055e513, destructor 0x0055e574.
//
#if !defined( nStoredProcedureArguments__tRequestPlaceBase_h )
#define nStoredProcedureArguments__tRequestPlaceBase_h

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"

namespace nStoredProcedureArguments
{

	class tRequestPlaceBase : public nDataStore::tStreamable
	{
	public:
		// 0x0055e4b2 takes no argument and leaves +0x2c unset; 0x0055e513 copies the two
		// identifiers and sets +0x2c.
		tRequestPlaceBase();
		tRequestPlaceBase( const nDatabase::tID& first, const nDatabase::tID& second, long third );
		virtual ~tRequestPlaceBase();

		// 0x0055e5be streams +0xc and +0x1c through the tStreamable operators, then +0x2c
		// through operator<<( int32u ) (0x00535919); 0x0055e5e6 reads them back, the last with
		// operator>>( long& ) (0x00535998). Neither calls a base.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the types of the two streamables, 0x10 bytes each (the next member's
		// offset); nAsyncScoreProcedures::tPlaceBase keeps two database identifiers.
		nDatabase::tID field_0c;
		nDatabase::tID field_1c;
		// HYPOTHESIS: signedness; read as a long, written as an int32u.
		long field_2c;
	};

}

typedef char nStoredProcedureArguments_tRequestPlaceBase_size_is_0x30[ sizeof( nStoredProcedureArguments::tRequestPlaceBase ) == 0x30 ? 1 : -1 ];

#endif
