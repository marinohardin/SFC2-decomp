// Unit:      unsorted/fn_00461000.cpp
// Functions: 0x00461164 to 0x004614b5, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/fn_005C8700.cpp).
// HYPOTHESIS: it belongs in Common/Thread/Optex.h, shared by the units, once they can move.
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

// MATCH-ONLY: the cast below names the folded Done (0x005f4352) by its one symbol, declared in
// unsorted/tAccessPointer_0060422e.h; empty lines keep the line numbers.
#include "unsorted/tAccessPointer_0060422e.h"





#include <ostream>
#include "unsorted/fn_00404ece_Streambuf.h"

// Defined in unsorted/fn_0041A000.cpp (0x0041a630, 0x0041a652).
template<> inline std::basic_ostream<char, std::char_traits<char> >::sentry::~sentry();
template<> inline bool std::basic_ostream<char, std::char_traits<char> >::opfx();

namespace std
{
// HYPOTHESIS: the library's operator<<(ostream&, const char*), as its header writes it. Not exact:
// the analysis splits off the tail after the catch block (0x00461283), so the rebuilt tail scores as
// extra. MATCH-ONLY: written as a specialization; sputc is called by the name 0x00404ece is claimed
// under.
// FUNCTION: STARFLEETOP 0x00461164
template<> inline basic_ostream<char, char_traits<char> >& __cdecl operator<<( basic_ostream<char, char_traits<char> >& _O, const char* _X )
{
	ios_base::iostate _St = ios_base::goodbit;
	size_t _N = char_traits<char>::length( _X );
	size_t _M = _O.width() <= 0 || (size_t)_O.width() <= _N ? 0 : _O.width() - _N;
	const basic_ostream<char, char_traits<char> >::sentry _Ok( _O );
	if ( !_Ok )
		_St |= ios_base::badbit;
	else
		{_TRY_IO_BEGIN
		if ( ( _O.flags() & ios_base::adjustfield ) != ios_base::left )
			for ( ; 0 < _M; --_M )
				if ( ((fn_00404ece_Streambuf *)_O.rdbuf())->fn_00404ece( _O.fill() ) == EOF )
					{_St |= ios_base::badbit;
					break;}
		if ( _St == ios_base::goodbit && _O.rdbuf()->sputn( _X, _N ) != (streamsize)_N )
			_St |= ios_base::badbit;
		if ( _St == ios_base::goodbit )
			for ( ; 0 < _M; --_M )
				if ( ((fn_00404ece_Streambuf *)_O.rdbuf())->fn_00404ece( _O.fill() ) == EOF )
					{_St |= ios_base::badbit;
					break;}
		_O.width( 0 );
		_CATCH_IO_( _O )}
	_O.setstate( _St );
	return _O;
}
}
// MATCH-ONLY: never called; makes this unit emit the operator above.
#pragma inline_depth( 0 )
void fn_00461164_use( std::ostream& stream, const char* text ) { stream << text; }
#pragma inline_depth()

// HYPOTHESIS: an out-of-line copy of the SDK's tAccessPointer destructor, by its body (Done at
// 0x005f4352, then the tOptex at +0); the instantiation is not identified.
class tAccessPointer_004612c8
{
public:
	tOptex	field_00;
	~tAccessPointer_004612c8();
};

// FUNCTION: STARFLEETOP 0x004612c8
tAccessPointer_004612c8::~tAccessPointer_004612c8()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

#include "Common/Callback.h"

// Only a reference to tServerInfo is needed here; empty lines keep the line numbers.
#include "unsorted/tServerListAquisition.h"





#include "Common/MemberCallback.h"

// MATCH-ONLY: single inheritance gives the four-byte member pointer the original copies.
namespace tState_Namespace_CampaignSelector { class __single_inheritance tState_CampaignSelector; }

// HYPOTHESIS: the SDK's CreateCallback helper with the constructor inlined, as at 0x0057aab3
// (unsorted/fn_0057A000.cpp); the object comes back through a hidden return pointer.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x004612f3
template< typename tParam, typename tClass >
tMemberCallback< tClass, tParam > CreateCallback( tClass* object, void (tClass::*func)( tParam result ) )
{
	return 	tMemberCallback< tClass, tParam >( object, func );
}

