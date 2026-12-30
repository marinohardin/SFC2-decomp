//	fn_0074eff0_num_get.h: the library's wide number facets, whose members are spread over the
//	units fn_0074E544.cpp to fn_00751000.cpp.
// Evidence:  vtable (the library's classes; original file unknown)

#ifndef fn_0074eff0_num_get_h
#define fn_0074eff0_num_get_h 1

#include <locale>
#include <string>
#include "unsorted/fn_00402b73_Src.h"
#include "unsorted/fn_0074fdda_money.h"

// MATCH-ONLY: the library's getloc by the name 0x00402b73 is claimed under.
#define fn_0074eff0_getloc( stream ) ( ( (const fn_00402b73_Src&)( stream ) ).fn_00402b73() )

// The wide token matcher, defined at 0x00753413 in fn_00753000.cpp.
int fn_00753413( fn_0074eff0_Iter& first, fn_0074eff0_Iter& last, size_t count, const wchar_t* text );

// The library's member at 0x007536ea, defined in fn_00753000.cpp.
template<> bool std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> >::equal( const fn_0074eff0_Iter& ) const;

// MATCH-ONLY: the linker folded numpunct<wchar_t>'s falsename with numpunct<char>'s (0x00405f49), which
// calls the same table slot, so it is called by that name; the cast keeps the wide string it returns.
template<> std::string std::numpunct<char>::falsename() const;
typedef std::wstring (std::numpunct<char>::*fn_00405f49_WideText)() const;
#define fn_00405f49_falsename( punct ) \
	( ( (const std::numpunct<char>&)( punct ) ).*(fn_00405f49_WideText)&std::numpunct<char>::falsename )()

// MATCH-ONLY: the two facets as explicit specializations whose members are declared only. VC6 compiles
// a library member's in-class body wherever a unit calls it or builds the facet's table, even where the
// member is declared as a specialization, and those copies name their callees otherwise than the claimed
// ones. Here each member has the one definition that is claimed, in the unit of its address.
namespace std
{
template<> class num_get<wchar_t, fn_0074eff0_Iter> : public locale::facet
{
public:
	num_get( const _Locinfo&, size_t refs = 0 ) : locale::facet( refs ) {}
	static size_t __cdecl _Getcat() { return _LC_NUMERIC; }
	static locale::id id;
	virtual ~num_get() {}
protected:
	virtual fn_0074eff0_Iter do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, ios_base&, ios_base::iostate&, bool& ) const;	// 0x0074eff0
	virtual fn_0074eff0_Iter do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, ios_base&, ios_base::iostate&, unsigned short& ) const;	// 0x0074f19a
	virtual fn_0074eff0_Iter do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, ios_base&, ios_base::iostate&, unsigned int& ) const;	// 0x0074f266
	virtual fn_0074eff0_Iter do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, ios_base&, ios_base::iostate&, long& ) const;	// 0x0074f32e
	virtual fn_0074eff0_Iter do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, ios_base&, ios_base::iostate&, unsigned long& ) const;	// 0x0074f3dc
	virtual fn_0074eff0_Iter do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, ios_base&, ios_base::iostate&, float& ) const;	// 0x0074f48a
	virtual fn_0074eff0_Iter do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, ios_base&, ios_base::iostate&, double& ) const;	// 0x0074f534
	virtual fn_0074eff0_Iter do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, ios_base&, ios_base::iostate&, long double& ) const;	// 0x0074f5de
	virtual fn_0074eff0_Iter do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, ios_base&, ios_base::iostate&, void*& ) const;	// 0x0074f688
private:
	static int __cdecl _Getifld( char*, fn_0074eff0_Iter&, fn_0074eff0_Iter&, ios_base::fmtflags, const locale& );	// 0x007507c1
	static int __cdecl _Getffld( char*, fn_0074eff0_Iter&, fn_0074eff0_Iter&, const locale& );	// 0x00750b90
};

template<> class num_put<wchar_t, fn_0074f786_Iter> : public locale::facet
{
public:
	num_put( const _Locinfo&, size_t refs = 0 ) : locale::facet( refs ) {}
	static size_t __cdecl _Getcat() { return _LC_NUMERIC; }
	static locale::id id;
	virtual ~num_put() {}
protected:
	virtual fn_0074f786_Iter do_put( fn_0074f786_Iter, ios_base&, wchar_t, bool ) const;	// 0x0074f786
	virtual fn_0074f786_Iter do_put( fn_0074f786_Iter, ios_base&, wchar_t, long ) const;
	virtual fn_0074f786_Iter do_put( fn_0074f786_Iter, ios_base&, wchar_t, unsigned long ) const;
	virtual fn_0074f786_Iter do_put( fn_0074f786_Iter, ios_base&, wchar_t, double ) const;
	virtual fn_0074f786_Iter do_put( fn_0074f786_Iter, ios_base&, wchar_t, long double ) const;
	virtual fn_0074f786_Iter do_put( fn_0074f786_Iter, ios_base&, wchar_t, const void* ) const;
	static char* _Ffmt( char*, char, ios_base::fmtflags );	// 0x00750edb
	static fn_0074f786_Iter __cdecl _Fput( fn_0074f786_Iter, ios_base&, wchar_t, const char*, size_t, size_t );	// 0x00750f39
	static fn_0074f786_Iter __cdecl _Iput( fn_0074f786_Iter, ios_base&, wchar_t, char*, size_t );	// 0x0075121e
	// The library's inline output loops.
	static fn_0074f786_Iter _Put( fn_0074f786_Iter out, const wchar_t* text, size_t count )
	{
		for( ; 0 < count; --count, ++out, ++text )
			*out = *text;
		return out;
	}
	static fn_0074f786_Iter _Putc( fn_0074f786_Iter out, const char* text, size_t count )
	{
		for( ; 0 < count; --count, ++out, ++text )
			*out = _Widen( *text, (wchar_t*)0 );
		return out;
	}
	static fn_0074f786_Iter _Rep( fn_0074f786_Iter out, wchar_t value, size_t count )
	{
		for( ; 0 < count; --count, ++out )
			*out = value;
		return out;
	}
};
}

#endif	// fn_0074eff0_num_get_h
