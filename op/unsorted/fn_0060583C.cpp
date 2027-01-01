// Unit:      unsorted/fn_0060583C.cpp
// Functions: 0x0060583c to 0x00605c6b, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Thread/AccessPointer.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tRelay.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}
// MATCH-ONLY: inline in the SDK; its out-of-line copy (0x004297fa) is claimed in
// unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's release,
// so the compiler knew Leave cannot throw; as in unsorted/tMetaClientMapPanel.cpp.
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as in MetaViewPortHandler.cpp.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer() { reinterpret_cast<tAccessPointer_0060422e*>( this )->Done(); }

// The SDK's inline functions of the writer; DataStoreOutput.h declares them only.
inline const nDataStore::tBuffer* nDataStore::tOutput::GetBuffer() const
{
	return fBuffer;
}

inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

// The class is in unsorted/fn_0060583c_class.h; empty lines keep the line numbers.
#include "unsorted/fn_0060583c_class.h"






// HYPOTHESIS: sends a server a number when it is not the one the player's character has, as
// 0x005e8376 does.
// MATCH-ONLY: 0x00714000 is declared with a tStreamable, but gets the writer's buffer here.
// FUNCTION: STARFLEETOP 0x0060583c
void fn_0060583c_class::fn_0060583c( long value )
{
	tOptex::tGuard guard( &field_b8 );
	bool changed = value != ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042aa4b();
	if( changed )
	{
		nDataStore::tOutput output( 0UL );
		output << value;
		( (nSwitch::tSwitch*) field_cc )->fn_00714000( fMyAddress.Get(), 2, (const nDataStore::tStreamable*) output.GetBuffer() );
	}
}

#include <map>
#define TMETACLIENTHELPLISTPANEL_WITH_TOPICS
#include "unsorted/tMetaClientHelpListPanelCreator.h"
#include "unsorted/tListBox_Base.h"

// HYPOTHESIS: adds a topic's name to the list box, drawn in the colours of a key and holding the
// topic's key.
// FUNCTION: STARFLEETOP 0x00605900
void tMetaClientHelpListPanel::fn_00605900( const std::string& param_1, long param_2, int32u param_3 )
{
	tOptex::tGuard guard( &field_b8 );
	if( field_13c )
	{
		field_13c->vfunction55( &tString( param_1.c_str() ), param_2, param_3, -1 );
	}
}

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/tMetaClientPlayerListPanel.cpp).
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		if( fEvent != NULL )
			::CloseHandle( fEvent );
		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// The folded operator* (0x00604259) and Lock (0x0042c709), claimed in
// tMetaClientPlayerListPanel__tRemoveItem.cpp and fn_0042C000.cpp.
template<> int& tAccessPointer< int, int >::operator*();
template<> tSingleAccessWrapper< std::vector< int > >::iPtr tSingleAccessWrapper< std::vector< int > >::Lock();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as above.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// The tree of a std::map<long, long>; its find (0x0047936e) is claimed in fn_00479000.cpp.
typedef std::map<long, long>::_Imp fn_004793a8_tree;
template<> fn_004793a8_tree::iterator fn_004793a8_tree::find( const long& _Kv );

// HYPOTHESIS: hands on the topic whose key the list box's item at an index holds.
// MATCH-ONLY: the casts name the folded Lock, operator*, Done and find by the symbols they are
// claimed with.
// FUNCTION: STARFLEETOP 0x00605988
void tMetaClientHelpListPanel::fn_00605988( long param_1 )
{
	if( field_13c && param_1 != -1 )
	{
		int key = field_13c->vfunction60( param_1 );
		tSingleAccessWrapper< std::vector< int > >::iPtr topics = reinterpret_cast<tSingleAccessWrapper< std::vector< int > >&>( field_144 ).Lock();
		std::map<long, long>::iterator topic = ( (std::map<long, long>&)*(tAccessPointer< int, int >&)topics ).find( key );
		if( topic != ( (std::map<long, long>&)*(tAccessPointer< int, int >&)topics ).end() )
		{
			fn_00605a2e( (tHelpTopic*)( *topic ).second );
		}
		reinterpret_cast<tAccessPointer_0060422e&>( topics ).Done();
	}
}

#include "unsorted/fn_00402fe2_sstream.h"
#include "Source/MetaClient/MetaClientNews/MetaClientNewsPanel.h"
#include "unsorted/fn_00607d61_class.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/fn_0060a61e_owner.h"
#include "unsorted/tLiveHelpTopic.h"
#include "unsorted/tNewsStory.h"

extern char g_00c38458;		// "ASCIICharacterSet"

