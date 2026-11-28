#include <string>
#include "Switch/AsyncProcedure.h"
#include "Common/DataStore/Streamable.h"

// HYPOTHESIS: the original's tVerification (name from the exe's RTTI; its destructor is
// 0x005d098d). A tStreamable; its size, 0x424, is the distance between the two members of the
// client security initialize procedure that follow the base.
class tVerification : public nDataStore::tStreamable
{
public:
	virtual ~tVerification();

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

protected:
	int8u field_0c[0x424 - 0xc];
};

namespace nAsyncClientSecurityProcedures
{

	// Name from the exe's RTTI (.?AVtInitialize@nAsyncClientSecurityProcedures@@).
	class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
	protected:
		int32 field_44;
		tVerification field_48;
		std::string field_46c;
	};

};

using namespace nAsyncClientSecurityProcedures;

// FUNCTION: STARFLEETOP 0x0060657a
// FUNCTION: STARFLEETOP 0x00606596
tInitialize::~tInitialize()
{
}
