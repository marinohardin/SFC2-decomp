// Unit:      unsorted/fn_00530B70.cpp
// Functions: 0x00530b70 to 0x00530c03, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <sstream>

#include "unsorted/C_00530b76.h"
#include "unsorted/fn_00403d05_String.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)
template<> std::string std::stringstream::str() const;
template<> std::string::size_type std::string::find_last_of( const char* _S, size_type _P, size_type _N ) const;

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00530b70_owner
{
public:
	int fn_00530b70();
};

// FUNCTION: STARFLEETOP 0x00530b70
int fn_00530b70_owner::fn_00530b70()
{
	return 0x80;
}

// FUNCTION: STARFLEETOP 0x00530b76
C_00530b76::C_00530b76() : m_000(0)
{
	for (int i = 0; i < 62; i++)
	{
		m_004[i] = 0;
		m_0fc[i] = "";
	}
}

// FUNCTION: STARFLEETOP 0x00530bed
C_00530b76::~C_00530b76()
{
	// The strings are destroyed by the compiler's member destruction.
}

// MATCH-ONLY: the library's inline string::find(const char*, pos), for 0x00530c03: its three
// argument form is claimed on a stand-in class.
static inline size_t FindMark( const std::string& aLine, const char* _S, size_t _P = 0 )
{
	return ( (const fn_00403d05_String *)&aLine )->fn_00403d05( _S, _P, std::char_traits<char>::length( _S ) );
}

// Splits a text into lines of at most 500 characters. A line ends at the first of eleven marks,
// whose number is the seconds the next line waits, or at the last space.
// FUNCTION: STARFLEETOP 0x00530c03
void C_00530b76::fn_00530c03(std::string aText)
{
	std::string text;
	std::stringstream stream;
	fn_00404e8a( stream, aText ) << "[0]";
	text = stream.str();

	int start = 0;
	int length = text.size();
	int time = 0;

	// The original goes on while the lines are full, and stops only while there is room; kept.
	while( start < length - 1 || m_000 >= 62 )
	{
		std::string line = "";
		int stop = start + 500;
		if( stop >= length )
			stop = length;
		line = text.substr( start, stop - start );

		int marks[11];
		marks[0] = FindMark( line, "[0]" );
		marks[1] = FindMark( line, "[1]" );
		marks[2] = FindMark( line, "[2]" );
		marks[3] = FindMark( line, "[3]" );
		marks[4] = FindMark( line, "[4]" );
		marks[5] = FindMark( line, "[5]" );
		marks[6] = FindMark( line, "[6]" );
		marks[7] = FindMark( line, "[7]" );
		marks[8] = FindMark( line, "[8]" );
		marks[9] = FindMark( line, "[9]" );
		marks[10] = FindMark( line, "[10]" );

		int first = -1;
		for( int i = 0; i < 11; i++ )
		{
			if( marks[i] != -1 )
			{
				if( first == -1 )
					first = i;
				else if( marks[i] < marks[first] )
					first = i;
			}
		}

		if( first == -1 )
		{
			int end = line.size();
			end = line.find_last_of( " ", end );
			if( end == -1 )
				end = line.size();
			line = line.substr( 0, end );
			start = start + end + 1;
		}
		else
		{
			int end = start + marks[first];
			line = line.substr( 0, marks[first] );
			start = end + 3;
			time = first * 1000;
		}

		if( m_000 > 0 )
			time += m_004[m_000];
		if( m_000 + 1 < 62 )
			m_004[m_000 + 1] = time;
		m_0fc[m_000] = line;
		m_000++;
	}
}
