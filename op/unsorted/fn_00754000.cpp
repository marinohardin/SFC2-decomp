// Unit:      unsorted/fn_00754000.cpp
// Functions: 0x00754045 to 0x00754f9a, 37 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
// MATCH-ONLY: the original's _Timevec releases its block with operator delete (0x00754edd), where
// this compiler's header writes free.
#define free(pointer) operator delete(pointer)
#include <xlocale>
// MATCH-ONLY: <locale> itself uses this instance, so the specialization at 0x007560cd is declared before it.
namespace std
{
template<class _E> class collate;
template<> const collate<char>& use_facet(const locale&, const collate<char>*, bool);
}
#include <locale>
#undef free
#include "unsorted/fn_00405f77_assign.h"
#include "unsorted/fn_00406540_Iter.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/fn_00402b90_Obj.h"
#include "unsorted/fn_00402b22_Inner.h"
#include "unsorted/fn_00402b73_Src.h"
#include "unsorted/fn_007547af_money_put.h"
#include "unsorted/fn_00754586_facets.h"

char* fn_004069bb(const char* s);

// The library's use_facet for ctype<char>, by the name 0x00404b5e is claimed under.
const std::ctype<char>& fn_00404b5e(const std::locale&, const std::ctype<char>*, bool);

// Defined in fn_00756000.cpp.
template<> std::_Mpunct<char>::_Mpunct(size_t, bool);
namespace std
{
template<> const moneypunct<char, false>& use_facet(
	const locale&, const moneypunct<char, false>*, bool);
template<> const moneypunct<char, true>& use_facet(
	const locale&, const moneypunct<char, true>*, bool);
}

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

typedef std::money_get<char, fn_00754586_Iter> fn_00754100_MoneyGet;
typedef std::money_put<char, fn_007547af_Iter> fn_00754100_MoneyPut;
typedef std::moneypunct<char, false> fn_00754100_Moneypunct;
typedef std::moneypunct<char, true> fn_00754100_MoneypunctIntl;
typedef std::time_get<char, fn_00754586_Iter> fn_00754100_TimeGet;
typedef std::time_put<char, fn_007547af_Iter> fn_00754100_TimePut;
typedef std::time_put<wchar_t, std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > > fn_00754100_WideTimePut;

// The library's use_facet for each narrow facet, defined in fn_00756000.cpp, and the wide
// time_put's _Init, defined in fn_00750000.cpp (0x0075072e).
namespace std
{
template<> const messages<char>& use_facet(const locale&, const messages<char>*, bool);
template<> const fn_00754100_MoneyGet& use_facet(const locale&, const fn_00754100_MoneyGet*, bool);
template<> const fn_00754100_MoneyPut& use_facet(const locale&, const fn_00754100_MoneyPut*, bool);
template<> const fn_00754100_TimeGet& use_facet(const locale&, const fn_00754100_TimeGet*, bool);
template<> const fn_00754100_TimePut& use_facet(const locale&, const fn_00754100_TimePut*, bool);
template<> void time_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > >::_Init(const _Locinfo&);
}

// Members of these facets that are defined further down, declared before their first use.
template<> int std::collate<char>::do_compare(const char*, const char*, const char*, const char*) const;
template<> long std::collate<char>::do_hash(const char*, const char*) const;
template<> inline std::messages<char>::~messages();
template<> inline std::_Mpunct<char>::~_Mpunct();
template<> inline std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >::~time_get();
template<> inline std::time_put<char, fn_007547af_Iter>::~time_put();

// MATCH-ONLY: the linker folded the narrow time_put's _Init with the wide one, whose name the call has.
struct fn_emit_00754100 : fn_00754100_WideTimePut
{
	void emit(const std::_Locinfo& info) { _Init(info); }
};

template<> inline void std::time_put<char, fn_007547af_Iter>::_Init(const std::_Locinfo& info)
{
	((fn_emit_00754100*)this)->emit(info);
}

