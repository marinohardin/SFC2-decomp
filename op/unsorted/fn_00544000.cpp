// MATCH-ONLY: SQLFillUpdateStream (0x00544150) destroys the buffer's vector through the folded
// 0x00571a7a, claimed as fn_005717f7_vector's destructor. tBuffer::Write stays in view: the vector
// writer (0x0054491b) expands it.
#include "unsorted/fn_005d6617_bytes.h"
#define DATASTORE_BUFFER_VECTOR fn_005d6617_bytes
#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the copy in fn_00428313.cpp (0x00428313)
#include "unsorted/tServCharacter.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/BaseException.h"
#include "unsorted/fn_0042b0fd_owner.h"
#include "unsorted/fn_0053baaf.h"
#include "unsorted/fn_0053f5ad_owner.h"
#include "unsorted/fn_00573a8a_Object.h"
#include "unsorted/tAccessPointer_0060422e.h"

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). With its body in view the compiler sets no unwind state before the
// member's destructor call, as the original does.
// MATCH-ONLY: the SDK declares no throw(); the operator delete in the body would otherwise keep
// the unwind state store (as in Source/MetaClient/MetaClientMap/MetaViewPortHandler.cpp).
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

// The SDK's inline destructors of the buffer and its writer, expanded into the function below
// as in the original.
inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

inline nDataStore::tBuffer::~tBuffer()
{
}

// The first is defined below, the second in unsorted/fn_0042C000.cpp.
namespace nDataStore
{
template<> inline tOutput& operator<<( tOutput& output, const std::vector< std::string >& value );
template<> tOutput& operator<<( tOutput& output, const std::vector< tServCharacter::tShipCache >& value );
}
nDataStore::tOutput &fn_0053d6fe( nDataStore::tOutput &output, const fn_0042b0fd_owner &value );
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)

typedef tSingleAccessWrapper< std::vector< int > > tVectorWrapper;

// Defined in unsorted/fn_0042C000.cpp and unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> tVectorWrapper::iPtr tSingleAccessWrapper< std::vector< int > >::Lock();
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// MATCH-ONLY: the casts name the folded Lock, operator* and GetObjectID (0x006fd600) by the types
// they are claimed with, and choose the stream operators the exe calls for the numbers.
// FUNCTION: STARFLEETOP 0x00544150
void tServCharacter::SQLFillUpdateStream( std::stringstream* SQL, bool lastOne )
{
	nDataStore::tBuffer buffer;
	nDataStore::tOutput output( &buffer );

	tDatabaseObject::SQLFillUpdateStream( SQL, lastOne );

	fn_00404e8a( *SQL << "WONLogon='", fn_006fc200( field_48 ) ) << "', LastLoggedOn=" << field_58 << ", ";

	output << (const std::vector< std::string >&)*(tAccessPointer< int, int >&)( (tVectorWrapper&)field_5c ).Lock();
	fn_00573882()->fn_00573a8a( SQL, "MissionsPlayedVectorSize", "MissionsPlayedVector", buffer, 0 );
	buffer.Clear();

	fn_00404e8a( fn_00404e8a( *SQL << "IPAddress='", fn_006fc200( field_74 ) ) << "', NextMissionTitle='", fn_006fc200( field_84 ) )
		<< "', NextMissionScore=" << (int32u)field_94
		<< ", HomeWorldLocationX=" << field_98.fn_0055f269() << ", HomeWorldLocationY=" << field_98.fn_005e8f21()
		<< ", LastMustPlayLocationX=" << field_ac.fn_0055f269() << ", LastMustPlayLocationY=" << field_ac.fn_005e8f21()
		<< ", PreparedMissionsID=" << (int32u)( (nException::tBaseException&)field_c0 ).tBaseException::GetFile() << ", ";

	fn_0053d6fe( output, (const fn_0042b0fd_owner&)field_d0 );
	fn_00573882()->fn_00573a8a( SQL, "OpenShipBidsSize", "OpenShipBids", buffer, 0 );
	buffer.Clear();

	fn_00404e8a( *SQL << "CharacterName='", fn_006fc200( field_e0 ) ) << "', ";

	output << (const std::vector< tShipCache >&)*(tAccessPointer< int, int >&)field_f0.Lock();
	fn_00573882()->fn_00573a8a( SQL, "ShipCacheVectorSize", "ShipCacheVector", buffer, 0 );
	// MATCH-ONLY: buffer.Clear(), which the original expanded only here, down to the call of the
	// clear() of the vector at +0x08; that one is claimed on fn_0053f5ad_owner (0x0053f461).
	( (fn_0053f5ad_owner*)( (char*)&buffer + 0x08 ) )->fn_0053f461();

	*SQL << "CharacterRace=" << (int)field_108 << ", CharacterRank=" << (int)field_10c
		<< ", CharacterPoliticalControl=" << (int)field_110 << ", Flags=" << (long)field_114
		<< ", CharacterLastBattleResult=" << field_118
		<< ", CharacterLocationX=" << field_11c.fn_0055f269() << ", CharacterLocationY=" << field_11c.fn_005e8f21()
		<< ", CharacterRating=" << (int32u)field_130 << ", Medals=" << field_134
		<< ", CharacterCurrentPrestige=" << (int32u)field_138 << ", CharacterLifetimePrestige=" << (int32u)field_13c
		<< ", CharacterBattlesPlayed=" << (int32u)field_140 << ", MissionSlotIdx=" << field_144
		<< ", MoveCompletes=" << field_148
		<< ", MoveDestinationX=" << field_14c.fn_0055f269() << ", MoveDestinationY=" << field_14c.fn_005e8f21();
}

