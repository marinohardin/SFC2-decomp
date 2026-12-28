//	DatabaseID.h
//
//	The identifier of an object in the database.
//	Declarations follow the SDK's header; only what the rebuilt functions need is declared yet.
//
#pragma once

#if !defined( DatabaseID_h )
#define DatabaseID_h

#include "port/types.h"
#include "Common/DataStore/Streamable.h"

namespace nDatabase
{

// CLASS PURPOSE: An identifier for an object in a database
class tID : public nDataStore::tStreamable
{
public:
	// Setup
	tID();
	tID( int32u objectID );
#ifdef DATABASEID_OUT_OF_LINE_COPY
	// MATCH-ONLY: the compiler's implicit copy constructor, declared for the units whose original calls
	// it; the one copy the game kept is 0x00564909 (unsorted/fn_00564870.cpp).
	tID( const tID& copy );
	// The same constructor for the calls the original expands.
	tID( const tID& copy, int ) : nDataStore::tStreamable( copy ), fObjectID( copy.fObjectID ) {}
#endif
	virtual ~tID();
#if defined( STREAMABLE_OUT_OF_LINE_ASSIGN )
	// MATCH-ONLY: the compiler's implicit assignment with its base's expanded, for the unit of
	// 0x0054258b, where tStreamable's own is only declared.
	tID& operator=( const tID& other )
	{
		( (nDataStore::tStreamable*)this )->fObjectID = ( (const nDataStore::tStreamable*)&other )->fObjectID;
		fObjectVersion = other.fObjectVersion;
		fObjectID = other.fObjectID;
		return *this;
	}
#endif

	// Operations
	bool IsValid() const;

	int32u	GetObjectID() const;

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	bool operator==( const tID& compare ) const;
	bool operator!=( const tID& compare ) const;
	bool operator<( const tID& compare ) const;

protected:
	// Fields
	int32u fObjectID;
};

};
namespace db = nDatabase;

#endif
