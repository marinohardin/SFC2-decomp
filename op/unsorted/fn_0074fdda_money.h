//	fn_0074fdda_money.h: the library's wide money facets, whose members are spread over the units
//	fn_0074F000.cpp to fn_00751000.cpp.
// Evidence:  vtable (the library's classes; original file unknown)

#ifndef fn_0074fdda_money_h
#define fn_0074fdda_money_h 1

#include <locale>
#include <string>

typedef std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> > fn_0074eff0_Iter;
typedef std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > fn_0074f786_Iter;

// MATCH-ONLY: the two facets as explicit specializations whose members are declared only, for the reason
// fn_0074eff0_num_get.h gives. fn_00751000.cpp, which instantiates both, keeps the library's classes.
namespace std
{
template<> class money_get<wchar_t, fn_0074eff0_Iter> : public locale::facet
{
public:
	money_get( const _Locinfo&, size_t refs = 0 ) : locale::facet( refs ) {}
	static size_t __cdecl _Getcat() { return _LC_MONETARY; }
	static locale::id id;
	virtual ~money_get() {}
protected:
	// MATCH-ONLY: inline, for the kind of COMDAT the copies of fn_00751000.cpp have.
	inline virtual fn_0074eff0_Iter do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, bool, ios_base&, ios_base::iostate&, long double& ) const;	// 0x0074fdda
	inline virtual fn_0074eff0_Iter do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, bool, ios_base&, ios_base::iostate&, wstring& ) const;	// 0x0074ff0f
private:
	wstring _Getmfld( fn_0074eff0_Iter&, fn_0074eff0_Iter&, bool, ios_base& ) const;	// 0x00751568
};

template<> class money_put<wchar_t, fn_0074f786_Iter> : public locale::facet
{
public:
	money_put( const _Locinfo&, size_t refs = 0 ) : locale::facet( refs ) {}
	static size_t __cdecl _Getcat() { return _LC_MONETARY; }
	static locale::id id;
	virtual ~money_put() {}
protected:
	// MATCH-ONLY: inline, for the kind of COMDAT the copies of fn_00751000.cpp have.
	inline virtual fn_0074f786_Iter do_put( fn_0074f786_Iter, bool, ios_base&, wchar_t, long double ) const;	// 0x0074ff99
	inline virtual fn_0074f786_Iter do_put( fn_0074f786_Iter, bool, ios_base&, wchar_t, const wstring& ) const;	// 0x007500cd
private:
	fn_0074f786_Iter _Putmfld( fn_0074f786_Iter, bool, ios_base&, wchar_t, bool, wstring ) const;	// 0x00751e16
	// The library's inline output loops.
	static fn_0074f786_Iter _Put( fn_0074f786_Iter out, const wchar_t* text, size_t count )
	{
		for( ; 0 < count; --count, ++out, ++text )
			*out = *text;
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

#endif	// fn_0074fdda_money_h
