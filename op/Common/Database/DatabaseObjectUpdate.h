//	DatabaseObjectUpdate.h
//
//	A recorded change to a database object.
//	The members are the SDK library's symbols; only what the rebuilt functions need is declared yet.
//
#if !defined( DatabaseObjectUpdate_h )
#define DatabaseObjectUpdate_h

#pragma once

#include "Common/DataStore/DataStoreBuffer.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"

namespace nDatabase
{

class tDatabaseObject;

// HYPOTHESIS: the base is a guess from the virtual StreamOut and StreamIn.
class tDatabaseObjectUpdate : public nDataStore::tStreamable
{
public:
//Setup
	tDatabaseObjectUpdate();
	tDatabaseObjectUpdate( const tDatabaseObject& object );
	// HYPOTHESIS: 0x00566d8a copies an update onto the stack through an out-of-line copy
	// constructor (0x0054d61d).
	tDatabaseObjectUpdate( const tDatabaseObjectUpdate& update );
	virtual ~tDatabaseObjectUpdate();
	// HYPOTHESIS: 0x005986fe assigns elements through an out-of-line operator (0x0054d5da).
	tDatabaseObjectUpdate& operator=( const tDatabaseObjectUpdate& update );

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

//Operations
	virtual void RecordUpdate( const tDatabaseObject& object );
	virtual void CommitUpdate( tDatabaseObject* pObject ) const;
	virtual void CommitCopy( tDatabaseObject* pObject ) const;

//Accessors
	const tID& GetUpdateID() const;

protected:
//Fields
	// HYPOTHESIS: the types come from the copy constructor (0x0054d61d), which stores the
	// vftables of tID and tBuffer; the original names are not known.
	tID field_0c;
	int32u field_1c;
	nDataStore::tBuffer field_20;
};

};

#endif
