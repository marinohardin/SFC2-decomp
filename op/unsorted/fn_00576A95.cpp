// Unit:      unsorted/fn_00576A95.cpp
// Functions: 0x00576a95 to 0x00576ad6, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/fn_00406003_append.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/tSFCFileDatabaseMgr.h"

#include <fstream>

// The campaign-info filename; 0x00576c0e writes the file under the same name.
extern std::string g_00c38758;

// The SDK's inline functions of the buffer and its reader, expanded into the function below as
// in the original.
inline nDataStore::tBuffer::~tBuffer()
{
}

inline void nDataStore::tInput::AddFlags( iInputFlags newFlags, bool replaceNewFlags )
{
	fInputFlags = replaceNewFlags ? newFlags : ( fInputFlags | newFlags );
}

// HYPOTHESIS: two differences remain. The original expands the stream's `vbase destructor'
// (~basic_ifstream, then ~basic_ios) where VC6 calls it here (0x004021b8), and the buffer's
// vector is destroyed through 0x00571a7a, which is claimed under another vector's name.
// FUNCTION: STARFLEETOP 0x00576ad6
bool tSFCFileDatabaseMgr::fn_00576ad6( tCampaignInfo* campaignInfo, const std::string& path )
{
	std::string filename = path + "\\" + g_00c38758;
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

	return loaded;
}
