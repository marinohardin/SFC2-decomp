#include "Common/Log/LogStream.h"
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
// The SDK's inline tOptex destructor, as in every unit; defined before its first use here so the
// compiler knows it cannot throw and sets no unwind state before the call, as in the original.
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
#include "unsorted/tMetaClientMapPanel.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0042a480_object.h"
#include "Common/Thread/AccessPointer.h"
#include "Switch/Switch.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tHexPoint.h"
#include <map>
#include "unsorted/tAccessPointer_0060422e.h"
// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as in MetaViewPortHandler.cpp.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer() { reinterpret_cast<tAccessPointer_0060422e*>( this )->Done(); }

// FUNCTION: STARFLEETOP 0x005e800f
void tMetaClientMapPanel::fn_005e800f( const tPoint* point, const tRect* area )
{
	tOptex::tGuard guard( &field_dc );
	if( fn_005e64ea() )
	{
		tHexPoint position;
		tMetaMapNormalHex hex;
		position = fn_005e7925( (long) point, (long) area, (int) &hex );
		if( position.fn_005b6a5c( 0, 0 ) )
			fn_005e843a( hex );
	}
	else
		fn_005e80ef();
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005e80ef
void tMetaClientMapPanel::fn_005e80ef()
{
	tOptex::tGuard guard( &field_dc );
	nLog::debug << "The map server is not responding, please try again in a few minutes." << nLog::report;
}
#define FN_0060A54D_CLASS_EMPIRE_NAME	// the class with dc_GetEmpireName
#include "unsorted/fn_0060a54d_class.h"
// The object fn_00607d61 returns is declared there.

// FUNCTION: STARFLEETOP 0x005e8140
void tMetaClientMapPanel::fn_005e8140( long param_1, const std::string& message )
{
	tOptex::tGuard guard( &field_dc );
	fn_00607d61()->dc_QueueMessage( message, 0x53c05 );
}


#include "Common/Exceptions/BaseException.h"
#include "unsorted/c_0060b6d0.h"
#include "unsorted/fn_00600b4a_class.h"
#include "unsorted/fn_0060b5e6_Object.h"
#include "unsorted/fn_005eb3c5_class.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tPanelMgr.h"
#include "unsorted/tSpecEntry.h"

fn_0060b61c_Object* fn_0060b666();
fn_00600b4a_class* __stdcall fn_00600ab8( int param_1, int param_2, int param_3 );

// MATCH-ONLY: the exe folds this getter with nException::tBaseException::GetFile (0x006fd600); the
// cast calls it under that name.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32) ( (nException::tBaseException*) this )->tBaseException::GetFile();
}

// MATCH-ONLY: inline as in unsorted/tMetaMapControl.cpp, which claims its out-of-line copy (0x005e41b6).
inline fn_005eb3c5_class::~fn_005eb3c5_class()
{
}

// HYPOTHESIS: hands the panel an empty move, which takes the one shown off.
// FUNCTION: STARFLEETOP 0x005e818f
void tMetaClientMapPanel::fn_005e818f()
{
	fn_005e5ae0( (long) &fn_005eb3c5_class() );
}

