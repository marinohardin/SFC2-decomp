//	unsorted/nAsyncDatabaseProcedure__tKillCharacters.h
//
//	nAsyncDatabaseProcedure::tKillCharacters. Not the character server's procedure of the
//	same name (nAsyncCharacterProcedures::tKillCharacters).
//
#if !defined( nAsyncDatabaseProcedure__tKillCharacters_h )
#define nAsyncDatabaseProcedure__tKillCharacters_h

#include <vector>
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the class is named by RTTI; the only member the destructor shows is a vector of
// database ids, whose destructor it calls.
namespace nAsyncDatabaseProcedure
{

class tKillCharacters : public tAsyncDatabaseProcedure
{
public:
	tKillCharacters( tAsyncDatabase* pAsyncDatabase );
	virtual ~tKillCharacters();
	// HYPOTHESIS: the callback the constructor registers for message 0x19.
	void fn_00563a6f( const nDataStore::tBuffer* buffer );

protected:
	std::vector<nDatabase::tID> fIDs;
};

}

#endif