// Adds one facet when its own category is asked for: a new one, or the one the source locale holds.
#define fn_00754100_ADD(Facet) \
	if ((((1 << Facet::_Getcat()) >> 1) & categories) == 0) \
		; \
	else if (source == 0) \
		result->_Addfac(new Facet(info), Facet::id); \
	else \
		result->_Addfac((facet*)&std::use_facet(*source, (const Facet*)0, true), Facet::id)

// FUNCTION: STARFLEETOP 0x00754100
void __cdecl std::locale::_Locimp::_Makexloc(const _Locinfo& info, category categories, _Locimp* result, const locale* source)
{
	std::_Lockit lock;
	fn_00754100_ADD(std::collate<char>);
	fn_00754100_ADD(std::messages<char>);
	fn_00754100_ADD(fn_00754100_MoneyGet);
	fn_00754100_ADD(fn_00754100_MoneyPut);
	fn_00754100_ADD(fn_00754100_Moneypunct);
	fn_00754100_ADD(fn_00754100_MoneypunctIntl);
	fn_00754100_ADD(fn_00754100_TimeGet);
	fn_00754100_ADD(fn_00754100_TimePut);
}

// Defined below; declared before its first use.
template<> inline void std::string::resize(size_type);

// HYPOTHESIS: the original is the library's collate<char>::do_compare. It does not rotate the loop and
// reads both ends from the stack; this body rotates the loop and keeps one end in a register.
// FUNCTION: STARFLEETOP 0x00754458
template<> int std::collate<char>::do_compare(const char* first1, const char* last1,
	const char* first2, const char* last2) const
{
	for (; first1 != last1 && first2 != last2; ++first1, ++first2)
	{
		if (*first2 > *first1)
			return -1;
		else if (*first2 < *first1)
			return 1;
	}
	if (first1 == last1 && first2 != last2)
		return -1;
	return first1 != last1;
}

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

// FUNCTION: STARFLEETOP 0x00754565
template<> long std::collate<char>::do_hash(const char* first, const char* last) const
{
	unsigned long value = 0;
	for (; first != last; ++first)
		value = (value << 8 | value >> 24) + *first;
	return (long)value;
}

// MATCH-ONLY: VC6 emits do_compare and do_hash only where they are used.
struct fn_emit_00754458 : std::collate<char>
{
	int compare_emit(const char* first, const char* last) const;
	long hash_emit(const char* first, const char* last) const;
};

#pragma inline_depth(0)
int fn_emit_00754458::compare_emit(const char* first, const char* last) const
{
	typedef std::collate<char> tFacet;
	return this->tFacet::do_compare(first, last, first, last);
}

