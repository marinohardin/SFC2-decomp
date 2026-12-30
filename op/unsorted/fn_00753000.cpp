// Unit:      unsorted/fn_00753000.cpp
// Functions: 0x007530a4 to 0x00753ff8, 39 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow and _Copy of basic_string are called, never emitted here
// MATCH-ONLY: keep the existing wide erase at 0x0055d0ee when the
// messages vtable reaches string assignment through do_get.
#define XSTRING_OUT_OF_LINE_ERASE
#include <locale>
#include "unsorted/fn_00405f77_assign.h"
#include "unsorted/fn_00402b90_Obj.h"
#include "unsorted/fn_00402b22_Inner.h"

fn_00402b90_Obj* fn_00753b5f(fn_00402b90_Obj* facet);
fn_00402b90_Obj* fn_00753bad(fn_00402b90_Obj* facet);
fn_00402b90_Obj* fn_00753bfb(fn_00402b90_Obj* facet);
fn_00402b90_Obj* fn_00753c49(fn_00402b90_Obj* facet);

// Defined at 0x0074ef14 in another unit.
template<> std::ostreambuf_iterator<unsigned short, std::char_traits<unsigned short> > std::time_put<unsigned short, std::ostreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >::do_put(std::ostreambuf_iterator<unsigned short, std::char_traits<unsigned short> >, std::ios_base&, const tm*, char, char) const;

// HYPOTHESIS: the allocation and virtual table identify the locale facet.
// The registration at 0x00753b5f supplies the fallback for the classic locale.
namespace std
{
// FUNCTION: STARFLEETOP 0x007530a4
template<> const std::moneypunct<unsigned short, true>& use_facet(const std::locale& loc, const std::moneypunct<unsigned short, true>*, bool classic)
{
	static const std::locale::facet* saved = 0;
	std::_Lockit lock;
	size_t id = std::moneypunct<unsigned short, true>::id;
	const std::locale::facet* facet = loc._Getfacet(id, true);
	if (!facet)
	{
		if (!classic || !loc._Iscloc())
			throw std::bad_cast("missing locale facet");
		if (saved)
			facet = saved;
		else
			facet = saved = (const std::locale::facet*)fn_00753b5f((fn_00402b90_Obj*)new std::moneypunct<unsigned short, true>);
	}
	return *static_cast<const std::moneypunct<unsigned short, true>*>(facet);
}
}

// HYPOTHESIS: the allocation and virtual table identify the locale facet.
// The registration at 0x00753bad supplies the fallback for the classic locale.
namespace std
{
// FUNCTION: STARFLEETOP 0x00753173
template<> const std::time_get<unsigned short, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >& use_facet(const std::locale& loc, const std::time_get<unsigned short, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >*, bool classic)
{
	static const std::locale::facet* saved = 0;
	std::_Lockit lock;
	size_t id = std::time_get<unsigned short, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >::id;
	const std::locale::facet* facet = loc._Getfacet(id, true);
	if (!facet)
	{
		if (!classic || !loc._Iscloc())
			throw std::bad_cast("missing locale facet");
		if (saved)
			facet = saved;
		else
			facet = saved = (const std::locale::facet*)fn_00753bad((fn_00402b90_Obj*)new std::time_get<unsigned short, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >);
	}
	return *static_cast<const std::time_get<unsigned short, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >*>(facet);
}
}

// HYPOTHESIS: the allocation and virtual table identify the locale facet.
// The registration at 0x00753bfb supplies the fallback for the classic locale.
namespace std
{
// FUNCTION: STARFLEETOP 0x00753237
template<> const std::time_put<unsigned short, std::ostreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >& use_facet(const std::locale& loc, const std::time_put<unsigned short, std::ostreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >*, bool classic)
{
	static const std::locale::facet* saved = 0;
	std::_Lockit lock;
	size_t id = std::time_put<unsigned short, std::ostreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >::id;
	const std::locale::facet* facet = loc._Getfacet(id, true);
	if (!facet)
	{
		if (!classic || !loc._Iscloc())
			throw std::bad_cast("missing locale facet");
		if (saved)
			facet = saved;
		else
			facet = saved = (const std::locale::facet*)fn_00753bfb((fn_00402b90_Obj*)new std::time_put<unsigned short, std::ostreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >);
	}
	return *static_cast<const std::time_put<unsigned short, std::ostreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >*>(facet);
}
}

