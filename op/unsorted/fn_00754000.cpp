// Unit:      unsorted/fn_00754000.cpp
// Functions: 0x00754045 to 0x00754f9a, 37 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <errno.h>
#include <locale>
#include <stdio.h>
#include "unsorted/fn_00405f77_assign.h"
#include "unsorted/fn_00406540_Iter.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/fn_00402b90_Obj.h"
#include "unsorted/fn_00402b22_Inner.h"
#include "unsorted/fn_00402b73_Src.h"
#include "unsorted/fn_00754586_facets.h"

char* fn_004069bb(const char* s);

// The library's use_facet for ctype<char>, by the name 0x00404b5e is claimed under.
const std::ctype<char>& fn_00404b5e(const std::locale&, const std::ctype<char>*, bool);

// Defined in fn_00756000.cpp.
template<> std::_Mpunct<char>::_Mpunct(size_t, bool);

extern fn_00402b90_Obj* g_00c807e0;
extern fn_00402b90_Obj* g_00c807e4;

// HYPOTHESIS: the exit-time release of the facet registered at 0x00753bfb.
// FUNCTION: STARFLEETOP 0x00754045
void fn_00754045()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c807e0)->fn_00402b3a();
	g_00c807e0 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x00753c49.
// FUNCTION: STARFLEETOP 0x00754092
void fn_00754092()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c807e4)->fn_00402b3a();
	g_00c807e4 = 0;
}

// Defined below; declared before its first use.
template<> inline void std::string::resize(size_type);

// FUNCTION: STARFLEETOP 0x00754496
template<> inline std::string std::collate<char>::do_transform(const char* first, const char* last) const
{
	std::string result;
	size_t size = last - first;
	for (size_t count = size; ; count = size - result.size())
	{
		result.append(count, '\0');
		size = std::_Strxfrm(result.begin(), result.end(), first, last, &_Coll);
		if (result.size() >= size)
			break;
	}
	result.resize(size);
	return (result);
}

// MATCH-ONLY: emit only do_transform at 0x00754496. Instantiating the whole class would also emit
// its constructors.
struct fn_emit_00754496 : std::collate<char>
{
	std::string emit(const char* first, const char* last) const;
};

std::string fn_emit_00754496::emit(const char* first, const char* last) const
{
	typedef std::collate<char> tFacet;
	return this->tFacet::do_transform(first, last);
}

// FUNCTION: STARFLEETOP 0x00754586
template<> inline std::string std::messages<char>::do_get(catalog, int,
	int message, const std::string& fallback) const
{
	if (message == 0)
		return (_No);
	else if (message == 1)
		return (_Yes);
	else
		return (fallback);
}

// FUNCTION: STARFLEETOP 0x007545f7
template<> inline fn_00754586_Iter std::money_get<char, fn_00754586_Iter>::do_get(fn_00754586_Iter first,
	fn_00754586_Iter last, bool international, std::ios_base& stream, std::ios_base::iostate& state, long double& value) const
{
	std::string field = _Getmfld(first, last, international, stream);
	if (first == last)
		state |= std::ios_base::eofbit;
	if (field.size() == 0)
		state |= std::ios_base::failbit;
	else
	{
		std::string digits;
		digits.reserve(field.size());
		for (size_t i = 0; i < field.size(); ++i)
			digits += (char)field[i];
		const char* text = digits.c_str();
		char* end;
		errno = 0;
		// MATCH-ONLY: _Stof is the name 0x0074d173 is claimed under; the result is stored as a double.
		const long double result = _Stof(text, &end, 0);
		if (end == text || errno != 0)
			state |= std::ios_base::failbit;
		else
			value = result;
	}
	return (first);
}

