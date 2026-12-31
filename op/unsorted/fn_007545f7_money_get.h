//	fn_007545f7_money_get.h: the library's money_get<char>, for the unit that only builds the facet
//	(fn_00756000.cpp).
// Evidence:  calls (original name and file unknown)

#ifndef fn_007545f7_money_get_h
#define fn_007545f7_money_get_h 1

#include <locale>
#include <string>

typedef std::istreambuf_iterator<char, std::char_traits<char> > fn_007545f7_Iter;

// MATCH-ONLY: money_get<char> as an explicit specialization whose members are declared only, for the
// reason fn_007547af_money_put.h gives. fn_00754000.cpp, which defines them, keeps the library's class.
namespace std
{
template<> class money_get<char, fn_007545f7_Iter> : public locale::facet
{
public:
	explicit money_get(size_t refs = 0) : locale::facet(refs) { _Init(_Locinfo()); }
	static size_t __cdecl _Getcat() { return _LC_MONETARY; }
	static locale::id id;
	virtual ~money_get() {}
protected:
	void _Init(const _Locinfo&) {}
	virtual fn_007545f7_Iter do_get(fn_007545f7_Iter, fn_007545f7_Iter, bool, ios_base&, ios_base::iostate&, long double&) const;	// 0x007545f7
	virtual fn_007545f7_Iter do_get(fn_007545f7_Iter, fn_007545f7_Iter, bool, ios_base&, ios_base::iostate&, string&) const;	// 0x00754725
private:
	string _Getmfld(fn_007545f7_Iter&, fn_007545f7_Iter&, bool, ios_base&) const;	// 0x00754f9a
};
}

#endif	// fn_007545f7_money_get_h
