//	tPreparedMissions.cpp

// MATCH-ONLY: StreamIn calls the out-of-line copy of tInput::Get (0x0042a309).
#define DATASTORE_OUT_OF_LINE_GET
// MATCH-ONLY: this unit emits the compiler's own destructor (0x0053ebd1).
#define TPREPAREDMISSIONS_IMPLICIT_DESTRUCTOR
#define FN_0042B0FD_OWNER_VECTOR_DESTRUCTOR
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"

#include "unsorted/fn_00402fe2_sstream.h"

#include "unsorted/tPreparedMissions.h"
#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/fn_0053f5ad_owner.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00573a8a_Object.h"

using nException::tBaseException;

// Defined in unsorted/fn_0053F000.cpp.
namespace nDataStore
{
tInput& operator>>( tInput& input, std::vector< fn_0053f491_elem >& value );
tInput& operator>>( tInput& input, std::vector< fn_0054340c_owner >& value );
}

// 0x0053d754, unclaimed; declared as unsorted/fn_0055921A.cpp calls it.
nDataStore::tInput& fn_0053d754( nDataStore::tInput& input, fn_0042b0fd_owner& value );

// The SDK's inline destructors of the buffer and its writer, expanded into the SQL functions below
// as in the original. MATCH-ONLY: tBuffer::Clear is not defined here, because the SQL functions
// call its out-of-line copy (0x0053efc7) and VC6 expands some of the calls when it sees the body.
inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

// MATCH-ONLY: the linker folded this destructor with the one claimed on fn_005717f7_vector
// (0x00571a7a); the SQL functions call it under that name.
template<> inline std::vector< byte >::~vector()
{
	( (fn_005717f7_vector*)this )->fn_005717f7_vector::~fn_005717f7_vector();
}

inline nDataStore::tBuffer::~tBuffer()
{
}

#include "unsorted/fn_0053ec2d_Object.h"
#include "unsorted/fn_0053f491_elem.h"
#include "unsorted/fn_0053f491_owner.h"
#include "unsorted/fn_0054340c_owner.h"

// Defined in unsorted/fn_0053F000.cpp (0x0053f4ea).
template<> std::vector< tServCharacter >::~vector();

// MATCH-ONLY: the originals are the library's own destructors; the casts call them by the names
// they are claimed under (0x0053f491, 0x0053f4ea).
template<> inline std::vector< fn_0053f491_elem >::~vector()
{
	( (fn_0053f491_owner*)this )->fn_0053f491();
}

typedef std::vector< tServCharacter > fn_0053f4ea_vector;
template<> inline std::vector< fn_0054340c_owner >::~vector()
{
	( (fn_0053f4ea_vector*)this )->fn_0053f4ea_vector::~fn_0053f4ea_vector();
}

// Defined in unsorted/fn_0053F000.cpp.
template<> void std::vector< fn_0053f491_elem >::assign( const_iterator _F, const_iterator _L );

// FUNCTION: STARFLEETOP 0x0053eb2a
tPreparedMissions::tPreparedMissions()
	: fHaveTriggeredMission( false ), fNearbyHumanIDs( std::allocator< nDatabase::tID >() ), fNumHumanPlayers( 0 ), fX( 0 ), fY( 0 )
{
	fObjectVersion = 1;
}

// The compiler's own destructor, emitted with the vftable the constructor stores.
// FUNCTION: STARFLEETOP 0x0053ebb5 ??_GtPreparedMissions@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0053ebd1 ??1tPreparedMissions@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0053ec2d
fn_0053ec2d_Object::fn_0053ec2d_Object( unsigned long a, bool b )
	: m00( a )
	, m04( b )
{
}

// FUNCTION: STARFLEETOP 0x0053ec3f
void tPreparedMissions::StreamOut( nDataStore::tOutput& output ) const
{
	tDatabaseObject::StreamOut( output );

	nDataStore::tOutput& stream = output << fCharacterID << fMissionProfiles;
	stream << fHaveTriggeredMission;
	fn_0053d6fe( stream << fNearbyCharacters, fNearbyHumanIDs ) << fNumHumanPlayers << fX << fY;
}

