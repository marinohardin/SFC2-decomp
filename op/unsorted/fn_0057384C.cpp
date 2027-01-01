//	fn_0057384C.cpp: functions of 0x0057384c to 0x00573c31 with no unit or class evidence.
// Evidence:  marker (original file unknown)
#include "unsorted/fn_005717f7_vector.h"
#define DATASTORE_FOLDED_BUFFER_VECTOR
#define DATASTORE_BUFFER_VECTOR std::vector<byte>
#define DATASTORE_OUT_OF_LINE_BUFFER_READ
#include "Common/DataStore/DataStoreBuffer.h"
#include "Source/entity/entity_physical.h"
#include <string>
#include "unsorted/fn_00573a8a_Object.h"
#include "unsorted/c_005cf073_Object.h"
#include "unsorted/tDynamicMemoryFreeListViaHandles.h"
#line 14
#undef DATASTORE_OUT_OF_LINE_BUFFER_READ
#undef DATASTORE_BUFFER_VECTOR
#undef DATASTORE_FOLDED_BUFFER_VECTOR
#include <stdio.h>
#include "unsorted/fn_00402fe2_sstream.h"
#include "unsorted/nAsyncDatabaseProcedure__tGetCampaignInfo.h"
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

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00573836 _$E17
fn_004bd431_Object g_00573836_object;

// HYPOTHESIS: an auto_ptr at 0x00c38740 whose destructor is guarded, so it is a static data
// member; its class and name are not known.
class g_00c38740_Owner
{
public:
	static c_auto_ptr<c_005cf073_Object> g_00c38740;
};

// FUNCTION: STARFLEETOP 0x00573867
// FUNCTION: STARFLEETOP 0x0057385b
// FUNCTION: STARFLEETOP 0x0057384c
c_auto_ptr<c_005cf073_Object> g_00c38740_Owner::g_00c38740;

// HYPOTHESIS: the one instance is held as the one-byte class of unsorted/c_005cf073_Object.h,
// as at 0x004bdc4d and 0x005b6e73.
// FUNCTION: STARFLEETOP 0x00573882
fn_00573a8a_Object *fn_00573882()
{
	if ( g_00c38740_Owner::g_00c38740.get() == 0 )
		g_00c38740_Owner::g_00c38740 = c_auto_ptr<c_005cf073_Object>( new c_005cf073_Object );
	return (fn_00573a8a_Object*)g_00c38740_Owner::g_00c38740.get();
}

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)
std::string __stdcall fn_00573b22( const unsigned char* param_1, int param_2 );

// HYPOTHESIS: writes the size and the bytes as a quoted hexadecimal text; the flag says that no
// value follows.
// MATCH-ONLY: the flag is read as one byte, so it was probably a bool; 0x00573978 is claimed with
// an int and hands it over unconverted.
// FUNCTION: STARFLEETOP 0x005738ec
void fn_00573a8a_Object::fn_005738ec( std::stringstream* param_1, const byte* param_2, int param_3, int param_4 )
{
	fn_00404e8a( *param_1 << param_3 << ", '", fn_00573b22( param_2, param_3 ) ) << "'";
	if( !(bool&)param_4 )
		*param_1 << ", ";
}

// HYPOTHESIS: passes the buffer's bytes and size on to 0x005738ec.
// FUNCTION: STARFLEETOP 0x00573978
void fn_00573a8a_Object::fn_00573978( std::stringstream* param_1, const nDataStore::tBuffer* param_2, int param_3 )
{
	// MATCH-ONLY: the header has no accessor of the bytes; the vector's first pointer is at +0xc.
	fn_005738ec(param_1, *(const byte* const*)((const char*)param_2 + 0xc), param_2->Size(), param_3);
}

// HYPOTHESIS: the form of an update: the size and the data, each after its column's name.
// MATCH-ONLY: the flag is read as one byte, as in 0x005738ec, and the bytes arrive as the long that
// 0x00573a8a passes.
// FUNCTION: STARFLEETOP 0x005739a2
void fn_00573a8a_Object::fn_005739a2( std::stringstream* param_1, std::string param_2, std::string param_3, long param_4, int param_5, int param_6 )
{
	fn_00404e8a( fn_00404e8a( fn_00404e8a( *param_1 << " ", param_2 ) << "=" << param_5 << ", ", param_3 ) << "='",
		fn_00573b22( (const unsigned char*)param_4, param_5 ) ) << "'";
	if( !(bool&)param_6 )
		*param_1 << ", ";
}

// FUNCTION: STARFLEETOP 0x00573a8a
void fn_00573a8a_Object::fn_00573a8a(std::stringstream* param_1, std::string param_2, std::string param_3, const nDataStore::tBuffer& param_4, int param_5)
{
	// HYPOTHESIS: the getter at 0x0043666d returns the dword at +0xc of the buffer; the linker
	// folded identical bodies, so the method the original named here is not known.
	// MATCH-ONLY: the cast reaches that body under the symbol the SDK evidence gives it.
	fn_005739a2(param_1, param_2, param_3,
		((tDynamicMemoryFreeListViaHandles*)&param_4)->tDynamicMemoryFreeListViaHandles::mNumberOfMembers(),
		param_4.Size(), param_5);
}

namespace nDataStore
{
// MATCH-ONLY: the switches above leave Size out of the header in this unit.
// The member remains the SDK byte vector. The unit uses neither Read nor Put.
// Taking the address emits its out-of-line copy, as at 0x0042a309.
tBuffer::iBufferSize (tBuffer::*gEmit00573b12)() const = &tBuffer::Size;

// FUNCTION: STARFLEETOP 0x00573b12
tBuffer::iBufferSize tBuffer::Size() const
{
	return fBuffer.size();
}
}

// FUNCTION: STARFLEETOP 0x00573b22
std::string __stdcall fn_00573b22(const unsigned char* param_1, int param_2)
{
	// HYPOTHESIS: the calling convention; the callee pops its arguments and never reads ecx, so
	// this may also be a member of a class the table does not give.
	std::string result;
	char text[3];
	text[2] = 0;

	for (int i = 0; i < param_2; i++)
	{
		sprintf(text, "%02X", param_1[i]);
		result.append(text);
	}

	return result;
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00573c0d
void fn_00573c0d()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00573c19
void fn_00573c19()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00573c25
void fn_00573c25()
{
	atexit(fn_004bd431);
}

namespace nAsyncDatabaseProcedure
{

// The symbol table names this address after the callback; the body is the constructor.
// FUNCTION: STARFLEETOP 0x00573c31
tGetCampaignInfo::tGetCampaignInfo( tAsyncDatabase* pDB, int32 param_2 )
	: tAsyncDatabaseProcedure( pDB ), field_48( param_2 )
{
	fn_00718f10( 0x40, new tMemberCallback<tGetCampaignInfo,const nDataStore::tBuffer*>( this, fn_00573cc3 ) );
	fn_00719050();
}

}
