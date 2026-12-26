// Unit:      unsorted/tSFCFileDatabaseMgr.cpp
// Functions: 0x005764e2 to 0x005768eb, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tCampaignInfo.h"
#include "unsorted/tSFCFileDatabaseMgr.h"
#include "unsorted/fn_00570754_owner.h"

// MATCH-ONLY: defined in unsorted/fn_0047D000.cpp (0x0047dda0).
namespace std { template<> void vector<tCampaignInfo>::push_back( const tCampaignInfo &value ); }
// MATCH-ONLY: defined in unsorted/fn_00576E12.cpp (0x00576eca).
namespace std { template<> void vector<nDatabase::tFileDatabaseMgr::tDatabaseInfo>::push_back( const nDatabase::tFileDatabaseMgr::tDatabaseInfo &value ); }
// HYPOTHESIS: the path the saved campaigns are kept under; the constructor below hands it to its
// base as a string.
extern const char* g_00865b34;

// FUNCTION: STARFLEETOP 0x005764e2
tSFCFileDatabaseMgr::tSFCFileDatabaseMgr()
	: nDatabase::tFileDatabaseMgr(g_00865b34), m_0x1dc(false), m_0x1dd(false)
{
}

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

// FUNCTION: STARFLEETOP 0x00576602
nDatabase::tDatabase* tSFCFileDatabaseMgr::fn_00576602(const tCampaignInfo& campaignInfo)
{
	tDatabaseInfo info;
	info.fField0c = campaignInfo.m_d4;
	tFileDatabaseMgr::New(info);

	// MATCH-ONLY: the casts name the class 0x00570754 is claimed on.
	tCampaignInfo* newCampaignInfo = new tCampaignInfo(campaignInfo);
	((fn_00570754_owner*)fField50)->fn_00570754((fn_00571018_object*)newCampaignInfo);
	m_0x64 = *newCampaignInfo;

	return fField50;
}

// MATCH-ONLY: instantiating these two here makes this unit emit its own std::string::append,
// which differs from the copies unsorted/fn_00406000.cpp and unsorted/fn_0040D63F.cpp claim.
// Declared as defined elsewhere, so this unit only calls them (0x00461358, 0x00450d17).
namespace std
{
template<> string __cdecl operator+(const string& _L, const string& _R);
template<> string __cdecl operator+(const string& _L, const char* _R);
}

// HYPOTHESIS: the free-function form and the types of these two are inferred from the calls;
// fn_0040503b is declared as in Meta/Servers/Map/MapCtlrS.cpp.
char fn_0040503b( const std::string& param_1, char* param_2 );
void fn_0070c770( bool param_1 );

// FUNCTION: STARFLEETOP 0x0057669f
nDatabase::tDatabase* tSFCFileDatabaseMgr::Load(const tDatabaseInfo& info)
{
	std::string saveDirectory = fField14 + kDatabaseSaveDirectory + "\\" + info.fField0c;
	std::string version = GetVersionInfo(saveDirectory);

	if (fn_0040503b(version, "2.0.0.2"))
	{
		m_0x1dc = true;
		fn_0070c770(true);
	}
	else
	{
		m_0x1dc = false;
		fn_0070c770(false);
	}

	tFileDatabaseMgr::Load(info);
	fn_00576ad6(&m_0x64, saveDirectory);

	return fField50;
}

// FUNCTION: STARFLEETOP 0x00576792
nDatabase::tDatabase* tSFCFileDatabaseMgr::Load(int32 index)
{
	return tFileDatabaseMgr::Load(index);
}

// FUNCTION: STARFLEETOP 0x0057679e
void tSFCFileDatabaseMgr::Save(const std::string& name)
{
	if (!m_0x1dd)
	{
		m_0x1dd = true;
		tFileDatabaseMgr::Save(name);

		std::string saveDirectory = fField14 + kDatabaseSaveDirectory + "\\" + name;
		fn_00576c0e(&m_0x64, saveDirectory);

		m_0x1dd = false;
	}
}

// FUNCTION: STARFLEETOP 0x00576852
void tSFCFileDatabaseMgr::AddDBInfo(const std::string& name)
{
	tDatabaseInfo info;

	if (ReadDatabaseInfo(name, &info))
	{
		fField54.push_back(info);

		tCampaignInfo campaignInfo;
		fn_00576ad6(&campaignInfo, name);
		m_0x1cc.push_back(campaignInfo);
	}
}
