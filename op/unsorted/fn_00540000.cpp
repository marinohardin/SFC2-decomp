#include <vector>
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tServCharacter.h"

// The game's out-of-line copy of the library's inline _Construct (<xmemory>) for a mission
// profile, which vector< tMissionProfile > uses to copy an element into place.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x0042c91b.
namespace std
{
// FUNCTION: STARFLEETOP 0x0054008d
template<> inline void _Construct( tMissionProfile* _P, const tMissionProfile& _V )
{
	new ((void*)_P) tMissionProfile(_V);
}
};

// The game's out-of-line copy of the library's inline _Construct (<xmemory>) for a character,
// through tServCharacter's implicit copy constructor (0x00541e73).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x0042c91b.
namespace std
{
// FUNCTION: STARFLEETOP 0x005400ba
template<> inline void _Construct( tServCharacter* _P, const tServCharacter& _V )
{
	new ((void*)_P) tServCharacter(_V);
}
};

// The member-by-member assignment of a mission entry: the base, then each member in order.
// MATCH-ONLY: written out so that it has a definition to carry its address; the original's was
// presumably the compiler's implicit one.
// FUNCTION: STARFLEETOP 0x005401e6
tMissionProfile::tMissionInfo& tMissionProfile::tMissionInfo::operator=( const tMissionInfo& source )
{
	(nDataStore::tStreamable&)*this = source;
	field_0c = source.field_0c;
	field_10 = source.field_10;
	field_20 = source.field_20;
	field_30 = source.field_30;
	return *this;
}

// The game's out-of-line copy of the library's vector::push_back (<vector>) for mission profiles;
// insert( end(), _X ) is inlined down to the call of insert( _P, 1, _X ) (0x005406e8).
// HYPOTHESIS: the element type, from the _Construct at 0x0054008d beside it.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x0042cb45.
// FUNCTION: STARFLEETOP 0x005405eb
template<> void std::vector< tMissionProfile >::push_back( const tMissionProfile& _X )
{
	insert(end(), _X);
}

// The game's out-of-line copy of the library's vector::push_back (<vector>) for characters;
// insert( end(), _X ) is inlined down to the call of insert( _P, 1, _X ) (0x0054091e).
// HYPOTHESIS: the element type, from the _Construct at 0x005400ba.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x0042cb45.
// FUNCTION: STARFLEETOP 0x005406d7
template<> void std::vector< tServCharacter >::push_back( const tServCharacter& _X )
{
	insert(end(), _X);
}

// The game's instantiation of the SDK's vector write for character scores (tTeamInfo::StreamOut,
// 0x00540cc1).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; inline, as
// tTeamInfo.cpp instantiates the same template, and the pointer below emits it out of line.
namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x00540da2
template<> inline tOutput& operator<<( tOutput& output, const std::vector< tCharacterScore >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tCharacterScore >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

// MATCH-ONLY: never called; it makes VC6 emit 0x00540da2 out of line.
tOutput& (*g_fn_00540da2)( tOutput&, const std::vector< tCharacterScore >& ) = &operator<<;

};

// The game's out-of-line copy of the library's vector::push_back (<vector>) for character scores;
// insert( end(), _X ) is inlined down to the call of insert( _P, 1, _X ) (0x00540fd5).
// HYPOTHESIS: the element type, from the reader of vector< tCharacterScore > (0x00540df8) before
// it, whose template pushes back each element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x0042cb45.
// FUNCTION: STARFLEETOP 0x00540f6d
template<> void std::vector< tCharacterScore >::push_back( const tCharacterScore& _X )
{
	insert(end(), _X);
}

// MATCH-ONLY: the callers of the three push_back copies are in other units; taking their
// addresses keeps the specializations above out of line in this unit.
void fn_005406d7_user( std::vector< tMissionProfile >* profiles, const tMissionProfile& profile,
	std::vector< tServCharacter >* characters, const tServCharacter& character,
	std::vector< tCharacterScore >* scores, const tCharacterScore& score )
{
	void (std::vector< tCharacterScore >::*addScore)( const tCharacterScore& ) = &std::vector< tCharacterScore >::push_back;
	(scores->*addScore)( score );
	void (std::vector< tMissionProfile >::*addProfile)( const tMissionProfile& ) = &std::vector< tMissionProfile >::push_back;
	(profiles->*addProfile)( profile );
	void (std::vector< tServCharacter >::*addCharacter)( const tServCharacter& ) = &std::vector< tServCharacter >::push_back;
	(characters->*addCharacter)( character );
}
