// Unit:      unsorted/tMetaClientHelpListPanel.cpp
// Functions: 0x00605390 to 0x006057df, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientHelpListPanelCreator.h"
#include "Common/MemberCallback.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00602914_color.h"
#include "unsorted/fn_0060603f_object.h"
#include "unsorted/fn_00606068_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tHelpSettings.h"
#include "unsorted/tListBox_Base.h"
#include "unsorted/tLiveHelpTopic.h"

// The SDK's template bodies, which Common/MemberCallback.h leaves to the units that instantiate
// them.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
    if( fNeedToLeave )
    {
        fOptex->Leave();
    }
}

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/tMetaClientPlayerListPanel.cpp).
inline tOptex::~tOptex() throw()
{
    if( fUse != tThreadState::kIgnoreThreadObject ) {
        if( fUseCriticalSections && fpSharedInfo != NULL )
            ::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
        if( fEvent != NULL )
            ::CloseHandle( fEvent );
        if( fFileMapping == NULL ) {
            delete fpSharedInfo;
        } else {
            ::UnmapViewOfFile( fpSharedInfo );
            ::CloseHandle( fFileMapping );
        }
    }
}

struct fn_006060ba_owner;
void __fastcall fn_006060ba(fn_006060ba_owner* owner);

// MATCH-ONLY: the cast names the wrapper's Delete by the symbol it is claimed with.
template<> inline void tSingleAccessWrapper< fn_006060eb_object >::Delete()
{
    fn_006060ba( (fn_006060ba_owner*)this );
}

// FUNCTION: STARFLEETOP 0x00605390
// FUNCTION: STARFLEETOP 0x006053ac
tMetaClientHelpListPanel::~tMetaClientHelpListPanel()
{
    tOptex::tGuard guard( &field_b8 );

    delete field_140;
    field_140 = 0;
    field_144.Delete();
    delete field_15c;
}

// Inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is claimed in
// tClientCharacter.cpp.
// MATCH-ONLY: with the body in view the compiler sets no unwind state before the guard's release;
// the original's destructor above does set one, so the body follows it.
inline void tOptex::Leave()
{
    if( fUse != tThreadState::kIgnoreThreadObject ) {
        if( fUseCriticalSections ) {
            ::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
        } else if( --fpSharedInfo->fRecurseCount > 0 ) {
            ::InterlockedDecrement( &fpSharedInfo->fLockCount );
        } else {
            fpSharedInfo->fThreadId = 0;
            if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
                ::SetEvent( fEvent );
        }
    }
}

// FUNCTION: STARFLEETOP 0x00605466
void tMetaClientHelpListPanel::fn_slot4()
{
    tOptex::tGuard guard( &field_b8 );
    fn_0071b620( 2,new tMemberCallback<tMetaClientHelpListPanel,nSwitch::tAsyncProcedure**>( this, &tMetaClientHelpListPanel::fn_00605508 ) );
}

struct fn_0060810e_entry;

// HYPOTHESIS: a global optex guards the table answered below; the original's names are not known.
#include "unsorted/g_00c3a2a0_Owner.h"
extern fn_0060810e_entry g_0087b250;

// FUNCTION: STARFLEETOP 0x006054cd
fn_0060810e_entry* fn_006054cd()
{
    tOptex::tGuard guard( &g_00c3a2a0_Owner::g_00c3a2a0 );

    return &g_0087b250;
}

// HYPOTHESIS: the int answered under the same lock; its name is not known.
extern int g_0087b258;

// FUNCTION: STARFLEETOP 0x006054e8
int fn_006054e8()
{
    tOptex::tGuard guard( &g_00c3a2a0_Owner::g_00c3a2a0 );

    return g_0087b258;
}

#include "Source/MetaClient/MetaClientHelpList/AsyncClientHelpListProcedures/nAsyncClientHelpListProcedures__tGetEmpireInfo.h"

// FUNCTION: STARFLEETOP 0x00605508
void tMetaClientHelpListPanel::fn_00605508( nSwitch::tAsyncProcedure** result )
{
    tOptex::tGuard guard( &field_b8 );

    *result = new nAsyncClientHelpListProcedures::tGetEmpireInfo( this );
}

// The folded operator* (0x00604259) and Lock (0x0042c709), claimed in
// tMetaClientPlayerListPanel__tRemoveItem.cpp and fn_0042C000.cpp.
template<> int& tAccessPointer< int, int >::operator*();
template<> tSingleAccessWrapper< std::vector< int > >::iPtr tSingleAccessWrapper< std::vector< int > >::Lock();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
    reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// HYPOTHESIS: the library map's operator[], as 0x0060603f, expanded in the second loop below.
