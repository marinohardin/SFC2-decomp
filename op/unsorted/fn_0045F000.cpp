// Unit:      unsorted/fn_0045F000.cpp
// Functions: 0x0045f264 to 0x0045fecc, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
#define TRECT_ISEMPTY_OUT_OF_CLASS
#include "unsorted/tVisObject.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tValueI.h"
#include "Tiger/tstring.h"
#include "unsorted/tState_CampaignSelector.h"
#include "unsorted/tServerListAquisition.h"
#include "unsorted/tSecurityRelayCreator.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_0046018d_class.h"
#include "unsorted/fn_004602b2_class.h"
#include "unsorted/fn_005d4ee3_class.h"
#include "unsorted/tListBox_Select.h"

// HYPOTHESIS: three pairs of a control name and its group, then two value names, as in
// tState_GameBrowser's tables.
extern const char *g_008440d0[];
extern const char *g_008440e8[];

// HYPOTHESIS: pointers to the names of the screen ("CampaignSelector") and of two of its controls
// ("CAMPAIGN_SELECTOR_JOIN" and "CAMPAIGN_SELECTOR_REFRESH").
extern char *g_00844118;
extern char *g_00844128;
extern char *g_00844130;

void fn_00460175();
bool __stdcall fn_004d269b( int a, int b, char c );

namespace tState_Namespace_CampaignSelector
{

// A member although it never reads ecx: 0x0045e70f loads the state into ecx for the call. It
// registers a screen's controls and values, as 0x00465f9e does for the game browser.
// FUNCTION: STARFLEETOP 0x0045f264
void tState_CampaignSelector::fn_0045f264()
{
	for (const char **p = g_008440d0; (int)p < (int)(g_008440d0 + 6); p += 2)
		fn_004d35e3( p[0], p[1], 0 );

	fn_004d35ac( new tValueI<tString>, "VersionString" );
	fn_004d35ac( new tValueI<tString>, g_008440e8[0] );
	fn_004d35ac( new tValueI<tString>, g_008440e8[1] );
}

}

// Undoes what 0x0045f264 registers: the groups of the three controls and the three values.
// FUNCTION: STARFLEETOP 0x0045f368
void fn_0045f368()
{
	for (const char **p = g_008440d0 + 1; (int)p < (int)(g_008440d0 + 7); p += 2)
		fn_004d35fa( *p );

	delete fn_004d35bf( "VersionString", false );
	delete fn_004d35bf( g_008440e8[0], false );
	delete fn_004d35bf( g_008440e8[1], false );
}

// HYPOTHESIS: the class is not known; it keeps two list boxes on the same selection. Only the
// members these functions use are declared.
class fn_0045f3d2_owner
{
public:
	void fn_0045f3d2( tListBox_Select *sender );
	void fn_0045f486( int index );
	void fn_0045f8bf();

	char	field_00[0x10];
	tListBox_Select *field_10;
	tListBox_Select *field_14;
	int field_18;
};

// FUNCTION: STARFLEETOP 0x0045f3d2
void fn_0045f3d2_owner::fn_0045f3d2( tListBox_Select *sender )
{
	tListBox_Select *box;
	if ( sender == (box = field_10) || sender == (box = field_14) )
		field_18 = box->vfunction71();
	fn_0045f486( field_18 );
}

namespace tState_Namespace_CampaignSelector
{

// Takes the waiting messages up to 0x1000f (the "ExitYesNo" control), then closes the question and
// switches two controls back on. False when that message has not come.
// The casts name 0x0046052c and 0x0046018d by their claims, which are written on views of this state.
// FUNCTION: STARFLEETOP 0x0045f400
bool tState_CampaignSelector::fn_0045f400()
{
	c_0046aa10_message msg;

	while ( fn_0046aa10( &msg ) )
	{
		if ( msg.id == 0x1000f )
		{
			// MATCH-ONLY: 0x00460175 and 0x004d269b ignore the object the original loads into ecx
			// for them, and are claimed as plain functions.
			union { void ( *plain )(); void ( tState_CampaignSelector::*member )(); } release;
			union { bool ( __stdcall *plain )( int, int, char ); bool ( fn_004d2636_object::*member )( int, int, char ); } enable;
			release.plain = ::fn_00460175;
			enable.plain = ::fn_004d269b;

			m_a4 = 0;
			reinterpret_cast<fn_004602b2_class *>( this )->fn_0046052c();
			( this->*release.member )();
			reinterpret_cast<fn_0046018d_class *>( this )->fn_0046018d();
			( m_2c.*enable.member )( (int)g_00844118, (int)g_00844128, true );
			( m_2c.*enable.member )( (int)g_00844118, (int)g_00844130, true );
			return true;
		}
	}
	return false;
}

}

