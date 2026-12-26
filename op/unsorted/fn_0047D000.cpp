// Unit:      unsorted/fn_0047D000.cpp
// Functions: 0x0047d17f to 0x0047de14, 26 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>
#include "unsorted/tObject_0092deb4.h"

// HYPOTHESIS: the owner is unknown; only the dword at +0xd20 is evidenced.
class fn_0047d3cd_owner
{
public:
	void fn_0047d3cd( char *buffer );

	char	pad00[0xd20];
	int	m_d20;
};

#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tGauge.h"
#include "unsorted/tMyApp.h"
#include "unsorted/tState_SingleCampaignScreen.h"
#include "unsorted/tWinClock.h"

void fn_004d3306( long arg1 );

// HYPOTHESIS: the application object at 0x00898c28 (unsorted/fn_0040C26C.cpp).
class fn_0040c28c_object;
extern fn_0040c28c_object g_00898c28;

// HYPOTHESIS: the global 0x0047c3ef passes on too; its type is not known.
extern char g_00849fe8[];
// HYPOTHESIS: the directory the campaign files are read from.
extern char g_0084a380[];
void __stdcall fn_0047cdb2( const char *directory, std::vector<tCampaignInfo> *campaigns );

namespace tState_Namespace_SingleCampaignScreen
{

// Reads the campaign files again and lists their titles.
// FUNCTION: STARFLEETOP 0x0047d17f
void tState_SingleCampaignScreen::fn_0047d17f()
{
	tString text;
	if ( field_d84 )
		field_d84->vfunction50();

	// MATCH-ONLY: 0x0047cdb2 is claimed as a free function; the original calls it on this state.
	union
	{
		void (__stdcall *plain)( const char *, std::vector<tCampaignInfo> * );
		void (tState_SingleCampaignScreen::*member)( const char *, std::vector<tCampaignInfo> * );
	} read;
	read.plain = fn_0047cdb2;
	(this->*read.member)( g_0084a380, &field_d88 );

	for ( std::vector<tCampaignInfo>::iterator it = field_d88.begin(); it != field_d88.end(); ++it )
	{
		if ( field_d84 )
		{
			text = it->m_48.c_str();
			field_d84->vfunction54( text, -1, 0, -1 );
		}
	}
}

// Goes on to the next picture of the loading screen, the given one at least and the fourth at most,
// and keeps the time.
// FUNCTION: STARFLEETOP 0x0047d23d
void tState_SingleCampaignScreen::fn_0047d23d( unsigned int step )
{
	tWinClock clock;
	char name[20];
	( (fn_0047d3cd_owner *)this )->fn_0047d3cd( name );
	fn_004d3306( (long)name );
	if ( field_d20 < step )
		field_d20 = step;
	else
		++field_d20;
	if ( field_d20 > 4 )
		field_d20 = 4;
	( (fn_0047d3cd_owner *)this )->fn_0047d3cd( name );
	fn_004d31ed( name, 1, g_00849fe8, 640, 480 );
	field_e18 = clock.GetCurrentSystemTime();
}

// Shows how far the start of the server has come: the picture that fits, a minute at least after
// the last one, and the gauge.
// FUNCTION: STARFLEETOP 0x0047d2ec
void tState_SingleCampaignScreen::fn_0047d2ec( tServerManager::tServerInitInfo info )
{
	tWinClock clock;
	int32u now = clock.GetCurrentSystemTime();
	unsigned int step = info.field_10 * 4 / info.field_11 + 1;
	if ( now - field_e18 > 60000 && field_d20 < step )
		fn_0047d23d( step );
	// HYPOTHESIS: the control 0x10006 is a tGauge, from the members called on it.
	tGauge *gauge = (tGauge *)fn_004d3446( 0x10006 );
	if ( gauge )
	{
		gauge->fn_004c40f4( info.field_11 );
		gauge->fn_004c4162( 0.0f );
		gauge->vfunction41( info.field_10 + 1 );
		gauge->vfunction42();
	}
	( (tMyApp *)&g_00898c28 )->vfunction24();
}

}

