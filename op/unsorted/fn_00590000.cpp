// Unit:      unsorted/fn_00590000.cpp
// Functions: 0x00590400 to 0x00590a34, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

char fn_0040503b( const std::string& param_1, char* param_2 );

// The twenty names the lookup walks.
extern char* g_00869c64[20];

// HYPOTHESIS: the class is not known; the function takes a this it never reads.
class fn_00590728_owner
{
public:
	int fn_00590728( const std::string& param_1 );
};

// FUNCTION: STARFLEETOP 0x00590728
int fn_00590728_owner::fn_00590728( const std::string& param_1 )
{
	for( int i = 0; i < 20; i++ )
	{
		if( fn_0040503b( param_1, g_00869c64[i] ) )
			return i;
	}

	return -1;
}