// MATCH-ONLY: the append the operator calls, written as the unit that claims it (0x00406003) does.
#include "unsorted/fn_00406003_append.h"

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized with throw(): the original keeps no
// unwind state for the temporary's destruction in the operator below.
template<> inline void std::string::_Tidy( bool _Built ) throw()
{
	if (!_Built || _Ptr == 0)
		;
	else if (_Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN)
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// The library's operator+ of two strings.
// MATCH-ONLY: written as an inline specialization so that the claim has a definition in this unit
// and the copies other units compile from the header still link beside it.
namespace std
{
// FUNCTION: STARFLEETOP 0x00461358
template<> inline string __cdecl operator+( const string& _L, const string& _R )
{
	// MATCH-ONLY: the exe passes the literal -1 where this library header's default is npos.
	return string( _L ).append( _R, 0, (size_t)-1 );
}
}

// MATCH-ONLY: a reference, so that VC6 emits the function above.
std::string (__cdecl *g_fn_00461358)( const std::string&, const std::string& ) = &std::operator+;

#include <new>
#include "unsorted/fn_0045e63a_record.h"

// The library's copy_backward (<xutility>) for the campaign record.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x004613da
template<> fn_0045e63a_record* copy_backward( fn_0045e63a_record* _F, fn_0045e63a_record* _L, fn_0045e63a_record* _X )
{
	while (_F != _L)
		*--_X = *--_L;
	return (_X);
}
}

// HYPOTHESIS: the library's _Construct for the campaign record, whose implicit copy constructor
// is the body at 0x004614d3.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x00461406
template<> void _Construct( fn_0045e63a_record* _P, const fn_0045e63a_record& _V )
{
	new ((void*)_P) fn_0045e63a_record(_V);
}
}

// The SDK's template body, which Common/Callback.h leaves to the units that instantiate it.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

// The deleting destructor of tCallback<const tServerListAquisition::tServerInfo&>.
// ~tCallback is expanded in it, so no source line leads to it.
// FUNCTION: STARFLEETOP 0x00461433 ??_G?$tCallback@ABVtServerInfo@tServerListAquisition@@@@UAEPAXI@Z

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCallback< const tServerListAquisition::tServerInfo& >;

// MATCH-ONLY: the SDK's template destructor, written out as this instance's explicit
// specialization so that its annotations name the one instance; inline, as other units expand it. Its body (storing the base
// vtable) is the same as ~tCallback's, which the analysis names at 0x00461312.
// FUNCTION: STARFLEETOP 0x00461450
// FUNCTION: STARFLEETOP 0x00461312
template<> inline
tMemberCallback< tState_Namespace_CampaignSelector::tState_CampaignSelector, const tServerListAquisition::tServerInfo& >::~tMemberCallback()
{}

// MATCH-ONLY: serves 0x00461450, which VC6 emits with the class's vftable.
template<> void tMemberCallback< tState_Namespace_CampaignSelector::tState_CampaignSelector, const tServerListAquisition::tServerInfo& >::Callback( const tServerListAquisition::tServerInfo& result );	// 0x00561e8d
template class tMemberCallback< tState_Namespace_CampaignSelector::tState_CampaignSelector, const tServerListAquisition::tServerInfo& >;

// The campaign record's implicit copy assignment, which the copy_backward above calls.
// FUNCTION: STARFLEETOP 0x0046146c ??4fn_0045e63a_record@@QAEAAV0@ABV0@@Z

template tMemberCallback< tState_Namespace_CampaignSelector::tState_CampaignSelector, const tServerListAquisition::tServerInfo& > CreateCallback( tState_Namespace_CampaignSelector::tState_CampaignSelector* object, void (tState_Namespace_CampaignSelector::tState_CampaignSelector::*func)( const tServerListAquisition::tServerInfo& result ) );

#include <utility>
#include "unsorted/fn_00461875_Iterator.h"
#include "unsorted/fn_00461875_Element.h"

fn_00461875_Iterator fn_00461875(fn_00461875_Element* _F, fn_00461875_Element* _L, fn_00461875_Iterator _O);

// HYPOTHESIS: as 0x0057aad9, a free function that hands a range's two iterators and a copy of the
// callback to the loop at 0x00461875. The range type is not identified; a pair of the element
// pointers stands in for it.
// MATCH-ONLY: the loop is declared on a stand-in iterator, so it is called through a cast that
// passes the callback by value.
// FUNCTION: STARFLEETOP 0x00461319
void fn_00461319( const std::pair< fn_00461875_Element*, fn_00461875_Element* >& range, const tMemberCallback< tState_Namespace_CampaignSelector::tState_CampaignSelector, const tServerListAquisition::tServerInfo& >& function )
{
	typedef tMemberCallback< tState_Namespace_CampaignSelector::tState_CampaignSelector, const tServerListAquisition::tServerInfo& > tFunction;
	((fn_00461875_Iterator (*)( fn_00461875_Element*, fn_00461875_Element*, tFunction ))&fn_00461875)( range.first, range.second, function );
}

// HYPOTHESIS: the record's implicit copy constructor, which _Construct (0x00461406) above makes
// this unit emit. The symbol table names it after the tDateAndTime member it expands.
// FUNCTION: STARFLEETOP 0x004614d3 ??0fn_0045e63a_record@@QAE@ABV0@@Z