// FUNCTION: STARFLEETOP 0x0047d3cd
void fn_0047d3cd_owner::fn_0047d3cd( char *buffer )
{
	char kind;
	switch ( gObject_0092deb4->vfunction39() )
	{
	case 0:
		kind = 'F';
		break;
	case 1:
		kind = 'K';
		break;
	case 2:
		kind = 'R';
		break;
	case 3:
		kind = 'L';
		break;
	case 4:
		kind = 'H';
		break;
	case 5:
		kind = 'G';
		break;
	case 6:
		kind = 'I';
		break;
	case 7:
		kind = 'Z';
		break;
	case 16:
		kind = 'O';
		break;
	// MATCH-ONLY: one body a case; the compiler merges them, and only so does it keep one jump table.
	case 8:
		kind = 'P';
		break;
	case 9:
		kind = 'P';
		break;
	case 10:
		kind = 'P';
		break;
	case 11:
		kind = 'P';
		break;
	case 12:
		kind = 'P';
		break;
	case 13:
		kind = 'P';
		break;
	case 14:
		kind = 'P';
		break;
	case 15:
		kind = 'P';
		break;
	default:
		kind = ' ';
		break;
	}
	sprintf( buffer, "%c_MetaLoader%d", kind, m_d20 );
}

namespace tState_Namespace_SingleCampaignScreen
{

// Puts the first loading picture in the place of this screen and keeps the time.
// FUNCTION: STARFLEETOP 0x0047d477
void tState_SingleCampaignScreen::fn_0047d477()
{
	char name[20];
	field_e17 = true;
	field_e1c = true;
	field_e1d = true;
	fn_004d3340( vfunction13() );
	field_d20 = 1;
	( (fn_0047d3cd_owner *)this )->fn_0047d3cd( name );
	fn_004d31ed( name, 1, g_00849fe8, 640, 480 );
	( (tMyApp *)&g_00898c28 )->vfunction24();
	tWinClock clock;
	field_e18 = clock.GetCurrentSystemTime();
}

}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0047d517_owner
{
public:
	void fn_0047d517();

	char	pad00[0xe1c];
	char	m_e1c;
};

// FUNCTION: STARFLEETOP 0x0047d517
void fn_0047d517_owner::fn_0047d517()
{
	m_e1c = 0;
}

#include "Common/Thread/ThreadPool.h"

// HYPOTHESIS: the owner is unknown; only the floats and dwords at +0xe28 and +0xe2c are evidenced.
class fn_0047d51f_owner
{
public:
	void fn_0047d51f();

	char	pad00[0xe28];
	float	m_e28;
	int32u	m_e2c;
};

// FUNCTION: STARFLEETOP 0x0047d51f
void fn_0047d51f_owner::fn_0047d51f()
{
	m_e28 = tThreadPool::Instance()->GetDelayMultiple();
	m_e2c = tThreadPool::Instance()->GetTimeBlockSize();
	tThreadPool::Instance()->SetDelayMultiple( 0.0f );
	tThreadPool::Instance()->SetTimeBlockSize( 99999999 );
}

#include "unsorted/fn_0047d56b_owner.h" // empty lines keep the line numbers










// FUNCTION: STARFLEETOP 0x0047d56b
void fn_0047d56b_owner::fn_0047d56b()
{
	tThreadPool::Instance()->EmptyWorkQue( true );
	tThreadPool::Instance()->SetDelayMultiple( m_e28 );
	tThreadPool::Instance()->SetTimeBlockSize( m_e2c );
}

#include "Common/Settings.h"
#include "Common/Thread/AccessPointer.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tSFCFileDatabaseMgr.h"

tSettings *fn_005d481f();

// HYPOTHESIS: the object at 0x0090e008 is a tServerManager, which 0x0047d5a6 builds; the class
// in the header is the view the units that shut it down have of it.
#include "unsorted/fn_0090e008_class.h"


// MATCH-ONLY: the SDK's inline tOptex destructor restated with throw(), which Optex.h does not declare,
// as in unsorted/fn_00478000.cpp.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0052C000.cpp does.
template<> inline tAccessPointer<fn_0042a480_object, tSingleAccessWrapper<fn_0042a480_object> >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

