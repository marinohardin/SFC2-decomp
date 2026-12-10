#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// HYPOTHESIS: element type and container are unnamed in the exe; layout from the bytes.
class fn_005578b0_Element
{
public:
	virtual ~fn_005578b0_Element();
	int m04[8];
};

class fn_005578b0_Vector
{
public:
	~fn_005578b0_Vector() { fn_005578b0(); }
	void fn_005578b0();
	int m00;
	fn_005578b0_Element* m04;
	fn_005578b0_Element* m08;
	fn_005578b0_Element* m0c;
};

namespace nStoredProcedureArguments
{
	// HYPOTHESIS: member types and order from the destructor's calls and offsets; their names are
	// unknown, and so is the type of the plain field before the id.
	class tCreateShipsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tCreateShipsRequest();

		int32u field_18;
		nDatabase::tID field_1c;
		fn_005578b0_Vector field_2c;
	};
}

// The original declares no destructor: the one at 0x005577fe stores no vtable pointer.

// FUNCTION: STARFLEETOP 0x005577fe ??1tCreateShipsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005578b0
void fn_005578b0_Vector::fn_005578b0()
{
	fn_005578b0_Element* end = m08;
	for (fn_005578b0_Element* p = m04; p != end; p++)
		p->~fn_005578b0_Element();
	operator delete(m04);
	m04 = 0;
	m08 = 0;
	m0c = 0;
}

#include <new>

// HYPOTHESIS: tMetaSpecLoader and its nested tCreateShipParams are declared here only as far as these
// two functions need; the member names and types are unknown.
class tMetaSpecLoader
{
public:
	class tCreateShipParams : public nDataStore::tStreamable
	{
	public:
		tCreateShipParams(int param_1);

		virtual void StreamOut(nDataStore::tOutput& output) const;
		virtual void StreamIn(nDataStore::tInput& input);

		int32u field_0c;
		int32u field_10;
		int32u field_14;
		int32u field_18;
		int32u field_1c;
		int32u field_20;
	};
};

// HYPOTHESIS: the library allocator's construct() instantiation for tCreateShipParams.
// FUNCTION: STARFLEETOP 0x005578e5
void fn_005578e5(tMetaSpecLoader::tCreateShipParams* _P, int _V)
{
	new ((void*)_P) tMetaSpecLoader::tCreateShipParams(_V);
}

// HYPOTHESIS: this is the compiler's copy constructor, hence inline; the symbol table gives its
// argument as an int, which holds the source object's address.
// FUNCTION: STARFLEETOP 0x00557912
inline tMetaSpecLoader::tCreateShipParams::tCreateShipParams(int param_1)
	: nDataStore::tStreamable(*(const tCreateShipParams*)param_1),
	field_0c(((const tCreateShipParams*)param_1)->field_0c),
	field_10(((const tCreateShipParams*)param_1)->field_10),
	field_14(((const tCreateShipParams*)param_1)->field_14),
	field_18(((const tCreateShipParams*)param_1)->field_18),
	field_1c(((const tCreateShipParams*)param_1)->field_1c),
	field_20(((const tCreateShipParams*)param_1)->field_20)
{
}

// The original's constructor at 0x00557aa4, not claimed; the class's vtable and implicit
// destructor are compiled from here.
nStoredProcedureArguments::tCreateShipsRequest::tCreateShipsRequest()
{
}