// MATCH-ONLY: the casts reach the response's folded getters (its hex at +0x20, the long at +0x34 and
// the identifier at +0x10) under the symbols the table has.
// FUNCTION: STARFLEETOP 0x005e81db
void tMetaClientMapPanel::fn_005e81db( nStoredProcedureArguments::tMetaMapMoveRequest::tMetaMapMoveResponse& response )
{
	typedef nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse tIDOwner;

	switch( response.GetResult() )
	{
	case 0:
		fn_005e818f();
		if( ( (tHexPoint&) ( (tSpecEntry&) response ).fn_0055d2b3() ).fn_005b6a5c( 0, 0 ) )
			fn_005e67a8( *(const nDatabase::tID*) ( (tIDOwner&) response ).fn_0058c2e1(), (const tHexPoint&) ( (tSpecEntry&) response ).fn_0055d2b3(), 9, nDatabase::tID( 0 ) );
		break;
	case 2:
		if( ( (tHexPoint&) ( (tSpecEntry&) response ).fn_0055d2b3() ).fn_005b6a5c( 0, 0 ) )
		{
			tHexPoint from = ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042abe4();
			tHexPoint to( (const tHexPoint&) ( (tSpecEntry&) response ).fn_0055d2b3() );
			fn_005eb3c5_class move( 0, from, to, ( (tSpecEntry&) response ).fn_0054deec() * 1000 );
			fn_005e5ae0( (long) &move );
		}
		break;
	case 3:
		fn_005e818f();
		break;
	case 4:
		fn_005e818f();
		break;
	case 5:
		{
			// MATCH-ONLY: 0x0060b6d0 is claimed as void, but this caller hands on what it leaves in eax.
			int (c_0060b6d0::*getText)( int ) = (int (c_0060b6d0::*)( int )) &c_0060b6d0::fn_0060b6d0;
			fn_005e818f();
			( (tPanelMgr*) fn_00607d61() )->dc_SelectPanel( 1 );
			int text = ( ( (c_0060b6d0*) fn_0060b666() )->*getText )( 3 );
			fn_00600ab8( text, 1, 0 )->fn_00600b4a();
		}
		break;
	case 6:
		fn_005e818f();
		break;
	default:
		fn_005e818f();
		break;
	}
}

#include "Common/DataStore/DataStoreOutput.h"

// The SDK's inline functions of the writer; DataStoreOutput.h declares them only.
inline const nDataStore::tBuffer* nDataStore::tOutput::GetBuffer() const
{
	return fBuffer;
}

inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

// HYPOTHESIS: sends the map server a number when it is not the one the player's character has.
// The linker folded the long write into the float one (0x00535919).
// MATCH-ONLY: 0x00714000 is declared with a tStreamable, but gets the writer's buffer here.
// FUNCTION: STARFLEETOP 0x005e8376
void tMetaClientMapPanel::fn_005e8376( long value )
{
	tOptex::tGuard guard( &field_dc );
	bool changed = value != ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042aa4b();
	if( changed )
	{
		nDataStore::tOutput output( 0UL );
		output << value;
		( (nSwitch::tSwitch*) field_cc )->fn_00714000( fMyAddress.Get(), 8, (const nDataStore::tStreamable*) output.GetBuffer() );
	}
}

#include "unsorted/fn_00402fe2_sstream.h"
#include "unsorted/fn_0053baaf.h"
#include "unsorted/tMetaMapHex.h"

// Defined in unsorted/fn_00404000.cpp, unsorted/fn_0041A000.cpp and unsorted/fn_0042D000.cpp.
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( long _X );
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;

extern char g_00c38458;		// "ASCIICharacterSet"

// MATCH-ONLY: names the folded Done (0x005f4352) by its one symbol, as above.
template<> inline tAccessPointer< tMetaMapHex, tSingleAccessWrapper< tMetaMapHex > >::~tAccessPointer() { reinterpret_cast<tAccessPointer_0060422e*>( this )->Done(); }

// MATCH-ONLY: the SDK's operator*, which 0x005e843a expands with calls to its guard's constructor
// (0x0042a0e4) and destructor (0x00429a18): the forwarding calls take the compiler past its eight
// levels of inline expansion, as fn_005f2c39_pointer in MetaClientShipPanel.cpp.
template< typename tnType >
class fn_005e843a_pointer : public tAccessPointer< tnType, tSingleAccessWrapper< tnType > >
{
public:
	__forceinline tnType& operator*()	{ return fn_access2(); }

protected:
	__forceinline tnType& fn_access2()	{ return fn_access3(); }
	__forceinline tnType& fn_access3()	{ return fn_access4(); }
	__forceinline tnType& fn_access4()	{ return fn_access5(); }
	__forceinline tnType& fn_access5()	{ return fn_access6(); }
	__forceinline tnType& fn_access6()	{ return fn_access7(); }
	__forceinline tnType& fn_access7()	{ return fn_access8(); }
	__forceinline tnType& fn_access8()
	{
		tOptex::tGuard guard( &fAccess );
		return *fPointer;
	}
};

