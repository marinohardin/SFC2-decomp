//	fn_0058b434_owner.h: the holder of the ship specification entries, declared for
//	unsorted/fn_0058B394.cpp and Meta/Servers/Ship/MetaSpecLoader.cpp.
#ifndef fn_0058b434_owner_h
#define fn_0058b434_owner_h 1

#include <string>
#include <vector>

#include "unsorted/tSpecEntry.h"
#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/tMetaSpecLoader.h"
#include "unsorted/tCurrentTime.h"

// The two vector destructors are claimed in unsorted/nAsyncShipProcedures__tInitialize_00588205.cpp.
template<> std::vector< tSpecEntry >::~vector();
template<> std::vector< tFighterSpecEntry >::~vector();
// Defined in unsorted/tHelpSettings_00604EFD.cpp.
template<> std::vector< long >& std::vector< long >::operator=( const std::vector< long >& _X );

// HYPOTHESIS: the class is not known; only what its constructor and destructor touch is declared.
class fn_0058b434_owner
{
public:
	fn_0058b434_owner();
	~fn_0058b434_owner();

	// HYPOTHESIS: the parameter and return types; 0x0058b957 calls the two and tests al.
	bool fn_0058b568( const std::string& param_1 );
	bool fn_0058b75f( const std::string& param_1 );
	void fn_0058b957( const std::string& param_1, const std::string& param_2 );
	int fn_0058b9d6( long param_1 );
	// HYPOTHESIS: the three are this class's because they step the entries at +4 by 0x304 bytes;
	// the parameter types are those their code needs. The lists hold indices into field_00.
	void fn_0058ba3c( int param_1, int param_2, std::vector< long >& param_3 );
	void fn_0058bacf( std::vector< long >& param_1, const tMetaSpecLoader::tCreateShipParams& param_2 );
	void fn_0058bbb7( std::vector< long >& param_1, const tMetaSpecLoader::tCreateShipParams& param_2 );
	// HYPOTHESIS: as above; both also read the clock position at +0x20.
	void fn_0058bcc5( std::vector< long >& param_1 );
	void fn_0058bd76( std::vector< long >& param_1 );
	// HYPOTHESIS: the parameter types; it picks an entry that fits the parameters and hands a ship
	// of it back through param_1.
	bool fn_0058be95( tShip& param_1, long param_2, tMetaSpecLoader::tCreateShipParams& param_3, bool param_4 );
	// HYPOTHESIS: the types; 0x0058be95 passes what it returns as the new ship's name.
	const std::string& fn_0058c2e5( long param_1 );
	// HYPOTHESIS: the parameter types; it collects the fighters a ship can carry.
	void fn_0058c202( const tShip& param_1, std::vector< tFighterSpecEntry >& param_2 );

	std::vector< tSpecEntry >			field_00;
	std::vector< tFighterSpecEntry >	field_10;
	tCurrentTime						field_20;
	tMetaSpecLoader::tMetaSpecSettings	field_50;

	// HYPOTHESIS: 0x0058b4d3 is taken as this class's because the two characters it reads, at
	// +0x275 and +0x276, lie right behind field_50, which ends at +0x274.
	void fn_0058b4d3( std::string& text );

	char	field_274;
	char	field_275;	// the character that may not stand twice in a row
	char	field_276;	// the character put between two of them
};

#endif	// fn_0058b434_owner_h
