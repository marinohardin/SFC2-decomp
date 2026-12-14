//	unsorted/tBattles.h: tBattles, a database record of one battle (its table is "Battles"). Its
//	functions are in unsorted/tBattles.cpp.

#if !defined( tBattles_h )
#define tBattles_h

#include "port/types.h"
#include "Common/Database/DatabaseObject.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tMissionCompleteResults.h"

class tBattles : public nDatabase::tDatabaseObject
{
public:
	tBattles();
	tBattles( const tBattles& other ); // HYPOTHESIS: its one call is to the assignment operator.
	tBattles& operator=( const tBattles& other );
	virtual ~tBattles();
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );
	virtual void SQLFillInsertStream( std::stringstream* SQL, bool lastOne = false );
	virtual void SQLFillUpdateStream( std::stringstream* SQL, bool lastOne = false );
	virtual const char* SQLTableName() const;
	virtual const char* SQLFieldNames() const;
	void fn_00548192( int32u value );
	void fn_0054815d( int32u value );
	void fn_00548167( int32u value );
	void fn_00548171( nDatabase::tID value );
	void fn_0054819c( const tMetaMapHex& value );
	void fn_005481ab( const tMissionCompleteResults& value );
	int32u m_48; // HYPOTHESIS: 4-byte fields at 0x48 and 0x4c; the constructor leaves them, operator= copies them.
	int32u m_4c;
	nDatabase::tID m_50;
	// HYPOTHESIS: a 4-byte field at 0x60 that operator= copies; 0x64 is padding.
	int32u m_60;
	char fPad_64[0x4];
	tMetaMapHex m_68;
	tMetaMapHex m_138;
	tMissionCompleteResults m_208;
};

// The size the exe allocates: tClassAllocator<tBattles>::mAllocate (0x005483d1) is exact.
typedef char tBattles_size_is_0x238[sizeof(tBattles) == 0x238 ? 1 : -1];

#endif