// HYPOTHESIS: the allocation and virtual table identify the locale facet.
// The registration at 0x00753c49 supplies the fallback for the classic locale.
namespace std
{
// FUNCTION: STARFLEETOP 0x007532fb
template<> const std::codecvt<unsigned short, char, int>& use_facet(const std::locale& loc, const std::codecvt<unsigned short, char, int>*, bool classic)
{
	static const std::locale::facet* saved = 0;
	std::_Lockit lock;
	size_t id = std::codecvt<unsigned short, char, int>::id;
	const std::locale::facet* facet = loc._Getfacet(id, true);
	if (!facet)
	{
		if (!classic || !loc._Iscloc())
			throw std::bad_cast("missing locale facet");
		if (saved)
			facet = saved;
		else
			facet = saved = (const std::locale::facet*)fn_00753c49((fn_00402b90_Obj*)new std::codecvt<unsigned short, char, int>);
	}
	return *static_cast<const std::codecvt<unsigned short, char, int>*>(facet);
}
}

#include <istream>
#include "unsorted/fn_00405f77_assign.h"

// HYPOTHESIS: wide counterpart of the locale token matcher at 0x0040619c.
// A token begins at each copy of the leading delimiter. Remember rejected
// lengths in one byte per token so later passes can skip those prefixes.
// FUNCTION: STARFLEETOP 0x00753413
template<class Character, class Cursor>
int fn_00753413(Cursor& first, Cursor& last, size_t count, const Character* text)
{
	for (size_t p = 0; text[p]; ++p)
		if (text[p] == text[0])
			++count;
	std::string skip(count, '\0');
	int answer = -2;
	for (size_t pos = 1; ; ++pos, ++first, answer = -1)
	{
		bool prefix = false;
		size_t offset = 0;
		for (size_t index = 0; index < count; ++index)
		{
			while (text[offset] && text[offset] != text[0])
				++offset;
			if (skip[index])
				offset += skip[index];
			else
			{
				offset += pos;
				if (text[offset] == text[0] || !text[offset])
				{
					skip[index] = (char)(pos < 127 ? pos : 127);
					answer = index;
				}
				else if (first == last || text[offset] != *first)
					skip[index] = (char)(pos < 127 ? pos : 127);
				else
					prefix = true;
			}
		}
		if (!prefix || first == last)
			break;
	}
	return answer;
}
template int fn_00753413<unsigned short, std::istreambuf_iterator<unsigned short> >(
	std::istreambuf_iterator<unsigned short>&, std::istreambuf_iterator<unsigned short>&, size_t, const unsigned short*);

#include <string.h>

unsigned short fn_00756f8d(int c);

namespace std
{
// Both calls from 0x007537d6 pass a null type tag and a string to this
// wide specialization. The copy includes the terminating zero.
// FUNCTION: STARFLEETOP 0x007535df
template<> unsigned short* __cdecl _Maklocstr(const char* text, unsigned short*)
{
	unsigned int n = strlen(text) + 1;
	unsigned short* dest = new unsigned short[n];
	unsigned short* next = dest;
	for (; n > 0; --n)
	{
		*next++ = fn_00756f8d(*text);
		++text;
	}
	return dest;
}
}

// HYPOTHESIS: the allocation stores the character classification data at offset eight.
// FUNCTION: STARFLEETOP 0x0075361d
template<> std::ctype<unsigned short>::ctype(size_t refs)
	: std::ctype_base(refs)
{
	_Init(std::_Locinfo());
}

// HYPOTHESIS: both time facets transfer the C locale's names.
// The two unwind entries cover the base and the name vector.
// MATCH-ONLY: specialize the inline initializer here to keep the
// call to _Gettnames and the two measured cleanup states together.
template<> inline void std::time_put<unsigned short, std::ostreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >::_Init(const std::_Locinfo& locale)
{
	_Tnames = locale._Gettnames();
}

// FUNCTION: STARFLEETOP 0x0075367d
template<> std::time_put<unsigned short, std::ostreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >::time_put(size_t refs)
	: std::time_base(refs)
{
	_Init(std::_Locinfo());
}

// HYPOTHESIS: 0x007526a8 caches a wide character or marks the iterator as end.
// FUNCTION: STARFLEETOP 0x007536ea
template<> bool std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> >::equal(const _Myt& other) const
{
	if (!_Got)
		const_cast<_Myt*>(this)->_Peek();
	if (!other._Got)
		const_cast<_Myt&>(other)._Peek();
	return (!_Sbuf && !other._Sbuf) || (_Sbuf && other._Sbuf);
}

