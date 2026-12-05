//	tSupplyDockInfo.h
// Evidence:  class (RTTI name; original file unknown)

#ifndef tSupplyDockInfo_h
#define tSupplyDockInfo_h 1

#include "Common/DataStore/DataStorePre.h"

// HYPOTHESIS: each reads one value from the stream and returns the stream; the value types are
// not known yet.
nDataStore::tInput& fn_0053e8db(nDataStore::tInput& input, void* value);
nDataStore::tInput& fn_0055977b(nDataStore::tInput& input, void* value);
nDataStore::tInput& fn_0055a236(nDataStore::tInput& input, void* value);

// HYPOTHESIS: the same four values moved through the stream by the next vtable slot. Slot order
// (destructor, StreamOut, StreamIn) and the symbol table's lead for 0x0053e950 suggest this set
// reads and the set above writes.
nDataStore::tInput& fn_005597df(nDataStore::tInput& input, void* value);
nDataStore::tInput& fn_0055a297(nDataStore::tInput& input, void* value);

// HYPOTHESIS: 0x58 bytes, from the allocation in tSFCPlayer's constructor.
class tSupplyDockInfo
{
	public:
		tSupplyDockInfo();
		void fn_005916f8(nDataStore::tInput& input);
		void fn_0059172e(nDataStore::tInput& input);

	private:
		char m_00[0x0c];
		char m_0c[0x10];
		char m_1c[0x14];
		char m_30[0x14];
		char m_44[0x14];
};

#endif // tSupplyDockInfo_h
