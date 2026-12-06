//	tSFCFileDatabaseMgr.h: tSFCFileDatabaseMgr, the game's manager of saved campaigns.
// Evidence:  class (RTTI, vftable 0x007b2ee4; original file unknown)

#ifndef tSFCFileDatabaseMgr_h
#define tSFCFileDatabaseMgr_h 1

#include "Common/Database/FileDatabaseMgr.h"
#include "unsorted/tCampaignInfo.h"

#include <vector>

// HYPOTHESIS: a 0x168-byte entry of the list fn_00576e12 returns, one per saved campaign (the
// assertion in SingleCampaignSelector.cpp calls it campaignList). Only the vector at +0xa8 is
// known: its first element indexes the list of full empire names.
struct fn_00576e12_entry
{
	char m_0x00[0xa8];
	std::vector<int> m_0xa8;
	char m_0xb8[0x168 - 0xb8];
};

class tSFCFileDatabaseMgr : public nDatabase::tFileDatabaseMgr
{
public:
	virtual ~tSFCFileDatabaseMgr();
	virtual void SetPath(const std::string& path);
	virtual nDatabase::tDatabase* Load(const tDatabaseInfo& info);
	virtual nDatabase::tDatabase* Load(int32 index);
	virtual void Save(const std::string& name);

protected:
	virtual void AddDBInfo(const std::string& name);

public:
	// HYPOTHESIS: 0x00576e12 (7 bytes, next to this class's virtual functions) returns a
	// member list.
	const std::vector<fn_00576e12_entry>& fn_00576e12();

	// HYPOTHESIS: reads the campaign information of the save directory. Name, return type and
	// parameter types are inferred from the call in Load (0x0057669f); the symbol table's name
	// for 0x00576ad6 (a tBuffer destructor) does not fit a call with two arguments.
	bool fn_00576ad6(tCampaignInfo* campaignInfo, const std::string& path);

	// HYPOTHESIS: writes the campaign information to the save directory. Name, return type and
	// parameter types are inferred from the call in Save (0x0057679e), after fn_00576ad6 above.
	void fn_00576c0e(tCampaignInfo* campaignInfo, const std::string& path);

	// HYPOTHESIS: the destructor (0x0057658f) destroys a tCampaignInfo (0x168 bytes) here.
	tCampaignInfo m_0x64;
	// HYPOTHESIS: the list SetPath empties holds tCampaignInfo (0x168 bytes; the vector's
	// destructor 0x0047dd68 lies next to the erase 0x0047ddb1). fn_00576e12_entry above is
	// probably the same class.
	std::vector<tCampaignInfo> m_0x1cc;
	// HYPOTHESIS: set when the loaded save's version is "2.0.0.2" (Load, 0x0057669f).
	bool m_0x1dc;
	// HYPOTHESIS: set while Save (0x0057679e) runs, so that it does not enter itself again.
	bool m_0x1dd;
};

// HYPOTHESIS: returns the game's tSFCFileDatabaseMgr (0x00576475).
tSFCFileDatabaseMgr* fn_00576475();

#endif	// tSFCFileDatabaseMgr_h