namespace tState_Namespace_SingleCampaignScreen
{

// Starts the selected campaign: puts the player's choices into its information and into the
// character, and builds the server if there is none yet.
// FUNCTION: STARFLEETOP 0x0047d5a6
void tState_SingleCampaignScreen::fn_0047d5a6()
{
	if ( !field_e15 && !field_e16 && field_d84 )
	{
		field_d98 = field_d84->vfunction70();
		if ( field_d98 < field_d88.size() )
		{
			field_e20 = 600;
			tString name( field_d44 );
			gObject_0092deb4->vfunction4( name );

			field_d88[field_d98].m_b8 = gObject_0090b730.fn_0060ca9e();
			field_d88[field_d98].m_bc = gObject_0092deb4->vfunction27();
			field_d88[field_d98].m_e4 = name.mCharStr();
			field_d88[field_d98].m_f4 = gObject_0092deb4->vfunction39();

			tSFCFileDatabaseMgr *dbMgr = fn_00576475();
			dbMgr->SetPath( ".\\MetaAssets\\db" );
			dbMgr->fn_00576602( field_d88[field_d98] );

			( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a535( name.mCharStr() );
			( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a5ad( name.mCharStr() );
			( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a5ff( gObject_0092deb4->vfunction39() );

			if ( g_0090e008 == 0 )
			{
				gObject_0090b730.fn_0060ca42( 4 );
				fn_005d481f()->SelectProfile( "SinglePlayer" );
				g_0090e008 = (fn_0090e008_class *)new tServerManager( 0 );
				( (tServerManager *)g_0090e008 )->fn_005d428b();
				fn_0047d477();
				( (fn_0047d51f_owner *)this )->fn_0047d51f();
				( (tServerManager *)g_0090e008 )->fn_005d4523( field_010 );
				( (tServerManager *)g_0090e008 )->fn_005d449a();
			}
			field_e25 = true;
		}
	}
}

}

#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tValueBase.h"

#include "unsorted/fn_0047da06_slots.h"













































#include "unsorted/fn_0047d982_owner.h" // empty lines keep the line numbers


































// FUNCTION: STARFLEETOP 0x0047d982
int fn_0047d982_owner::fn_0047d982(int a1)
{
	int n = 0x12;
	int index = m_d24.m18;
	int step;
	if (a1 == 0) {
		step = 1;
	} else {
		step = a1 < 0 ? -1 : 1;
		index += step;
	}
	do {
		if (index > 0x12) {
			index = 1;
		}
		if (index < 1) {
			index = 0x12;
		}
		int key = index - 1;
		fn_0047936e_map::iterator it = m_d9c.fn_0047936e(key);
		if (it.m_node == m_d9c.m_4) {
			index += step;
		} else {
			fn_0047da06(index - 1);
			break;
		}
	} while (--n);
	return m_d24.m18;
}

#include "unsorted/fn_0047da06_elem.h"















extern fn_0047da06_elem * g_00898c24;
extern int g_0084a078[];
void fn_004be81f(int arg);

// FUNCTION: STARFLEETOP 0x0047da06
void fn_0047d982_owner::fn_0047da06(int a1)
{
	m_d24 = a1 + 1;
	int & value = m_d24.m18;
	m_d40 = value;
	int index = value - 1;
	reinterpret_cast<fn_0047da06_slots *>(gObject_0092deb4)->vfunction38(index);
	fn_004be81f(index);
	g_00898c24->vfunction9(g_0084a078[index]);
}

#include "unsorted/tObject_0090b730.h"

// HYPOTHESIS: the owner is unknown; its vftable slot 12 returns a text (slots 0 to 11 are not evidenced).
extern const char * g_0084a0e0;
void fn_004d3564(const char *, const char *, int);

#include "unsorted/fn_0047da92_owner.h" // empty lines keep the line numbers



















extern const char * g_0084a0dc;

// FUNCTION: STARFLEETOP 0x0047da61
void fn_0047da92_owner::fn_0047da61(int a1)
{
	reinterpret_cast<fn_0047da06_slots *>(gObject_0092deb4)->vfunction26(a1);
	fn_004d3564(vfunction12(), g_0084a0dc, a1 + 1);
}

// FUNCTION: STARFLEETOP 0x0047da92
void fn_0047da92_owner::fn_0047da92(int a1)
{
	gObject_0090b730.fn_0060ca83(a1);
	fn_004d3564(vfunction12(), g_0084a0e0, a1 + 1);
}

#include <sstream>
#include "unsorted/fn_004d27fa_owner.h"

// HYPOTHESIS: 0x0047dcb3 and 0x0047dd24 are members of one class: both use the byte at +0xe14.
// 0x0047dac2 calls the first on its own object, and 0x0047dbbe uses the same member at +0xdb0.
class fn_0047dd24_owner
{
public:
	void fn_0047dac2( int code );
	void fn_0047dbbe( const char *text, int seconds );
	void fn_0047dcb3( const char *text, const std::string &name );
	void fn_0047dd24();

	char	pad00[0xdb0];
	fn_004d27fa_owner	m_db0;
	char	m_e14;
};

class c_005cf073_Object;
c_005cf073_Object *fn_004bdc4d();
const std::string &fn_004bdcb7();
const std::string &fn_004bdcbd();
const std::string &fn_004bdcc3();
const std::string &fn_004bdcc9();

// The getters at 0x004bdcb7 read no `this`, but the original passes the object in ecx.
typedef const std::string &(__fastcall *fn_004bdcb7_getter)( void * );

// Shows the message that a result code selects, with an empty text.
// MATCH-ONLY: the four getters are claimed as free functions; the casts pass the object in ecx, as
// to a member.
// FUNCTION: STARFLEETOP 0x0047dac2
void fn_0047dd24_owner::fn_0047dac2( int code )
{
	std::string text;
	switch ( code )
	{
	default:
		fn_0047dcb3( text.c_str(), ( (fn_004bdcb7_getter)fn_004bdcb7 )( fn_004bdc4d() ) );
		break;
	case 5:
		fn_0047dcb3( text.c_str(), ( (fn_004bdcb7_getter)fn_004bdcbd )( fn_004bdc4d() ) );
		break;
	case 6:
		fn_0047dcb3( text.c_str(), ( (fn_004bdcb7_getter)fn_004bdcc3 )( fn_004bdc4d() ) );
		break;
	case 9:
		fn_0047dcb3( text.c_str(), ( (fn_004bdcb7_getter)fn_004bdcc9 )( fn_004bdc4d() ) );
		break;
	}
}

// The object at 0x0090e008; empty lines keep the line numbers.
#include "unsorted/fn_0090e008_class.h"







#include "unsorted/fn_0047db81_owner.h" // empty lines keep the line numbers











// FUNCTION: STARFLEETOP 0x0047db81
void fn_0047db81_owner::fn_0047db81()
{
	m_e24 = false;
	if (g_0090e008 != 0) {
		m_e26 = true;
		tThreadPool::Instance()->EmptyWorkQue( true );
		g_0090e008->fn_005d46d3();
	}
	gObject_0090b730.fn_0060ca42(0);
}

// HYPOTHESIS: the text pieces of the countdown line, as in unsorted/fn_00460000.cpp.
extern const char g_00843190[];
extern const char g_00844538[];

// Shows a text and the time left, as minutes and two digits of seconds.
// FUNCTION: STARFLEETOP 0x0047dbbe
void fn_0047dd24_owner::fn_0047dbbe( const char *text, int seconds )
{
	std::stringstream stream;
	int minutes = seconds / 60;
	seconds = seconds % 60;
	stream << text << g_00843190 << minutes << g_00844538 << ( seconds < 10 ? "0" : "" ) << seconds;
	m_db0.fn_004d288f( "BigYesNoMessage" )->fn_004d2573( stream.str() );
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern const char * g_0084a0f4;
void fn_004d32c4(const char *);

// FUNCTION: STARFLEETOP 0x0047dca6
void fn_0047dca6()
{
	fn_004d32c4(g_0084a0f4);
}

#include <string>
#include "unsorted/fn_004d27fa_owner.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern const char * g_0084a0f8;
bool fn_004d31ed( const char *name, int arg, void *p, int width, int height );

// FUNCTION: STARFLEETOP 0x0047dcb3
void fn_0047dd24_owner::fn_0047dcb3( const char *text, const std::string &name )
{
	m_e14 = 1;
	if ( name.length() == 0 )
	{
		fn_004d31ed( g_0084a0f8, 0, 0, 640, 480 );
		m_db0.fn_004d288f( "ErrorMessage" )->fn_004d2521( text );
	}
	else
	{
		fn_004d31ed( name.c_str(), 0, 0, 640, 480 );
	}
}

// FUNCTION: STARFLEETOP 0x0047dd24
void fn_0047dd24_owner::fn_0047dd24()
{
	m_e14 = 0;
	fn_004d32c4(g_0084a0f8);
}

#include "unsorted/tState_SingleCampaignScreen.h"

// FUNCTION: STARFLEETOP 0x0047dd4c
// FUNCTION: STARFLEETOP 0x0047dd42
tState_Namespace_SingleCampaignScreen::tState_SingleCampaignScreen g_00913318;

// HYPOTHESIS: the owner is unknown; the function answers the address of the tState_SingleCampaignScreen global.
// FUNCTION: STARFLEETOP 0x0047dd62
tState_Namespace_SingleCampaignScreen::tState_SingleCampaignScreen *fn_0047dd62()
{
	return &g_00913318;
}

#include <vector>
#include "unsorted/tCampaignInfo.h"

// MATCH-ONLY: the library's destructor of this vector, written out so that the claim has a line of
// its own; inline, so that other units may emit their own copy.
// FUNCTION: STARFLEETOP 0x0047dd68
template<>
inline std::vector<tCampaignInfo>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; makes this unit emit the destructor above.
#pragma inline_depth( 0 )
void fn_0047dd68_use( std::vector<tCampaignInfo> *v )
{
	v->~vector();
}
#pragma inline_depth()

// MATCH-ONLY: the library's push_back, written out so that the claim has a line of its own.
// FUNCTION: STARFLEETOP 0x0047dda0
template<>
inline void std::vector< tCampaignInfo >::push_back( const tCampaignInfo &value )
{
	insert( end(), 1, value );
}

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fd7e.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0047ddb1
template<>
std::vector< tCampaignInfo >::iterator std::vector< tCampaignInfo >::erase( iterator first, iterator last )
{
	tCampaignInfo *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0047ddb1_use( std::vector< tCampaignInfo >& v )
{
	tCampaignInfo* (std::vector< tCampaignInfo >::*range_erase)( tCampaignInfo*, tCampaignInfo* ) = &std::vector< tCampaignInfo >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// MATCH-ONLY: declared only, so that the library's _Construct (0x0047e10f) stays a call.
namespace std { template<> void _Construct( tCampaignInfo* _P, const tCampaignInfo& _V ); }

// The library's vector::insert( iterator, size_type, const T& ) for tCampaignInfo.
// HYPOTHESIS: the element is tCampaignInfo, from its size and the assignment at 0x00460736.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0047de14
template<> void std::vector< tCampaignInfo >::insert( iterator _P, size_type _M, const tCampaignInfo& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; the specialization of 0x0047de14 is inline, and this makes VC6 emit it.
void fn_0047de14_use( std::vector< tCampaignInfo >* v, const tCampaignInfo& value )
{
	void (std::vector< tCampaignInfo >::*insert)( tCampaignInfo*, unsigned int, const tCampaignInfo& ) = &std::vector< tCampaignInfo >::insert;
	(v->*insert)( v->end(), 1, value );
}

// MATCH-ONLY: never called; makes this unit emit the push_back of 0x0047dda0.
#pragma inline_depth( 0 )
void fn_emit_0047dda0( std::vector< tCampaignInfo > *campaigns, const tCampaignInfo &campaign )
{
	campaigns->push_back( campaign );
}
#pragma inline_depth()
