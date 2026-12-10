#include "Switch/AsyncProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tHexPoint.h"

namespace nStoredProcedureArguments
{

	// Name from the exe's RTTI (.?AVtRequestPlaceBase@nStoredProcedureArguments@@).
	// HYPOTHESIS: this is the request tPlaceBase holds, from the matching names; its destructor
	// destroys a tHexPoint at +0x18 and then the tRequestWithResponse base. Other members are not
	// declared.
	class tRequestPlaceBase : public nSwitch::tRequestWithResponse
	{
	public:
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		tHexPoint field_18;
	};

};

namespace nAsyncScoreProcedures
{

	// Name from the exe's RTTI (.?AVtPlaceBase@nAsyncScoreProcedures@@).
	class tPlaceBase : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tPlaceBase();

	protected:
		int8u field_44[0x4];
		nDatabase::tID field_48;
		nDatabase::tID field_58;
		int8u field_68[0x8];
		nStoredProcedureArguments::tRequestPlaceBase field_70;
	};

};

using namespace nAsyncScoreProcedures;

// FUNCTION: STARFLEETOP 0x0059f923
// FUNCTION: STARFLEETOP 0x0059f93f
tPlaceBase::~tPlaceBase()
{
}