// FUNCTION: STARFLEETOP 0x0045f486
void fn_0045f3d2_owner::fn_0045f486( int index )
{
	field_10->vfunction70( index );
	field_14->vfunction70( index );
	field_10->fn_0045f4c2();
	field_14->fn_0045f4c2();
	fn_0045f8bf();
}

// Hands the object's rectangle to its parent when it has one and the rectangle is not empty.
// HYPOTHESIS: a member of tVisObject. The address sits in tVarButtonGroup's vftable, but
// tListBox_Base, tScrollBar and tMetaMapControl call it directly on themselves, so it belongs
// to a base they share.
// FUNCTION: STARFLEETOP 0x0045f4c2
void tVisObject::fn_0045f4c2()
{
	if ( field_0C && !field_34.mIsEmpty() )
		field_0C->vfunction32( &field_34 );
}

// FUNCTION: STARFLEETOP 0x0045f4e6
inline unsigned char tRect::mIsEmpty( void ) const
{
	return ( ( left >= right ) || ( top >= bottom ) );
}

namespace tState_Namespace_CampaignSelector
{

// FUNCTION: STARFLEETOP 0x0045f500
void tState_CampaignSelector::fn_0045f500()
{
	// MATCH-ONLY: 0x004d269b ignores the object the original loads into ecx for it, and is
	// claimed as a plain function.
	union { bool ( __stdcall *plain )( int, int, char ); bool ( fn_004d2636_object::*member )( int, int, char ); } enable;
	enable.plain = ::fn_004d269b;

	m_a4 = 1;
	m_ec.clear();
	m_a8 = false;
	m_e8->fn_005db155();
	m_fc = fn_005d5643()->fn_005d5a0f();
	( m_2c.*enable.member )( (int)g_00844118, (int)g_00844128, false );
	( m_2c.*enable.member )( (int)g_00844118, (int)g_00844130, false );
}

}

#include <sstream>
#include <string>
#include <vector>
#include "Common/Settings.h"
#include "unsorted/c_00468677_source.h"

tSettings *fn_0040c868();
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

namespace tState_Namespace_CampaignSelector
{

// Fills the two lists with the campaigns' names and the initials of the empires each one offers,
// and keeps the campaign chosen before selected.
// FUNCTION: STARFLEETOP 0x0045f571
void tState_CampaignSelector::fn_0045f571()
{
	std::vector<std::string> empireNames;
	std::string empireName;
	fn_0040c868()->GetList( "RaceNames/FullEmpireNames", &empireNames, NULL );

	if ( m_10 )
		m_10->vfunction50();
	if ( m_14 )
		m_14->vfunction50();

	// MATCH-ONLY: the original expands the library's begin(), end(), empty() and size(), which
	// fn_00460b73_class lacks or declares out of line; the member is read as the library's vector.
	typedef std::vector<fn_0045e63a_record> tRecords;

	int index = 0;
	for ( tRecords::iterator record = reinterpret_cast<tRecords &>( m_ec ).begin(); record != reinterpret_cast<tRecords &>( m_ec ).end(); ++record, ++index )
	{
		if ( m_10 )
			m_10->vfunction54( tString( record->m_48 ), -1, 0, -1 );
		if ( record->m_48 == m_1c )
			m_18 = index;
		if ( m_14 )
		{
			std::stringstream stream;
			for ( std::vector<long>::iterator race = record->m_a8.begin(); race != record->m_a8.end(); ++race )
			{
				if ( *race > -1 && *race < 26 )
				{
					std::string name;
					if ( empireNames.size() > *race )
						name = empireNames[*race];
					else
						name = "???";
					fn_00404e8a( stream, name.substr( 0, 1 ) ) << " ";
				}
			}
			m_14->vfunction54( tString( stream.str().c_str() ), -1, 0, -1 );
		}
	}

	if ( !reinterpret_cast<tRecords &>( m_ec ).empty() )
	{
		if ( m_18 < 0 )
			m_18 = 0;
		else if ( m_18 >= reinterpret_cast<tRecords &>( m_ec ).size() )
			m_18 = reinterpret_cast<tRecords &>( m_ec ).size() - 1;
	}
	else
		m_18 = -1;

	// MATCH-ONLY: 0x004d269b ignores the object the original loads into ecx for it, and is
	// claimed as a plain function.
	union { bool ( __stdcall *plain )( int, int, char ); bool ( fn_004d2636_object::*member )( int, int, char ); } enable;
	enable.plain = ::fn_004d269b;
	( m_2c.*enable.member )( (int)g_00844118, (int)g_00844130, true );
	// The cast names 0x0045f486 by its claim, which is written on a view of this state.
	reinterpret_cast<fn_0045f3d2_owner *>( this )->fn_0045f486( m_18 );
}

}

