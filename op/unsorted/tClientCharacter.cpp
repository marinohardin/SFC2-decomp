#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
// Unit:      unsorted/tClientCharacter.cpp
// Functions: 0x004295da to 0x0042a165, 20 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <string>
#include <vector>
#include <functional>

// HYPOTHESIS: nDataStore::tStreamable (dtor 0x006f8ed0) is a polymorphic base 0xc bytes long.
// MATCH-ONLY: tBuffer::Write and tOutput::operator<<(const std::string &) are defined below,
// out of line, instead of in Common/DataStore (see DataStoreBuffer.h).
#define DATASTORE_OUT_OF_LINE_WRITE
#include "Common/DataStore/Streamable.h"







#include "Common/Object.h"














namespace nDataStore {



}
#include "Common/DataStore/DataStoreBuffer.h"
namespace nDataStore {









}

namespace OSSPECIFIC {
extern LONG (*OS_InterlockedCompareExchange)(LPLONG Destination, LONG Exchange, LONG Comperand);
}

#include "unsorted/tHexPoint.h"

// tObject_0042ade3: a 0x14-byte member type with an out-of-line destructor at 0x0042ade3.
#include "unsorted/tObject_0042ade3.h"


























#include "Common/Thread/Optex.h"
// The lines below up to tSingleAccessWrapper stay blank so the code keeps its line numbers.




























// The SDK's tSingleAccessWrapper: exclusive access to a pointer. The members at +0xb4 and
// +0xcc are two instances; the constructor (0x0048589c) and IsValid (0x0058f829) are shared
// by both, Delete is 0x0042cc05 for the first and 0x005ff84a for the second.
#include "Common/Thread/SingleAccessWrapper.h"






















































#include "unsorted/tClientCharacter.h"
template<> void tSingleAccessWrapper<tObject_005391b0>::Delete();	// defined in unsorted/fn_005FF000.cpp
// The classes tObject_005391b0, tObject_00543551 and tClientCharacter are in
// unsorted/tClientCharacter.h; empty lines keep the line numbers.




#include "unsorted/tMetaMapHex.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tAccessPointer_0060422e.h"

// MATCH-ONLY: names the folded Done (0x005f4352) by its one symbol.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}
// (tObject_00543551 and tClientCharacter: see the include above.)






































































// The calls to tOptex::~tOptex go to the game's copy (0x004296c8). 0x0070f100 is not a second
// copy: it is tResourceGuard's destructor, which expands tOptex's inline. Short of exact.
// FUNCTION: STARFLEETOP 0x004295af
// FUNCTION: STARFLEETOP 0x004295d0
tClientCharacter::~tClientCharacter()
{
	m_e4.Enter();
	m_e4.Leave();
}

// The game's out-of-line copies of the SDK's inline tOptex members.
// FUNCTION: STARFLEETOP 0x004296c8
inline tOptex::~tOptex()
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

// FUNCTION: STARFLEETOP 0x00429717
inline void tOptex::Enter()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections) {
			::EnterCriticalSection(&fpSharedInfo->fCriticalSection);
		} else if (!TryEnter()) {
			int32u threadId = ::GetCurrentThreadId();
			if (::InterlockedIncrement(&fpSharedInfo->fLockCount) == 1) {
				fpSharedInfo->fThreadId = threadId;
				fpSharedInfo->fRecurseCount = 1;
			} else if (fpSharedInfo->fThreadId == threadId) {
				++fpSharedInfo->fRecurseCount;
			} else {
				::WaitForSingleObject(fEvent, INFINITE);
				fpSharedInfo->fThreadId = threadId;
				fpSharedInfo->fRecurseCount = 1;
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x00429785
inline bool tOptex::TryEnter()
{
	if (fUse == tThreadState::kIgnoreThreadObject)
		return false;

	if (fUseCriticalSections)
		return false;

	int32u threadId = ::GetCurrentThreadId();

	bool thisThreadOwnsTheOptex = false;
	int32u spinCount = fpSharedInfo->fSpinCount;

	do {
		thisThreadOwnsTheOptex =
			(0 == (*(OSSPECIFIC::OS_InterlockedCompareExchange))(&fpSharedInfo->fLockCount, 1, 0));

		if (thisThreadOwnsTheOptex) {
			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		} else {
			if (fpSharedInfo->fThreadId == threadId) {
				::InterlockedIncrement(&fpSharedInfo->fLockCount);
				++fpSharedInfo->fRecurseCount;
				thisThreadOwnsTheOptex = TRUE;
			}
		}
	} while (!thisThreadOwnsTheOptex && (spinCount-- > 0));

	return thisThreadOwnsTheOptex;
}

// FUNCTION: STARFLEETOP 0x004297fa
inline void tOptex::Leave()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections) {
			::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
		} else if (--fpSharedInfo->fRecurseCount > 0) {
			::InterlockedDecrement(&fpSharedInfo->fLockCount);
		} else {
			fpSharedInfo->fThreadId = 0;
			if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
				::SetEvent(fEvent);
		}
	}
}