long fn_emit_00754458::hash_emit(const char* first, const char* last) const
{
	typedef std::collate<char> tFacet;
	return this->tFacet::do_hash(first, last);
}
#pragma inline_depth()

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
fn_007547af_Iter std::money_put<char, fn_007547af_Iter>::do_put(fn_007547af_Iter out,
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
fn_007547af_Iter std::money_put<char, fn_007547af_Iter>::do_put(fn_007547af_Iter out,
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

// MATCH-ONLY: emit the two do_put overloads at 0x007547af and 0x007548d9, which VC6 otherwise leaves out.
struct fn_emit_007547af : std::money_put<char, fn_007547af_Iter>
{
	void emit(fn_007547af_Iter out, std::ios_base& stream, const std::string& text) const;
};

#pragma inline_depth(0)
void fn_emit_007547af::emit(fn_007547af_Iter out, std::ios_base& stream, const std::string& text) const
{
	typedef std::money_put<char, fn_007547af_Iter> tFacet;
	this->tFacet::do_put(out, false, stream, ' ', (long double)0);
	this->tFacet::do_put(out, false, stream, ' ', text);
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x007549f1
template<> inline char std::numpunct<char>::do_decimal_point() const
{
	return _Dp;
}

// MATCH-ONLY: VC6 emits the specialization above only where it is called.
struct fn_emit_007549f1 : std::numpunct<char>
{
	char emit() const;
};

#pragma inline_depth( 0 )
char fn_emit_007549f1::emit() const
{
	typedef std::numpunct<char> tFacet;
	return this->tFacet::do_decimal_point();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x007549f5
bool tFx_Base::vfunction6()
{
	// MATCH-ONLY: the byte is returned as it is; a char converted to bool is compared with 0.
	return *(bool*)&field_0d;
}

// FUNCTION: STARFLEETOP 0x007549f9
template<> inline std::string std::numpunct<char>::do_falsename() const
{
	return (std::string(_Nf));
}

// FUNCTION: STARFLEETOP 0x00754a2f
template<> inline std::string std::numpunct<char>::do_truename() const
{
	return (std::string(_Nt));
}

// MATCH-ONLY: VC6 emits the two specializations above only where they are called.
struct fn_emit_007549f9 : std::numpunct<char>
{
	std::string emit_false() const;
	std::string emit_true() const;
};

#pragma inline_depth( 0 )
std::string fn_emit_007549f9::emit_false() const
{
	typedef std::numpunct<char> tFacet;
	return this->tFacet::do_falsename();
}

std::string fn_emit_007549f9::emit_true() const
{
	typedef std::numpunct<char> tFacet;
	return this->tFacet::do_truename();
}
#pragma inline_depth()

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

#include "unsorted/fn_00754a9f_time_get.h"	// 0x00754a9f to 0x00754ce1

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

// HYPOTHESIS: the table at 0x007bd88c identifies the narrow time_put facet.
// FUNCTION: STARFLEETOP 0x00754edd
template<> inline std::time_put<char, fn_007547af_Iter>::~time_put()
{
}

// MATCH-ONLY: emit only the time_put destructor at 0x00754edd.
void fn_emit_00754edd(std::time_put<char, fn_007547af_Iter>* facet)
{
	typedef std::time_put<char, fn_007547af_Iter> tFacet;
	facet->tFacet::~tFacet();
}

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

// MATCH-ONLY: the library iterator's postfix ++, calling _Peek as fn_emit_00754a9f does.
inline fn_00754586_Iter fn_emit_00754f9a(fn_00754586_Iter& position)
{
	if (!((fn_00406540_Iter&)position)._Got)
		((fn_00406540_Iter*)&position)->fn_00405fdf();
	fn_00754586_Iter previous = position;
	++position;
	return (previous);
}

// MATCH-ONLY: the library's neg_format, as a reference: the original copies the pattern through
// the pointer the virtual call returns. Safe only because emit is expanded in its caller.
struct fn_emit_00754f9a_Punct : std::_Mpunct<char>
{
	const pattern& emit() const { return do_neg_format(); }
};

// MATCH-ONLY: the library's _Tidy, written out so that it is compiled here: before the parser
// below, which then needs no exception state for the string it returns, and after the do_get
// overloads at 0x007545f7 and 0x00754725, which keep theirs. A throw() would reach those too.
template<> inline void std::string::_Tidy(bool _Built)
{
	if (!_Built || _Ptr == 0)
		;
	else if (_Refcnt(_Ptr) == 0 || _Refcnt(_Ptr) == _FROZEN)
		allocator.deallocate(_Ptr - 1, _Res + 2);
	else
		--_Refcnt(_Ptr);
	_Ptr = 0, _Len = 0, _Res = 0;
}

// MATCH-ONLY: getloc and ctype's use_facet are called by the names 0x00402b73 and 0x00404b5e are
// claimed under. The linker folded curr_symbol and positive_sign with numpunct's falsename
// (0x00405f49) and truename (0x00405f60), which call the same table slots.
// FUNCTION: STARFLEETOP 0x00754f9a
template<> inline std::string std::money_get<char, fn_00754586_Iter>::_Getmfld(
	fn_00754586_Iter& first, fn_00754586_Iter& last, bool international, std::ios_base& stream) const
{
	const std::_Mpunct<char>* punct;
	if (international)
		punct = &std::use_facet(((const fn_00402b73_Src&)stream).fn_00402b73(), (std::moneypunct<char, true>*)0, true);
	else
		punct = &std::use_facet(((const fn_00402b73_Src&)stream).fn_00402b73(), (std::moneypunct<char, false>*)0, true);
	const std::ctype<char>& ctype = fn_00404b5e(((const fn_00402b73_Src&)stream).fn_00402b73(), 0, true);

	bool failed = false;
	bool negative = false;
	std::string sign;
	std::string digits;
	std::money_base::pattern format;
	format = ((const fn_emit_00754f9a_Punct*)punct)->emit();
	for (size_t field = 0; !failed && field < 4; ++field)
	{
		switch (format.field[field])
		{
		case std::money_base::symbol:
			{
				std::string currency = ((const std::numpunct<char>*)punct)->falsename();
				if (!(stream.flags() & std::ios_base::showbase) &&
					((field == 3 && sign.size() == 0) || first == last ||
					 fn_emit_00754a9f(first) != *currency.c_str()))
					currency.erase();
				const char* symbol = currency.begin();
				while (first != last && symbol != currency.end() && fn_emit_00754a9f(first) == *symbol)
					++symbol, ++first;
				if (symbol != currency.end())
					failed = true;
			}
			break;
		case std::money_base::sign:
			if (first != last)
			{
				if (0 < ((const std::numpunct<char>*)punct)->truename().size() &&
					((const std::numpunct<char>*)punct)->truename()[0] == fn_emit_00754a9f(first))
				{
					++first;
					sign = ((const std::numpunct<char>*)punct)->truename();
				}
				else if (0 < punct->negative_sign().size() &&
					punct->negative_sign()[0] == fn_emit_00754a9f(first))
				{
					++first;
					sign = punct->negative_sign(), negative = true;
				}
			}
			if (sign.size() == 1)
				sign.erase();
			break;
		case std::money_base::value:
			{
				int decimals = 0;
				int fraction = punct->frac_digits();
				const std::string grouping = ((const std::numpunct<char>*)punct)->grouping();
				if (*grouping.c_str() <= 0)
				{
					while (first != last && ctype.is(std::ctype_base::digit, fn_emit_00754a9f(first)))
						digits += fn_emit_00754a9f(fn_emit_00754f9a(first));
				}
				else
				{
					char separator = punct->thousands_sep();
					std::string groups((size_t)1, '\0');
					size_t group = 0;
					for (; first != last; ++first)
					{
						if (ctype.is(std::ctype_base::digit, fn_emit_00754a9f(first)))
						{
							digits += fn_emit_00754a9f(first);
							if (groups[group] != CHAR_MAX)
								++groups[group];
						}
						else if (groups[group] == 0 || fn_emit_00754a9f(first) != separator)
							break;
						else
						{
							groups.append((size_t)1, '\0');
							++group;
						}
					}
					if (group == 0)
						;
					else if (0 < groups[group])
						++group;
					else
						failed = true;
					for (const char* rule = grouping.c_str(); !failed && 0 < group; --group)
					{
						if (*rule == CHAR_MAX)
							break;
						else if ((0 < --group && *rule != groups[group]) ||
							(group == 0 && *rule < groups[group]))
							failed = true;
						else if (0 < rule[1])
							++rule;
					}
					if (failed)
						break;
				}

				if (first != last && fn_emit_00754a9f(first) == punct->decimal_point())
				{
					while (++first != last && ctype.is(std::ctype_base::digit, fn_emit_00754a9f(first)))
						if (decimals < fraction)
						{
							digits += fn_emit_00754a9f(first);
							++decimals;
						}
				}
				if (digits.size() == 0)
					failed = true;
				else
					for (; decimals < fraction; ++decimals)
						digits.append((size_t)1, '0');
			}
			break;
		default:
			if (field != 3)
				while (first != last && ctype.is(std::ctype_base::space, fn_emit_00754a9f(first)))
					++first;
			break;
		}
	}

	if (!failed && 0 < sign.size())
	{
		const char* suffix = sign.begin();
		while (first != last && ++suffix != sign.end() && fn_emit_00754a9f(first) == *suffix)
			++first;
		if (suffix != sign.end())
			failed = true;
	}
	if (failed)
		digits.erase();
	else if (negative)
		digits.insert((size_t)0, (size_t)1, '-');
	return (digits);
}

#include "unsorted/fn_00755dfa_init.h"