#include "unsorted/tBaseWeapon.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/fn_0043bb8a_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_00460e13_class.h"

// HYPOTHESIS: this is the campaign state. Its fn_0045f571 calls
// fn_0045f486 on this view, which in turn calls this function.
// MATCH-ONLY: as in tCampaignInfo::fn_0054a075, the linker shares these
// getters with other classes. Use the direct, nonvirtual entry at +0x148
// and the four reads of +0x138, +0x13c, +0x140 and +0x144.
// FUNCTION: STARFLEETOP 0x0045f8bf
void fn_0045f3d2_owner::fn_0045f8bf()
{
	tState_Namespace_CampaignSelector::tState_CampaignSelector &state =
		*reinterpret_cast<tState_Namespace_CampaignSelector::tState_CampaignSelector *>(this);
	typedef std::vector<fn_0045e63a_record> tRecords;
	tRecords &records = reinterpret_cast<tRecords &>(state.m_ec);
	// MATCH-ONLY: like fn_0045f571, pass the control in ecx to 0x004d269b.
	union { bool ( __stdcall *plain )( int, int, char ); bool ( fn_004d2636_object::*member )( int, int, char ); } enable;
	enable.plain = ::fn_004d269b;

	if ( field_18 != -1 && (unsigned int)field_18 < records.size() )
	{
		std::stringstream stream;
		( state.m_2c.*enable.member )( (int)g_00844118, (int)g_00844128, true );
		fn_0045e63a_record &record = records[field_18];
		state.m_1c = record.m_48;
		( (fn_00460e13_class*)stream.rdbuf() )->str( "" );
		stream << "~F:Arial12~" << record.m_48.c_str();
		fn_004d3179( g_008440e8[0], tString( stream.str().c_str() ) );

		( (fn_00460e13_class*)stream.rdbuf() )->str( "" );
		stream << "~F:Arial8~";
		fn_00404e8a( stream << "Ver: ", *(std::string *)( (tBaseWeapon *)&record )->tBaseWeapon::vfunction121() ) << std::endl << std::endl;
		fn_00404e8a( stream, record.m_58 ) << "\n";
		stream << "\nPopulation: " << static_cast<long>( ( (tObject_00543551 *)&record )->fn_0054a8c8() ) << "/" << static_cast<long>( ( (tObject_00543551 *)&record )->fn_0054a61d() )
			<< " players, " << static_cast<long>( ( (fn_0043bb8a_owner *)&record )->fn_0043bb8a() ) << "/" << static_cast<long>( ( (fn_005430ad_owner *)&record )->fn_00543514() ) << " logged on.";

		std::vector<std::string> empireNames;
		fn_0040c868()->GetList( "RaceNames/FullEmpireNames", &empireNames, NULL );
		stream << "\nEmpires:";
		for ( std::vector<long>::iterator race = record.m_a8.begin(); race != record.m_a8.end(); ++race )
		{
			if ( *race > -1 && *race < 26 )
			{
				std::string name;
				if ( empireNames.size() > *race )
					fn_00404e8a( stream << "\n - ", empireNames[*race] );
				else
					stream << "\n - " << "invalid race (" << *race << ")";
			}
		}
		fn_004d3179( g_008440e8[1], tString( stream.str().c_str() ) );
	}
	else
	{
		( state.m_2c.*enable.member )( (int)g_00844118, (int)g_00844128, false );
		fn_004d3179( g_008440e8[0], tString() );
		fn_004d3179( g_008440e8[1], tString() );
	}
}

#include "unsorted/c_005cf073_Object.h"
#include "unsorted/fn_004601db_class.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tServerManager.h"

// HYPOTHESIS: the text shown while the chosen campaign's server is reached.
extern char *g_00844134;

