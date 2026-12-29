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

// The successful path passes _Closefl (2). The compiler emits the
// library initializer too. Only _Newfl enters its locale replacement.
// HYPOTHESIS: the file pointer and close flag follow 0x00404267.
// FUNCTION: STARFLEETOP 0x0074e49d
template<> std::wfilebuf* std::basic_filebuf<unsigned short, std::char_traits<unsigned short> >::close()
{
	if (_File && !fclose(_File))
	{
		_Init(0, _Closefl);
		return this;
	}
	return 0;
}

// MATCH-ONLY: never called. Without a caller VC6 omits the
// out-of-line wide close at 0x0074e49d in this unit.
std::wfilebuf* fn_0074e49d_use(std::wfilebuf& stream)
{
	return stream.close();
}
