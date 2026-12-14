#include "Common/Database/DatabaseID.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/nStoredProcedureArguments__tMoveToNearestBaseRequest.h"
// The class is in unsorted/nStoredProcedureArguments__tMoveToNearestBaseRequest.h; empty lines keep the line numbers.
















// Name from the exe's RTTI (.?AVtMoveToNearestBase@nAsyncCharacterProcedures@@).
namespace nAsyncCharacterProcedures
{

	class tMoveToNearestBase : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tMoveToNearestBase();

		nStoredProcedureArguments::tMoveToNearestBaseRequest m_44;
		tHexPoint m_60;
	};

	// FUNCTION: STARFLEETOP 0x00597ac6
	// FUNCTION: STARFLEETOP 0x00597ae2
	tMoveToNearestBase::~tMoveToNearestBase()
	{
	}

}
