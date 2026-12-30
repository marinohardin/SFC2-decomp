// Unit:      unsorted/fn_0074C740.cpp
// Functions: 0x0074c740 to 0x0074cd11, 9 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: 0x0074c758 calls the string's assign (0x00403b49)
#include <locale.h>
#include <locale>
#include <string>
#include <stdlib.h>

#include "unsorted/fn_00402b22_Inner.h"
#include "unsorted/fn_00402b90_Obj.h"
#include "unsorted/fn_0040683e_Numpunct.h"

void fn_004bd431();
void fn_0074e55c();

typedef std::istreambuf_iterator<char, std::char_traits<char> > fn_0074c811_InIter;
typedef std::ostreambuf_iterator<char, std::char_traits<char> > fn_0074c811_Iter;

// MATCH-ONLY: num_get<char> and num_put<char> with their members declared only. This unit builds the
// facets and so their tables, for which VC6 compiles every library member; the claimed ones are defined
// in other units, those of num_get in fn_00405000.cpp and do_put for bool at 0x0041a8b2 in
// fn_0041A000.cpp.
namespace std
{
template<> class num_get<char, fn_0074c811_InIter> : public locale::facet
{
public:
	num_get( const _Locinfo&, size_t refs = 0 ) : locale::facet( refs ) {}
	static size_t __cdecl _Getcat() { return _LC_NUMERIC; }
	static locale::id id;
	virtual ~num_get() {}
protected:
	virtual fn_0074c811_InIter do_get( fn_0074c811_InIter, fn_0074c811_InIter, ios_base&, ios_base::iostate&, bool& ) const;
	virtual fn_0074c811_InIter do_get( fn_0074c811_InIter, fn_0074c811_InIter, ios_base&, ios_base::iostate&, unsigned short& ) const;
	virtual fn_0074c811_InIter do_get( fn_0074c811_InIter, fn_0074c811_InIter, ios_base&, ios_base::iostate&, unsigned int& ) const;
	virtual fn_0074c811_InIter do_get( fn_0074c811_InIter, fn_0074c811_InIter, ios_base&, ios_base::iostate&, long& ) const;
	virtual fn_0074c811_InIter do_get( fn_0074c811_InIter, fn_0074c811_InIter, ios_base&, ios_base::iostate&, unsigned long& ) const;
	virtual fn_0074c811_InIter do_get( fn_0074c811_InIter, fn_0074c811_InIter, ios_base&, ios_base::iostate&, float& ) const;
	virtual fn_0074c811_InIter do_get( fn_0074c811_InIter, fn_0074c811_InIter, ios_base&, ios_base::iostate&, double& ) const;
	virtual fn_0074c811_InIter do_get( fn_0074c811_InIter, fn_0074c811_InIter, ios_base&, ios_base::iostate&, long double& ) const;
	virtual fn_0074c811_InIter do_get( fn_0074c811_InIter, fn_0074c811_InIter, ios_base&, ios_base::iostate&, void*& ) const;
};

template<> class num_put<char, fn_0074c811_Iter> : public locale::facet
{
public:
	num_put( const _Locinfo&, size_t refs = 0 ) : locale::facet( refs ) {}
	static size_t __cdecl _Getcat() { return _LC_NUMERIC; }
	static locale::id id;
	virtual ~num_put() {}
protected:
	virtual fn_0074c811_Iter do_put( fn_0074c811_Iter, ios_base&, char, bool ) const;
	virtual fn_0074c811_Iter do_put( fn_0074c811_Iter, ios_base&, char, long ) const;
	virtual fn_0074c811_Iter do_put( fn_0074c811_Iter, ios_base&, char, unsigned long ) const;
	virtual fn_0074c811_Iter do_put( fn_0074c811_Iter, ios_base&, char, double ) const;
	virtual fn_0074c811_Iter do_put( fn_0074c811_Iter, ios_base&, char, long double ) const;
	virtual fn_0074c811_Iter do_put( fn_0074c811_Iter, ios_base&, char, const void* ) const;
};
}

typedef std::num_get<char, std::istreambuf_iterator<char, std::char_traits<char> > > fn_0074c811_NumGet;
typedef std::num_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > > fn_0074c811_NumPut;
typedef std::codecvt<char, char, int> fn_0074c811_Codecvt;

// The library's use_facet for each narrow facet, by the names they are claimed under. The one for
// codecvt<char, char, int> is claimed as collate<char>'s.
const std::ctype<char>& __cdecl fn_00404b5e( const std::locale&, const std::ctype<char>*, bool );
namespace std
{
template<> const num_get<char, istreambuf_iterator<char, char_traits<char> > >& use_facet( const locale&, const num_get<char, istreambuf_iterator<char, char_traits<char> > >*, bool );
}
const fn_0074c811_NumPut& fn_0041a7d6( const std::locale&, const fn_0074c811_NumPut*, bool );
const std::numpunct<char>& fn_004060d8( const std::locale&, const std::numpunct<char>*, bool );
const std::collate<char>& fn_00406355( const std::locale&, const std::collate<char>*, bool );

