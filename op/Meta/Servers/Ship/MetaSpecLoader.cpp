// Unit:      Meta/Servers/Ship/MetaSpecLoader.cpp
// Functions: 0x0058b957 to 0x0058be95, 8 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Exceptions/Validate.h"
#include "unsorted/fn_0058b434_owner.h"

// HYPOTHESIS: the owner and the parameter types; it checks two names and only reports.
// FUNCTION: STARFLEETOP 0x0058b957
void fn_0058b434_owner::fn_0058b957( const std::string& param_1, const std::string& param_2 )
{
	if( !fn_0058b568( param_1 ) )
	{
#line 432
		validate( 0 );
#line 18 "MetaSpecLoader.cpp"
	}

	if( !param_2.empty() )
	{
		if( !fn_0058b75f( param_2 ) )
		{
#line 442
			validate( 0 );
#line 27 "MetaSpecLoader.cpp"
		}
	}
}

// HYPOTHESIS: the value compared is the entry's field at +0xc, read through a folded getter.
// FUNCTION: STARFLEETOP 0x0058b9d6
int fn_0058b434_owner::fn_0058b9d6( long param_1 )
{
	int index = 0;
	std::vector< tSpecEntry >::iterator i;

	for( i = field_00.begin(); i != field_00.end(); ++i, ++index )
	{
		if( reinterpret_cast<tCurrentTime*>( i )->fn_0055f269() == param_1 )
			break;
	}

	if( i == field_00.end() )
	{
#line 470
		validate( 0 );
#line 49 "MetaSpecLoader.cpp"
		return -1;
	}

	return index;
}
