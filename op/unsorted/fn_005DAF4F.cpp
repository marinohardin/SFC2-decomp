// Unit:      unsorted/fn_005DAF4F.cpp
// Functions: 0x005daf4f to 0x005daf4f, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/fn_005db2da_owner.h"
#include "unsorted/tServerListAquisition.h"

class fn_005db409_owner;

void fn_005db4f2( int a1, int a2, fn_005db409_owner* a3, int a4, int a5 );
void fn_005db50b( int a1, int a2, fn_005db409_owner* a3, int a4, int a5 );

// HYPOTHESIS: makes the objects kept at +0x00 and +0x04; the types follow this one caller.
void* fn_006cb410( const char*, const char*, const char*, int, void (*callback)( int, int, fn_005db409_owner*, int, int ), int, void* context );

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

#include <stdlib.h>

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005daf43
void fn_005daf43()
{
	atexit( fn_004bd431 );
}

// The cast names 0x005db4c7 by its claim, which is written on a view of this class.
// FUNCTION: STARFLEETOP 0x005daf4f
tServerListAquisition::tServerListAquisition() :
	m_1c( false ),
	m_1d( false ),
	m_54( new tHeartbeatTimer ),
	m_5c( 0 )
{
	fn_005db300();

	m_58 = new tMemberCallback<tServerListAquisition,unsigned long>( this,
		(void (tServerListAquisition::*)( unsigned long ))&fn_005db2da_owner::fn_005db4c7 );

	{
		char key[6];
		key[0] = 'G';
		key[1] = 'j';
		key[2] = '2';
		key[3] = 'k';
		key[4] = '7';
		key[5] = 'A';

		m_00 = fn_006cb410( m_30.c_str(), m_30.c_str(), key, 10, fn_005db50b, 1, this );
		m_04 = fn_006cb410( m_30.c_str(), m_30.c_str(), key, 10, fn_005db4f2, 1, this );
	}

	m_54->StartTimer( 5, 5, m_58, 0 );
}
