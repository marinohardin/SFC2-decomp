// Unit:      unsorted/fn_0047E000.cpp
// Functions: 0x0047e08b to 0x0047e227, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Callback.h"
#include "unsorted/tServerManager.h"
#include "unsorted/tCampaignInfo.h"
#include "Common/MemberCallback.h"
#include "unsorted/tState_SingleCampaignScreen.h"
#include <new>

// MATCH-ONLY: never called; a use of the string destructor ahead of the two bodies below, so that
// the compiler has seen _Tidy when it compiles them and sets no unwind state before the call.
void fn_0047e08b_use()
{
	std::string name;
}

// The template's bodies, which the explicit instantiation below emits for this callback.
// FUNCTION: STARFLEETOP 0x0047e08b
template< typename tnMemberClass, typename tnResult >
void tMemberCallback<tnMemberClass,tnResult>::Callback( tnResult result )
{
	(fpMemberClass->*fpMemberFunction)( result );
}

// FUNCTION: STARFLEETOP 0x0047e0cd
template< typename tnMemberClass, typename tnResult >
void tMemberCallback<tnMemberClass,tnResult>::operator()( tnResult result )
{
	(fpMemberClass->*fpMemberFunction)( result );
}

// HYPOTHESIS: the library's _Construct for a tCampaignInfo element.
namespace std {
// FUNCTION: STARFLEETOP 0x0047e10f
template<> inline void _Construct( tCampaignInfo* _P, const tCampaignInfo& _V )
{
	new ((void*)_P) tCampaignInfo( _V );
} }

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void (*fn_0047e10f_use)( tCampaignInfo*, const tCampaignInfo& ) = &std::_Construct;

// The SDK's template body, which Common/Callback.h leaves to the units that instantiate it.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

// HYPOTHESIS: as in unsorted/fn_005EA000.cpp, this destructor with ~tCallback inlined is
// 0x0047e158, which the deleting destructor calls.
// FUNCTION: STARFLEETOP 0x0047e13c
// FUNCTION: STARFLEETOP 0x0047e158
template<>
inline tMemberCallback<tState_Namespace_SingleCampaignScreen::tState_SingleCampaignScreen,tServerManager::tServerInitInfo>::~tMemberCallback()
{}

// HYPOTHESIS: the original unit built this callback; an explicit instantiation emits it.
template class tMemberCallback<tState_Namespace_SingleCampaignScreen::tState_SingleCampaignScreen,tServerManager::tServerInitInfo>;

// The deleting destructor of tCallback<tServerManager::tServerInitInfo>.
// ~tCallback is expanded in it, so no source line leads to it.
// FUNCTION: STARFLEETOP 0x0047e15f ??_G?$tCallback@VtServerInitInfo@tServerManager@@@@UAEPAXI@Z

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCallback< tServerManager::tServerInitInfo >;

// The implicit copy constructor, which the two calls above emit out of line.
// FUNCTION: STARFLEETOP 0x0047e17c ??0tServerInitInfo@tServerManager@@QAE@ABV01@@Z

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0047e203
void fn_0047e203()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0047e20f
void fn_0047e20f()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0047e21b
void fn_0047e21b()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0047e227
void fn_0047e227()
{
	atexit(fn_004bd431);
}

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global matrix at 0x00914248, built as the identity; its name is not known.
// FUNCTION: STARFLEETOP 0x0047e238
tMatrix g_00914248;