// Inline in the SDK; defined before its first use so that the functions below inline it. The
// out-of-line copy (0x00429a18) is the one their unwind code calls, emitted after 0x0042984d.
// FUNCTION: STARFLEETOP 0x00429a18
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// HYPOTHESIS: a copy assignment (it returns *this), likely the class's operator=; the name is
// not recovered. Under the lock at +0xe4 it copies every field but +0x58, the two locked
// members through the SDK's `*Lock() = *copy.Lock()` idiom; the game calls the one Lock (0x0042c709) on both sides.
// FUNCTION: STARFLEETOP 0x0042984d
tClientCharacter &tClientCharacter::fn_0042984d(const tClientCharacter &other)
{
	tOptex::tGuard guard(&m_e4);

	m_0c = other.m_0c;
	m_1c = other.m_1c;
	m_2c = other.m_2c;
	m_30 = other.m_30;
	m_40 = other.m_40;
	m_44 = other.m_44;
	m_48 = other.m_48;
	m_4c = other.m_4c;
	m_50 = other.m_50;
	m_54 = other.m_54;
	m_5c = other.m_5c;
	m_70 = other.m_70;
	m_84 = other.m_84;
	*m_b4.Lock() = *const_cast<tClientCharacter &>(other).m_b4.Lock();
	*m_cc.Lock() = *const_cast<tClientCharacter &>(other).m_cc.Lock();
	m_98 = other.m_98;
	*(char *)&m_9c = *(char *)&other.m_9c;

	guard.Leave();
	return *this;
}

// HYPOTHESIS: copy constructor: default-constructs the members, makes sure both guarded
// pointers hold an object and ends with *this = other (0x0042984d).
// FUNCTION: STARFLEETOP 0x00429a26
tClientCharacter::tClientCharacter(const tClientCharacter &other)
{
	tOptex::tGuard guard(&m_e4);
	if (!m_b4.IsValid()) {
		m_b4.SetPointer(new std::vector<int>);
	}
	if (!m_cc.IsValid()) {
		m_cc.SetPointer((tObject_005391b0 *)new tMetaMapHex(false));
	}
	fn_0042984d(other);
	guard.Leave();
}

// HYPOTHESIS: a constructor from the object 0x00429d06 copies: builds the members, gives both
// guarded pointers a new object and, under the lock at +0xe4, copies the fields through
// 0x00429d06.
// FUNCTION: STARFLEETOP 0x00429bb2
tClientCharacter::tClientCharacter(const tObject_00543551 *source)
	: m_b4(new std::vector<int>)
	, m_cc((tObject_005391b0 *)new tMetaMapHex(false))
{
	tOptex::tGuard guard(&m_e4);
	fn_00429d06(source);
	guard.Leave();
}

