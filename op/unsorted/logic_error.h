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
#ifdef LOGIC_ERROR_CONSTRUCTOR_CLAIMED	// MATCH-ONLY: for unsorted/fn_0045E000.cpp, which defines it (0x0045e187)
	explicit logic_error( const string& message );
#else
	explicit logic_error( const string& message ) : ::exception( "" ), _Str( message ) {}
#endif
#ifdef LOGIC_ERROR_COPIES_DECLARED	// MATCH-ONLY: for a unit built for speed that throws one of the three
	logic_error( const logic_error& that );	// 0x0045e261
#endif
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

// MATCH-ONLY: as for out_of_range below: the vftable by address, for unsorted/fn_006F4000.cpp, whose constructor
// (0x006f5040) stores it, and no copy of the claimed deleting destructor (0x0045e318) from there.
#ifdef LENGTH_ERROR_VFTABLE_BY_ADDRESS
extern const void* const g_0079e8a0 [];
namespace std { class __declspec( novtable ) length_error; }
#endif

namespace std { class length_error : public logic_error
{
public:
#ifdef LENGTH_ERROR_CONSTRUCTOR_DECLARED	// MATCH-ONLY: for unsorted/fn_006F4000.cpp, which defines the constructor (0x006f5040) after its caller
	explicit length_error( const string& _S );
	length_error( const length_error& that );	// 0x0045e334
	virtual ~length_error();

protected:
	virtual void _Doraise() const;

private:
	// MATCH-ONLY: the library's class ends before this member. 0x006f4e40 keeps four bytes more in its
	// frame than it uses; no other source tried gives them, and what they are is not known.
	long _Unused;
#else
	explicit length_error( const string& message ) : logic_error( message ) {}
#ifdef LOGIC_ERROR_COPIES_DECLARED
	length_error( const length_error& that );	// 0x0045e334
#endif
	virtual ~length_error();

protected:
	virtual void _Doraise() const;
#endif
}; }

// MATCH-ONLY: out_of_range's vftable by address, stored by the constructor's own statement: a unit built for
// speed that expands it otherwise emits the vftable, and with it its own copy of the claimed deleting destructor
// (0x005e96ba).
#ifdef OUT_OF_RANGE_VFTABLE_BY_ADDRESS
extern const void* const g_007b5278[];
namespace std { class __declspec( novtable ) out_of_range; }
#define OUT_OF_RANGE_STORE_VFTABLE *reinterpret_cast< const void* const** >( this ) = g_007b5278;
#else
#define OUT_OF_RANGE_STORE_VFTABLE
#endif

namespace std { class out_of_range : public logic_error
{
public:
	explicit out_of_range( const string& message ) : logic_error( message ) { OUT_OF_RANGE_STORE_VFTABLE }
#ifdef LOGIC_ERROR_COPIES_DECLARED
	out_of_range( const out_of_range& that );	// 0x005e96d6
#endif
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
