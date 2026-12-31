#ifndef OP_UNSORTED_LOGIC_ERROR_H
#define OP_UNSORTED_LOGIC_ERROR_H

// MATCH-ONLY: the library's exception classes, declared here in place of <stdexcept> so that the
// unit that emits their members can claim each at a definition. Include this before anything that
// includes <stdexcept>.
#define _STDEXCEPT_

#include <exception>
#include <xstring>

namespace std { class logic_error : public ::exception
{
public:
	explicit logic_error( const string& message ) : ::exception( "" ), _Str( message ) {}
	virtual ~logic_error();
	virtual const char* what() const;

protected:
	virtual void _Doraise() const;

private:
	string _Str;
}; }

namespace std { class length_error : public logic_error
{
public:
	explicit length_error( const string& message ) : logic_error( message ) {}
	virtual ~length_error();

protected:
	virtual void _Doraise() const;
}; }

// The stream headers' locale code throws this one.
namespace std { class runtime_error : public ::exception
{
public:
	explicit runtime_error( const string& message ) : ::exception( "" ), _Str( message ) {}
	virtual ~runtime_error() {}
	virtual const char* what() const { return _Str.c_str(); }

protected:
	virtual void _Doraise() const { throw *this; }

private:
	string _Str;
}; }

#endif
