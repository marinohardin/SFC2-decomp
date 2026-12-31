#ifndef OP_UNSORTED_LOGIC_ERROR_H
#define OP_UNSORTED_LOGIC_ERROR_H

// MATCH-ONLY: the library's exception classes, declared here in place of <stdexcept> so that a
// unit that emits their members can claim each at a definition: unsorted/fn_0045E000.cpp, and
// unsorted/fn_005E9000.cpp through fn_005E9000_stdexcept.h. Include this before anything that
// includes <stdexcept>.
#define _STDEXCEPT_

#include <exception>
#include <xstring>

// MATCH-ONLY: a unit whose ~logic_error has no exception frame defines this as throw().
#ifndef LOGIC_ERROR_DESTRUCTOR_THROW
#define LOGIC_ERROR_DESTRUCTOR_THROW
#endif

namespace std { class logic_error : public ::exception
{
public:
	explicit logic_error( const string& message ) : ::exception( "" ), _Str( message ) {}
	virtual ~logic_error() LOGIC_ERROR_DESTRUCTOR_THROW;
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

namespace std { class out_of_range : public logic_error
{
public:
	explicit out_of_range( const string& message ) : logic_error( message ) {}
	virtual ~out_of_range() LOGIC_ERROR_DESTRUCTOR_THROW;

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
