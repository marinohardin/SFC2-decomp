// Unit:      unsorted/fn_005E0616.cpp
// Functions: 0x005e0616 to 0x005e081b (op/UNITS.tsv); original file unknown.

#include <string>

#include "unsorted/nAsyncClientMapProcedures__tReceiveMapData.h"
#include "Common/MemberCallback.h"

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

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005e0600
void fn_005e0600()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global std::string at 0x00c38c28; its name is not known.
// FUNCTION: STARFLEETOP 0x005e0655
// FUNCTION: STARFLEETOP 0x005e0649
// FUNCTION: STARFLEETOP 0x005e0616
std::string g_00c38c28 = "MetaViewPortHandlerNameC";

unsigned int __fastcall fn_006078f5( const unsigned char* p );

// HYPOTHESIS: 29 three-byte entries at 0x007b4e8c and the values read from them, at 0x00c38c38;
// their names are not known.
extern const unsigned char g_007b4e8c[29][3];

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00c38c38_VALUE { \
	fn_006078f5( g_007b4e8c[0] ), \
	fn_006078f5( g_007b4e8c[1] ), \
	fn_006078f5( g_007b4e8c[2] ), \
	fn_006078f5( g_007b4e8c[3] ), \
	fn_006078f5( g_007b4e8c[4] ), \
	fn_006078f5( g_007b4e8c[5] ), \
	fn_006078f5( g_007b4e8c[6] ), \
	fn_006078f5( g_007b4e8c[7] ), \
	fn_006078f5( g_007b4e8c[8] ), \
	fn_006078f5( g_007b4e8c[9] ), \
	fn_006078f5( g_007b4e8c[10] ), \
	fn_006078f5( g_007b4e8c[11] ), \
	fn_006078f5( g_007b4e8c[12] ), \
	fn_006078f5( g_007b4e8c[13] ), \
	fn_006078f5( g_007b4e8c[14] ), \
	fn_006078f5( g_007b4e8c[15] ), \
	fn_006078f5( g_007b4e8c[16] ), \
	fn_006078f5( g_007b4e8c[17] ), \
	fn_006078f5( g_007b4e8c[18] ), \
	fn_006078f5( g_007b4e8c[19] ), \
	fn_006078f5( g_007b4e8c[20] ), \
	fn_006078f5( g_007b4e8c[21] ), \
	fn_006078f5( g_007b4e8c[22] ), \
	fn_006078f5( g_007b4e8c[23] ), \
	fn_006078f5( g_007b4e8c[24] ), \
	fn_006078f5( g_007b4e8c[25] ), \
	fn_006078f5( g_007b4e8c[26] ), \
	fn_006078f5( g_007b4e8c[27] ), \
	fn_006078f5( g_007b4e8c[28] ) }

typedef unsigned int UINT;	// as <windows.h> has it; the manifest reads a one-word type only

// FUNCTION: STARFLEETOP 0x005e0667
UINT g_00c38c38[29] = g_00c38c38_VALUE;

// FUNCTION: STARFLEETOP 0x005e081b
nAsyncClientMapProcedures::tReceiveMapData::tReceiveMapData( void* param_1 ) :
	field_44( param_1 )
{
	fn_00718f10( 2, new tMemberCallback<tReceiveMapData,const nDataStore::tBuffer*>( this, fn_005e08aa ) );
	fn_00719050();
}
