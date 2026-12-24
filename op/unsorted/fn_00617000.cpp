// Unit:      unsorted/fn_00617000.cpp
// Functions: 0x00617055 to 0x00617fb0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>

// HYPOTHESIS: the context and the thrown type that 0x00616fd0 uses (unsorted/fn_00616000.cpp).
class fn_00619a20_Context
{
public:
	fn_00619a20_Context();
	long fA;
	long fB;
	long fC;
	char fD;
};

class fn_00616000_Error
{
public:
	fn_00616000_Error( const char* pName, const fn_00619a20_Context& context );
	fn_00616000_Error( const fn_00616000_Error& other );
	virtual ~fn_00616000_Error();
	virtual const char* v1();
	char fData[0x18];
};

void fn_006123b0( const char* pText );

// HYPOTHESIS: the value kept in the map; 0x00614270 is its destructor.
class fn_00614270_Entry
{
public:
	~fn_00614270_Entry();
};

// HYPOTHESIS: the owner is not known; a member, as 0x00616fd0 is.
class fn_006172c0_owner
{
public:
	void fn_006172c0( std::map< long, long >* pEntries );
};

// The analysis ends this function inside its catch block, as 0x00616fd0's.
// FUNCTION: STARFLEETOP 0x006172c0
void fn_006172c0_owner::fn_006172c0( std::map< long, long >* pEntries )
{
	try
	{
		if ( pEntries == 0 )
			throw fn_00616000_Error( "oldMap", fn_00619a20_Context() );
		std::map< long, long >::iterator it = pEntries->begin();
		while ( it != pEntries->end() )
		{
			if ( ( *it ).second != 0 )
				delete (fn_00614270_Entry*)( *it ).second;
			it = pEntries->erase( it );
		}
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
}