// Shows what is known of a hex: its owner, its position, the two defenses, the economy and the
// impedance. When the hex's empire is not the player's, tells the map server first.
// HYPOTHESIS: the record's words at +0x30 to +0x3c are floats here.
// FUNCTION: STARFLEETOP 0x005e843a
void tMetaClientMapPanel::fn_005e843a( tMetaMapNormalHex& hex )
{
	tOptex::tGuard guard( &field_dc );
	int empire = hex.vfunction0( fpMetaMapControl->fn_005e4351() );
	tMetaMapHex& own = *(fn_005e843a_pointer< tMetaMapHex >&) ( *(fn_005e843a_pointer< fn_0042a480_object >&) gObject_0092deb4->fn_004d16b2() ).FUN_0042ab08();
	own.fn_0053a414( 1 );
	bool changed = empire != ( *(fn_005e843a_pointer< fn_0042a480_object >&) gObject_0092deb4->fn_004d16b2() ).FUN_0042aa4b();
	if( changed )
		fn_005e8376( empire );

	std::string position;
	std::string empireDefense;
	std::string cartelDefense;
	std::string economy;
	std::string impedance;
	if( !g_00c38458 )
	{
		position = "Scan";
		empireDefense = "Empire Defense";
		cartelDefense = "Cartel Defense";
		economy = "Economy";
		impedance = "Impedence";
	}
	else
	{
		position = "Skandieren";
		empireDefense = "Verteidigung";
		economy = "Sparsamkeit";
		impedance = "Widerstand";
	}

	std::stringstream title;
	fn_00404e8a( fn_00404e8a( title, position ) << " ( " << hex.field_18.fn_0055f269() << " , " << hex.field_18.fn_005e8f21() << " ) : ", fn_00607d61()->dc_GetEmpireName( empire ) );
	std::stringstream defense;
	fn_00404e8a( fn_00404e8a( defense, empireDefense ) << " : " <<(float&) hex.field_30 * 100.0f << "  |  ", cartelDefense ) << " : " <<(float&) hex.field_34 * 100.0f;
	std::stringstream economyLine;
	fn_00404e8a( economyLine, economy ) << " : " <<(float&) hex.field_38 * 100.0f;
	std::stringstream impedanceLine;
	fn_00404e8a( impedanceLine, impedance ) << " : " <<(float&) hex.field_3c;

	fn_00607d61()->dc_QueueMessage( title.str(), 0x145514 );
	fn_00607d61()->dc_QueueMessage( defense.str(), 0x806000 );
	fn_00607d61()->dc_QueueMessage( economyLine.str(), 0x806000 );
	fn_00607d61()->dc_QueueMessage( impedanceLine.str(), 0x806000 );
}

// fn_005e89fd_layout is in unsorted/fn_005e89fd_layout.h; empty lines keep the line numbers.
#include "unsorted/fn_005e89fd_layout.h"









long __fastcall fn_005c7fb3( char* param_1 );
long __fastcall fn_005c7fb7( class tCurrentTime* param_1 );

#include "unsorted/fn_005e89fd_panel.h"
// The class is in unsorted/fn_005e89fd_panel.h; empty lines keep the line numbers.




