// Unit:      unsorted/tSFCFileDatabaseMgr.cpp
// Functions: 0x005764e2 to 0x005768eb, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tCampaignInfo.h"
#include "unsorted/tSFCFileDatabaseMgr.h"

// FUNCTION: STARFLEETOP 0x00576573
// FUNCTION: STARFLEETOP 0x0057658f
tSFCFileDatabaseMgr::~tSFCFileDatabaseMgr()
{
}

// FUNCTION: STARFLEETOP 0x005765dc
void tSFCFileDatabaseMgr::SetPath(const std::string& path)
{
	m_0x1cc.clear();
	tFileDatabaseMgr::SetPath(path);
}

// FUNCTION: STARFLEETOP 0x00576792
nDatabase::tDatabase* tSFCFileDatabaseMgr::Load(int32 index)
{
	return tFileDatabaseMgr::Load(index);
}
