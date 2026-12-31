// Unit:      unsorted/fn_00576A95.cpp
// Functions: 0x00576a95 to 0x00576ad6, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include "unsorted/fn_00406003_append.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/tSFCFileDatabaseMgr.h"
#include "unsorted/fn_00576a95_owner.h"

#include "unsorted/fn_00404230_open.h"

// The campaign-info filename; 0x00576c0e writes the file under the same name.
#include "unsorted/g_00c38758_Owner.h"

// MATCH-ONLY: the linker folded this destructor with the one claimed on fn_005717f7_vector
// (0x00571a7a); the function below calls it under that name.
template<> inline std::vector< byte >::~vector()
{
	( (fn_005717f7_vector*)this )->fn_005717f7_vector::~fn_005717f7_vector();
}

// The SDK's inline functions of the buffer and its reader, expanded into the function below as
// in the original.
inline nDataStore::tBuffer::~tBuffer()
{
}

inline void nDataStore::tInput::AddFlags( iInputFlags newFlags, bool replaceNewFlags )
{
	fInputFlags = replaceNewFlags ? newFlags : ( fInputFlags | newFlags );
}

// FUNCTION: STARFLEETOP 0x00576a95
fn_00576a95_owner& fn_00576a95_owner::fn_00576a95( const nDatabase::tFileDatabaseMgr::tDatabaseInfo& _X )
{
	nDatabase::tFileDatabaseMgr::tDatabaseInfo* info = (nDatabase::tFileDatabaseMgr::tDatabaseInfo*)this;
	(nDataStore::tStreamable&)*info = _X;
	info->fField0c = _X.fField0c;
	info->fField1c = _X.fField1c;
	return *this;
}

// MATCH-ONLY: leaves no code. Its calls at the end of 0x00576ad6 change the shares of VC6's inline
// budget, so that the stream's `vbase destructor' (0x004021b8) is expanded, as in the original;
// what changed that budget there is not recovered.
inline int fn_00576ad6_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// FUNCTION: STARFLEETOP 0x00576ad6
bool tSFCFileDatabaseMgr::fn_00576ad6( tCampaignInfo* campaignInfo, const std::string& path )
{
	std::string filename = path + "\\" + g_00c38758_Owner::g_00c38758;
	bool loaded = false;
	std::ifstream campaignInfoFile( filename.c_str(), std::ios::in | std::ios::binary );

	if( !campaignInfoFile.fail() )
	{
		{
			nDataStore::tBuffer buffer;
			campaignInfoFile >> buffer;

			nDataStore::tInput input( &buffer );
			input.AddFlags( nDataStore::tInput::kReadVersion | nDataStore::tInput::kReadCRC, true );
			input >> *campaignInfo;
		}
		loaded = true;
	}

	fn_00576ad6_budget( (const int*)this ); fn_00576ad6_budget( (const int*)this );
	fn_00576ad6_budget( (const int*)this ); fn_00576ad6_budget( (const int*)this );
	fn_00576ad6_budget( (const int*)this ); fn_00576ad6_budget( (const int*)this );
	fn_00576ad6_budget( (const int*)this ); fn_00576ad6_budget( (const int*)this );
	fn_00576ad6_budget( (const int*)this ); fn_00576ad6_budget( (const int*)this );
	fn_00576ad6_budget( (const int*)this ); fn_00576ad6_budget( (const int*)this );
	return loaded;
}
