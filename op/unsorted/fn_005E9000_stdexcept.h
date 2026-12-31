// MATCH-ONLY: the classes of the library's <stdexcept> that this unit needs (0x005e9627 throws one),
// declared as that header declares them, except where noted. A copy of our own, because the harness
// claims a function with source lines only on the line before its definition, and the library's
// header cannot carry an annotation.
#ifndef FN_005E9000_STDEXCEPT_H
#define FN_005E9000_STDEXCEPT_H

#define _STDEXCEPT_
#include <exception>
#include <xstring>

#pragma pack(push,8)
namespace std { class logic_error : public exception {
public:
	explicit logic_error(const string& _S)
		: exception(""), _Str(_S) {}
	virtual ~logic_error() throw();
	virtual const char *what() const
		{return (_Str.c_str()); }
protected:
	virtual void _Doraise() const
		{_RAISE(*this); }
private:
	string _Str;
	};
}

// The second address is out_of_range's deleting destructor, which calls this body.
// MATCH-ONLY: throw(), to keep the compiler from setting up an exception frame, as the original has
// none.
// FUNCTION: STARFLEETOP 0x005e96ba
// FUNCTION: STARFLEETOP 0x005e9681
inline std::logic_error::~logic_error() throw()
{
}

namespace std { class length_error : public logic_error {
public:
	explicit length_error(const string& _S)
		: logic_error(_S) {}
	virtual ~length_error()
		{}
protected:
	virtual void _Doraise() const
		{_RAISE(*this); }
	};
}

namespace std { class out_of_range : public logic_error {
public:
	explicit out_of_range(const string& _S)
		: logic_error(_S) {}
protected:
	virtual void _Doraise() const;
	};
}

namespace std { class runtime_error : public exception {
public:
	explicit runtime_error(const string& _S)
		: exception(""), _Str(_S) {}
	virtual ~runtime_error()
		{}
	virtual const char *what() const
		{return (_Str.c_str()); }
protected:
	virtual void _Doraise() const
		{_RAISE(*this); }
private:
	string _Str;
	};
}

#pragma pack(pop)

#endif
