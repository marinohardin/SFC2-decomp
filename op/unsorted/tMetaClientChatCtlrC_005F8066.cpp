// Unit:      unsorted/tMetaClientChatCtlrC_005F8066.cpp
// Functions: 0x005f8066 to 0x005f8066, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <string.h>
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

#include "Common/MemberCallback.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/fn_0042511e_tree.h"
#include "unsorted/fn_005fa6f0_owner.h"
#include "unsorted/fn_005fb14e_tree.h"
#include "unsorted/fn_005fb1e5_erase.h"
#include "unsorted/tMetaClientChatCtlrC.h"

tThreadState *fn_005d4c97();
std::string __cdecl fn_005c8caf( const std::string & a1, const std::string & a2 );

// The chat library's callbacks, defined in unsorted/fn_005FA000.cpp.
void fn_005faed1(int a1, int a2, int a3, int a4, int a5, fn_005faabe_owner * a6);
void fn_005faeed(int a1, int a2, int a3, int a4);
void fn_005faf03(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
void fn_005faf22(std::stringstream * a1, bool a2, tBattles * a3);
void fn_005faf34(int a1, int a2, int a3, int a4, tEntityControlShip * a5);
// The functions the linker folded with two of them; see fn_005f8066_callbacks.
void fn_005faeed( long, int, int, int );
void fn_005faf34( long, int, int, int, tEntityControlShip* );
void fn_005faf34( long, long, int, int, tEntityControlShip* );
void fn_005faf34( long, long, long, int, tEntityControlShip* );

// Defined in unsorted/tVerification.cpp (0x0055fd14).
template<> void fn_0055dd78_tree::_Init();

// MATCH-ONLY: opens the tree's protected _Init, the one body the exe keeps for the two maps with a
// string below.
struct fn_005f8066_tree : fn_0055dd78_tree
{
	void fn_init() { _Init(); }
};

template<> inline void std::map<std::string, int>::_Imp::_Init()
{
	( (fn_005f8066_tree*)this )->fn_init();
}

template<> inline void std::map<int, std::vector<std::string> >::_Imp::_Init()
{
	( (fn_005f8066_tree*)this )->fn_init();
}

// MATCH-ONLY: the set-up of the map of two ints is claimed as fn_0042511e_tree's (0x0042511e).
template<> inline void std::map<int, int>::_Imp::_Init()
{
	( (fn_0042511e_tree*)this )->fn_0042511e();
}

// The tree destructors claimed in unsorted/fn_005FA000.cpp (0x005fafd2) and
// unsorted/fn_005FB000.cpp (0x005fb033, 0x005fb0e4).
template<> std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int>::_Kfn, std::less<std::string>, std::allocator<int> >::~_Tree();
template<> std::_Tree<int, std::pair<const int, int>, std::map<int, int>::_Kfn, std::less<int>, std::allocator<int> >::~_Tree();
template<> std::_Tree<int, std::pair<const int, std::vector<std::string> >, std::map<int, std::vector<std::string> >::_Kfn, std::less<int>, std::allocator<std::vector<std::string> > >::~_Tree();
// MATCH-ONLY: keeps this unit from emitting the trees' other members; unsorted/fn_005FB000.cpp holds them.
extern template class std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int>::_Kfn, std::less<std::string>, std::allocator<int> >;
extern template class std::_Tree<int, std::pair<const int, int>, std::map<int, int>::_Kfn, std::less<int>, std::allocator<int> >;
extern template class std::_Tree<int, std::pair<const int, std::vector<std::string> >, std::map<int, std::vector<std::string> >::_Kfn, std::less<int>, std::allocator<std::vector<std::string> > >;

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

typedef tMemberCallback<tMetaClientChatCtlrC, int32u> fn_005f8066_callback;

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005f8043
void fn_005f8043()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x005f8054
tMatrix g_00c399c8;

// The class by the vftable it stores (0x007b5884, RTTI).
// FUNCTION: STARFLEETOP 0x005f8066
tMetaClientChatCtlrC::tMetaClientChatCtlrC( tMetaClientChatPanel* panel, const std::string& name )
	: field_4( panel ),
	field_88( 0 ),
	field_ec( fn_005c8caf( name, std::string( " " ) ) ),
	field_fc( false ),
	field_16c( fn_005d4c97()->DefaultThreadObjectUse() ),
	field_180( (fn_005f8375_member*)new tHeartbeatTimer ),
	field_188( (fn_005f8375_member*)new tHeartbeatTimer )
{
	fn_005f8558();
	fn_005f8c0b();
	fn_005f8b14();

	memset( &field_8c, 0, sizeof( field_8c ) );
	field_8c.m_00 = fn_005faed1;
	field_8c.m_18 = fn_005faeed;
	field_8c.m_04 = fn_005faf34;
	field_8c.m_14 = fn_005faeed;
	field_8c.m_0c = fn_005faf03;
	field_8c.m_08 = fn_005faf34;
	field_8c.m_20 = fn_005faf22;
	field_8c.m_1c = fn_005faf34;
	field_8c.m_10 = fn_005faf34;
	field_8c.m_2c = this;

	// MATCH-ONLY: the cast names the first member function by the class it is claimed on.
	field_184 = (fn_005f8375_member*)new fn_005f8066_callback( this, (void (tMetaClientChatCtlrC::*)( int32u ))&fn_005fa6f0_owner::fn_005fa6f0 );
	field_18c = (fn_005f8375_member*)new fn_005f8066_callback( this, &tMetaClientChatCtlrC::fn_005fa719 );
}