// The string inserter (unsorted/fn_00404000.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// Claimed in unsorted/fn_0042D000.cpp (0x0042d292).
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the
// stream's `vbase destructor' (0x00401fd2) is expanded, as in the original; with
// 17 calls it is not, with 19 the guard's destructor becomes a call. What used that budget is not
// recovered.
inline int fn_00605a2e_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// HYPOTHESIS: shows a help topic as a story in the news panel, between a line that opens the
// library search and one that ends it; a live topic first makes its callback.
// FUNCTION: STARFLEETOP 0x00605a2e
void tMetaClientHelpListPanel::fn_00605a2e( tHelpTopic* topic )
{
	tOptex::tGuard guard( &field_b8 );
	if( field_13c && topic )
	{
		switch( topic->vfunction1() )
		{
		case 1:
			( (tLiveHelpTopic*)topic )->fn_00604eef();
			// falls through
		case 0:
			{
				tMetaClientNewsPanel* panel = ( (fn_0060a61e_owner*)fn_00607d61() )->dc_GetNewsPanel();
				std::stringstream stream;
				if( !g_00c38458 )
				{
					fn_00404e8a( fn_00404e8a( stream << "<Library Search:  ", topic->field_04 ) << ">  ", topic->field_14 ) << "  <End Search>";
				}
				else
				{
					fn_00404e8a( fn_00404e8a( stream << "<Suche in Bibliothek:  ", topic->field_04 ) << ">  ", topic->field_14 ) << "  <Suche beenden>";
				}
				tNewsStory story( stream.str(), 0, 1, 5, 0xc6d9f4 );
				fn_00605bf1( panel, std::string( "" ) );
				panel->fn_005df2b3( story );
				( (fn_00607d61_class*)fn_00607d61() )->dc_SelectPanel( 2 );
			}
			break;
		}
	}
	fn_00605a2e_budget( (const int*)this ); fn_00605a2e_budget( (const int*)this ); fn_00605a2e_budget( (const int*)this ); fn_00605a2e_budget( (const int*)this );
	fn_00605a2e_budget( (const int*)this ); fn_00605a2e_budget( (const int*)this ); fn_00605a2e_budget( (const int*)this ); fn_00605a2e_budget( (const int*)this );
	fn_00605a2e_budget( (const int*)this ); fn_00605a2e_budget( (const int*)this ); fn_00605a2e_budget( (const int*)this ); fn_00605a2e_budget( (const int*)this );
	fn_00605a2e_budget( (const int*)this ); fn_00605a2e_budget( (const int*)this ); fn_00605a2e_budget( (const int*)this ); fn_00605a2e_budget( (const int*)this );
	fn_00605a2e_budget( (const int*)this ); fn_00605a2e_budget( (const int*)this );
}

// HYPOTHESIS: shows a text as a story in the news panel.
// FUNCTION: STARFLEETOP 0x00605bf1
void tMetaClientHelpListPanel::fn_00605bf1( tMetaClientNewsPanel* panel, const std::string& text )
{
	tOptex::tGuard guard( &field_b8 );
	tNewsStory story( text, 0, 1, 5, 0xc6d9f4 );
	panel->fn_005df2b3( story );
}

#include "Common/Settings.h"
#include "unsorted/fn_0060a5d6_owner.h"
#include "unsorted/tCurrentTime.h"

// 0x0040c868, the game's settings, in unsorted/fn_0040C832.cpp.
tSettings *fn_0040c868();

// MATCH-ONLY: the SDK's operator* of the access pointer. The original expands it but calls its
// guard's constructor (0x0042a0e4) and destructor (0x00429a18), which the compiler does past its
// eight levels of inline expansion, hence the forwarding calls (as in
// unsorted/tMetaClientPlayerListPanel.cpp).
class fn_00605c6b_pointer : public tAccessPointer_0060422e
{
public:
	__forceinline fn_0042a480_object* fn_access1()	{ return fn_access2(); }
	__forceinline fn_0042a480_object* fn_access2()	{ return fn_access3(); }
	__forceinline fn_0042a480_object* fn_access3()	{ return fn_access4(); }
	__forceinline fn_0042a480_object* fn_access4()	{ return fn_access5(); }
	__forceinline fn_0042a480_object* fn_access5()	{ return fn_access6(); }
	__forceinline fn_0042a480_object* fn_access6()	{ return fn_access7(); }
	__forceinline fn_0042a480_object* fn_access7()	{ return fn_access8(); }
	__forceinline fn_0042a480_object* fn_access8()
	{
		tOptex::tGuard guard( &field_00 );
		return (fn_0042a480_object*)field_14;
	}
};

// HYPOTHESIS: shows an empire's political notice in the news panel: the name of the player's own
// empire and the date, then the name of the empire asked for and the text about it.
// FUNCTION: STARFLEETOP 0x00605c6b
void tMetaClientHelpListPanel::fn_00605c6b( long param_1, const std::string& param_2 )
{
	tOptex::tGuard guard( &field_b8 );
	tMetaClientNewsPanel* newsPanel = ( (fn_0060a61e_owner*)fn_00607d61() )->dc_GetNewsPanel();
	tPlayerInfoPanel* infoPanel = ( (fn_0060a5d6_owner*)fn_00607d61() )->dc_GetPlayerInfoPanel();
	int empire = ( (fn_00605c6b_pointer&)gObject_0092deb4->fn_004d16b2() ).fn_access1()->FUN_0042aa2b();
	if( !newsPanel || !infoPanel || empire == param_1 )
		return;

	tCurrentTime time = infoPanel->fn_005fecdf();
	std::vector<std::string> empireNames;
	std::string empireName;
	fn_0040c868()->GetList( "RaceNames/FullEmpireNames", &empireNames, NULL );

	std::stringstream stream;
	if( empireNames.size() > empire )
		empireName = empireNames[empire];
	else
		empireName = "???";
	if( !g_00c38458 )
	{
		fn_00404e8a( stream << empireName.c_str() << " political advisory notice  (", time.fn_005c7eb6() ) << ")";
	}
	else
	{
		fn_00404e8a( stream << empireName.c_str() << " politische Lage (", time.fn_005c7eb6() ) << ")";
	}
	fn_00605bf1( newsPanel, stream.str() );

	if( empireNames.size() > param_1 )
		empireName = empireNames[param_1];
	else
		empireName = "???";
	fn_00605bf1( newsPanel, std::string( "" ) );
	fn_00605bf1( newsPanel, empireName.c_str() );
	fn_00605bf1( newsPanel, param_2 );
	( (fn_00607d61_class*)fn_00607d61() )->dc_SelectPanel( 2 );
}
