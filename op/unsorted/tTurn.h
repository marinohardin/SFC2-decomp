//	unsorted/tTurn.h: tTurn, the campaign's turn counter as the server's database holds it. Its
//	functions are in unsorted/tTurn.cpp.

#if !defined( tTurn_h )
#define tTurn_h

#include "Common/Database/DatabaseObject.h"

// The class and its base are the exe's RTTI (tTurn, nDatabase::tQuery<tTurn>). The overrides
// are its vtables 0x007b0adc (tAllocatedClass's, slots 5 to 8) and 0x007b0acc (tStreamable's,
// slots 1 and 2). The symbol table has no destructor of its own: the scalar deleting
// destructor 0x00538ca9 is emitted in another unit, so the destructor is the implicit one.
class tTurn : public nDatabase::tDatabaseObject
{
public:
	tTurn();												// STARFLEETOP 0x00541618

	virtual	void StreamOut( nDataStore::tOutput& output ) const;	// 0x00541637
	virtual	void StreamIn( nDataStore::tInput& input );				// 0x00541653

	virtual void SQLFillInsertStream( std::stringstream* SQL, bool lastOne = false );	// 0x00541670
	virtual void SQLFillUpdateStream( std::stringstream* SQL, bool lastOne = false );	// 0x0054169d
	virtual const char* SQLTableName() const;				// 0x005416d6
	virtual const char* SQLFieldNames() const;				// 0x005416dc

	// +0x48: the turn 0x0056c414 reads.
	long fField48;
};

typedef char tTurn_size_is_0x4c[sizeof(tTurn) == 0x4c ? 1 : -1];

#endif
