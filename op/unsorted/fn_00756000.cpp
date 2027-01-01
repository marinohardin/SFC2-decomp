// Unit:      unsorted/fn_00756000.cpp
// Functions: 0x0075606c to 0x00756da9, 30 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include <xlocale>
#include "unsorted/fn_00404b5e_ctype.h"
// MATCH-ONLY: <locale> itself uses this instance, in locale::operator(), so the
// specialization at 0x007560cd is declared before it.
namespace std
{
template<class _E> class collate;
template<> const collate<char>& use_facet(const locale&, const collate<char>*, bool);
}
#include <locale>
template<> int std::collate<char>::do_compare(const char*, const char*, const char*, const char*) const; template<> long std::collate<char>::do_hash(const char*, const char*) const;	// 0x00754458, 0x00754565
#include "unsorted/fn_00405f77_assign.h"
#include "unsorted/fn_00406540_Iter.h"
#include "unsorted/fn_00402b90_Obj.h"
#include "unsorted/fn_00402b22_Inner.h"
char* fn_004069bb(const char* s);

fn_00402b90_Obj* fn_007568bf(fn_00402b90_Obj* facet);
fn_00402b90_Obj* fn_0075690d(fn_00402b90_Obj* facet);
fn_00402b90_Obj* fn_0075695b(fn_00402b90_Obj* facet);
fn_00402b90_Obj* fn_007569a9(fn_00402b90_Obj* facet);
fn_00402b90_Obj* fn_007569f7(fn_00402b90_Obj* facet);
fn_00402b90_Obj* fn_00756a45(fn_00402b90_Obj* facet);
fn_00402b90_Obj* fn_00756a93(fn_00402b90_Obj* facet);
fn_00402b90_Obj* fn_00756ae1(fn_00402b90_Obj* facet);
#include <string.h>
#include "unsorted/fn_007547af_money_put.h"
#include "unsorted/fn_007545f7_money_get.h"
#include "unsorted/fn_00754586_facets.h"
#include "unsorted/fn_00754a9f_time_get.h"
// The constructor at 0x00756733, defined below.
template<> std::collate<char>::collate(size_t refs);
// HYPOTHESIS: the allocation and virtual table identify the locale facet.
// The registration at 0x007568bf supplies the fallback for the classic locale.
namespace std
{
// FUNCTION: STARFLEETOP 0x007560cd
template<> const std::collate<char>& use_facet(const std::locale& loc, const std::collate<char>*, bool classic)
{
	static const std::locale::facet* saved = 0;
	std::_Lockit lock;
	size_t id = std::collate<char>::id;
	const std::locale::facet* facet = loc._Getfacet(id, true);
	if (!facet)
	{
		if (!classic || !loc._Iscloc())
			throw std::bad_cast("missing locale facet");
		if (saved)
			facet = saved;
		else
			facet = saved = (const std::locale::facet*)fn_007568bf((fn_00402b90_Obj*)new std::collate<char>);
	}
	return *static_cast<const std::collate<char>*>(facet);
}
}

// HYPOTHESIS: the allocation and virtual table identify the locale facet.
// The registration at 0x0075690d supplies the fallback for the classic locale.
namespace std
{
// FUNCTION: STARFLEETOP 0x00756191
template<> const std::messages<char>& use_facet(const std::locale& loc, const std::messages<char>*, bool classic)
{
	static const std::locale::facet* saved = 0;
	std::_Lockit lock;
	size_t id = std::messages<char>::id;
	const std::locale::facet* facet = loc._Getfacet(id, true);
	if (!facet)
	{
		if (!classic || !loc._Iscloc())
			throw std::bad_cast("missing locale facet");
		if (saved)
			facet = saved;
		else
			facet = saved = (const std::locale::facet*)fn_0075690d((fn_00402b90_Obj*)new std::messages<char>);
	}
	return *static_cast<const std::messages<char>*>(facet);
}
}

// HYPOTHESIS: the allocation and virtual table identify the locale facet.
// The registration at 0x0075695b supplies the fallback for the classic locale.
namespace std
{
// FUNCTION: STARFLEETOP 0x00756255
template<> const std::money_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >& use_facet(const std::locale& loc, const std::money_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >*, bool classic)
{
	static const std::locale::facet* saved = 0;
	std::_Lockit lock;
	size_t id = std::money_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >::id;
	const std::locale::facet* facet = loc._Getfacet(id, true);
	if (!facet)
	{
		if (!classic || !loc._Iscloc())
			throw std::bad_cast("missing locale facet");
		if (saved)
			facet = saved;
		else
			facet = saved = (const std::locale::facet*)fn_0075695b((fn_00402b90_Obj*)new std::money_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >);
	}
	return *static_cast<const std::money_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >*>(facet);
}
}

