// Unit:      unsorted/tChatCtlrS_005C8EFD.cpp
// Functions: 0x005c8efd to 0x005c8efd, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00402fe2_sstream.h"
#include <string>
#include <string.h>

#include "Common/MemberCallback.h"
#include "unsorted/fn_0042cd23_Class.h"
#include "unsorted/fn_0042cfd9_Class.h"
#include "unsorted/fn_005c9767_owner.h"
#include "unsorted/fn_005fb14e_tree.h"
#include "unsorted/tChatCtlrS.h"

tThreadState *fn_005d4c97();
void fn_005ca563( int a1, int a2, int a3, int a4, int a5, fn_005ca342_owner* object );
// The empty functions the linker folded at 0x005d80e0; see fn_005c8efd_callbacks.
void fn_005d80e0( void * );
void fn_005d80e0( void*, void* );
void fn_005d80e0( void*, void*, void* );
void fn_005d80e0( void*, void*, void*, void* );
void fn_005d80e0( void*, void*, void*, void*, void* );
void fn_005d80e0( void*, void*, void*, void*, void*, void* );
void fn_005d80e0( void*, void*, void*, void*, void*, void*, void* );
void fn_005d80e0( void*, void*, void*, void*, void*, void*, void*, void* );

// Defined in unsorted/tVerification.cpp (0x0055fd14), unsorted/fn_0053F000.cpp (0x0053f34e) and
// unsorted/fn_0042D000.cpp (0x0042d292).
template<> void fn_0055dd78_tree::_Init();
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;

// MATCH-ONLY: opens the tree's protected _Init, the one body the exe keeps for the two maps below.
struct fn_005c8efd_tree : fn_0055dd78_tree
{
	void fn_init() { _Init(); }
};

template<> inline void fn_0055dca2_tree::_Init()
{
	( (fn_005c8efd_tree*)this )->fn_init();
}

// MATCH-ONLY: the library map's default constructor, for the reduced declaration of the tree: an
// allocator and a comparison byte, the multi flag at +0xc, then the tree's set-up.
struct fn_005c8efd_less {};

inline void fn_005c8efd_construct( fn_005ca79e_tree* tree, const fn_005c8efd_less& pred, const std::allocator<int>& al )
{
	*(std::allocator<int>*)&tree->m_00[0] = al;
	*(fn_005c8efd_less*)&tree->m_00[1] = pred;
	tree->m_0c[0] = false;
	( (fn_005c8efd_tree*)tree )->fn_init();
}

inline fn_005ca79e_tree::fn_005ca79e_tree()
{
	fn_005c8efd_construct( this, fn_005c8efd_less(), std::allocator<int>() );
}

template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

typedef tMemberCallback<tChatCtlrS, int32u> fn_005c8efd_callback;

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005c8ef1
void fn_005c8ef1()
{
	atexit( fn_004bd431 );
}

// The class by the vftable it stores (0x007b4548, RTTI).
// FUNCTION: STARFLEETOP 0x005c8efd
tChatCtlrS::tChatCtlrS()
	: m_134( new std::vector<tChatChannel> ),
	m_14c( fn_005d4c97()->DefaultThreadObjectUse() ),
	m_160( 0 ),
	m_164( new tHeartbeatTimer ),
	m_16c( new tHeartbeatTimer )
{
	fn_005c991d();

	// HYPOTHESIS: the object 0x0042d079 is called on is the one 0x0042cd23 builds.
	fn_0042cd23_Class campaign;
	m_02c = ( (fn_0042cfd9_Class*)&campaign )->fn_0042d079();

	std::stringstream ss;
	ss << fn_005ca1ab( m_02c );
	m_03c = ss.str();

	memset( &m_04c, 0, sizeof( m_04c ) );
	m_04c.m_00 = fn_005ca563;
	m_04c.m_18 = fn_005d80e0;
	m_04c.m_04 = fn_005d80e0;
	m_04c.m_14 = fn_005d80e0;
	m_04c.m_0c = fn_005d80e0;
	m_04c.m_08 = fn_005d80e0;
	m_04c.m_20 = fn_005d80e0;
	m_04c.m_1c = fn_005d80e0;
	m_04c.m_10 = fn_005d80e0;
	m_04c.m_2c = this;

	// MATCH-ONLY: the cast names the first member function by the class it is claimed on.
	m_168 = new fn_005c8efd_callback( this, (void (tChatCtlrS::*)( int32u ))&fn_005c9767_owner::fn_005ca22f );
	m_170 = new fn_005c8efd_callback( this, &tChatCtlrS::fn_005ca294 );
}
