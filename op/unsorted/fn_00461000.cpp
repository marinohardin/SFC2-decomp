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

// Names from RTTI (the vftable at 0x0079e91c). Only a reference to tServerInfo is needed here.
class tServerListAquisition
{
public:
	class tServerInfo;
};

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
// specialization so that its annotations name the one instance. Its body (storing the base
// vtable) is the same as ~tCallback's, which the analysis names at 0x00461312.
// FUNCTION: STARFLEETOP 0x00461450
// FUNCTION: STARFLEETOP 0x00461312
template<>
tMemberCallback< tState_Namespace_CampaignSelector::tState_CampaignSelector, const tServerListAquisition::tServerInfo& >::~tMemberCallback()
{}

// MATCH-ONLY: serves 0x00461450, which VC6 emits with the class's vftable.
template class tMemberCallback< tState_Namespace_CampaignSelector::tState_CampaignSelector, const tServerListAquisition::tServerInfo& >;

template tMemberCallback< tState_Namespace_CampaignSelector::tState_CampaignSelector, const tServerListAquisition::tServerInfo& > CreateCallback( tState_Namespace_CampaignSelector::tState_CampaignSelector* object, void (tState_Namespace_CampaignSelector::tState_CampaignSelector::*func)( const tServerListAquisition::tServerInfo& result ) );
