// Unit:      unsorted/fn_0058B394.cpp
// Functions: 0x0058b394 to 0x0058b75f, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "Common/DataStore/Streamable.h"
#include "unsorted/fn_0058b434_owner.h"

// HYPOTHESIS: the class of 0x0058b394 is not known. It takes six words and stores five.
class fn_0058b394_owner
{
public:
	void fn_0058b394( long param_1, long param_2, long param_3, long param_4, long param_5, long param_6 );

	char	pad00[0x0c];
	long	field_0c;
	long	field_10;
	long	field_14;
	long	field_18;
	long	field_1c;
	long	field_20;
};

// FUNCTION: STARFLEETOP 0x0058b394
void fn_0058b394_owner::fn_0058b394( long param_1, long param_2, long param_3, long param_4, long param_5, long param_6 )
{
	field_0c = param_1;
	field_10 = param_2;
	field_14 = param_3;
	field_18 = param_4;
	field_20 = param_5;
}

// FUNCTION: STARFLEETOP 0x0058b3b9
fn_0058b434_owner::fn_0058b434_owner()
{
	field_274 = '\n';
	field_275 = '\t';
	field_276 = '0';
	field_50.fn_0058ac34();
}

// HYPOTHESIS: the owner is unknown; it returns a copy of the clock position at +0x20.
class fn_0058b4b8_owner
{
public:
	tCurrentTime fn_0058b4b8();
	void fn_0058b484( tCurrentTime value );

	char			pad00[0x20];
	tCurrentTime	m_20;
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
