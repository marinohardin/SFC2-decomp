//	nAsyncDatabaseProcedure__tMakeBid.h
//
//	The procedure that makes a bid (RTTI), vftable 0x007b290c. The constructor is 0x0056af4f,
//	the destructor 0x0056b033.
//
#if !defined( nAsyncDatabaseProcedure__tMakeBid_h )
#define nAsyncDatabaseProcedure__tMakeBid_h

#include <vector>

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; the members are the ones its destructor destroys. The
// vector's element type is a guess.
class tMakeBid : public tAsyncDatabaseProcedure
{
public:
	tMakeBid( tAsyncDatabase* pAsyncDatabase );
	virtual ~tMakeBid();

	// Callback 0x38, registered by the constructor through tAsyncProcedure::fn_00718f10. Callback
	// 0x39 is 0x005ab2df, declared in unsorted/nAsyncMapProcedures__tCreateBaseAIs.h.
	void fn_0056b097( const nDataStore::tBuffer* pBuffer );

	// The addresses tAddressMgr's GetCharacterRelayAddress and fn_005d2d7e return.
	tSmartPtr<nSwitch::tAddress> m_48;
	tSmartPtr<nSwitch::tAddress> m_4c;
	std::vector<nDatabase::tID> m_50;
};

}

#endif