inline long& fn_00606068_at( fn_00606068_object& map, const int32u& key )
{
    fn_00479331_iterator it = map.fn_00606068( fn_00479331_value( *(const long*)&key, long() ) ).first;
    return ( *it ).second;
}

// MATCH-ONLY: the call of 0x0060603f, whose key the original converts before the pointer's
// operator* and passes after it.
inline int& fn_0060603f_at( fn_0060603f_object& map, const int32u& key )
{
    return *map.fn_0060603f( key );
}

// MATCH-ONLY: the two stores into the locked map. The original reads the topic after the lock and
// before the pointer's operator*, which these inline functions' locals give.
__forceinline void fn_0060556c_set( tAccessPointer< int, int >& pointer, int index, tHelpTopic* const& topic )
{
    tHelpTopic* item = topic;
    fn_0060603f_at( (fn_0060603f_object&)*pointer, index ) = (int)item;
}

__forceinline void fn_0060556c_insert( tAccessPointer< int, int >& pointer, int32u key, tHelpTopic* const& topic )
{
    tHelpTopic* item = topic;
    fn_00606068_at( (fn_00606068_object&)*pointer, key ) = (long)item;
}

// HYPOTHESIS: the 18 colours of the list box's text.
extern const fn_00602914_color g_007b5fe8[18];

int fn_00607906( int param_1, int param_2, int param_3 );

// MATCH-ONLY: 0x00607906 is claimed with int parameters; the bytes pushed here are not widened, so
// the original's prototype took bytes. The cast keeps the claimed name.
typedef int (*fn_00607906_bytes)( unsigned char, unsigned char, unsigned char );

// MATCH-ONLY: the casts name the folded Lock, operator* and map members by the symbols they are
// claimed with.
// HYPOTHESIS: not exact: in the first loop the original keeps the topic pointer in ebx and the
// zero and the colour pointer in edi; the rebuilt code has the two registers the other way round.
// The instructions are the same. Tried without effect: a second variable for the second loop, the
// colour by index or by a moving pointer, an iterator class, begin() and end(), a do loop.
// FUNCTION: STARFLEETOP 0x0060556c
void tMetaClientHelpListPanel::fn_slot18( void )
{
    typedef tSingleAccessWrapper< std::vector< int > > tWrapper;
    tOptex::tGuard guard( &field_b8 );

    field_13c = (tListBox_Base*)fn_004d3446( 0x1000d );
    field_13c->vfunction51();
    ( (c_00468677_source*)field_13c )->vfunction67( 1, 0 );

    fn_005717f7_vector topics;
    field_140->fn_00604efd( &topics );
    tHelpTopic** topic = (tHelpTopic**)topics.m_first;

    c_tListBox_Base_Colors colors = field_13c->vfunction63( -1 );
    for( int i = 0; i < 18; i++ )
    {
        const fn_00602914_color& color = g_007b5fe8[i];
        colors.field_00 = ( (fn_00607906_bytes)fn_00607906 )( color.red, color.green, color.blue );
        colors.field_04 = ( (fn_00607906_bytes)fn_00607906 )( 0, 0, 0 );
        colors.field_0C = ( (fn_00607906_bytes)fn_00607906 )( color.red, color.green, color.blue );
        colors.field_10 = 0;
        colors.field_11[0] = 1;
        field_13c->vfunction62( i, &colors );

        if( topic != (tHelpTopic**)topics.m_last )
        {
            if( ( *topic )->vfunction1() == 1 )
            {
                ( (tLiveHelpTopic*)*topic )->fn_00604ee5( field_15c );
            }
            fn_0060556c_set( (tAccessPointer< int, int >&)( (tWrapper&)field_144 ).Lock(), i, *topic );
            fn_00605900( ( *topic )->field_04, i, i );
            ++topic;
        }
    }

    field_140->fn_00604f0d( &topics );
    int32u key = 1000;
    for( topic = (tHelpTopic**)topics.m_first; topic != (tHelpTopic**)topics.m_last; ++topic )
    {
        fn_0060556c_insert( (tAccessPointer< int, int >&)( (tWrapper&)field_144 ).Lock(), key, *topic );
        fn_00605900( ( *topic )->field_04, -1, key );
        ++key;
    }
}

// FUNCTION: STARFLEETOP 0x00605794
void tMetaClientHelpListPanel::fn_slot19()
{
    tOptex::tGuard guard( &field_b8 );
    field_13c->vfunction51();
}

// HYPOTHESIS: the words are a window message, its sender and its arguments.
// FUNCTION: STARFLEETOP 0x006057df
void tMetaClientHelpListPanel::fn_slot14( long message, long sender, long param_3, long, long, long, long, long )
{
    tOptex::tGuard guard( &field_b8 );

    if( message == WM_LBUTTONUP && sender == reinterpret_cast<long>( field_13c ) )
    {
        fn_00605988( param_3 );
    }
}
