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
	};
}

#endif