// The units that call it through a view of their own name its class by that view.
extern tServerManager *g_0090e008;

namespace tState_Namespace_CampaignSelector
{

// Makes the server manager for the chosen campaign and shows a waiting text for two minutes.
// FUNCTION: STARFLEETOP 0x0045fd54
void tState_CampaignSelector::fn_0045fd54()
{
	if ( m_18 != -1 && g_0090e008 == 0 )
	{
		// MATCH-ONLY: 0x004d269b ignores the object the original loads into ecx for it, and is
		// claimed as a plain function.
		union { bool ( __stdcall *plain )( int, int, char ); bool ( fn_004d2636_object::*member )( int, int, char ); } enable;
		enable.plain = ::fn_004d269b;

		m_a4 = 2;
		( m_2c.*enable.member )( (int)g_00844118, (int)g_00844128, false );
		( m_2c.*enable.member )( (int)g_00844118, (int)g_00844130, false );
		gObject_0090b730.fn_0060ca42( 5 );
		// MATCH-ONLY: the original expands the library's operator[], which fn_00460b73_class lacks;
		// the member is read as the library's vector.
		g_0090e008 = new tServerManager( &reinterpret_cast<std::vector<fn_0045e63a_record> &>( m_ec )[m_18] );
		g_0090e008->fn_005d428b();
		// The casts name 0x004601db and 0x004602b2 by their claims, which are written on views of
		// this state.
		reinterpret_cast<fn_004602b2_class *>( this )->fn_004602b2( reinterpret_cast<fn_004601db_class *>( this )->fn_004601db( g_00844134 ), 120, false );
	}
}

}

// HYPOTHESIS: what creator.vfunction2 makes; only the slot of its virtual destructor (10) is known.
class fn_0045fe71_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual ~fn_0045fe71_object();
};

// HYPOTHESIS: the class is not known; it replaces the object it holds at +0x100.
class fn_0045fe71_owner
{
public:
	void fn_0045fe71();

	char	pad00[0x100];
	fn_0045fe71_object*	m_100;
};

// FUNCTION: STARFLEETOP 0x0045fe71
void fn_0045fe71_owner::fn_0045fe71()
{
	if ( m_100 )
	{
		delete m_100;
		m_100 = 0;
	}
	tSecurityRelayCreator creator;
	m_100 = (fn_0045fe71_object *)creator.vfunction2();
}

c_005cf073_Object *fn_004bdc4d();
const std::string &fn_004bdcb7();
const std::string &fn_004bdcbd();
const std::string &fn_004bdcc3();

namespace tState_Namespace_CampaignSelector
{

// Drops the server manager and shows the message for the code it failed with.
// The casts name 0x0046018d and 0x00460539 by their claims, which are written on views of this
// state.
// FUNCTION: STARFLEETOP 0x0045fecc
void tState_CampaignSelector::fn_0045fecc( int code )
{
	// MATCH-ONLY: 0x004bdcb7, 0x004bdcbd and 0x004bdcc3 ignore the object the original loads into
	// ecx for them, and are claimed as plain functions.
	union uName { const std::string &( *plain )(); const std::string &( c_005cf073_Object::*member )(); };
	uName other;
	uName five;
	uName six;
	other.plain = ::fn_004bdcb7;
	five.plain = ::fn_004bdcbd;
	six.plain = ::fn_004bdcc3;

	std::string text;
	reinterpret_cast<fn_0046018d_class *>( this )->fn_0046018d();
	switch ( code )
	{
	default:
		reinterpret_cast<fn_004602b2_class *>( this )->fn_00460539( text.c_str(), ( fn_004bdc4d()->*other.member )() );
		break;
	case 1:
		text = "The password you supplied is incorrect.";
		reinterpret_cast<fn_004602b2_class *>( this )->fn_00460539( text.c_str(), std::string( "" ) );
		break;
	case 2:
		text = "This server is currently full. Please try again later.";
		reinterpret_cast<fn_004602b2_class *>( this )->fn_00460539( text.c_str(), std::string( "" ) );
		break;
	case 5:
		reinterpret_cast<fn_004602b2_class *>( this )->fn_00460539( text.c_str(), ( fn_004bdc4d()->*five.member )() );
		break;
	case 6:
		reinterpret_cast<fn_004602b2_class *>( this )->fn_00460539( text.c_str(), ( fn_004bdc4d()->*six.member )() );
		break;
	}
}

}
