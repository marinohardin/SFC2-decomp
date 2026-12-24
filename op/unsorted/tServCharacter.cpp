// Unit:      unsorted/tServCharacter.cpp
// Functions: 0x00541d33 to 0x0054258b, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the original calls the out-of-line string write (0x0042a116) and tBuffer::Write (0x0042a0fc)
#include <new>	// declares operator delete throw(), so that ~tOptex below is known not to throw
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_0042b0fd_owner.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "Common/DataStore/DataStoreOutput.h"

// Defined in unsorted/fn_0053D691.cpp.
template<> std::vector< nDatabase::tID >::~vector();
nDataStore::tOutput &fn_0053d6fe( nDataStore::tOutput &output, const fn_0042b0fd_owner &value );

// Defined in unsorted/fn_00544000.cpp and unsorted/fn_0042C000.cpp.
namespace nDataStore
{
template<> tOutput& operator<<( tOutput& output, const std::vector< std::string >& value );
template<> tOutput& operator<<( tOutput& output, const std::vector< tServCharacter::tShipCache >& value );
}
template<> void tSingleAccessWrapper< std::vector< int > >::Delete();
template<> tSingleAccessWrapper< std::vector< int > >::iPtr tSingleAccessWrapper< std::vector< int > >::Lock();
template<> void tSingleAccessWrapper< std::vector< fn_00544725_elem > >::Delete();
// Defined in unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// FUNCTION: STARFLEETOP 0x00541d33
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
tServCharacter* tServCharacter::scalar_deleting_destructor( unsigned char flags )
{
	this->tServCharacter::~tServCharacter();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x00541d4f
tServCharacter::~tServCharacter()
{
	field_f0.Delete();
	field_5c.Delete();
}

// FUNCTION: STARFLEETOP 0x00541e73
tServCharacter::tServCharacter( const tServCharacter& other )
{
	*this = other;
}

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). It stands after the destructor above, which sets an unwind state before each
// call of it, and before StreamOut, which sets none before its last one.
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

typedef tSingleAccessWrapper< std::vector< int > > tVectorWrapper;

// MATCH-ONLY: names the folded Done (0x005f4352) by its one symbol.
template<> inline void tAccessPointer< std::vector< int >, tVectorWrapper >::Done()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// MATCH-ONLY: tOptex::tGuard, whose constructor StreamOut (0x0054231a) calls out of line
// (0x0042a0e4); Optex.h defines it inline and VC6 would expand it here.
class fn_0042a0e4_guard : public tOptex::tGuard
{
public:
	fn_0042a0e4_guard( tOptex* optex );
};

// MATCH-ONLY: the SDK's tAccessPointer::operator*, which StreamOut (0x0054231a) expands once. VC6
// expands a function that holds a guard only for __forceinline, which it ignores on the
// template's own member, so the body sits in a derived class.
class fn_0054231a_pointer : public tVectorWrapper::iPtr
{
public:
	__forceinline std::vector< int >& operator*()
	{
		fn_0042a0e4_guard lock( &fAccess );
		return *fPointer;
	}
};

// MATCH-ONLY: the SDK's inline signed and float writes. The unsigned one is left without its body,
// so that the last writes of each statement call the copy at 0x00535919 as the original does.
inline nDataStore::tOutput& nDataStore::tOutput::operator<<( int32s value )
{
	Write( (const byte*)&value, sizeof( value ) );

	return *this;
}

inline nDataStore::tOutput& nDataStore::tOutput::operator<<( float value )
{
	Write( (const byte*)&value, sizeof( value ) );

	return *this;
}

// The casts name the folded Lock, operator* and vector writes by the types they are claimed with.
// HYPOTHESIS: every byte agrees; what the harness counts as different is the name of the guard's
// destructor (0x00429a18), which a fuzzy library match in its evidence gives to another class.
// FUNCTION: STARFLEETOP 0x0054231a
void tServCharacter::StreamOut( nDataStore::tOutput& output ) const
{
	tDatabaseObject::StreamOut( output );

	( fn_0053d6fe( output << (int32s)field_58, (const fn_0042b0fd_owner&)field_d0 )
		<< (const std::vector< tShipCache >&)*(fn_0054231a_pointer&)( (tVectorWrapper&)field_f0 ).Lock() )
		<< field_e0 << (int32s)field_130 << (int32s)field_138 << (int32s)field_13c
		<< (int32s)field_140 << field_118 << field_11c << (int32s)field_148 << field_14c
		<< (int32s)field_144 << (int32s)field_134 << (int32s)field_110 << (int32s)field_10c
		<< (int32u)field_108 << (int32u)field_114;

	if( !fn_005433e8() )
	{
		output << field_48
			<< (const std::vector< std::string >&)*(tAccessPointer< int, int >&)( (tVectorWrapper&)field_5c ).Lock()
			<< field_74 << field_84 << (int32u)field_94 << field_98 << field_ac << field_c0;
	}
}