// FUNCTION: STARFLEETOP 0x00544719
const char* tServCharacter::SQLTableName() const
{
	return "ServCharacter";
}

// FUNCTION: STARFLEETOP 0x0054471f
const char* tServCharacter::SQLFieldNames() const
{
	return " ( ID, Locked, LockID, WONLogon, LastLoggedOn, MissionsPlayedVectorSize, MissionsPlayedVector, IPAddress, "
		"NextMissionTitle, NextMissionScore, HomeWorldLocationX, HomeWorldLocationY, LastMustPlayLocationX, "
		"LastMustPlayLocationY, PreparedMissionsID, OpenShipBidsSize, OpenShipBids, CharacterName, "
		"ShipCacheVectorSize, ShipCacheVector, CharacterRace, CharacterRank, CharacterPoliticalControl, Flags, "
		"CharacterLastBattleResult, CharacterLocationX, CharacterLocationY, CharacterRating, Medals, "
		"CharacterCurrentPrestige, CharacterLifetimePrestige, CharacterBattlesPlayed, MissionSlotIdx, "
		"MoveCompletes, MoveDestinationX, MoveDestinationY ) ";
}

#include "unsorted/fn_00544725_elem.h"











#include <vector>

template<> std::vector< fn_00544725_elem >::iterator std::vector< fn_00544725_elem >::erase( iterator _P );

