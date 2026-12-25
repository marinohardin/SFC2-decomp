// Unit:      unsorted/tMetaClientHelpListPanel.cpp
// Functions: 0x00605390 to 0x006057df, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientHelpListPanelCreator.h"

// The SDK's template bodies, which Common/MemberCallback.h leaves to the units that instantiate
// them.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is claimed in
// tClientCharacter.cpp.
// MATCH-ONLY: the original sets no unwind state before the guard's release; the SDK declares no
// throw().
inline void tOptex::Leave() throw()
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

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
    if( fNeedToLeave )
    {
        fOptex->Leave();
    }
}

// The original also calls 0x006060ba on the member at +0x144 under the lock and destroys the
// members at +0xd8 and +0x144; those classes cannot be declared here yet (see the class).
// FUNCTION: STARFLEETOP 0x00605390
// FUNCTION: STARFLEETOP 0x006053ac
tMetaClientHelpListPanel::~tMetaClientHelpListPanel()
{
    tOptex::tGuard guard( &field_b8 );

    delete field_140;
    field_140 = 0;

    if( field_15c )
    {
        delete field_15c;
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
extern tOptex g_00c3a2a0;
extern fn_0060810e_entry g_0087b250;

// FUNCTION: STARFLEETOP 0x006054cd
fn_0060810e_entry* fn_006054cd()
{
    tOptex::tGuard guard( &g_00c3a2a0 );

    return &g_0087b250;
}

// HYPOTHESIS: the int answered under the same lock; its name is not known.
extern int g_0087b258;

// FUNCTION: STARFLEETOP 0x006054e8
int fn_006054e8()
{
    tOptex::tGuard guard( &g_00c3a2a0 );

    return g_0087b258;
}

#include "Source/MetaClient/MetaClientHelpList/AsyncClientHelpListProcedures/nAsyncClientHelpListProcedures__tGetEmpireInfo.h"

// FUNCTION: STARFLEETOP 0x00605508
void tMetaClientHelpListPanel::fn_00605508( nSwitch::tAsyncProcedure** result )
{
    tOptex::tGuard guard( &field_b8 );

    *result = new nAsyncClientHelpListProcedures::tGetEmpireInfo( this );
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