// HYPOTHESIS: a tMetaClientMapPanel member returning the screen position of a hex; the lane may
// not edit the class header, so this is a free __fastcall function with a dummy edx argument.
// FUNCTION: STARFLEETOP 0x005e89fd
tPoint fn_005e89fd_panel::fn_005e89fd( const tHexPoint& position )
{
	tMetaClientMapPanel* panel = this;
	tOptex::tGuard guard( &panel->field_dc );
	tMetaClientMapQueue* queue = &panel->field_fc;
	fn_005e89fd_layout* layout = (fn_005e89fd_layout*) ( (char*) panel + 0x120 );
	// HYPOTHESIS: 0x0055f269 is tCurrentTime's accessor in the symbol table; the hex point and the
	// queue share the same one-line getter, so both are called through it.
	tCurrentTime* hex = (tCurrentTime*) &position;
	long left = queue->fn_005e8efe();
	long x = ( hex->fn_0055f269() - left ) * layout->fn_005e8efe() + fn_005c7fb7( (tCurrentTime*) layout ) + layout->fn_005e8f25();
	long y = ( position.fn_005e8f21() - ( (tCurrentTime*) queue )->fn_0055f269() ) * layout->fn_005e8efa() + layout->fn_005e8f02( position ) + layout->fn_005e8f29(); y += fn_005c7fb3( (char*) layout );
	return tPoint( (short) x, (short) y );
}

// HYPOTHESIS: the position moved inside the limits of the viewport's corner, the four shorts at
// +0x198. Each limit is applied by the usual macro, which reads the coordinate again.
// FUNCTION: STARFLEETOP 0x005e8acc
tHexPoint tMetaClientMapPanel::fn_005e8acc( const tHexPoint& position )
{
	tOptex::tGuard guard( &field_dc );
	const tRect* limits = (const tRect*) field_198;
	// HYPOTHESIS: 0x0055f269 is tCurrentTime's accessor in the symbol table; the hex point shares the getter.
	tCurrentTime* hex = (tCurrentTime*) &position;
	tHexPoint result(
		limits->left > ( limits->right < hex->fn_0055f269() ? limits->right : hex->fn_0055f269() )
			? limits->left : ( limits->right < hex->fn_0055f269() ? limits->right : hex->fn_0055f269() ),
		limits->top > ( limits->bottom < position.fn_005e8f21() ? limits->bottom : position.fn_005e8f21() )
			? limits->top : ( limits->bottom < position.fn_005e8f21() ? limits->bottom : position.fn_005e8f21() ) );
	return result;
}
#include "unsorted/fn_0042c4ac_map.h"
// HYPOTHESIS: the record is an object holding a tHexPoint at +0x18 and a flag at +0x44; its
// class is not recovered, so it is read through offsets.
// FUNCTION: STARFLEETOP 0x005e8be0
void __stdcall fn_005e8be0( std::map< std::pair< int, int >, bool >* known, char* record )
{
	long y = ( (tHexPoint*) ( record + 0x18 ) )->fn_005e8f21();
	// HYPOTHESIS: 0x0055f269 is tCurrentTime's accessor in the symbol table; the hex point shares the getter.
	long x = ( (tCurrentTime*) ( record + 0x18 ) )->fn_0055f269();
	std::map< std::pair< int, int >, bool >::iterator it = known->find( std::pair< int, int >( x, y ) );
	if( it != known->end() )
	{
		*(long*) ( record + 0x44 ) = 0;
	}
}

int fn_005e4a3c();
int fn_005e4a4d();
void __fastcall fn_005e8ee6( void* self, int unused, long value );
void __fastcall fn_005e8ef0( void* self, int unused, long value );
long __fastcall fn_005e8efa( void* self );
#include "unsorted/fn_004232aa_List.h"

