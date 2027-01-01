//	fn_007547af_money_put.h: the library's money_put<char>, for the units that define its members, call
//	them or build the facet (fn_00754000.cpp to fn_00756000.cpp).
// Evidence:  calls (original name and file unknown)

#ifndef fn_007547af_money_put_h
#define fn_007547af_money_put_h 1

#include <locale>
#include <string>

typedef std::ostreambuf_iterator<char, std::char_traits<char> > fn_007547af_Iter;

// MATCH-ONLY: money_put<char> as an explicit specialization whose members are declared only. VC6 compiles
// the library's in-class body wherever a unit calls a member or builds the facet's table, even where the
// member is declared as a specialization, and those copies differ from the claimed ones. Here each member
// has the one definition that is claimed.
namespace std
{
template<> class money_put<char, fn_007547af_Iter> : public locale::facet
{
public:
	explicit money_put(size_t refs = 0) : locale::facet(refs) { _Init(_Locinfo()); }
	money_put(const _Locinfo& info, size_t refs = 0) : locale::facet(refs) { _Init(info); }
	static size_t __cdecl _Getcat() { return _LC_MONETARY; }
	static locale::id id;
	virtual ~money_put() {}
protected:
	void _Init(const _Locinfo&) {}
	// Defined in fn_00754000.cpp (0x007547af, 0x007548d9).
	inline virtual fn_007547af_Iter do_put(fn_007547af_Iter, bool, ios_base&, char, long double) const;
	inline virtual fn_007547af_Iter do_put(fn_007547af_Iter, bool, ios_base&, char, const string&) const;
private:
	// Defined in fn_00755000.cpp (0x0075580f).
	fn_007547af_Iter _Putmfld(fn_007547af_Iter, bool, ios_base&, char, bool, string) const;
	// The library's inline output loops.
	static fn_007547af_Iter _Put(fn_007547af_Iter out, const char* text, size_t count)
	{
		for (; 0 < count; --count, ++out, ++text)
			*out = *text;
		return (out);
	}
	static fn_007547af_Iter _Rep(fn_007547af_Iter out, char value, size_t count)
	{
		for (; 0 < count; --count, ++out)
			*out = value;
		return (out);
	}
};
}

#endif	// fn_007547af_money_put_h
