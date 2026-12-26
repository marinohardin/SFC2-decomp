// Unit:      unsorted/nSwitch__tInvalidSwitchID.cpp
// Functions: 0x00726e40 to 0x00726fb0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <ios>

// MATCH-ONLY: the library's char output stream with its members only declared: ReportException calls
// the game's copies (0x0041a2f0, 0x0041a403, 0x00461164), and a member of the library's template that
// is called is also written into this unit.
namespace std
{
template<> class basic_ostream<char, char_traits<char> > : virtual public basic_ios<char, char_traits<char> >
{
public:
	explicit basic_ostream( basic_streambuf<char, char_traits<char> >* _S, bool _Isstd = false, bool _Doinit = true );
	virtual ~basic_ostream();

	basic_ostream& operator<<( basic_ostream& ( __cdecl *_F )( basic_ostream& ) )
	{
		return ( *_F )( *this );
	}
	basic_ostream& operator<<( long _X );
	basic_ostream& put( char _X );
	basic_ostream& flush()
	{
		iostate _St = goodbit;
		if ( !fail() && rdbuf()->pubsync() == -1 )
			_St |= badbit;
		setstate( _St );
		return *this;
	}
};

template<> ostream& operator<<( ostream& _O, const char* _X );
}

#include "unsorted/nSwitch__tInvalidSwitchID.h"
#include "Common/Log/LogStream.h"

// The deleting destructor and the implicit destructor, emitted with the constructor's vftable.
// FUNCTION: STARFLEETOP 0x00705d10 ??_GtInvalidSwitchID@nSwitch@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0071fd40 ??1tInvalidSwitchID@nSwitch@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00726e40
nSwitch::tInvalidSwitchID::tInvalidSwitchID( int32 switchID, const char* pFile, int32 lineNumber )
	: nException::tBaseException( "", pFile, lineNumber ),
	  field_14( switchID )
{
}

// FUNCTION: STARFLEETOP 0x00726e70
void nSwitch::tInvalidSwitchID::ReportException( const char* caughtDescription ) throw()
{
	nLog::error << "An Invalid SwitchID, " << field_14 << " was used" << std::endl
		<< "Exception Caught: " << caughtDescription << std::endl
		<< "in " << fpFileName << "(" << fLineNumber << ")" << nLog::report;
}

// FUNCTION: STARFLEETOP 0x00726fb0
const char* nSwitch::tInvalidSwitchID::GetDescription() throw()
{
	return "";
}
