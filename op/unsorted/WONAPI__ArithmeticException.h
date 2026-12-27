//	WONAPI__ArithmeticException.h: what the big integer's functions throw.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__ArithmeticException_h
#define WONAPI__ArithmeticException_h 1

#include <exception>
#include <string>

// The exe's type information names the class and its base; slot 1 of its vftable (0x007bb00c) is
// exception's own.
// HYPOTHESIS: 0x1c bytes, from the object 0x006ec1c0 throws; the member's name; the constructor from
// a string is only seen expanded, at the throws.
namespace WONAPI { class ArithmeticException : public std::exception
{
public:
	// MATCH-ONLY: for 0x006ec1c0: the exe passes the literal -1 where this library header's
	// operator= passes npos.
	ArithmeticException( const std::string& description ) { m_0c.assign( description, 0, (size_t)-1 ); }

private:
	std::string m_0c;
}; }

#endif	// WONAPI__ArithmeticException_h
