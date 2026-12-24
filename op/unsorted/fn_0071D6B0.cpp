// Unit:      unsorted/fn_0071D6B0.cpp
// Functions: 0x0071d6b0 to 0x0071d8b0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: StreamOut inlines the int32u write
#define DATASTORE_BUFFER_READ_LINE	// MATCH-ONLY: StreamIn's inlined read throws with the original's line
#include "Common/Database/DatabaseObject.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// HYPOTHESIS: a tStreamable with a tID at +0x0c and a dword at +0x54. The symbol table names
// 0x0071d8b0 nDatabase::tDatabaseObject::StreamIn, but that symbol is 0x006fc090's and the
// layout differs, so the class keeps a placeholder.
class fn_0071d8b0_object : public nDataStore::tStreamable
{
public:
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	// tStreamable is the first 0x0c bytes.
	nDatabase::tID m0c;
	char m28[0x54 - 0x0c - sizeof(nDatabase::tID)];
	int32u m54;
};

// FUNCTION: STARFLEETOP 0x0071d6b0
void fn_0071d8b0_object::StreamOut( nDataStore::tOutput& output ) const
{
	output << m0c << m54;
}

// FUNCTION: STARFLEETOP 0x0071d8b0
void fn_0071d8b0_object::StreamIn( nDataStore::tInput& input )
{
	input >> m0c >> m54;
}
