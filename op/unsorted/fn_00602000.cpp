#include "Switch/AsyncProcedure.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tMetaClientPlayerListPanel.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAddItem.h"
#include "Common/Thread/Optex.h"
#include "unsorted/g_00c3a138_Owner.h"
#include "Tiger/tvectormath.h"
#include "unsorted/fn_00602914_color.h"

// HYPOTHESIS: the owning class is unknown; a procedure like tCharacterInfoProcedure.
class fn_006020f9_object : public nSwitch::tAsyncProcedure
{
public:
	// HYPOTHESIS: the callback for a client character message.
	void fn_006020f9( const nDataStore::tBuffer* buffer );

protected:
	tMetaClientPlayerListPanel* field_44;
};

// FUNCTION: STARFLEETOP 0x006020f9
void fn_006020f9_object::fn_006020f9( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse response;
	input >> response;

	fn_00719050();

	field_44->fn_00603aac( response.fn_0058c2e1() );
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00602196
void fn_00602196()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x006021a7
tMatrix g_00c3a150;

unsigned int __fastcall fn_006078f5( const unsigned char* p );

// HYPOTHESIS: the player list's colours at 0x007b5e78, of which the initializer reads 29, and the
// values read from them, at 0x00c3a194; their names are not known.
extern const fn_00602914_color g_007b5e78[];

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00c3a194_VALUE { \
	fn_006078f5( &g_007b5e78[0].red ), \
	fn_006078f5( &g_007b5e78[1].red ), \
	fn_006078f5( &g_007b5e78[2].red ), \
	fn_006078f5( &g_007b5e78[3].red ), \
	fn_006078f5( &g_007b5e78[4].red ), \
	fn_006078f5( &g_007b5e78[5].red ), \
	fn_006078f5( &g_007b5e78[6].red ), \
	fn_006078f5( &g_007b5e78[7].red ), \
	fn_006078f5( &g_007b5e78[8].red ), \
	fn_006078f5( &g_007b5e78[9].red ), \
	fn_006078f5( &g_007b5e78[10].red ), \
	fn_006078f5( &g_007b5e78[11].red ), \
	fn_006078f5( &g_007b5e78[12].red ), \
	fn_006078f5( &g_007b5e78[13].red ), \
	fn_006078f5( &g_007b5e78[14].red ), \
	fn_006078f5( &g_007b5e78[15].red ), \
	fn_006078f5( &g_007b5e78[16].red ), \
	fn_006078f5( &g_007b5e78[17].red ), \
	fn_006078f5( &g_007b5e78[18].red ), \
	fn_006078f5( &g_007b5e78[19].red ), \
	fn_006078f5( &g_007b5e78[20].red ), \
	fn_006078f5( &g_007b5e78[21].red ), \
	fn_006078f5( &g_007b5e78[22].red ), \
	fn_006078f5( &g_007b5e78[23].red ), \
	fn_006078f5( &g_007b5e78[24].red ), \
	fn_006078f5( &g_007b5e78[25].red ), \
	fn_006078f5( &g_007b5e78[26].red ), \
	fn_006078f5( &g_007b5e78[27].red ), \
	fn_006078f5( &g_007b5e78[28].red ) }

typedef unsigned long ULONG;	// as <windows.h> has it; the manifest reads a one-word type only

// FUNCTION: STARFLEETOP 0x006021be
ULONG g_00c3a194[29] = g_00c3a194_VALUE;

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// MATCH-ONLY: the manifest reads a global's definition only without a parameter list.
#define DEFAULT_THREAD_USE fn_005d4c97()->DefaultThreadObjectUse()

// FUNCTION: STARFLEETOP 0x006023a9
// FUNCTION: STARFLEETOP 0x0060239d
// FUNCTION: STARFLEETOP 0x0060237c
tOptex g_00c3a138_Owner::g_00c3a138 = DEFAULT_THREAD_USE;

// FUNCTION: STARFLEETOP 0x006023c4
tMetaClientPlayerListPanel::tMetaClientPlayerListPanel()
	: field_13c( 0 ),
	field_140( 0 ),
	field_144( 0 ),
	field_148( 0 ),
	field_14c( 0 ),
	field_160( new std::vector< void* > ),
	field_178( new std::vector< void* > ),
	field_190( new std::vector< void* > )
{
}