// HYPOTHESIS: fits the viewport to the area: how many hexes it shows, the limits of its corner, and
// where the map starts on the screen, centred when the area is larger than the map or than the
// hexes shown.
// FUNCTION: STARFLEETOP 0x005e8c29
void tMetaClientMapPanel::fn_005e8c29( const tRect& area )
{
	tOptex::tGuard guard( &field_dc );
	int width = area.mWidth();
	int height = area.mHeight();
	tMetaClientMapQueueMember* layout = &field_fc.field_24;
	int cellWidth = (int) ( (fn_004232aa_List*) layout )->fn_00423402();
	int cellHeight = ::fn_005e8efa( layout );
	tMetaClientMapQueue* queue = &field_fc;
	tHexPoint corner( queue->fn_0058c2e1() );
	corner = fn_005e8acc( corner );

	int side = cellWidth >> 2;
	int fitColumns = (int) ( ( width - side ) / ( cellWidth * 0.75f ) );
	int columns = field_190 < fitColumns ? field_190 : fitColumns;
	int half = cellHeight >> 1;
	int fitRows = (int) ( (float) ( height - half ) / cellHeight );
	int rows = field_194 < fitRows ? field_194 : fitRows;
	( (tRect*) field_198 )->left = 0;
	( (tRect*) field_198 )->top = 0;
	( (tRect*) field_198 )->right = (short) ( field_190 - columns );
	( (tRect*) field_198 )->bottom = (short) ( field_194 - rows );

	// MATCH-ONLY: the original loads the object into ecx for these four calls and nothing into edx;
	// all four are claimed as free functions.
	union tOrigin
	{
		int (*plain)();
		int (tMetaClientMapQueue::*member)();
	};
	union tSetter
	{
		void (__fastcall *plain)( void*, int, long );
		void (tMetaClientMapQueueMember::*member)( long );
	};
	tOrigin left;
	tOrigin top;
	tSetter setLeft;
	tSetter setTop;
	left.plain = fn_005e4a3c;
	top.plain = fn_005e4a4d;
	setLeft.plain = fn_005e8ee6;
	setTop.plain = fn_005e8ef0;
	int x = ( queue->*left.member )();
	int y = ( queue->*top.member )();

	int mapWidth = side + (int) ( field_190 * cellWidth * 0.75f );
	int mapHeight = field_194 * cellHeight + half;
	int viewWidth = side + (int) ( columns * cellWidth * 0.75f );
	int viewHeight = rows * cellHeight + half;
	if( mapWidth < width )
		x += ( width - mapWidth ) >> 1;
	else if( mapWidth > width )
		x += ( width - viewWidth ) >> 1;
	if( mapHeight < height )
		y += ( height - mapHeight ) >> 1;
	else if( mapHeight > height )
		y += ( height - viewHeight ) >> 1;

	( layout->*setLeft.member )( x );
	( layout->*setTop.member )( y );
	queue->fn_005e4a01( ( (tCurrentTime*) &corner )->fn_0055f269(), corner.fn_005e8f21(), columns, rows, (long) &corner );
}

// HYPOTHESIS: the member is a table of seven longs (colours of a palette entry); the class header
// places only its first byte, so the fields are written through offsets.
// FUNCTION: STARFLEETOP 0x005e8e55
void tMetaClientMapQueueMember::fn_005e8e55( int arg )
{
	long* p = (long*) this;
	switch( arg )
	{
	case 0:
		p[ 0 ] = 0x88;
		p[ 1 ] = 0x72;
		p[ 2 ] = 0x66;
		p[ 3 ] = 0x39;
		p[ 4 ] = 0x11;
		p[ 5 ] = 0x44;
		p[ 6 ] = 0x39;
		break;
	case 1:
		p[ 0 ] = 0x68;
		p[ 1 ] = 0x58;
		p[ 2 ] = 0x4e;
		p[ 3 ] = 0x2c;
		p[ 4 ] = 0xd;
		p[ 5 ] = 0x34;
		p[ 6 ] = 0x2c;
		break;
	case 2:
		p[ 0 ] = 0x18;
		p[ 1 ] = 0x16;
		p[ 2 ] = 0x12;
		p[ 3 ] = 0xb;
		p[ 4 ] = 3;
		p[ 5 ] = 0xc;
		p[ 6 ] = 0xb;
	}
}

// HYPOTHESIS: a setter of the long at 0x1c in a class not yet declared; a free __fastcall
// function with a dummy edx argument until a header holds the class.
// FUNCTION: STARFLEETOP 0x005e8ee6
void __fastcall fn_005e8ee6( void* self, int unused, long value )
{
	*(long*)( (char*)self + 0x1c ) = value;
}

