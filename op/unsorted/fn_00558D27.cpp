//	fn_00558D27.cpp
// Evidence:  page (original file unknown)

#include <map>
#include <string>

#include "unsorted/tSupplyDockInfo.h"
#include "unsorted/tShip.h"

// MATCH-ONLY: the destructors the original calls out of line.
typedef std::map<std::string, double>::_Imp fn_00558d27_doubleTree;
typedef std::map<std::string, float>::_Imp fn_00558d27_floatTree;
template<> fn_00558d27_doubleTree::~_Tree();
template<> fn_00558d27_floatTree::~_Tree();
template<> std::vector<tShip>::~vector();

// HYPOTHESIS: the three containers are std::map<std::string, double> twice and
// std::map<std::string, float>, from the tree destructors their destruction calls.
inline fn_004857c8_Table::~fn_004857c8_Table()
{
	((fn_00558d27_doubleTree*)this)->~_Tree();
}

inline fn_00485818_Table::~fn_00485818_Table()
{
	((fn_00558d27_floatTree*)this)->~_Tree();
}

// HYPOTHESIS: the original stores no vftable before the member destructors, as the compiler's
// implicit destructor would not; the deleting destructor needs this definition.
// FUNCTION: STARFLEETOP 0x00558d83
// FUNCTION: STARFLEETOP 0x00558d27
tSupplyDockInfo::~tSupplyDockInfo()
{
}

#include "unsorted/tGetNearestBaseResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"

// FUNCTION: STARFLEETOP 0x00558d9f
void nStoredProcedureArguments::tGetNearestBaseRequest::tGetNearestBaseResponse::fn_00558d9f( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the linker shares tDateAndTime::StreamOut with nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	output << m_10;
}

// FUNCTION: STARFLEETOP 0x00558dbe
void nStoredProcedureArguments::tGetNearestBaseRequest::tGetNearestBaseResponse::fn_00558dbe( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	input >> m_10;
}

#include "unsorted/c_00546027.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "unsorted/tServerWatchdog.h"

// HYPOTHESIS: the class of these accessors is not known. Each passes the member at +0x10 to an
// accessor that the symbol table knows under another class, so the bodies are probably folded.
class fn_00558ddd_Object
{
	public:
		c_004280f1* fn_00558ddd();
		const nDatabase::tID& fn_00558de5() const;
		char* fn_00558df5();

		char m_00[0x10];
		char m_10[4];
};

// FUNCTION: STARFLEETOP 0x00558ddd
c_004280f1* fn_00558ddd_Object::fn_00558ddd()
{
	return reinterpret_cast<c_00427db2*>(m_10)->fn_0055e60f();
}

// FUNCTION: STARFLEETOP 0x00558de5
const nDatabase::tID& fn_00558ddd_Object::fn_00558de5() const
{
	return reinterpret_cast<const nStoredProcedureArguments::tSellShipRequest*>(m_10)->fn_0055e613();
}

// FUNCTION: STARFLEETOP 0x00558df5
char* fn_00558ddd_Object::fn_00558df5()
{
	return reinterpret_cast<tServerWatchdog*>(m_10)->tServerWatchdog::vfunction7();
}
