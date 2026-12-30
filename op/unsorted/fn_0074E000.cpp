// Unit:      unsorted/fn_0074E000.cpp
// Functions: 0x0074e000 to 0x0074e4c4, 20 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <ios>
#include <fstream>

// HYPOTHESIS: the wide counterpart of 0x004043de. The final flag registers a standard stream.
// FUNCTION: STARFLEETOP 0x0074e3fa
template<> void std::basic_ios<unsigned short, std::char_traits<unsigned short> >::init(std::wstreambuf* buffer, bool standard)
{
	_Sb = buffer;
	_Tiestr = 0;
	_Fillch = std::_Widen(' ', (unsigned short*)0);
	_Init();
	if (!_Sb)
		setstate(badbit);
	if (standard)
		_Addstd();
}

#include <streambuf>

// HYPOTHESIS: the get pointers in the wide stream buffer move in two-byte steps.
// FUNCTION: STARFLEETOP 0x0074e444
template<> void std::basic_streambuf<unsigned short, std::char_traits<unsigned short> >::gbump(int amount)
{
	*_IGcnt -= amount;
	*_IGnext += amount;
}

// HYPOTHESIS: 0x0074e000 uses the preceding wide character.
// FUNCTION: STARFLEETOP 0x0074e458
template<> unsigned short* std::basic_streambuf<unsigned short, std::char_traits<unsigned short> >::_Gndec()
{
	++*_IGcnt;
	return --*_IGnext;
}

// HYPOTHESIS: 0x0074dd78 advances the put area by a wide character count.
// FUNCTION: STARFLEETOP 0x0074e479
template<> void std::basic_streambuf<unsigned short, std::char_traits<unsigned short> >::pbump(int amount)
{
	*_IPcnt -= amount;
	*_IPnext += amount;
}

// HYPOTHESIS: the pointer returned to 0x0074deb8 precedes the two-byte advance.
// FUNCTION: STARFLEETOP 0x0074e48d
template<> unsigned short* std::basic_streambuf<unsigned short, std::char_traits<unsigned short> >::_Pninc()
{
	--*_IPcnt;
	return (*_IPnext)++;
}

// MATCH-ONLY: never called. Require the four buffer accessors above
// without instantiating unrelated stream operations.
struct fn_0074e444_use : std::wstreambuf
{
	void apply(int amount);
};

void fn_0074e444_use::apply(int amount)
{
	gbump(amount);
	_Gndec();
	pbump(amount);
	_Pninc();
}

// MATCH-ONLY: never called. Reach the protected init member at
// 0x0074e3fa without instantiating every member of basic_ios.
struct fn_0074e3fa_use : std::wios
{
	void apply(std::wstreambuf* buffer, bool standard);
};

void fn_0074e3fa_use::apply(std::wstreambuf* buffer, bool standard)
{
	init(buffer, standard);
}

#include "unsorted/fn_00404184_Locale.h"
#include "unsorted/fn_00404b1c_Streambuf.h"

template<> void std::wfilebuf::_Init( FILE* file, std::wfilebuf::_Initfl which );

// MATCH-ONLY: 0x0074e49d calls _Init, which the header defines in the class, out of line.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x0074e49d
template<> std::wfilebuf* std::wfilebuf::close()
{
	if( _File != 0 && fclose( _File ) == 0 )
	{
		_Init( 0, _Closefl );
		return this;
	}
	else
		return 0;
}
#pragma inline_depth()

// MATCH-ONLY: never called; makes VC6 emit 0x0074e49d, an inline member, in this unit.
#pragma inline_depth(0)
std::wfilebuf* fn_emit_0074e49d( std::wfilebuf* buffer )
{
	return buffer->close();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0074e4c4
template<> void std::wfilebuf::_Init( FILE* file, std::wfilebuf::_Initfl which )
{
	static mbstate_t state;
	_Closef = which == _Openfl;
	if( which == _Newfl )
	{
		_Loc.locale::~locale();
		new ( (fn_00404184_LocaleT<char>*)&_Loc ) fn_00404184_LocaleT<char>;
		_Str = 0;
	}
	( (fn_00404b1c_Streambuf*)this )->fn_00404b1c();
	_File = file;
	_State = state;
	_State0 = state;
	_Pcvt = 0;
}
