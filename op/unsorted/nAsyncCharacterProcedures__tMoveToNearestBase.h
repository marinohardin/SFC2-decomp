//	nAsyncCharacterProcedures__tMoveToNearestBase.h
//
#if !defined( nAsyncCharacterProcedures__tMoveToNearestBase_h )
#define nAsyncCharacterProcedures__tMoveToNearestBase_h

#include "Common/Database/DatabaseID.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/nStoredProcedureArguments__tMoveToNearestBaseRequest.h"

// Name from the exe's RTTI (.?AVtMoveToNearestBase@nAsyncCharacterProcedures@@).
namespace nAsyncCharacterProcedures { class tMoveToNearestBase : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tMoveToNearestBase();

		nStoredProcedureArguments::tMoveToNearestBaseRequest m_44;
		tHexPoint m_60;

	public:
		tMoveToNearestBase();
		// The callbacks the constructor registers for messages 14 to 18.
		void fn_00597b40( const nDataStore::tBuffer* pBuffer );
		void fn_00597c37( const nDataStore::tBuffer* pBuffer );
		void fn_00597dcd( const nDataStore::tBuffer* pBuffer );
		void fn_00597f41( const nDataStore::tBuffer* pBuffer );
		void fn_00598102( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
