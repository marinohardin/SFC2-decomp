// Unit:      unsorted/tServCharacter.cpp
// Functions: 0x00541d33 to 0x0054258b, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the original calls the out-of-line string write (0x0042a116) and tBuffer::Write (0x0042a0fc)

#include <new>	// declares operator delete throw(), so that ~tOptex below is known not to throw
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_0042b0fd_owner.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/fn_0046090a_assign.h"
#include "unsorted/fn_0053e0e7_assign.h"
#include "Common/DataStore/DataStoreOutput.h"

// Defined in unsorted/fn_0042A000.cpp.
template<> std::vector< tServCharacter::tShipCache >& std::vector< tServCharacter::tShipCache >::operator=( const std::vector< tServCharacter::tShipCache >& _X );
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
// call of it, and before operator= and StreamOut, which set none before some of them.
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

// MATCH-ONLY: tOptex::tGuard, whose constructor operator= (0x00541f81) and StreamOut (0x0054231a)
// call out of line (0x0042a0e4); Optex.h defines it inline and VC6 would expand it here.
#include "unsorted/fn_0042a0e4_guard.h"





// MATCH-ONLY: the SDK's tAccessPointer::operator*, which operator= (0x00541f81) and StreamOut
// (0x0054231a) each expand once. VC6 expands a function that holds a guard only for __forceinline, which it ignores on the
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

// The casts name the folded Lock and operator* by the types they are claimed with, and the wrapped
// vectors by the types their assignments are claimed with. The original assigns the vector at
// +0x5c twice.
// HYPOTHESIS: every byte agrees; what the harness counts as different is the name of the guard's
// destructor (0x00429a18), as for StreamOut below.
// FUNCTION: STARFLEETOP 0x00541f81
tServCharacter& tServCharacter::operator=( const tServCharacter& other )
{
	if( this == &other )
		return *this;

	tDatabaseObject::operator=( other );

	if( !other.fn_005433e8() )
	{
		field_5c.Delete();
		field_5c.SetPointer( new std::vector< fn_00544725_elem > );
		(std::vector< std::string >&)*(tAccessPointer< int, int >&)( (tVectorWrapper&)field_5c ).Lock()
			= (const std::vector< std::string >&)*(tAccessPointer< int, int >&)( (tVectorWrapper&)other.field_5c ).Lock();
		field_48 = other.field_48;
		field_58 = other.field_58;
		(std::vector< std::string >&)*(tAccessPointer< int, int >&)( (tVectorWrapper&)field_5c ).Lock()
			= (const std::vector< std::string >&)*(tAccessPointer< int, int >&)( (tVectorWrapper&)other.field_5c ).Lock();
		field_74 = other.field_74;
		field_84 = other.field_84;
		field_94 = other.field_94;
		field_98 = other.field_98;
		field_ac = other.field_ac;
		field_c0 = other.field_c0;
	}

	field_d0 = other.field_d0;
	field_f0.Delete();
	field_f0.SetPointer( new std::vector< int > );
	(std::vector< tShipCache >&)*(fn_0054231a_pointer&)field_f0.Lock()
		= (const std::vector< tShipCache >&)*(tAccessPointer< int, int >&)( (tVectorWrapper&)other.field_f0 ).Lock();
	field_e0 = other.field_e0;
	field_108 = other.field_108;
	field_130 = other.field_130;
	field_10c = other.field_10c;
	field_138 = other.field_138;
	field_13c = other.field_13c;
	field_110 = other.field_110;
	field_140 = other.field_140;
	field_118 = other.field_118;
	field_11c = other.field_11c;
	field_148 = other.field_148;
	field_14c = other.field_14c;
	field_144 = other.field_144;
	field_134 = other.field_134;
	field_114 = other.field_114;

	return *this;
}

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

#define DATASTORE_OUT_OF_LINE_READ	// MATCH-ONLY: the original calls the out-of-line tInput::Read (0x0042a377)
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#define DATASTORE_OUT_OF_LINE_READ_INT32U	// MATCH-ONLY: the copy at 0x00535998
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tMissionProfile.h"
#include <time.h>

// Defined in unsorted/fn_0053D691.cpp, unsorted/fn_0042C000.cpp and unsorted/fn_00544000.cpp.
namespace nDataStore
{
template<> tInput& operator>>( tInput& input, std::vector< tMissionProfile::tMissionInfo >& value );
template<> tInput& operator>>( tInput& input, std::vector< tServCharacter::tShipCache >& value );
template<> tInput& operator>>( tInput& input, std::vector< std::string >& value );
}

// MATCH-ONLY: the SDK's inline signed and float reads. The unsigned one is left without its body:
// the reads the original leaves out of line call its copy at 0x00535998, so the casts below say
// which reads are expanded (int32s, float) and which are called (int32u).
inline nDataStore::tInput& nDataStore::tInput::operator>>( int32s& value )
{
	Read( (byte*)&value, sizeof( value ) );

	return *this;
}

inline nDataStore::tInput& nDataStore::tInput::operator>>( float& value )
{
	Read( (byte*)&value, sizeof( value ) );

	return *this;
}

// MATCH-ONLY: the ID's implicit assignment with its base's (0x0053e2b9) called. The original calls
// it in three of StreamIn's cases and expands it in the last; the pointer keeps VC6 from expanding it.
class fn_0054258b_id : public db::tID
{
public:
	void operator=( const db::tID& other )
	{
		nDataStore::tStreamable& (nDataStore::tStreamable::*assign)( const nDataStore::tStreamable& ) = &nDataStore::tStreamable::operator=;
		(this->*assign)( other );
		fObjectID = ( (const fn_0054258b_id*)&other )->fObjectID;
	}
};