// FUNCTION: STARFLEETOP 0x0053ecc1
void tPreparedMissions::StreamIn( nDataStore::tInput& input )
{
	tDatabaseObject::StreamIn( input );

	iObjectVersion version = fObjectVersion;
	fObjectVersion = 1;

	// HYPOTHESIS: the casts; the three numbers are read through the signed reader (0x00535998).
	switch( version )
	{
	case 1:
		{
			nDataStore::tInput& stream = input >> fCharacterID >> fMissionProfiles;
			stream >> fHaveTriggeredMission;
			fn_0053d754( stream >> fNearbyCharacters, fNearbyHumanIDs )
				>> (int32s&)fNumHumanPlayers >> (int32s&)fX >> (int32s&)fY;
		}
		break;
	case 0:
		{
			nDataStore::tInput& stream = input >> fCharacterID >> fMissionProfiles;
			stream >> fHaveTriggeredMission;
			stream >> fNearbyCharacters >> (int32s&)fNumHumanPlayers >> (int32s&)fX >> (int32s&)fY;

			// HYPOTHESIS: the class fn_0053f25c_owner is tPreparedMissions; both are claimed on it.
			( (fn_0053f25c_owner*)this )->fn_0053f2fd();
			( (fn_0053f25c_owner*)this )->fn_0053f30f();
		}
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0053edc7
tPreparedMissions& tPreparedMissions::operator=( const tPreparedMissions& other )
{
	if( this != &other )
	{
		tDatabaseObject::operator=( other );
		fCharacterID = other.fCharacterID;
		fMissionProfiles.assign( other.fMissionProfiles.begin(), other.fMissionProfiles.end() );
		fHaveTriggeredMission = other.fHaveTriggeredMission;
		fNearbyCharacters.assign( other.fNearbyCharacters.begin(), other.fNearbyCharacters.end() );
		fNearbyHumanIDs.fn_0053f46d( other.fNearbyHumanIDs.m_04, other.fNearbyHumanIDs.m_08 );
		fNumHumanPlayers = other.fNumHumanPlayers;
		fX = other.fX;
		fY = other.fY;
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x0053ee4c
void tPreparedMissions::SQLFillInsertStream( std::stringstream* SQL, bool lastOne )
{
	nDataStore::tBuffer buffer;
	nDataStore::tOutput output( &buffer );

	tDatabaseObject::SQLFillInsertStream( SQL );

	// MATCH-ONLY: the linker folded tID::GetObjectID with tBaseException::GetFile (0x006fd600, both
	// return the field at +0x0c), and the symbol table gives the address the latter's name.
	*SQL << (int32u)( (tBaseException&)fCharacterID ).tBaseException::GetFile() << ", ";

	output << fMissionProfiles;
	fn_00573882()->fn_00573978( SQL, &buffer, 0 );
	buffer.Clear();

	*SQL << fHaveTriggeredMission << ", ";

	output << fNearbyCharacters;
	fn_00573882()->fn_00573978( SQL, &buffer, 0 );
	buffer.Clear();

	fn_0053d6fe( output, fNearbyHumanIDs );
	fn_00573882()->fn_00573978( SQL, &buffer, 0 );
	buffer.Clear();

	// HYPOTHESIS: the casts; the three numbers are written as signed ones (0x0041a2f0).
	*SQL << (int32s)fNumHumanPlayers << ", " << (int32s)fX << ", " << (int32s)fY << ") ";
}

namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x0053efc7
void tBuffer::Clear()
{
	fn_0053f5ad_owner* bytes = (fn_0053f5ad_owner*)&fBuffer;
	bytes->fn_0053f5ad( bytes->m_04, bytes->end() );
}

}

// FUNCTION: STARFLEETOP 0x0053efd6
void tPreparedMissions::SQLFillUpdateStream( std::stringstream* SQL, bool lastOne )
{
	nDataStore::tBuffer buffer;
	nDataStore::tOutput output( &buffer );

	tDatabaseObject::SQLFillUpdateStream( SQL, lastOne );

	// MATCH-ONLY: GetFile stands for tID::GetObjectID, as in SQLFillInsertStream.
	*SQL << "CharacterID="
		 << (int32u)( (tBaseException&)fCharacterID ).tBaseException::GetFile() << ", ";

	output << fMissionProfiles;
	fn_00573882()->fn_00573a8a( SQL, "MissionProfilesSize", "MissionProfiles", buffer, 0 );
	buffer.Clear();

	*SQL << "HaveTriggeredMission=" << fHaveTriggeredMission << ", ";

	output << fNearbyCharacters;
	fn_00573882()->fn_00573a8a( SQL, "NearbyCharactersSize", "NearbyCharacters", buffer, 0 );
	buffer.Clear();

	fn_0053d6fe( output, fNearbyHumanIDs );
	fn_00573882()->fn_00573a8a( SQL, "NearbyHumanIDsSize", "NearbyHumanIDs", buffer, 0 );
	// MATCH-ONLY: buffer.Clear(), which the original expanded only here, down to the call of the
	// clear() of the vector at +0x08; that one is claimed on fn_0053f5ad_owner (0x0053f461).
	( (fn_0053f5ad_owner*)( (char*)&buffer + 0x08 ) )->fn_0053f461();

	// HYPOTHESIS: the casts, as in SQLFillInsertStream.
	*SQL << "NumHumanPlayers=" << (int32s)fNumHumanPlayers << ", X=" << (int32s)fX
		 << ", Y=" << (int32s)fY << " ";
}

// FUNCTION: STARFLEETOP 0x0053f223
const char* tPreparedMissions::SQLTableName() const
{
	return "PreparedMissions";
}

// FUNCTION: STARFLEETOP 0x0053f229
const char* tPreparedMissions::SQLFieldNames() const
{
	return " ( ID, Locked, LockID, CharacterID, MissionProfilesSize, MissionProfiles, HaveTriggeredMission, NearbyCharactersSize, NearbyCharacters, NearbyHumanIDsSize, NearbyHumanIDs, NumHumanPlayers, X, Y ) ";
}

// The adjustor thunk of the deleting destructor, in the stream base's vftable.
// FUNCTION: STARFLEETOP 0x00540bf7 ??_EtPreparedMissions@@W7AEPAXI@Z