// HYPOTHESIS: the allocation and virtual table identify the locale facet.
// The registration at 0x007569a9 supplies the fallback for the classic locale.
namespace std
{
// FUNCTION: STARFLEETOP 0x00756331
template<> const std::money_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >& use_facet(const std::locale& loc, const std::money_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >*, bool classic)
{
	static const std::locale::facet* saved = 0;
	std::_Lockit lock;
	size_t id = std::money_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >::id;
	const std::locale::facet* facet = loc._Getfacet(id, true);
	if (!facet)
	{
		if (!classic || !loc._Iscloc())
			throw std::bad_cast("missing locale facet");
		if (saved)
			facet = saved;
		else
			facet = saved = (const std::locale::facet*)fn_007569a9((fn_00402b90_Obj*)new std::money_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >);
	}
	return *static_cast<const std::money_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >*>(facet);
}
}

// HYPOTHESIS: the allocation and virtual table identify the locale facet.
// The registration at 0x007569f7 supplies the fallback for the classic locale.
namespace std
{
// FUNCTION: STARFLEETOP 0x0075640d
template<> const std::moneypunct<char, false>& use_facet(const std::locale& loc, const std::moneypunct<char, false>*, bool classic)
{
	static const std::locale::facet* saved = 0;
	std::_Lockit lock;
	size_t id = std::moneypunct<char, false>::id;
	const std::locale::facet* facet = loc._Getfacet(id, true);
	if (!facet)
	{
		if (!classic || !loc._Iscloc())
			throw std::bad_cast("missing locale facet");
		if (saved)
			facet = saved;
		else
			facet = saved = (const std::locale::facet*)fn_007569f7((fn_00402b90_Obj*)new std::moneypunct<char, false>);
	}
	return *static_cast<const std::moneypunct<char, false>*>(facet);
}
}

// HYPOTHESIS: the allocation and virtual table identify the locale facet.
// The registration at 0x00756a45 supplies the fallback for the classic locale.
namespace std
{
// FUNCTION: STARFLEETOP 0x007564dc
template<> const std::moneypunct<char, true>& use_facet(const std::locale& loc, const std::moneypunct<char, true>*, bool classic)
{
	static const std::locale::facet* saved = 0;
	std::_Lockit lock;
	size_t id = std::moneypunct<char, true>::id;
	const std::locale::facet* facet = loc._Getfacet(id, true);
	if (!facet)
	{
		if (!classic || !loc._Iscloc())
			throw std::bad_cast("missing locale facet");
		if (saved)
			facet = saved;
		else
			facet = saved = (const std::locale::facet*)fn_00756a45((fn_00402b90_Obj*)new std::moneypunct<char, true>);
	}
	return *static_cast<const std::moneypunct<char, true>*>(facet);
}
}

// HYPOTHESIS: the allocation and virtual table identify the locale facet.
// The registration at 0x00756a93 supplies the fallback for the classic locale.
namespace std
{
// FUNCTION: STARFLEETOP 0x007565ab
template<> const std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >& use_facet(const std::locale& loc, const std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >*, bool classic)
{
	static const std::locale::facet* saved = 0;
	std::_Lockit lock;
	size_t id = std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >::id;
	const std::locale::facet* facet = loc._Getfacet(id, true);
	if (!facet)
	{
		if (!classic || !loc._Iscloc())
			throw std::bad_cast("missing locale facet");
		if (saved)
			facet = saved;
		else
			facet = saved = (const std::locale::facet*)fn_00756a93((fn_00402b90_Obj*)new std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >);
	}
	return *static_cast<const std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >*>(facet);
}
}

// HYPOTHESIS: the allocation and virtual table identify the locale facet.
// The registration at 0x00756ae1 supplies the fallback for the classic locale.
namespace std
{
// FUNCTION: STARFLEETOP 0x0075666f
template<> const std::time_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >& use_facet(const std::locale& loc, const std::time_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >*, bool classic)
{
	static const std::locale::facet* saved = 0;
	std::_Lockit lock;
	size_t id = std::time_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >::id;
	const std::locale::facet* facet = loc._Getfacet(id, true);
	if (!facet)
	{
		if (!classic || !loc._Iscloc())
			throw std::bad_cast("missing locale facet");
		if (saved)
			facet = saved;
		else
			facet = saved = (const std::locale::facet*)fn_00756ae1((fn_00402b90_Obj*)new std::time_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >);
	}
	return *static_cast<const std::time_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >*>(facet);
}
}

// FUNCTION: STARFLEETOP 0x00756733
template<> std::collate<char>::collate(size_t refs)
	: std::locale::facet(refs)
{
	_Init(std::_Locinfo());
}

// HYPOTHESIS: the table at 0x007bd930 identifies the narrow messages facet.
// FUNCTION: STARFLEETOP 0x00756787
template<> std::messages<char>::messages(size_t refs)
	: std::messages_base(refs)
{
	// MATCH-ONLY: the body of _Init, written here because its specialization
	// is out of line (0x00754f72).
	std::_Locinfo info;
	_No = ((char* (*)(const char*, char*))fn_004069bb)(info._Getno(), (char*)0);
	_Yes = ((char* (*)(const char*, char*))fn_004069bb)(info._Getyes(), (char*)0);
}

