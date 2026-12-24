#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: tInput::Get is the copy in fn_0042A000.cpp (0x0042a309)
#include <vector>
#include "unsorted/tClientCharacter.h"
#include "unsorted/tAddItem.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tPreparedMissions.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/tMissionProfile.h"

namespace nDataStore
{

template<> tInput& operator>>( tInput& input, std::vector< tMissionProfile::tMissionInfo >& value );

}

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00553e9c
void tGetCharactersRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	fn_0053d6fe( output, (const fn_0042b0fd_owner&)field_18 ) << field_28;
}

// MATCH-ONLY: the vector of tIDs is read by the operator the symbol table gives for tMissionInfo.
// FUNCTION: STARFLEETOP 0x00553ed4
void tGetCharactersRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::StreamIn( input );
	( input >> (std::vector< tMissionProfile::tMissionInfo >&)field_18 ) >> field_28;
}

}

void fn_005540a7( tClientCharacter* _P, const tClientCharacter& _V );

// MATCH-ONLY: the library's _Ucopy, calling the construct helper by the name the tree gives it.
inline tClientCharacter* fn_00553f02_ucopy( const tClientCharacter* _F, const tClientCharacter* _L,
	tClientCharacter* _P )
{
	for( ; _F != _L; ++_P, ++_F )
		fn_005540a7( _P, *_F );
	return _P;
}

// HYPOTHESIS: the copy constructor of a std::vector<tClientCharacter>; the class is written out
// with the library vector's layout.
class fn_00553f02_vector
{
public:
	fn_00553f02_vector( const fn_00553f02_vector& other );

	unsigned int size() const { return first == 0 ? 0 : last - first; }

	char				allocator;
	tClientCharacter*	first;
	tClientCharacter*	last;
	tClientCharacter*	limit;
};

// FUNCTION: STARFLEETOP 0x00553f02
fn_00553f02_vector::fn_00553f02_vector( const fn_00553f02_vector& other )
{
	allocator = other.allocator;
	first = std::allocator<tClientCharacter>().allocate( other.size(), (void*)0 );
	last = fn_00553f02_ucopy( other.first, other.last, first );
	limit = last;
}

// MATCH-ONLY: the vector teardown written out; VC6 /O1 leaves std::vector's destructor out of
// line, so a vector member would compile to a jump to it.
// FUNCTION: STARFLEETOP 0x00553f6d
tAddItem::~tAddItem()
{
	tClientCharacter* last = field_08;
	for (tClientCharacter* item = field_04; item != last; ++item)
		item->~tClientCharacter();
	operator delete(field_04);
	field_04 = 0;
	field_08 = 0;
	field_0c = 0;
}

// HYPOTHESIS: the SDK's template stream operator for vectors, instanced for the vector of
// tClientCharacters that tAddItem stands for; the body is the template's.
// FUNCTION: STARFLEETOP 0x00553fa5
nDataStore::tOutput& fn_00553fa5( nDataStore::tOutput& output, const tAddItem& item )
{
	int32u size = item.field_04 == 0 ? 0 : item.field_08 - item.field_04;
	output.Write( (const byte*)&size, sizeof( size ) );

	for( const tClientCharacter* i = item.field_04; i != item.field_08; i++ )
	{
		output << *i;
	}

	return output;
}