// FUNCTION: STARFLEETOP 0x00754725
template<> inline fn_00754586_Iter std::money_get<char, fn_00754586_Iter>::do_get(fn_00754586_Iter first,
	fn_00754586_Iter last, bool international, std::ios_base& stream, std::ios_base::iostate& state, std::string& value) const
{
	std::string field = _Getmfld(first, last, international, stream);
	if (first == last)
		state |= std::ios_base::eofbit;
	if (field.size() == 0)
		state |= std::ios_base::failbit;
	else
		value = field;
	return (first);
}

// MATCH-ONLY: emit only the two do_get overloads at 0x007545f7 and 0x00754725.
struct fn_emit_007545f7 : std::money_get<char, fn_00754586_Iter>
{
	fn_00754586_Iter emit(fn_00754586_Iter first, fn_00754586_Iter last, std::ios_base& stream,
		std::ios_base::iostate& state, long double& value, std::string& text) const;
};

fn_00754586_Iter fn_emit_007545f7::emit(fn_00754586_Iter first, fn_00754586_Iter last, std::ios_base& stream,
	std::ios_base::iostate& state, long double& value, std::string& text) const
{
	typedef std::money_get<char, fn_00754586_Iter> tFacet;
	this->tFacet::do_get(first, last, false, stream, state, value);
	return this->tFacet::do_get(first, last, false, stream, state, text);
}

// FUNCTION: STARFLEETOP 0x007547af
template<> inline fn_007547af_Iter std::money_put<char, fn_007547af_Iter>::do_put(fn_007547af_Iter out,
	bool international, std::ios_base& stream, char fill, long double value) const
{
	bool negative = false;
	if (value < 0)
		negative = true, value = -value;
	size_t exponent;
	for (exponent = 0; 1e35 <= value && exponent < 5000; exponent += 10)
		value /= 1e10;
	std::string digits;
	char buffer[40];
	int count = sprintf(buffer, "%.0Lf", value);
	for (int i = 0; i < count; ++i)
		digits += (char)buffer[i];
	digits.append(exponent, '0');
	// MATCH-ONLY: the iterator's operator*, which returns itself, makes VC6 copy the result
	// instead of building it in place.
	return (*_Putmfld(out, international, stream, fill, negative, digits));
}

// FUNCTION: STARFLEETOP 0x007548d9
template<> inline fn_007547af_Iter std::money_put<char, fn_007547af_Iter>::do_put(fn_007547af_Iter out,
	bool international, std::ios_base& stream, char fill, const std::string& value) const
{
	// MATCH-ONLY: the library's getloc by the name 0x00402b73 is claimed under.
	const std::ctype<char>& ctype = fn_00404b5e(((const fn_00402b73_Src&)stream).fn_00402b73(), 0, true);
	const char* text = value.c_str();
	bool negative = false;
	if (*text == '-')
		negative = true, ++text;
	size_t count;
	for (count = 0; ctype.is(std::ctype_base::digit, text[count]); ++count)
		;
	std::string digits(text, count);
	if (count == 0)
		digits.append(1, '0');
	// MATCH-ONLY: operator* as in the overload above.
	return (*_Putmfld(out, international, stream, fill, negative, digits));
}

// MATCH-ONLY: emit only the two do_put overloads at 0x007547af and 0x007548d9.
struct fn_emit_007547af : std::money_put<char, fn_007547af_Iter>
{
	fn_007547af_Iter emit(fn_007547af_Iter out, std::ios_base& stream, long double value,
		const std::string& text) const;
};

fn_007547af_Iter fn_emit_007547af::emit(fn_007547af_Iter out, std::ios_base& stream, long double value,
	const std::string& text) const
{
	typedef std::money_put<char, fn_007547af_Iter> tFacet;
	this->tFacet::do_put(out, false, stream, ' ', value);
	return this->tFacet::do_put(out, false, stream, ' ', text);
}

// FUNCTION: STARFLEETOP 0x007549f5
bool tFx_Base::vfunction6()
{
	// MATCH-ONLY: the byte is returned as it is; a char converted to bool is compared with 0.
	return *(bool*)&field_0d;
}