// HYPOTHESIS: single erase of the vector of the elements above: the elements after it are
// assigned down one place, the last is destroyed and the end moves back.
// FUNCTION: STARFLEETOP 0x00544725
template<>
std::vector< fn_00544725_elem >::iterator std::vector< fn_00544725_elem >::erase( iterator _P )
{
	fn_00544725_elem *last = _Last;
	fn_00544725_elem *dest = _P;
	for ( fn_00544725_elem *src = _P + 1; src != last; ++dest, ++src )
		*dest = *src;
	fn_00544725_elem *e = _Last;
	for ( fn_00544725_elem *p = e - 1; p != e; ++p )
		p->~fn_00544725_elem();
	--_Last;
	return _P;
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line; the original's
// callers of 0x00544725 are in other units.
void fn_00544725_user( std::vector< fn_00544725_elem > *v )
{
	v->erase( v->begin() );
}

template<> std::vector< tServCharacter::tShipCache >::iterator std::vector< tServCharacter::tShipCache >::erase( iterator _P );

// FUNCTION: STARFLEETOP 0x0054477b
template<>
std::vector< tServCharacter::tShipCache >::iterator std::vector< tServCharacter::tShipCache >::erase( iterator _P )
{
	tServCharacter::tShipCache *last = _Last;
	tServCharacter::tShipCache *dest = _P;
	for ( tServCharacter::tShipCache *src = _P + 1; src != last; ++dest, ++src )
		*dest = *src;
	tServCharacter::tShipCache *e = _Last;
	for ( tServCharacter::tShipCache *p = e - 1; p != e; ++p )
		p->~tShipCache();
	--_Last;
	return _P;
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
void fn_0054477b_user( std::vector< tServCharacter::tShipCache > *v )
{
	v->erase( v->begin() );
}

// HYPOTHESIS: the destructor of the wrapper at +0x5c of tServCharacter, over the vector whose
// erase is 0x00544725; 0x005447ff is its Delete.
// MATCH-ONLY: written as a specialization so the out-of-line copy sits in this unit.
#include "Common/Thread/SingleAccessWrapper.h"

template<> void tSingleAccessWrapper< std::vector< fn_00544725_elem > >::Delete();

// FUNCTION: STARFLEETOP 0x005447d0
template<> inline tSingleAccessWrapper< std::vector< fn_00544725_elem > >::~tSingleAccessWrapper()
{
	Delete();
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
#pragma inline_depth( 0 )
void fn_005447d0_user( tSingleAccessWrapper< std::vector< fn_00544725_elem > > *w )
{
	w->~tSingleAccessWrapper();
}
#pragma inline_depth()

// MATCH-ONLY: the vector's destructor is called by the name its address is claimed with (0x00402d42).
template<> std::vector< std::string >::~vector();
typedef std::vector< std::string > fn_00402d42_vector;

// FUNCTION: STARFLEETOP 0x005447ff
template<> void tSingleAccessWrapper< std::vector< fn_00544725_elem > >::Delete()
{
	fPointerOptex.Enter();
	std::vector< fn_00544725_elem > *p = fpPointer;
	if ( p != 0 )
	{
		( (fn_00402d42_vector*)p )->~fn_00402d42_vector();
		::operator delete( p );
		fpPointer = 0;
	}
	fPointerOptex.Leave();
}

// MATCH-ONLY: the SDK's template constructor, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x00544830
template<>
tClassAllocator<tServCharacter>::tClassAllocator()
{
	tDynamicAllocator::Instance()->mAddToAllocList( typeid( tServCharacter ), this );
}

// MATCH-ONLY: the SDK's template mAllocate, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x0054486c
template<>
tAllocatedClass* tClassAllocator<tServCharacter>::mAllocate()
{
	tServCharacter* pClass = new tServCharacter( 0 );

	pClass->mSetAllocatorID( fAllocID );

	return pClass;
}

// MATCH-ONLY: the SDK's template mAssignAllocID, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x005448b9
template<>
void tClassAllocator<tServCharacter>::mAssignAllocID( iAllocatorID allocID )
{
	fAllocID = allocID;
}

// MATCH-ONLY: the casts below name the folded Done (0x005f4352) by its one symbol, declared in
// unsorted/tAccessPointer_0060422e.h; empty lines keep the line numbers.
#include "unsorted/tAccessPointer_0060422e.h"





// HYPOTHESIS: an out-of-line copy of the SDK's tAccessPointer destructor, by its body (Done at
// 0x005f4352, then the tOptex at +0); the instantiation is not identified.
class tAccessPointer_005448c5
{
public:
	tOptex	field_00;
	~tAccessPointer_005448c5();
};

// FUNCTION: STARFLEETOP 0x005448c5
tAccessPointer_005448c5::~tAccessPointer_005448c5()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: one more such copy, by the same body; the instantiation is not identified.
class tAccessPointer_005448f0
{
public:
	tOptex	field_00;
	~tAccessPointer_005448f0();
};

// FUNCTION: STARFLEETOP 0x005448f0
tAccessPointer_005448f0::~tAccessPointer_005448f0()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_00402d77_Obj.h"
#include "unsorted/fn_00404044_Vector.h"

// HYPOTHESIS: the vector writer instantiated for std::string (the size, then each string).
namespace nDataStore
{
// MATCH-ONLY: the header's template, written out so that the claim has a line of its own; it is
// inline, so the pointer below makes this unit emit it out of line.
// FUNCTION: STARFLEETOP 0x0054491b
template<>
inline tOutput& operator<<( tOutput& output, const std::vector< std::string >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< std::string >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

// MATCH-ONLY: never called; it makes VC6 emit 0x0054491b out of line. HYPOTHESIS: a caller in the
// original used it so.
tOutput& (*g_fn_0054491b)( tOutput&, const std::vector< std::string >& ) = &operator<<;
}

// Defined at its address, below.
template<> void std::vector< std::string >::reserve( size_type _N );

// The SDK's template stream operator for a vector (DataStoreInput.h), for strings.
// MATCH-ONLY: the casts name the erase (0x00404044) and the push_back (0x00402d77) as they are
// claimed.
namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x00544970
template<>
tInput& operator>>( tInput& input, std::vector< std::string >& value )
{
	((fn_00404044_Vector*)&value)->fn_00404044( value.begin(), value.end() );

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		std::string type;
		input >> type;
		((fn_00402d77_Obj*)&value)->fn_00402d77( type );
	}

	return input;
}

}

// Defined in unsorted/fn_00406000.cpp: the library's _Construct for a string.
void fn_004064d5( std::string* _P, const std::string& _V );

// The library's vector::reserve for strings.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; the loop is the
// library's _Ucopy, whose _Construct is claimed as fn_004064d5.
// FUNCTION: STARFLEETOP 0x00544a0d
template<> void std::vector< std::string >::reserve( size_type _N )
{
	if (capacity() < _N)
		{iterator _S = allocator.allocate(_N, (void *)0);
		iterator _P = _S;
		for (const_iterator _F = _First, _L = _Last; _F != _L; ++_P, ++_F)
			fn_004064d5(_P, *_F);
		_Destroy(_First, _Last);
		allocator.deallocate(_First, _End - _First);
		_End = _S + _N;
		_Last = _S + size();
		_First = _S; }
}

extern "C" int atexit( void ( *func )( void ) );

void fn_004bd431();

// HYPOTHESIS: arranges at exit the cleanup at 0x004bd431 (Ghidra labels it tApp3dBase::vfunction5, unconfirmed).
// FUNCTION: STARFLEETOP 0x00544b06
void fn_00544b06()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00544b12
void fn_00544b12()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00544b1e
void fn_00544b1e()
{
	atexit( fn_004bd431 );
}

class tAuctionItem;

// HYPOTHESIS: the SDK's allocator idiom (tClassAllocator<tX> gXAllocator;) for the auction item
// class; the global sits at 0x00c384d4 and its constructor is 0x0054560f.
// FUNCTION: STARFLEETOP 0x00544b52
// FUNCTION: STARFLEETOP 0x00544b46
// FUNCTION: STARFLEETOP 0x00544b3c
tClassAllocator<tAuctionItem> g_00c384d4;