// HYPOTHESIS: the virtual table and the allocating caller identify this locale facet.
// FUNCTION: STARFLEETOP 0x007567f9
template<> std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >::time_get(size_t refs)
	: std::time_base(refs)
{
	_Init(std::_Locinfo());
}

// HYPOTHESIS: both time facets transfer the C locale's names.
// The two unwind entries cover the base and the name vector.
// MATCH-ONLY: specialize the inline initializer here to keep the
// call to _Gettnames and the two measured cleanup states together.
template<> inline void std::time_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >::_Init(const std::_Locinfo& locale)
{
	_Tnames = locale._Gettnames();
}

// FUNCTION: STARFLEETOP 0x00756852
template<> std::time_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >::time_put(size_t refs)
	: std::time_base(refs)
{
	_Init(std::_Locinfo());
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c80828;
void fn_00756b8e();

// FUNCTION: STARFLEETOP 0x007568bf
fn_00402b90_Obj* fn_007568bf(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c80828 = facet;
	facet->fn_00402b90();
	atexit(fn_00756b8e);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c8082c;
void fn_00756bdb();

// FUNCTION: STARFLEETOP 0x0075690d
fn_00402b90_Obj* fn_0075690d(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c8082c = facet;
	facet->fn_00402b90();
	atexit(fn_00756bdb);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c80830;
void fn_00756c28();

// FUNCTION: STARFLEETOP 0x0075695b
fn_00402b90_Obj* fn_0075695b(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c80830 = facet;
	facet->fn_00402b90();
	atexit(fn_00756c28);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c80834;
void fn_00756c75();

// FUNCTION: STARFLEETOP 0x007569a9
fn_00402b90_Obj* fn_007569a9(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c80834 = facet;
	facet->fn_00402b90();
	atexit(fn_00756c75);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c80838;
void fn_00756cc2();

// FUNCTION: STARFLEETOP 0x007569f7
fn_00402b90_Obj* fn_007569f7(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c80838 = facet;
	facet->fn_00402b90();
	atexit(fn_00756cc2);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c8083c;
void fn_00756d0f();

// FUNCTION: STARFLEETOP 0x00756a45
fn_00402b90_Obj* fn_00756a45(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c8083c = facet;
	facet->fn_00402b90();
	atexit(fn_00756d0f);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c80840;
void fn_00756d5c();

// FUNCTION: STARFLEETOP 0x00756a93
fn_00402b90_Obj* fn_00756a93(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c80840 = facet;
	facet->fn_00402b90();
	atexit(fn_00756d5c);
	return facet;
}

// HYPOTHESIS: the same facet registration sequence as 0x0040678d.
extern fn_00402b90_Obj* g_00c80844;
void fn_00756da9();

// FUNCTION: STARFLEETOP 0x00756ae1
fn_00402b90_Obj* fn_00756ae1(fn_00402b90_Obj* facet)
{
	std::_Lockit lock;
	g_00c80844 = facet;
	facet->fn_00402b90();
	atexit(fn_00756da9);
	return facet;
}

// HYPOTHESIS: both monetary facets pass their international flag through the base.
// FUNCTION: STARFLEETOP 0x00756b2f
template<> std::_Mpunct<char>::_Mpunct(size_t refs, bool international)
	: std::money_base(refs), _Ifl(international)
{
	_Init(std::_Locinfo());
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x007568bf.
// FUNCTION: STARFLEETOP 0x00756b8e
void fn_00756b8e()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c80828)->fn_00402b3a();
	g_00c80828 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x0075690d.
// FUNCTION: STARFLEETOP 0x00756bdb
void fn_00756bdb()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c8082c)->fn_00402b3a();
	g_00c8082c = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x0075695b.
// FUNCTION: STARFLEETOP 0x00756c28
void fn_00756c28()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c80830)->fn_00402b3a();
	g_00c80830 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x007569a9.
// FUNCTION: STARFLEETOP 0x00756c75
void fn_00756c75()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c80834)->fn_00402b3a();
	g_00c80834 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x007569f7.
// FUNCTION: STARFLEETOP 0x00756cc2
void fn_00756cc2()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c80838)->fn_00402b3a();
	g_00c80838 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x00756a45.
// FUNCTION: STARFLEETOP 0x00756d0f
void fn_00756d0f()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c8083c)->fn_00402b3a();
	g_00c8083c = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x00756a93.
// FUNCTION: STARFLEETOP 0x00756d5c
void fn_00756d5c()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c80840)->fn_00402b3a();
	g_00c80840 = 0;
}

// HYPOTHESIS: the exit-time release of the facet registered at 0x00756ae1.
// FUNCTION: STARFLEETOP 0x00756da9
void fn_00756da9()
{
	std::_Lockit lock;
	delete ((fn_00402b22_Inner*)g_00c80844)->fn_00402b3a();
	g_00c80844 = 0;
}

// MATCH-ONLY: emit the constructor in this unit.
template class std::_Mpunct<char>;

// MATCH-ONLY: emit the constructor in this unit.
template class std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> > >;

// MATCH-ONLY: emit the time_put constructor for 0x00756852.
template class std::time_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >;

#include "unsorted/fn_00755dfa_init.h"