// HYPOTHESIS: the allocation and table identify the wide messages facet.
// FUNCTION: STARFLEETOP 0x007537d6
template<> std::messages<unsigned short>::messages(size_t refs)
	: std::messages_base(refs)
{
	_Init(std::_Locinfo());
}

// HYPOTHESIS: the virtual table and the allocating caller identify this locale facet.
// FUNCTION: STARFLEETOP 0x00753848
template<> std::time_get<unsigned short, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >::time_get(size_t refs)
	: std::time_base(refs)
{
	_Init(std::_Locinfo());
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c807b4;
void fn_00753cf6();

// FUNCTION: STARFLEETOP 0x007538a1
fn_00402b90_Obj* fn_007538a1(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c807b4 = facet;
	facet->fn_00402b90();
	atexit(fn_00753cf6);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c807b8;
void fn_00753d43();

// FUNCTION: STARFLEETOP 0x007538ef
fn_00402b90_Obj* fn_007538ef(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c807b8 = facet;
	facet->fn_00402b90();
	atexit(fn_00753d43);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c807bc;
void fn_00753d90();

// FUNCTION: STARFLEETOP 0x0075393d
fn_00402b90_Obj* fn_0075393d(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c807bc = facet;
	facet->fn_00402b90();
	atexit(fn_00753d90);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c807c0;
void fn_00753ddd();

// FUNCTION: STARFLEETOP 0x0075398b
fn_00402b90_Obj* fn_0075398b(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c807c0 = facet;
	facet->fn_00402b90();
	atexit(fn_00753ddd);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c807c4;
void fn_00753e2a();

// FUNCTION: STARFLEETOP 0x007539d9
fn_00402b90_Obj* fn_007539d9(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c807c4 = facet;
	facet->fn_00402b90();
	atexit(fn_00753e2a);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c807c8;
void fn_00753e77();

// FUNCTION: STARFLEETOP 0x00753a27
fn_00402b90_Obj* fn_00753a27(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c807c8 = facet;
	facet->fn_00402b90();
	atexit(fn_00753e77);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c807cc;
void fn_00753ec4();

// FUNCTION: STARFLEETOP 0x00753a75
fn_00402b90_Obj* fn_00753a75(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c807cc = facet;
	facet->fn_00402b90();
	atexit(fn_00753ec4);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c807d0;
void fn_00753f11();

// FUNCTION: STARFLEETOP 0x00753ac3
fn_00402b90_Obj* fn_00753ac3(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c807d0 = facet;
	facet->fn_00402b90();
	atexit(fn_00753f11);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c807d4;
void fn_00753f5e();

// FUNCTION: STARFLEETOP 0x00753b11
fn_00402b90_Obj* fn_00753b11(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c807d4 = facet;
	facet->fn_00402b90();
	atexit(fn_00753f5e);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c807d8;
void fn_00753fab();

// FUNCTION: STARFLEETOP 0x00753b5f
fn_00402b90_Obj* fn_00753b5f(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c807d8 = facet;
	facet->fn_00402b90();
	atexit(fn_00753fab);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c807dc;
void fn_00753ff8();

// FUNCTION: STARFLEETOP 0x00753bad
fn_00402b90_Obj* fn_00753bad(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c807dc = facet;
	facet->fn_00402b90();
	atexit(fn_00753ff8);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c807e0;
void fn_00754045();

// FUNCTION: STARFLEETOP 0x00753bfb
fn_00402b90_Obj* fn_00753bfb(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c807e0 = facet;
	facet->fn_00402b90();
	atexit(fn_00754045);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c807e4;
void fn_00754092();

// FUNCTION: STARFLEETOP 0x00753c49
fn_00402b90_Obj* fn_00753c49(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c807e4 = facet;
	facet->fn_00402b90();
	atexit(fn_00754092);
	return facet;
}

// HYPOTHESIS: both monetary facets pass their international flag through the base.
// FUNCTION: STARFLEETOP 0x00753c97
template<> std::_Mpunct<unsigned short>::_Mpunct(size_t refs, bool international)
	: std::money_base(refs), _Ifl(international)
{
	_Init(std::_Locinfo());
}
template<> unsigned short std::ctype<unsigned short>::do_widen(char) const; template<> char std::ctype<unsigned short>::do_narrow(unsigned short, char) const; template<> const unsigned short* std::ctype<unsigned short>::do_is(const unsigned short*, const unsigned short*, mask*) const; template<> const unsigned short* std::ctype<unsigned short>::do_scan_is(mask, const unsigned short*, const unsigned short*) const; template<> const unsigned short* std::ctype<unsigned short>::do_scan_not(mask, const unsigned short*, const unsigned short*) const; template<> unsigned short std::ctype<unsigned short>::do_tolower(unsigned short) const; template<> const unsigned short* std::ctype<unsigned short>::do_tolower(unsigned short*, const unsigned short*) const; template<> unsigned short std::ctype<unsigned short>::do_toupper(unsigned short) const; template<> const unsigned short* std::ctype<unsigned short>::do_toupper(unsigned short*, const unsigned short*) const; template<> const char* std::ctype<unsigned short>::do_widen(const char*, const char*, unsigned short*) const; template<> const unsigned short* std::ctype<unsigned short>::do_narrow(const unsigned short*, const unsigned short*, char, char*) const;
// MATCH-ONLY: emit the constructor in this unit.
template class std::ctype<unsigned short>;

// MATCH-ONLY: emit equal outside the wide iterator's callers.
template class std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> >;

// MATCH-ONLY: emit the constructor in this unit.
template<> std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > std::time_get<unsigned short, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >::do_get_time(std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> >, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> >, std::ios_base&, std::ios_base::iostate&, tm*) const; template<> std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > std::time_get<unsigned short, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >::do_get_date(std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> >, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> >, std::ios_base&, std::ios_base::iostate&, tm*) const; template<> std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > std::time_get<unsigned short, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >::do_get_weekday(std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> >, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> >, std::ios_base&, std::ios_base::iostate&, tm*) const; template<> std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > std::time_get<unsigned short, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >::do_get_monthname(std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> >, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> >, std::ios_base&, std::ios_base::iostate&, tm*) const; template<> std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > std::time_get<unsigned short, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >::do_get_year(std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> >, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> >, std::ios_base&, std::ios_base::iostate&, tm*) const; template class std::time_get<unsigned short, std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >;

// MATCH-ONLY: emit the constructor in this unit.
template<> std::basic_string<unsigned short> std::_Mpunct<unsigned short>::do_negative_sign() const; template class std::_Mpunct<unsigned short>;
template<> int std::messages<unsigned short>::do_open(const std::string&, const std::locale&) const; template<> std::basic_string<unsigned short> std::messages<unsigned short>::do_get(catalog, int, int, const std::basic_string<unsigned short>&) const;
// MATCH-ONLY: instantiate the wide constructor at 0x007537d6.
template class std::messages<unsigned short>;

// MATCH-ONLY: emit the time_put constructor for 0x0075367d.
template class std::time_put<unsigned short, std::ostreambuf_iterator<unsigned short, std::char_traits<unsigned short> > >;

// HYPOTHESIS: the exit-time release of the facet registered at 0x007538a1.
// FUNCTION: STARFLEETOP 0x00753cf6
void fn_00753cf6()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c807b4)->fn_00402b3a();
	g_00c807b4 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x007538ef.
// FUNCTION: STARFLEETOP 0x00753d43
void fn_00753d43()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c807b8)->fn_00402b3a();
	g_00c807b8 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x0075393d.
// FUNCTION: STARFLEETOP 0x00753d90
void fn_00753d90()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c807bc)->fn_00402b3a();
	g_00c807bc = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x0075398b.
// FUNCTION: STARFLEETOP 0x00753ddd
void fn_00753ddd()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c807c0)->fn_00402b3a();
	g_00c807c0 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x007539d9.
// FUNCTION: STARFLEETOP 0x00753e2a
void fn_00753e2a()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c807c4)->fn_00402b3a();
	g_00c807c4 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x00753a27.
// FUNCTION: STARFLEETOP 0x00753e77
void fn_00753e77()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c807c8)->fn_00402b3a();
	g_00c807c8 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x00753a75.
// FUNCTION: STARFLEETOP 0x00753ec4
void fn_00753ec4()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c807cc)->fn_00402b3a();
	g_00c807cc = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x00753ac3.
// FUNCTION: STARFLEETOP 0x00753f11
void fn_00753f11()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c807d0)->fn_00402b3a();
	g_00c807d0 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x00753b11.
// FUNCTION: STARFLEETOP 0x00753f5e
void fn_00753f5e()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c807d4)->fn_00402b3a();
	g_00c807d4 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x00753b5f.
// FUNCTION: STARFLEETOP 0x00753fab
void fn_00753fab()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c807d8)->fn_00402b3a();
	g_00c807d8 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x00753bad.
// FUNCTION: STARFLEETOP 0x00753ff8
void fn_00753ff8()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c807dc)->fn_00402b3a();
	g_00c807dc = 0;
}
