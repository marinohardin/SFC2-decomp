// Unit:      unsorted/fn_0058B394.cpp
// Functions: 0x0058b394 to 0x0058b75f, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "Common/DataStore/Streamable.h"
#include "unsorted/tSpecEntry.h"
#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/tMetaSpecLoader.h"

// The two vector destructors are claimed in unsorted/fn_00588205.cpp.
template<> std::vector< tSpecEntry >::~vector();
template<> std::vector< tFighterSpecEntry >::~vector();

// HYPOTHESIS: a 0x30-byte streamable member with nothing of its own to destroy; its class is not
// known.
class fn_0058b434_member : public nDataStore::tStreamable
{
public:
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	char pad0c[0x30 - 0x0c];
};

#include "unsorted/tCurrentTime.h"

// HYPOTHESIS: the owner is unknown; it returns a copy of the clock position at +0x20.
class fn_0058b4b8_owner
{
public:
	tCurrentTime fn_0058b4b8();
	void fn_0058b484( tCurrentTime value );

	char			pad00[0x20];
	tCurrentTime	m_20;
};

// HYPOTHESIS: the class is not known; only what its destructor destroys is declared.
class fn_0058b434_owner
{
public:
	~fn_0058b434_owner();

	std::vector< tSpecEntry >			field_00;
	std::vector< tFighterSpecEntry >	field_10;
	fn_0058b434_member					field_20;
	tMetaSpecLoader::tMetaSpecSettings	field_50;

	// HYPOTHESIS: 0x0058b4d3 is taken as this class's because the two characters it reads, at
	// +0x275 and +0x276, lie right behind field_50, which ends at +0x274.
	void fn_0058b4d3( std::string& text );

	char	field_274;
	char	field_275;	// the character that may not stand twice in a row
	char	field_276;	// the character put between two of them
};

// FUNCTION: STARFLEETOP 0x0058b434
fn_0058b434_owner::~fn_0058b434_owner()
{
}

// HYPOTHESIS: the setter of the same position; the table names no class for it.
// FUNCTION: STARFLEETOP 0x0058b484
void fn_0058b4b8_owner::fn_0058b484( tCurrentTime value )
{
	m_20 = value;
}

// FUNCTION: STARFLEETOP 0x0058b4b8
tCurrentTime fn_0058b4b8_owner::fn_0058b4b8()
{
	return m_20;
}

// FUNCTION: STARFLEETOP 0x0058b4d3
void fn_0058b434_owner::fn_0058b4d3( std::string& text )
{
	text.reserve( text.capacity() * 2 );

	std::string::iterator i = text.begin();
	bool repeated = false;

	while( i != text.end() )
	{
		if( *i == field_275 )
		{
			if( repeated )
			{
				text.insert( i, field_276 );
				i++;
				if( i == text.end() )
					break;
			}
			else
				repeated = true;
		}
		else
			repeated = false;

		i++;
	}
}