// MATCH-ONLY: always expanded, so that the constructor in 0x0074c811 calls the library's _Init by the
// name it is claimed under (0x0040683e) and this unit emits no copy of its own.
template<> inline void std::numpunct<char>::_Init( const std::_Locinfo& info )
{
	( (fn_0040683e_Numpunct*)this )->fn_0040683e( info );
}

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0074c740
void fn_0074c740()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: as above.
// FUNCTION: STARFLEETOP 0x0074c74c
void fn_0074c74c()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: no caller or class name is known; the function returns a copy of a string at +0x30.
class fn_0074c758_Owner
{
public:
	std::string fn_0074c758() const;
	char m0[0x30];
	std::string m30;
};

// FUNCTION: STARFLEETOP 0x0074c758
std::string fn_0074c758_Owner::fn_0074c758() const
{
	return m30;
}

// FUNCTION: STARFLEETOP 0x0074c78e
std::locale& std::locale::_Addfac( facet* newFacet, size_t id, size_t category )
{
	if ( _Ptr->_Refs > 1 )
	{
		( (fn_00402b22_Inner*)_Ptr )->fn_00402b3a();
		_Ptr = new _Locimp( *_Ptr );
	}
	_Ptr->_Addfac( newFacet, id );
	if ( category != 0 )
		_Ptr->_Name = "*";
	return *this;
}

// FUNCTION: STARFLEETOP 0x0074c811
std::locale::_Locimp* __cdecl std::locale::_Locimp::_Makeloc( const _Locinfo& info, category categories, _Locimp* result, const locale* source )
{
	std::_Lockit lock;
	if ( categories & _M_CTYPE )
	{
		if ( source == 0 )
			result->_Addfac( new std::ctype<char>( info ), std::ctype<char>::id );
		else
			result->_Addfac( (facet*)&fn_00404b5e( *source, 0, true ), std::ctype<char>::id );
	}
	if ( categories & _M_NUMERIC )
	{
		if ( source == 0 )
			result->_Addfac( new fn_0074c811_NumGet( info ), fn_0074c811_NumGet::id );
		else
			result->_Addfac( (facet*)&std::use_facet( *source, (const fn_0074c811_NumGet*)0, true ), fn_0074c811_NumGet::id );
	}
	if ( categories & _M_NUMERIC )
	{
		if ( source == 0 )
			result->_Addfac( new fn_0074c811_NumPut( info ), fn_0074c811_NumPut::id );
		else
			result->_Addfac( (facet*)&fn_0041a7d6( *source, 0, true ), fn_0074c811_NumPut::id );
	}
	if ( categories & _M_NUMERIC )
	{
		if ( source == 0 )
			result->_Addfac( new std::numpunct<char>( info ), std::numpunct<char>::id );
		else
			result->_Addfac( (facet*)&fn_004060d8( *source, 0, true ), std::numpunct<char>::id );
	}
	if ( categories & _M_CTYPE )
	{
		if ( source == 0 )
			result->_Addfac( new fn_0074c811_Codecvt( info ), fn_0074c811_Codecvt::id );
		else
			result->_Addfac( (facet*)&fn_00406355( *source, 0, true ), fn_0074c811_Codecvt::id );
	}
	_Makexloc( info, categories, result, source );
	_Makewloc( info, categories, result, source );
	result->_Cat |= categories;
	result->_Name = ( (const fn_0074c758_Owner&)info ).fn_0074c758();
	return result;
}

// FUNCTION: STARFLEETOP 0x0074ca85
std::locale::_Locimp::_Locimp( const _Locimp& other )
	: facet( 1 ), _Fv( 0 ), _Nfv( other._Nfv ), _Cat( other._Cat ), _Xpar( other._Xpar ), _Name( other._Name )
{
	std::_Lockit lock;
	if ( &other == _Clocptr )
		_Makeloc( _Locinfo(), all, this, 0 );
	else
	{
		std::_Lockit copyLock;
		if ( _Nfv > 0 )
		{
			if ( ( _Fv = (facet**)malloc( _Nfv * sizeof( facet* ) ) ) == 0 )
				fn_0074e55c();
			for ( size_t index = _Nfv; index > 0; )
			{
				--index;
				facet* entry = other._Fv[index];
				_Fv[index] = entry;
				if ( entry != 0 )
					( (fn_00402b90_Obj*)entry )->fn_00402b90();
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x0074cba5
void std::locale::_Locimp::_Addfac( facet* newFacet, size_t id )
{
	std::_Lockit lock;
	const size_t minimumCount = 32;
	if ( _Nfv <= id )
	{
		size_t count = id + 1;
		if ( count < minimumCount )
			count = minimumCount;
		facet** facets = (facet**)realloc( _Fv, count * sizeof( facet* ) );
		if ( facets == 0 )
			fn_0074e55c();
		_Fv = facets;
		for ( ; _Nfv < count; ++_Nfv )
			_Fv[_Nfv] = 0;
	}
	( (fn_00402b90_Obj*)newFacet )->fn_00402b90();
	if ( _Fv[id] != 0 )
		delete ( (fn_00402b22_Inner*)_Fv[id] )->fn_00402b3a();
	_Fv[id] = newFacet;
}

// FUNCTION: STARFLEETOP 0x0074cc58
std::_Locinfo::_Locinfo( const char* name )
{
	_Oname = setlocale( LC_ALL, 0 );
	const char* current;
	_Nname = !name || !( current = setlocale( LC_ALL, name ) ) ? "*" : current;
}

// FUNCTION: STARFLEETOP 0x0074cd11
std::_Locinfo::~_Locinfo()
{
	if( _Oname.size() > 0 )
		setlocale( LC_ALL, _Oname.c_str() );
}
