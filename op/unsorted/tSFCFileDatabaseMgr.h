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
	// Named by RTTI (vtable 0x007b2ed4, base tDatabaseInfo). Size 0x198: 0x005768f5 keeps one on
	// its stack at -0x27c with its flag at -0x250 and the campaign information at -0x24c, the next
	// local at -0xe4. The constructor (0x0057631b) builds the base, clears the flag, builds the
	// campaign information (0x005484bd) and stores the vtable.
	class tSFCDatabaseInfo : public nDatabase::tFileDatabaseMgr::tDatabaseInfo
	{
	public:
		tSFCDatabaseInfo();
		// No destructor is declared: the out-of-line one (0x005763b8) stores no vtable pointer,
		// which is what VC6 generates for an implicit destructor.
		// 0x005763ed calls tDatabaseInfo::StreamOut.
		void StreamOut( nDataStore::tOutput& output ) const;
		// 0x005763f9 sets the version to 1; a version 0 stream holds the date (+0x1c) and the
		// campaign information, sets the flag and copies the campaign's text at +0xd4 to the
		// base's string at +0xc; a version 1 stream is tDatabaseInfo's; any other version throws.
		void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: set when the stream held the campaign information (StreamIn); 0x005768f5
		// tests it before it saves the campaign again.
		bool field_002c;
		tCampaignInfo field_0030;
	};

	// 0x005764e2
	tSFCFileDatabaseMgr();
	virtual nDatabase::tDatabase* GetCurDB();
	virtual ~tSFCFileDatabaseMgr();
	virtual void SetPath(const std::string& path);
	// The override in vtable slot 2 (0x00576eb1).
	virtual nDatabase::tDatabase* New(const tDatabaseInfo& info);
	virtual nDatabase::tDatabase* Load(const tDatabaseInfo& info);
	virtual nDatabase::tDatabase* Load(int32 index);
	virtual void Save(const std::string& name);
	virtual std::string GetVersionInfo(const std::string& path);

protected:
	virtual void AddDBInfo(const std::string& name);
	// The override of the base's virtual function (0x005768eb).
	virtual bool ReadDatabaseInfo(const std::string& path, tDatabaseInfo* info);

public:
	// HYPOTHESIS: a member of this class by its use of +0x50 and +0x64; it makes a new database
	// for a campaign and stores the campaign in it. Name and parameter form are not known.
	// 0x0056c1af passes a campaign information built from the campaign file and saves the database
	// next, 0x0047d5a6 the selected one; neither uses the result.
	nDatabase::tDatabase* fn_00576602(const tCampaignInfo& campaignInfo);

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





	// HYPOTHESIS: the entry of the campaign list at an index; name not known.
	tCampaignInfo& fn_00576daa(int32u dbInfoIndex);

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

typedef char tSFCDatabaseInfo_size_is_0x198[ sizeof( tSFCFileDatabaseMgr::tSFCDatabaseInfo ) == 0x198 ? 1 : -1 ];
typedef char tDatabaseInfo_size_is_0x2c[ sizeof( nDatabase::tFileDatabaseMgr::tDatabaseInfo ) == 0x2c ? 1 : -1 ];
typedef char tSFCFileDatabaseMgr_size_is_0x1e0[ sizeof( tSFCFileDatabaseMgr ) == 0x1e0 ? 1 : -1 ];

// HYPOTHESIS: returns the game's tSFCFileDatabaseMgr (0x00576475).
tSFCFileDatabaseMgr* fn_00576475();

#endif	// tSFCFileDatabaseMgr_h
