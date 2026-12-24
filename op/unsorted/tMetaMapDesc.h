//	unsorted/tMetaMapDesc.h
//
//	tMetaMapDesc, the map description the database stores in its MapDescription table. Its
//	functions are in unsorted/tMetaMapDesc.cpp.
//
//	Name from the exe's RTTI (.?AVtMetaMapDesc@@, derived from nDatabase::tDatabaseObject; its
//	vtables are 0x007b085c and 0x007b086c, the second for the tStreamable base).

#if !defined( tMetaMapDesc_h )
#define tMetaMapDesc_h

#include "Common/Database/DatabaseObject.h"

class tMetaMapDesc : public nDatabase::tDatabaseObject
{
public:
	tMetaMapDesc();	// HYPOTHESIS: defined at 0x00538c7e, called by the allocator's mAllocate.
	// HYPOTHESIS: the three arguments are stored as they come; their meaning is not known.
	tMetaMapDesc( void** param_1, int32u param_2, bool param_3 );
	// HYPOTHESIS: the member-wise copy at 0x0054cdba; written out so a unit can claim it.
	tMetaMapDesc( const tMetaMapDesc& copy );
	// 0x0054cec5: tDatabaseObject's assignment (0x006fa870), then m_48, m_4c and m_50.
	tMetaMapDesc& operator=( const tMetaMapDesc& other );

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );
// SQL Operations
	virtual void SQLFillInsertStream( std::stringstream* SQL, bool lastOne = false );
	virtual void SQLFillUpdateStream( std::stringstream* SQL, bool lastOne = false );
	virtual const char* SQLTableName() const;
	virtual const char* SQLFieldNames() const;
	// HYPOTHESIS: streamed and written to SQL as a 32-bit number, so it may not be a pointer.
	// The SQL column names are Width, Height and CorrectedBaseAIs.
	void** m_48;
	int32u m_4c;
	bool m_50;
};

// 0x54 bytes: the three members after the 0x48 bytes of tDatabaseObject, as the constructor
// 0x00538cca and the streaming functions place them.
typedef char tMetaMapDesc_size_is_0x54[sizeof(tMetaMapDesc) == 0x54 ? 1 : -1];

#endif