// HYPOTHESIS: a setter of the long at 0x20 in the same not yet declared class.
// FUNCTION: STARFLEETOP 0x005e8ef0
void __fastcall fn_005e8ef0( void* self, int unused, long value )
{
	*(long*)( (char*)self + 0x20 ) = value;
}

// HYPOTHESIS: a getter of the long at 4 in the same not yet declared class.
// FUNCTION: STARFLEETOP 0x005e8efa
long __fastcall fn_005e8efa( void* self )
{
	return *(long*)( (char*)self + 4 );
}

// FUNCTION: STARFLEETOP 0x005e8efe
int tMetaClientMapQueue::fn_005e8efe()
{
	return *(int*)( (char*)this + 8 );
}

// FUNCTION: STARFLEETOP 0x005e8f02
int fn_005e89fd_layout::fn_005e8f02( const tHexPoint& position )
{
	unsigned long flags = ( (tCurrentTime*) &position )->fn_0055f269();
	if( flags & 1 )
		return ( (tCurrentTime*) this )->fn_0055f269();
	return 0;
}

// FUNCTION: STARFLEETOP 0x005e8f21
long tHexPoint::fn_005e8f21() const
{
	return m_10;
}

// FUNCTION: STARFLEETOP 0x005e8f25
int fn_005e89fd_layout::fn_005e8f25()
{
	return *(int*)( (char*)this + 0x14 );
}

// FUNCTION: STARFLEETOP 0x005e8f29
int fn_005e89fd_layout::fn_005e8f29()
{
	return *(int*)( (char*)this + 0x20 );
}

// MATCH-ONLY: the map's tree insert (0x005e980b, unsorted/fn_005E9000.cpp) as a member of a class of
// its own: named as the tree's, VC6 would emit a second copy of it here.
struct fn_005e980b_owner
{
	std::map<int, tHexPoint>::_Imp::_Pairib fn_005e980b( const std::map<int, tHexPoint>::value_type& _V );
};

// HYPOTHESIS: the original is the out-of-line copy of operator[] of a std::map whose mapped
// type is tHexPoint; the key type (a 4-byte value) is not known.
// MATCH-ONLY: the explicit specialization carries the library template's body so the claim
// has a line of its own.
// FUNCTION: STARFLEETOP 0x005e8f2d
template<>
tHexPoint& std::map<int, tHexPoint>::operator[]( const int& _Kv )
{
	_Imp::_Pairib _Ans = ( (fn_005e980b_owner*)&_Tr )->fn_005e980b( value_type( _Kv, tHexPoint() ) );
	iterator _P = _Pairib( _Ans.first, _Ans.second ).first;
	return ( (*_P).second );
}

// MATCH-ONLY: the original's caller of 0x005e8f2d is not known; this use makes the unit emit
// the out-of-line copy it claims. Not a function of the original.
tHexPoint& fn_emit_005e8f2d( std::map<int, tHexPoint>& m, const int& key )
{
	tHexPoint& ( std::map<int, tHexPoint>::*f )( const int& ) = &std::map<int, tHexPoint>::operator[];
	return ( m.*f )( key );
}

#include "unsorted/fn_005e8f9a_tree.h"
// The tree is in unsorted/fn_005e8f9a_tree.h; empty lines keep the line numbers.


















// FUNCTION: STARFLEETOP 0x005e8f9a
void fn_005e8f9a_tree::fn_005e8f9a()
{
	char result[ 4 ];
	void** last = field_4;
	fn_005e8f9a_iter first = *(fn_005e8f9a_iter*) last;
	fn_005e9425( result, first, last );
	operator delete( field_4 );
	field_4 = 0;
	field_10 = 0;
	operator delete( field_8 );
	field_8 = 0;
}

#include "unsorted/fn_005e8fd2_vector.h"
// The class is in unsorted/fn_005e8fd2_vector.h; empty lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x005e8fd2
void* fn_005e8fd2_vector::fn_005e8fd2( unsigned int pos )
{
	if( first == 0 || (unsigned int)( ( last - first ) / 100 ) <= pos )
		fn_005e9627();
	return first + pos * 100;
}
