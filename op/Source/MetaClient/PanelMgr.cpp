// Unit:      Source/MetaClient/PanelMgr.cpp
// Functions: 0x006094c7 to 0x006094c7, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#define XTREE_OUT_OF_LINE_ERASE	// MATCH-ONLY: this unit must emit no copy of the single-node erase (0x0060ac82)
#include "unsorted/fn_0060a9f6_map.h"

#include "unsorted/fn_00402fe2_sstream.h"
#include <string>
#include <vector>

#include "Common/DateAndTime.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Settings.h"
#include "Tiger/tstring.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_00576da6_owner.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/tPanelMgr.h"
#include "unsorted/tSFCFileDatabaseMgr.h"

// Declared only: the original calls the game's copies (0x0041a2f0, 0x00461164, 0x0042d292,
// 0x00402d42).
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( long _X );
namespace std { template<> ostream& operator<<( ostream& _O, const char* _X ); }
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;
template<> std::vector<std::string>::~vector();

tSettings* fn_0040c868();
// Defined in unsorted/fn_004D2000.cpp; no header declares it.
int __stdcall fn_004d269b( int a, int b, char c );

extern char* g_0083e2ec[];	// the names of the empires
extern void* g_0087b694;
extern void* g_0087b6ac;
extern void* g_0087b6b0;

// HYPOTHESIS: the campaign's text is read through an inline accessor of tCampaignInfo; the original
// computes the member's address before it copies the string. The accessor's name is not known.
inline const std::string& fn_006094c7_name( const tCampaignInfo& campaign ) { return campaign.m_d4; }

// Loads the panel of saved games and fills its three lists: the name, the empire and the date of
// each saved campaign.
// HYPOTHESIS: the member at +0x1b4 maps a control id to its list box; the tree functions it calls are
// claimed for maps of 4-byte types, so the pointers are cast here.
// FUNCTION: STARFLEETOP 0x006094c7
void tPanelMgr::dc_ShowSavedGames()
{
	typedef std::map<unsigned long, unsigned long> tInsertMap;
	typedef std::map<unsigned long, int> tListMap;

	dc_LeaveNavigatorPanel();
	dc_OpenSavedGamesWindow();

	std::vector<std::string> empireNames;
	fn_0040c868()->GetList( "RaceNames/FullEmpireNames", &empireNames, NULL );

	tSFCFileDatabaseMgr* dbMgr = fn_00576475();
	const std::vector<nDatabase::tFileDatabaseMgr::tDatabaseInfo>& dbList = dbMgr->GetListOfDatabases( true );
	const std::vector<fn_00576e12_entry>& campaignList = dbMgr->fn_00576e12();
	int campaignCount = campaignList.size();

#line 1037
	validate( campaignCount == dbList.size() );
#line 67

	// The cast names 0x00576da6 by its claim, which is written on a view of the manager.
	const tCampaignInfo& current = *(tCampaignInfo*)( (fn_00576da6_owner*)dbMgr )->fn_00576da6();
	std::string name = fn_006094c7_name( current );
	m_0x174 = name.c_str();

	// MATCH-ONLY: the map's index operator written out, as the original expands it here; the
	// iterator is read as its node, since the library's operator* adds an address step.
	( (c_00468677_source*)( *(fn_0052e144_Node**)&( (tInsertMap*)&m_0x1b4 )->insert( tInsertMap::value_type( 0x10009, 0 ) ).first )->value.m_04 )->vfunction50();
	( (c_00468677_source*)( *(fn_0052e144_Node**)&( (tInsertMap*)&m_0x1b4 )->insert( tInsertMap::value_type( 0x1000a, 0 ) ).first )->value.m_04 )->vfunction50();
	( (c_00468677_source*)( *(fn_0052e144_Node**)&( (tInsertMap*)&m_0x1b4 )->insert( tInsertMap::value_type( 0x1000b, 0 ) ).first )->value.m_04 )->vfunction50();

	for( int i = 0; i < campaignCount; i++ )
	{
		// HYPOTHESIS: the entry is a tCampaignInfo, whose size it has.
		const tCampaignInfo& campaign = (const tCampaignInfo&)campaignList[i];
		const nDatabase::tFileDatabaseMgr::tDatabaseInfo& info = dbList[i];
		tString text;
		std::stringstream date;

		text = info.fField0c.c_str();
		( (c_00468677_source*)( *(tListMap*)&m_0x1b4 )[0x10009] )->vfunction54( text, -1, 0, -1 );

		if( empireNames.size() > campaign.m_f4 )
			text = empireNames[campaign.m_f4];
		text = g_0083e2ec[campaign.m_f4];
		( (c_00468677_source*)( *(tListMap*)&m_0x1b4 )[0x1000a] )->vfunction54( text, -1, 0, -1 );

		date << info.fField1c.GetYear() << "." << info.fField1c.GetMonth() << "." << info.fField1c.GetDay() << "." << info.fField1c.GetHour() << "." << info.fField1c.GetMinute();
		text = date.str().c_str();
		( (c_00468677_source*)( *(tListMap*)&m_0x1b4 )[0x1000b] )->vfunction54( text, -1, 0, -1 );
	}

	// MATCH-ONLY: 0x004d269b ignores the object the original loads into ecx for it, and is
	// claimed as a plain function.
	union { int ( __stdcall *plain )( int, int, char ); int ( fn_004d290d_object::*member )( int, int, char ); } enable;
	enable.plain = ::fn_004d269b;

	( m_0x100.*enable.member )( (int)g_0087b694, (int)g_0087b6ac, campaignCount > 0 );
	( m_0x100.*enable.member )( (int)g_0087b694, (int)g_0087b6b0, campaignCount > 0 );

	if( campaignCount > 0 )
	{
		if( m_0x1b4.m_14 >= campaignCount )
			m_0x1b4.m_14 = campaignCount - 1;
		else if( m_0x1b4.m_14 < 0 )
			m_0x1b4.m_14 = 0;

		( (c_00468677_source*)( *(tListMap*)&m_0x1b4 )[0x10009] )->vfunction69( m_0x1b4.m_14 );
		dc_SelectSavedGame( ( *(tListMap*)&m_0x1b4 )[0x10009] );
	}
	else
		m_0x1b4.m_14 = -1;
}
