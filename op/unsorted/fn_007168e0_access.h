//	fn_007168e0_access.h
//
//	Reaches the getter at 0x007168e0 under the name the symbol table has for it.
//
#if !defined( fn_007168e0_access_h )
#define fn_007168e0_access_h

#include <locale>

// MATCH-ONLY: the request's getter of the byte at +0x0c (0x007168e0) is folded with a protected
// member of the library's numpunct, the name the symbol table has. The library's class defines it
// inline, so only as much of the class is declared here as the call needs; the class derived from
// it only reaches the protected member.
namespace std
{
template<> class numpunct<char>
{
protected:
	virtual char do_decimal_point() const;
};
}

class fn_007168e0_access : public std::numpunct<char>
{
public:
	typedef std::numpunct<char> base;
	char fn_007168e0() const
	{
		return this->base::do_decimal_point();
	}
};

#endif