// HYPOTHESIS: under the lock at +0xe4 it copies every field from the object passed in, through
// its accessors. The argument's class is not recovered; it is declared here from the calls
// alone.
// FUNCTION: STARFLEETOP 0x00429d06
void tClientCharacter::fn_00429d06(const tObject_00543551 *source)
{
	tOptex::tGuard guard(&m_e4);

	m_0c = source->fn_00543551();
	m_1c = source->fn_005433a7();
	m_2c = source->vfunction30()->GetObjectID();
	m_30 = source->fn_00543459();
	m_40 = source->fn_00543495();
	m_44 = source->fn_005434a3();
	m_48 = source->fn_00413c68();
	m_4c = source->fn_0054349c();
	m_50 = source->fn_0054a8c8();
	m_54 = source->fn_0054a61d();
	m_5c = source->fn_005434b1();
	m_58 = source->fn_00543514();
	m_5c = source->fn_005434b1();
	m_70 = source->fn_005435c3();
	m_84 = source->fn_005434d6();
	m_98 = source->fn_0054312b();
	*(char *)&m_9c = source->fn_005433e8();
	*m_b4.Lock() = *source->fn_005434f7();

	guard.Leave();
}

#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tServCharacter.h"

// Defined in unsorted/fn_0042C000.cpp and unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp.
namespace nDataStore {
template<> tOutput& operator<<( tOutput& output, const std::vector< tServCharacter::tShipCache >& value );
}
template<> int& tAccessPointer< int, int >::operator*();

typedef tSingleAccessWrapper< std::vector< int > > tVectorWrapper;

// MATCH-ONLY: the SDK's tAccessPointer::operator*, which StreamOut and StreamIn expand with calls
// to its guard's constructor (0x0042a0e4) and destructor (0x00429a18): the forwarding calls take
// the compiler past its eight levels of inline expansion, as fn_005e843a_pointer in
// unsorted/fn_005E8000.cpp.
class fn_00429f0d_pointer : public tVectorWrapper::iPtr
{
public:
	__forceinline std::vector< int >& operator*()	{ return fn_access2(); }

protected:
	__forceinline std::vector< int >& fn_access2()	{ return fn_access3(); }
	__forceinline std::vector< int >& fn_access3()	{ return fn_access4(); }
	__forceinline std::vector< int >& fn_access4()	{ return fn_access5(); }
	__forceinline std::vector< int >& fn_access5()	{ return fn_access6(); }
	__forceinline std::vector< int >& fn_access6()	{ return fn_access7(); }
	__forceinline std::vector< int >& fn_access7()	{ return fn_access8(); }
	__forceinline std::vector< int >& fn_access8()
	{
		tOptex::tGuard guard( &fAccess );
		return *fPointer;
	}
};

// MATCH-ONLY: the SDK's inline operator<<( int32s ). Past the forwarding calls above VC6 expands it
// only for __forceinline, which it ignores on the class's own member, so the body sits in a derived
// class, whose own forwarding calls keep tBuffer::Write (0x0042a0fc) a call. The int32u writes below
// call the copy at 0x00535919.
class fn_00429f0d_output : public nDataStore::tOutput
{
public:
	__forceinline nDataStore::tOutput& operator<<( int32s value )
	{
		fn_write2( (const byte*)&value );
		return *this;
	}

protected:
	__forceinline void fn_write2( const byte* data )	{ fn_write3( data ); }
	__forceinline void fn_write3( const byte* data )	{ fn_write4( data ); }
	__forceinline void fn_write4( const byte* data )	{ fn_write5( data ); }
	__forceinline void fn_write5( const byte* data )	{ fn_write6( data ); }
	__forceinline void fn_write6( const byte* data )	{ fn_write7( data ); }
	__forceinline void fn_write7( const byte* data )	{ fn_write8( data ); }
	__forceinline void fn_write8( const byte* data )	{ fBuffer->Write( data, sizeof( int32s ) ); }
};

