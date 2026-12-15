//	unsorted/tNotify.h: tNotify, a notification as the server's database holds it. Its functions
//	are in unsorted/tNotify.cpp.

#if !defined( tNotify_h )
#define tNotify_h

#include "Common/Database/DatabaseObject.h"
#include "unsorted/nSwitch__tUniqueName.h"

// The class and its base are the exe's RTTI (tNotify, nDatabase::tQuery<tNotify>). The
// overrides are its vtables 0x007b0cf4 (tAllocatedClass's, slots 5 to 8) and 0x007b0ce4
// (tStreamable's, slots 1 and 2).
class tNotify : public nDatabase::tDatabaseObject
{
public:
	tNotify();												// STARFLEETOP 0x005475ba
	// The copy constructor: it copies the base and each member from its argument. The symbol
	// table also names a constructor at 0x00547616, whose arguments are not recovered.
	tNotify( const tNotify& copy );							// STARFLEETOP 0x0055ed0f
	virtual ~tNotify();										// STARFLEETOP 0x00547687

	virtual	void StreamOut( nDataStore::tOutput& output ) const;	// 0x00547712
	virtual	void StreamIn( nDataStore::tInput& input );				// 0x00547769

	virtual void SQLFillInsertStream( std::stringstream* SQL, bool lastOne = false );	// 0x005477b6
	virtual void SQLFillUpdateStream( std::stringstream* SQL, bool lastOne = false );	// 0x005478ba
	virtual const char* SQLTableName() const;				// 0x00547a10
	virtual const char* SQLFieldNames() const;				// 0x00547a16

	// HYPOTHESIS: the members are placed only by the getters in this class's unit (0x00547a20
	// reads the byte at +0x4c, 0x00547a24 returns the address of +0x54, 0x00547a28 reads the
	// word at +0x84), if they are this class's; the size by the query 0x0056fefb, which steps
	// back one element of a vector of them. The destructor 0x00547687 destroys a
	// nSwitch::tUniqueName at +0x54, which runs to the end of the object (size 0x34).
	// StreamOut (0x00547712) writes +0x48 and +0x50 as int32u, +0x4c as a byte, +0x54 as a
	// stream object and the word at +0x84 as int32u.
	int32u	field_48;
	int8u	field_4c;
	int32u	field_50;
	nSwitch::tUniqueName	field_54;
};

typedef char tNotify_size_is_0x88[sizeof(tNotify) == 0x88 ? 1 : -1];

#endif
