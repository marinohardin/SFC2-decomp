// Unit:      unsorted/tMapCtlrS_005B6F8A.cpp
// Functions: 0x005b6f8a to 0x005b6f8a, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/Servers/Map/MapCtlrS.h"
#include "Common/MemberCallback.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0054b3b5_Vec.h"
#include "unsorted/fn_005bbcab_owner.h"
#include "unsorted/fn_005c427c_Owner.h"
#include "unsorted/fn_005c55f8_owner.h"
#include "unsorted/fn_005c5618_owner.h"
#include "unsorted/fn_005c5638_owner.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tCampaignInfo.h"
#include "unsorted/tChatChannel.h"

tThreadState *fn_005d4c97();

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view and throw(), which Optex.h
// does not declare: the original sets no unwind state before calling the game's copy (0x004296c8).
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

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Defined in unsorted/fn_0053D691.cpp and unsorted/fn_0045275F.cpp.
template<> std::vector< nDatabase::tID >::~vector();
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::~vector();

// MATCH-ONLY: the destructor is called by the name 0x0054b3b5 is claimed under, as in
// unsorted/tMapCtlrS.cpp.
template<> inline std::vector< tMetaMapHex >::~vector()
{
	( (fn_0054b3b5_Vec*)this )->fn_0054b3b5();
}

// The two assign copies claimed in unsorted/fn_005BB000.cpp and unsorted/tTaskDetermineMissionList_005816BC.cpp.
// MATCH-ONLY: the instances are declared here with that one member and no body. With the library's
// template VC6 emits this unit's own copies of assign, insert and erase, even where a member
// specialization or an extern template is declared.
class fn_005bbd03_elem;

template<> class std::vector< fn_005bbd03_elem*, std::allocator< fn_005bbd03_elem* > >
{
public:
	void assign( size_t _N, fn_005bbd03_elem* const& _X );
};
// The other is in unsorted/fn_0058195b_vector.h; empty lines keep the line numbers.
#include "unsorted/fn_0058195b_vector.h"



typedef std::vector< fn_005bbd03_elem* > fn_005bbd03_vector;


extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005b6f7e
void fn_005b6f7e()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the five vectors hold 4-byte values, all set to -1; the casts name the assign copies
// and the settings' and the mask count's functions by the classes they are claimed on.
// HYPOTHESIS: every byte agrees; what differs is one name: the closure passed for m_650 is the
// folded body 0x0052132e, known under other vectors' names and not under std::vector<tHexPoint>'s.
// FUNCTION: STARFLEETOP 0x005b6f8a
tMapCtlrS::tMapCtlrS( void* param_1 ) :
	m_18( fn_005d4c97()->DefaultThreadObjectUse() ),
	m_2c( false ),
	m_a8( param_1 ),
	m_5d4( new std::vector< tChatChannel > ),
	m_5f4( (tObject_005391b0*)new tCampaignInfo ),
	m_60c( nSwitch::tSwitch::fn_00713b20() ),
	m_610( tAddressMgr::Instance()->GetCharacterRelayAddress() ),
	m_634( 0 ),
	m_638( 0 ),
	m_63c( 0 ),
	m_64c( true ),
	m_64d( true )
{
	m_5ec = (fn_005b72e8_object*)new tHeartbeatTimer;
	m_5f0 = (fn_005b72e8_object*)new tMemberCallback< tMapCtlrS, unsigned long >( this, fn_005bbb07 );

	( (fn_005bbd03_vector*)&m_58 )->assign( 0x19, (fn_005bbd03_elem*)-1 );
	( (fn_005bbd03_vector*)&m_68 )->assign( 0x19, (fn_005bbd03_elem*)-1 );
	( (fn_0058195b_vector*)&m_78 )->assign( ( (fn_005bbcab_owner*)this )->fn_005bb7d9( 0x4000001 ), (fn_0058195b_elem*)-1 );
	( (fn_0058195b_vector*)&m_88 )->assign( ( (fn_005bbcab_owner*)this )->fn_005bb7d9( 0x1001 ), (fn_0058195b_elem*)-1 );
	( (fn_0058195b_vector*)&m_98 )->assign( ( (fn_005bbcab_owner*)this )->fn_005bb7d9( 0x21 ), (fn_0058195b_elem*)-1 );

	( (fn_005c427c_Owner*)&m_d0 )->FUN_005c2394();
	m_640 = ( (fn_005c55f8_owner*)&m_d0 )->fn_005c55f8();
	m_644 = ( (fn_005c5618_owner*)&m_d0 )->fn_005c5618();
	m_648 = ( (fn_005c5638_owner*)&m_d0 )->fn_005c5638();
}
