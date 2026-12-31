#ifndef OP_UNSORTED_LOGIC_ERROR_H
#define OP_UNSORTED_LOGIC_ERROR_H

// MATCH-ONLY: the library's exception classes, declared here in place of <stdexcept> so that a
// unit that emits their members can claim each at a definition: unsorted/fn_0045E000.cpp, and
// unsorted/fn_005E9000.cpp through fn_005E9000_stdexcept.h. Include this before anything that
// includes <stdexcept>.
#define _STDEXCEPT_

#include <exception>
#include <xstring>


namespace std { class logic_error : public ::exception
{
public:
	explicit logic_error( const string& message ) : ::exception( "" ), _Str( message ) {}
#ifdef LOGIC_ERROR_DESTRUCTOR_THROW	// MATCH-ONLY: for a unit whose copy has no exception frame
	virtual ~logic_error() throw();
#else
	virtual ~logic_error();
#endif
	virtual const char* what() const;

protected:
	virtual void _Doraise() const;

private:
	string _Str;
}; }

namespace std { class length_error : public logic_error
{
public:
#ifdef LENGTH_ERROR_CONSTRUCTOR_DECLARED	// MATCH-ONLY: for unsorted/fn_006F4000.cpp, which defines the constructor (0x006f5040) after its caller
	explicit length_error( const string& _S );
	virtual ~length_error() {}

protected:
	virtual void _Doraise() const { throw *this; }

private:
	// MATCH-ONLY: the library's class ends before this member. 0x006f4e40 keeps four bytes more in its
	// frame than it uses; no other source tried gives them, and what they are is not known.
	long _Unused;
#else
	explicit length_error( const string& message ) : logic_error( message ) {}
	virtual ~length_error();

protected:
	virtual void _Doraise() const;
#endif
}; }

namespace std { class out_of_range : public logic_error
{
public:
	explicit out_of_range( const string& message ) : logic_error( message ) {}
	virtual ~out_of_range() throw();

protected:
	virtual void _Doraise() const;
}; }

// The stream headers' locale code throws this one.
namespace std { class runtime_error : public ::exception
{
public:
#ifdef RUNTIME_ERROR_MEMBERS_DECLARED	// MATCH-ONLY: for unsorted/fn_0074B000.cpp, which defines them
	explicit runtime_error( const string& what );
	runtime_error( const runtime_error& that );
	virtual ~runtime_error();
	virtual const char* what() const;

protected:
	virtual void _Doraise() const;
#else
	explicit runtime_error( const string& message ) : ::exception( "" ), _Str( message ) {}
	virtual ~runtime_error() {}
	virtual const char* what() const { return _Str.c_str(); }

protected:
	virtual void _Doraise() const { throw *this; }
#endif

private:
	string _Str;
}; }

#endif