// Slot 1 of the class's vtable. The casts name the folded Lock by the type it is claimed with.
// FUNCTION: STARFLEETOP 0x00429f0d
void tClientCharacter::StreamOut(nDataStore::tOutput &output) const
{
	tOptex::tGuard guard(const_cast<tOptex *>(&m_e4));

	typedef fn_00429f0d_output tOut;

	(tOut &)((tOut &)((tOut &)((tOut &)((tOut &)(output << m_0c << m_1c) << (int32s)m_2c << m_30)
		<< (int32s)m_40) << (int32s)m_44) << (int32s)m_48) << (int32s)m_4c << (int32u)m_50 << (int32u)m_54
		<< (int32u)m_58 << m_5c << m_70 << m_84
		<< (const std::vector< tServCharacter::tShipCache > &)*(fn_00429f0d_pointer &)((tVectorWrapper &)m_b4).Lock()
		<< (const tMetaMapHex &)*(fn_00429f0d_pointer &)((tVectorWrapper &)m_cc).Lock()
		<< (int32u)m_98 << m_9c;

	guard.Leave();
}
namespace nDataStore {
// FUNCTION: STARFLEETOP 0x0042a0fc
void tBuffer::Write( const byte* data, int32u size )
{
	fBuffer.insert(fBuffer.end(), data, data + size);
}
}

namespace nDataStore {
// MATCH-ONLY: Write and operator<< are declared inline in Common/DataStore, so the compiler
// emits their out-of-line copies (0x0042a0fc, 0x0042a116) only for a use it cannot inline;
// these pointers are that use.
void (tBuffer::*gEmitBufferWrite)( const byte*, int32u ) = &tBuffer::Write;
tOutput& (tOutput::*gEmitOutputString)( const std::string& ) = &tOutput::operator<<;














// FUNCTION: STARFLEETOP 0x0042a116
tOutput& tOutput::operator<<( const std::string& string )
{
	int32u size = string.size();
	Write((const byte *)&size, sizeof(size));

	Write((const byte *)string.data(), size);

	return *this;
}
}
#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line tInput::Get (0x0042a309)
#define DATASTORE_OUT_OF_LINE_READ	// MATCH-ONLY: the original calls the out-of-line tInput::Read (0x0042a377)
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#define DATASTORE_OUT_OF_LINE_READ_INT32U	// MATCH-ONLY: the copy at 0x00535998
#include "Common/DataStore/DataStoreInput.h"

// Defined in unsorted/fn_0042C000.cpp.
namespace nDataStore {
template<> tInput& operator>>( tInput& input, std::vector< tServCharacter::tShipCache >& value );
}

// MATCH-ONLY: the SDK's inline signed read. The unsigned one is left without its body, so the casts
// below say which reads are expanded (int32s) and which call the copy at 0x00535998 (int32u).
inline nDataStore::tInput& nDataStore::tInput::operator>>( int32s& value )
{
	Read( (byte*)&value, sizeof( value ) );

	return *this;
}

// Slot 2 of the class's vtable: reads the fields back in the order StreamOut writes them.
// FUNCTION: STARFLEETOP 0x0042a165
void tClientCharacter::StreamIn(nDataStore::tInput &input)
{
	tOptex::tGuard guard(&m_e4);

	input >> m_0c >> m_1c >> (int32s &)m_2c >> m_30 >> (int32s &)m_40 >> (int32s &)m_44
		>> (int32s &)m_48 >> (int32s &)m_4c >> (int32u &)m_50 >> (int32u &)m_54
		>> (int32u &)m_58 >> m_5c >> m_70 >> m_84
		>> (std::vector< tServCharacter::tShipCache > &)*(fn_00429f0d_pointer &)((tVectorWrapper &)m_b4).Lock()
		>> (tMetaMapHex &)*(tAccessPointer< int, int > &)((tVectorWrapper &)m_cc).Lock()
		>> (int32u &)m_98 >> m_9c;

	guard.Leave();
}

// The same folded Lock (0x0042c709, claimed in unsorted/fn_0042C000.cpp on the vector's wrapper)
// for the wrapper at +0xcc. MATCH-ONLY: defined here so that the calls above resolve to a body.
template<> tSingleAccessWrapper<tObject_005391b0>::iPtr tSingleAccessWrapper<tObject_005391b0>::Lock()
{
	fPointerOptex.Enter();
	return iPtr( fpPointer, this );
}