// The casts name the folded Lock, operator* and vector reads by the types they are claimed with.
// Each case reads the layout of one version of the record; 4 is the one StreamOut writes.
// FUNCTION: STARFLEETOP 0x0054258b
void tServCharacter::StreamIn( nDataStore::tInput& input )
{
	tDatabaseObject::StreamIn( input );

	iObjectVersion version = fObjectVersion;
	fObjectVersion = 4;

	switch( version )
	{
	case 4:
		input >> (int32s&)field_58 >> (std::vector< tMissionProfile::tMissionInfo >&)field_d0
			>> (std::vector< tShipCache >&)*(fn_0054231a_pointer&)( (tVectorWrapper&)field_f0 ).Lock()
			>> field_e0 >> (int32s&)field_130 >> (int32s&)field_138 >> (int32s&)field_13c
			>> (int32s&)field_140 >> field_118 >> field_11c >> (int32s&)field_148 >> field_14c
			>> (int32s&)field_144 >> (int32s&)field_134 >> (int32s&)field_110 >> (int32s&)field_10c
			>> (int32s&)field_108 >> (int32s&)field_114;

		if( !fn_005433e8() )
		{
			input >> field_48
				>> (std::vector< std::string >&)*(fn_0054231a_pointer&)( (tVectorWrapper&)field_5c ).Lock()
				>> field_74 >> field_84 >> (int32s&)field_94 >> field_98 >> field_ac >> field_c0;
		}
		break;

	case 3:
		input >> (int32s&)field_58 >> (std::vector< tMissionProfile::tMissionInfo >&)field_d0
			>> (std::vector< tShipCache >&)*(fn_0054231a_pointer&)( (tVectorWrapper&)field_f0 ).Lock()
			>> field_e0 >> (int32s&)field_130 >> (int32s&)field_138 >> (int32s&)field_13c
			>> (int32s&)field_140 >> field_118 >> field_11c >> (int32s&)field_148 >> field_14c
			>> (int32s&)field_144 >> (int32s&)field_134 >> (int32s&)field_110 >> (int32s&)field_10c
			>> (int32s&)field_108 >> (int32s&)field_114;

		if( !fn_005433e8() )
		{
			input >> field_48
				>> (std::vector< std::string >&)*(fn_0054231a_pointer&)( (tVectorWrapper&)field_5c ).Lock()
				>> field_74 >> field_84 >> (int32s&)field_94 >> field_98 >> field_ac;
			(fn_0054258b_id&)field_c0 = db::tID();
		}
		break;

	case 2:
		input >> (int32s&)field_58 >> (std::vector< tMissionProfile::tMissionInfo >&)field_d0
			>> (std::vector< tShipCache >&)*(fn_0054231a_pointer&)( (tVectorWrapper&)field_f0 ).Lock()
			>> field_e0 >> (int32s&)field_130 >> (int32s&)field_138 >> (int32s&)field_13c
			>> (int32s&)field_140 >> field_118 >> field_11c
			>> (int32s&)field_144 >> (int32s&)field_134 >> (int32s&)field_110 >> (int32s&)field_10c
			>> (int32s&)field_108 >> (int32s&)field_114;

		if( !fn_005433e8() )
		{
			input >> field_48
				>> (std::vector< std::string >&)*(tAccessPointer< int, int >&)( (tVectorWrapper&)field_5c ).Lock()
				>> field_74 >> field_84 >> (int32s&)field_94 >> field_98 >> field_ac;
			(fn_0054258b_id&)field_c0 = db::tID();
		}
		break;

	case 1:
		time( &field_58 );
		input >> (std::vector< tMissionProfile::tMissionInfo >&)field_d0
			>> (std::vector< tShipCache >&)*(fn_0054231a_pointer&)( (tVectorWrapper&)field_f0 ).Lock()
			>> field_e0 >> (int32s&)field_130 >> (int32s&)field_138 >> (int32s&)field_13c
			>> (int32s&)field_140 >> field_118 >> field_11c
			>> (int32s&)field_144 >> (int32s&)field_134 >> (int32s&)field_110 >> (int32s&)field_10c
			>> (int32s&)field_108 >> (int32u&)field_114;

		if( !fn_005433e8() )
		{
			input >> field_48
				>> (std::vector< std::string >&)*(tAccessPointer< int, int >&)( (tVectorWrapper&)field_5c ).Lock()
				>> field_74 >> field_84 >> (int32s&)field_94 >> field_98 >> field_ac;
			(fn_0054258b_id&)field_c0 = db::tID();
		}
		break;

	case 0:
		time( &field_58 );
		input >> (std::vector< tShipCache >&)*(tAccessPointer< int, int >&)( (tVectorWrapper&)field_f0 ).Lock()
			>> field_e0 >> (int32s&)field_130 >> (int32s&)field_138 >> (int32s&)field_13c
			>> (int32u&)field_140 >> (int32u&)field_118 >> field_11c
			>> (int32u&)field_144 >> (int32u&)field_134 >> (int32u&)field_110 >> (int32u&)field_10c
			>> (int32u&)field_108 >> (int32u&)field_114;

		if( !fn_005433e8() )
		{
			input >> field_48
				>> (std::vector< std::string >&)*(tAccessPointer< int, int >&)( (tVectorWrapper&)field_5c ).Lock()
				>> field_74 >> field_84 >> (int32u&)field_94 >> field_98 >> field_ac;
			field_c0 = db::tID();
		}
		break;
	}
}