// FUNCTION: STARFLEETOP 0x00754a65
template<> inline std::string std::_Mpunct<char>::do_negative_sign() const
{
	return (std::string(_Mns));
}

// FUNCTION: STARFLEETOP 0x00754a9b
tID tEntityShip::fn_00754a9b()
{
	return fID;
}

// MATCH-ONLY: the library iterator's operator*, calling _Peek (0x00405fdf) by the name equal uses.
inline char fn_emit_00754a9f(const fn_00754586_Iter& position)
{
	if (!((const fn_00406540_Iter&)position)._Got)
		((fn_00406540_Iter*)&position)->fn_00405fdf();
	return ((const fn_00406540_Iter&)position)._Val;
}

// FUNCTION: STARFLEETOP 0x00754a9f
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_time(fn_00754586_Iter first,
	fn_00754586_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time) const
{
	state |= _Getint(first, last, 0, 23, time->tm_hour);
	if (state != std::ios_base::goodbit || fn_emit_00754a9f(first) != ':')
		state |= std::ios_base::failbit;
	else
		state |= _Getint(++first, last, 0, 59, time->tm_min);
	if (state != std::ios_base::goodbit || fn_emit_00754a9f(first) != ':')
		state |= std::ios_base::failbit;
	else
		state |= _Getint(++first, last, 0, 59, time->tm_sec);
	return (first);
}

// FUNCTION: STARFLEETOP 0x00754b50
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_date(fn_00754586_Iter first,
	fn_00754586_Iter last, std::ios_base& stream, std::ios_base::iostate& state, tm* time) const
{
	first = do_get_monthname(first, last, stream, state, time);
	if (state != std::ios_base::goodbit || fn_emit_00754a9f(first) != ' ')
		state |= std::ios_base::failbit;
	else
		state |= _Getint(++first, last, 1, 31, time->tm_mday);
	if (state != std::ios_base::goodbit || fn_emit_00754a9f(first) != ',')
		state |= std::ios_base::failbit;
	else if (++first == last || fn_emit_00754a9f(first) != ' ')
		state |= std::ios_base::failbit;
	else
		first = do_get_year(++first, last, stream, state, time);
	if (first == last)
		state |= std::ios_base::eofbit;
	return (first);
}

// FUNCTION: STARFLEETOP 0x00754c65
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_weekday(fn_00754586_Iter first,
	fn_00754586_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time) const
{
	int index = fn_0040619c(first, last, (size_t)0, _Days);
	if (index < 0)
		state |= std::ios_base::failbit;
	else
		time->tm_wday = index >> 1;
	return (first);
}

// FUNCTION: STARFLEETOP 0x00754ca3
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_monthname(fn_00754586_Iter first,
	fn_00754586_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time) const
{
	int index = fn_0040619c(first, last, (size_t)0, _Months);
	if (index < 0)
		state |= std::ios_base::failbit;
	else
		time->tm_mon = index >> 1;
	return (first);
}

// FUNCTION: STARFLEETOP 0x00754ce1
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_year(fn_00754586_Iter first,
	fn_00754586_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time) const
{
	int year;
	state |= _Getint(first, last, 0, 2035, year);
	if (state & std::ios_base::failbit)
		;
	else if (1900 <= year)
		year -= 1900;
	else if (2035 - 1900 < year)
		state |= std::ios_base::failbit;
	if (!(state & std::ios_base::failbit))
		time->tm_year = year;
	return (first);
}

