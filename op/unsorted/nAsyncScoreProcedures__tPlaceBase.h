//	nAsyncScoreProcedures__tPlaceBase.h
//
//	Name from the exe's RTTI (.?AVtPlaceBase@nAsyncScoreProcedures@@), vftable 0x007b38d0. The
//	constructor is 0x0059f7fc (unsorted/fn_0059F000.cpp), the destructor 0x0059f93f.
//
#if !defined( nAsyncScoreProcedures__tPlaceBase_h )
#define nAsyncScoreProcedures__tPlaceBase_h

#include "Switch/AsyncProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"

namespace nAsyncScoreProcedures { class tPlaceBase : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tPlaceBase( void* relay );
		virtual ~tPlaceBase();

		// The callbacks the constructor registers for the messages 4 to 8.
		void fn_0059f9aa( const nDataStore::tBuffer* buffer );
		void fn_0059fad5( const nDataStore::tBuffer* buffer );
		void fn_0059fd53( const nDataStore::tBuffer* buffer );
		void fn_0059fe58( const nDataStore::tBuffer* buffer );
		void fn_0059ff99( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
		nDatabase::tID field_48;
		nDatabase::tID field_58;
		// HYPOTHESIS: signedness; 0x0059f9aa keeps the request's last value here.
		int32 field_68;
		// HYPOTHESIS: signedness; 0x0059fad5 keeps the character's value from 0x005434a3 here.
		int32 field_6c;
		nStoredProcedureArguments::tMetaMapHexRequest field_70;
	};
}

#endif