// FUNCTION: STARFLEETOP 0x00754d47
template<> inline fn_007547af_Iter std::time_put<char, fn_007547af_Iter>::do_put(fn_007547af_Iter out,
	std::ios_base&, const tm* time, char specifier, char modifier) const
{
	char format[] = "!%x\0";
	std::string text;
	size_t count;
	if (modifier == '\0')
		format[2] = specifier;
	else
		format[2] = modifier, format[3] = specifier;
	for (size_t size = 16; ; size *= 2)
	{
		text.append(size, '\0');
		if (0 < (count = _Strftime(text.begin(), text.size(), format, time, _Tnames._Getptr())))
			break;
	}
	for (const char* next = text.begin(); 0 < --count; )
	{
		char ch = *++next;
		*out++ = ch;
	}
	return (out);
}

// MATCH-ONLY: emit only do_put at 0x00754d47.
struct fn_emit_00754d47 : std::time_put<char, fn_007547af_Iter>
{
	fn_007547af_Iter emit(fn_007547af_Iter out, std::ios_base& stream, const tm* time) const;
};

fn_007547af_Iter fn_emit_00754d47::emit(fn_007547af_Iter out, std::ios_base& stream, const tm* time) const
{
	typedef std::time_put<char, fn_007547af_Iter> tFacet;
	return this->tFacet::do_put(out, stream, time, 'x', '\0');
}

// HYPOTHESIS: 0x00754100 installs the messages<char> table at 0x007bd930.
// FUNCTION: STARFLEETOP 0x00754e43
template<> inline std::messages<char>::~messages()
{
	delete[] _No;
	delete[] _Yes;
}

// MATCH-ONLY: emit the ordinary messages destructor at 0x00754e43 in this unit.
template class std::messages<char>;

// HYPOTHESIS: the facet's own destructor is compiler-made; the table at 0x007bd8e4
// identifies the deleting destructor at 0x00754e66.
// FUNCTION: STARFLEETOP 0x00754e66 ??_G?$moneypunct@D$0A@@std@@UAEPAXI@Z

// HYPOTHESIS: the table at 0x007bd898 identifies the narrow time_get facet.
// FUNCTION: STARFLEETOP 0x00754e9e
template<> inline std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >::~time_get()
{
	delete[] _Days;
	delete[] _Months;
}

// MATCH-ONLY: emit the ordinary time_get destructor at 0x00754e9e in this unit.
template class std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >;

// HYPOTHESIS: both moneypunct variants share the base table at 0x007bd958.
// FUNCTION: STARFLEETOP 0x00754efc
template<> inline std::_Mpunct<char>::~_Mpunct()
{
	delete[] _Mgr;
	delete[] _Mcs;
	delete[] _Mps;
	delete[] _Mns;
}

// MATCH-ONLY: the facet table of moneypunct, for its deleting destructor and the thunk to
// ~_Mpunct at 0x00754ef7.
// FUNCTION: STARFLEETOP 0x00754ef7 ??1?$moneypunct@D$0A@@std@@UAE@XZ
template class std::moneypunct<char, false>;

// MATCH-ONLY: emit only the destructor. fn_00756000.cpp owns _Makpat.
void fn_emit_00754efc(std::_Mpunct<char>* facet)
{
	typedef std::_Mpunct<char> tFacet;
	facet->tFacet::~tFacet();
}

#include <string>

// FUNCTION: STARFLEETOP 0x00754f4c
template<> inline void std::string::resize(size_type count)
{
	if (count <= _Len)
		erase(count);
	else
		append(count - _Len, '\0');
}

// MATCH-ONLY: taking the address emits the one-argument resize at 0x00754f4c.
void (std::string::*g_fn_00754f4c)(std::string::size_type) = &std::string::resize;

// FUNCTION: STARFLEETOP 0x00754f72
template<> void std::messages<char>::_Init(const std::_Locinfo& info)
{
	// MATCH-ONLY: the narrow copy at 0x004069bb is claimed with one parameter, but
	// this caller passes the null type tag as the library's _Maklocstr does.
	_No = ((char* (*)(const char*, char*))fn_004069bb)(info._Getno(), (char*)0);
	_Yes = ((char* (*)(const char*, char*))fn_004069bb)(info._Getyes(), (char*)0);
}
