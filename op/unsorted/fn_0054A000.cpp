// Unit:      unsorted/fn_0054A000.cpp
// Functions: 0x0054a04e to 0x0054aca8, 32 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_READ_INT32U	// MATCH-ONLY: the copy at 0x00535998
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the copy in fn_00428313.cpp
#include <string>
#include "unsorted/fn_00402fe2_sstream.h"
#include <vector>
#include "unsorted/tClientCharacter.h"
#include "unsorted/tSpecEntry.h"
#include "Common/DynamicAllocator.h"
#include "unsorted/tCampaignInfo.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tObject_0042772f.h"

// MATCH-ONLY: the linker folded the erase of four-byte vectors into this instance.
template<> std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L );

// HYPOTHESIS: the owner is unknown; the string at +0xf8 is all the bytes show.
class fn_0054a04e_owner
{
public:
	void fn_0054a04e( const std::string& a1 );

	char		pad00[0xf8];
	std::string	m_f8;
};

// FUNCTION: STARFLEETOP 0x0054a04e
void fn_0054a04e_owner::fn_0054a04e( const std::string& a1 )
{
	m_f8 = a1;
}

// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_0054a068_owner.h"








// FUNCTION: STARFLEETOP 0x0054a068
void fn_0054a068_owner::fn_0054a068(int a1)
{
	m_138 = a1;
}

#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/fn_0054a6d1_owner.h"
#include "unsorted/fn_0054a771_owner.h"
#include "unsorted/fn_0054a7d1_owner.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tShip.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a890_owner
{
public:
	std::string fn_0054a890();
};

// Compares two campaign infos.
// HYPOTHESIS: the casts. A getter whose code is shared with another class's getter is claimed
// under that class, and three of those return a text member by its address.
// FUNCTION: STARFLEETOP 0x0054a075
bool tCampaignInfo::fn_0054a075(tCampaignInfo &other)
{
	if( (const std::string&)( (tShip*)this )->fn_0055658b() == (const std::string&)( (tShip*)&other )->fn_0055658b()
		&& ( (fn_0054a6d1_owner*)this )->fn_0054a6d1() == ( (fn_0054a6d1_owner*)&other )->fn_0054a6d1() )
	{
		if( *(std::string*)( (fn_0053f25c_owner*)this )->fn_0053f25c() == *(std::string*)( (fn_0053f25c_owner*)&other )->fn_0053f25c()
		&& ( (fn_0054a771_owner*)this )->fn_0054a771() == ( (fn_0054a771_owner*)&other )->fn_0054a771()
		&& ( (fn_0054a7d1_owner*)this )->fn_0054a7d1() == ( (fn_0054a7d1_owner*)&other )->fn_0054a7d1()
		&& *(std::string*)( (tSpecEntry*)this )->fn_0054a889() == *(std::string*)( (tSpecEntry*)&other )->fn_0054a889()
		&& ( (fn_0054a890_owner*)this )->fn_0054a890() == ( (fn_0054a890_owner*)&other )->fn_0054a890()
		&& ( (tObject_00543551*)this )->fn_0054a8c8() == ( (tObject_00543551*)&other )->fn_0054a8c8()
		&& fn_0054a8cf() == other.fn_0054a8cf()
		&& *(std::string*)( (tBaseWeapon*)this )->tBaseWeapon::vfunction121() == *(std::string*)( (tBaseWeapon*)&other )->tBaseWeapon::vfunction121()
		&& fn_0054a8d4() == other.fn_0054a8d4() )
			return true;
	}

	return false;
}

// Orders two campaign infos by the getters the comparison above uses.
// HYPOTHESIS: the casts, for the same reason.
// FUNCTION: STARFLEETOP 0x0054a27f
bool tCampaignInfo::fn_0054a27f(tCampaignInfo &other)
{
	if( (const std::string&)( (tShip*)this )->fn_0055658b() != (const std::string&)( (tShip*)&other )->fn_0055658b() )
	{
		if( (const std::string&)( (tShip*)this )->fn_0055658b() < (const std::string&)( (tShip*)&other )->fn_0055658b() )
			return true;
		else
			return false;
	}
	if( ( (fn_0054a6d1_owner*)this )->fn_0054a6d1() != ( (fn_0054a6d1_owner*)&other )->fn_0054a6d1() )
	{
		if( ( (fn_0054a6d1_owner*)this )->fn_0054a6d1() < ( (fn_0054a6d1_owner*)&other )->fn_0054a6d1() )
			return true;
		else
			return false;
	}
	if( ( (tObject_00543551*)this )->fn_0054a8c8() != ( (tObject_00543551*)&other )->fn_0054a8c8() )
	{
		if( ( (tObject_00543551*)this )->fn_0054a8c8() < ( (tObject_00543551*)&other )->fn_0054a8c8() )
			return true;
		else
			return false;
	}
	if( *(std::string*)( (fn_0053f25c_owner*)this )->fn_0053f25c() != *(std::string*)( (fn_0053f25c_owner*)&other )->fn_0053f25c() )
	{
		if( *(std::string*)( (fn_0053f25c_owner*)this )->fn_0053f25c() < *(std::string*)( (fn_0053f25c_owner*)&other )->fn_0053f25c() )
			return true;
		else
			return false;
	}
	if( ( (fn_0054a771_owner*)this )->fn_0054a771() != ( (fn_0054a771_owner*)&other )->fn_0054a771() )
	{
		if( ( (fn_0054a771_owner*)this )->fn_0054a771() < ( (fn_0054a771_owner*)&other )->fn_0054a771() )
			return true;
		else
			return false;
	}
	if( ( (fn_0054a7d1_owner*)this )->fn_0054a7d1() != ( (fn_0054a7d1_owner*)&other )->fn_0054a7d1() )
	{
		if( ( (fn_0054a7d1_owner*)this )->fn_0054a7d1() < ( (fn_0054a7d1_owner*)&other )->fn_0054a7d1() )
			return true;
		else
			return false;
	}
	if( *(std::string*)( (tSpecEntry*)this )->fn_0054a889() != *(std::string*)( (tSpecEntry*)&other )->fn_0054a889() )
	{
		if( *(std::string*)( (tSpecEntry*)this )->fn_0054a889() < *(std::string*)( (tSpecEntry*)&other )->fn_0054a889() )
			return true;
		else
			return false;
	}
	if( ( (fn_0054a890_owner*)this )->fn_0054a890() != ( (fn_0054a890_owner*)&other )->fn_0054a890() )
	{
		if( ( (fn_0054a890_owner*)this )->fn_0054a890() < ( (fn_0054a890_owner*)&other )->fn_0054a890() )
			return true;
		else
			return false;
	}
	if( fn_0054a8cf() != other.fn_0054a8cf() )
	{
		if( fn_0054a8cf() < other.fn_0054a8cf() )
			return true;
		else
			return false;
	}
	if( *(std::string*)( (tBaseWeapon*)this )->tBaseWeapon::vfunction121() != *(std::string*)( (tBaseWeapon*)&other )->tBaseWeapon::vfunction121() )
	{
		if( *(std::string*)( (tBaseWeapon*)this )->tBaseWeapon::vfunction121() < *(std::string*)( (tBaseWeapon*)&other )->tBaseWeapon::vfunction121() )
			return true;
		else
			return false;
	}
	if( fn_0054a8d4() != other.fn_0054a8d4() )
	{
		if( fn_0054a8d4() < other.fn_0054a8d4() )
			return true;
		else
			return false;
	}

	return false;
}

// HYPOTHESIS: tClientCharacter.h declares this accessor on tObject_00543551 without placing its
// members, so it reads the int at +0x13c by offset.
// FUNCTION: STARFLEETOP 0x0054a61d
int tObject_00543551::fn_0054a61d() const
{
	return *(const int *)((const char *)this + 0x13c);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a624_owner
{
public:
	int fn_0054a624();

	char	pad00[0x138];
	int	m_138;
};

// FUNCTION: STARFLEETOP 0x0054a624
int fn_0054a624_owner::fn_0054a624()
{
	int & r = m_138;
	++r;
	return r;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a637_owner
{
public:
	bool fn_0054a637();

	char	pad00[0x138];
	int	m_138;
	int	m_13c;
};

// FUNCTION: STARFLEETOP 0x0054a637
bool fn_0054a637_owner::fn_0054a637()
{
	return m_138 < m_13c;
}

// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_0054a64b_owner.h"








// FUNCTION: STARFLEETOP 0x0054a64b
void fn_0054a64b_owner::fn_0054a64b(int a1)
{
	m_144 = a1;
}

// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_0054a658_owner.h"








// FUNCTION: STARFLEETOP 0x0054a658
void fn_0054a658_owner::fn_0054a658(const std::string & a1)
{
	m_148 = a1;
}

// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_0054a672_owner.h"








// FUNCTION: STARFLEETOP 0x0054a672
void fn_0054a672_owner::fn_0054a672(const std::string & a1)
{
	m_158 = a1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a68c_owner
{
public:
	int fn_0054a68c();

	char	pad00[0x140];
	int	m_140;
};

// FUNCTION: STARFLEETOP 0x0054a68c
int fn_0054a68c_owner::fn_0054a68c()
{
	int & r = m_140;
	++r;
	return r;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a69f_owner
{
public:
	int fn_0054a69f();

	char	pad00[0x140];
	int	m_140;
};

// FUNCTION: STARFLEETOP 0x0054a69f
int fn_0054a69f_owner::fn_0054a69f()
{
	int & r = m_140;
	r = (r - 1 >= 0) ? r - 1 : 0;
	return r;
}

#include "unsorted/fn_0054a6b5_owner.h"
// The class is in the header above; empty lines keep the line numbers.








// FUNCTION: STARFLEETOP 0x0054a6b5
void fn_0054a6b5_owner::fn_0054a6b5()
{
	m_140 = 0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a6bd_owner
{
public:
	bool fn_0054a6bd();

	char	pad00[0x140];
	int	m_140;
	int	m_144;
};

// FUNCTION: STARFLEETOP 0x0054a6bd
bool fn_0054a6bd_owner::fn_0054a6bd()
{
	return m_140 < m_144;
}

// MATCH-ONLY: the two append overloads operator+ uses, written as the units that claim them
// (0x00406003 and 0x0040ed42) write them, so that the copies this unit compiles equal the
// original's rather than the header's.
template<> inline std::string& std::string::append( const std::string& _X, size_type _P, size_type _M )
{
	if (_X.size() < _P)
		_Xran();
	size_type _N = _X.size() - _P;
	if (_N < _M)
		_M = _N;
	if (npos - _Len <= _M)
		_Xlen();
	if (0 < _M && _Grow(_N = _Len + _M))
	{
		std::char_traits<char>::copy(_Ptr + _Len, &_X.c_str()[_P], _M);
		_Eos(_N);
	}
	return (*this);
}

template<> inline std::string& std::string::append( const char* _S, size_type _M )
{
	if (npos - _Len <= _M)
		_Xlen();
	size_type _N;
	if (0 < _M && _Grow(_N = _Len + _M))
	{
		std::char_traits<char>::copy(_Ptr + _Len, _S, _M);
		_Eos(_N);
	}
	return (*this);
}

// The class is in the header below; empty lines keep the line numbers.
#include "unsorted/fn_0054a6d1_owner.h"










// FUNCTION: STARFLEETOP 0x0054a6d1
std::string fn_0054a6d1_owner::fn_0054a6d1()
{
	return m_68 + " " + m_78 + " " + m_88;
}

// The class is in the header below; empty lines keep the line numbers.
#include "unsorted/fn_0054a771_owner.h"





// FUNCTION: STARFLEETOP 0x0054a771
const std::string & fn_0054a771_owner::fn_0054a771()
{
	static std::string s( "Open" );
	return s;
}

// The class is in the header below; empty lines keep the line numbers.
#include "unsorted/fn_0054a7d1_owner.h"








// FUNCTION: STARFLEETOP 0x0054a7d1
std::string fn_0054a7d1_owner::fn_0054a7d1()
{
	std::stringstream ss;
	char buffer[0x100];
	for ( std::vector<int>::iterator i = m_a8.begin(); i != m_a8.end(); ++i )
		ss << _itoa( *i, buffer, 10 ) << " ";
	return ss.str();
}

// FUNCTION: STARFLEETOP 0x0054a889
tStoresState* tSpecEntry::fn_0054a889()
{
	return &field_0xf8;
}

// FUNCTION: STARFLEETOP 0x0054a890
std::string fn_0054a890_owner::fn_0054a890()
{
	return std::string( "" );
}

// HYPOTHESIS: tClientCharacter.h declares this accessor on tObject_00543551 without placing its
// members, so it reads the int at +0x138 by offset.
// FUNCTION: STARFLEETOP 0x0054a8c8
int tObject_00543551::fn_0054a8c8() const
{
	return *(const int *)((const char *)this + 0x138);
}

template<> tAllocatedClass* tClassAllocator<tCampaignInfo>::mAllocate();
template<> void tClassAllocator<tCampaignInfo>::mAssignAllocID( iAllocatorID allocID );

// FUNCTION: STARFLEETOP 0x0054a8d4
const std::string &tCampaignInfo::fn_0054a8d4()
{
	return m_158;
}

// MATCH-ONLY: the SDK's template constructor, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x0054a8db
template<>
tClassAllocator<tCampaignInfo>::tClassAllocator()
{
	tDynamicAllocator::Instance()->mAddToAllocList( typeid( tCampaignInfo ), this );
}

// FUNCTION: STARFLEETOP 0x0054a917
template<>
tAllocatedClass* tClassAllocator<tCampaignInfo>::mAllocate()
{
	tCampaignInfo* pClass = new tCampaignInfo();

	pClass->mSetAllocatorID( fAllocID );

	return pClass;
}

// MATCH-ONLY: the SDK's template mAssignAllocID, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x0054a963
template<>
void tClassAllocator<tCampaignInfo>::mAssignAllocID( iAllocatorID allocID )
{
	fAllocID = allocID;
}

// HYPOTHESIS: the vector writer for tCampaignInfo's list; the cast names the unsigned write, as
// tCampaignInfo::StreamOut does for the same address.
// FUNCTION: STARFLEETOP 0x0054a96f
nDataStore::tOutput& fn_0054a96f( nDataStore::tOutput& output, const std::vector< long >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< long >::const_iterator i = value.begin(); i != value.end(); i++ )
		output << (int32u)*i;

	return output;
}

// Defined below (0x0054abc5).
template<> void std::vector< long >::reserve( size_type _N );

// MATCH-ONLY: hands the call in the reader below on to the vector's reserve.
class fn_0054abc5_owner
{
public:
	void fn_0054abc5( int32u size ) { ((std::vector< long >*)this)->reserve( size ); }
};

// HYPOTHESIS: the vector reader that pairs with the writer above; the casts name the folded
// library members the original calls.
// FUNCTION: STARFLEETOP 0x0054a9c5
nDataStore::tInput& fn_0054a9c5( nDataStore::tInput& input, std::vector< long >& value )
{
	std::vector< tObject* >& objects = *(std::vector< tObject* >*)&value;
	objects.erase( objects.begin(), objects.end() );

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	((fn_0054abc5_owner*)&value)->fn_0054abc5( size );

	for( int32u i = 0; i < size; i++ )
	{
		int32u element;
		input >> element;
		((tObject_0042772f*)&value)->fn_0042772f( *(const int*)&element );
	}

	return input;
}

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized so that VC6 compiles it here, after
// 0x0054a6d1 and before the function below, which keeps no unwind state for its returned copy.
template<> inline void std::string::_Tidy( bool _Built )
{
	if (!_Built || _Ptr == 0)
		;
	else if (_Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN)
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// Returns the next piece of a text up to the separator and moves the position past it; the piece is
// empty at the end of the text.
// HYPOTHESIS: the cast. The original compares the position as a signed number.
// FUNCTION: STARFLEETOP 0x0054aa2a
std::string fn_0054aa2a( const std::string& text, const std::string& separator, std::string::size_type& position )
{
	int count = 0;
	std::string piece;

	std::string::const_iterator i = text.begin();
	for( int skip = 0; skip < (int)position && i != text.end(); skip++ )
		i++;

	while( i != text.end() )
	{
		std::string::const_iterator s = separator.begin();
		while( s != separator.end() && *i == *s )
			s++;
		if( s != separator.end() )
			break;
		i++;
		count++;
	}

	while( i != text.end() )
	{
		piece.append( 1, *i );
		i++;
		count++;

		std::string::const_iterator s = separator.begin();
		while( s != separator.end() && *i != *s )
			s++;
		if( s != separator.end() )
			break;
	}

	position += count;
	return piece;
}

// The library's vector::reserve for the list of longs that the reader above fills.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054abc5
template<> void std::vector< long >::reserve( size_type _N )
{
	if( capacity() < _N )
	{
		iterator _S = allocator.allocate( _N, (void *)0 );
		_Ucopy( _First, _Last, _S );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size();
		_First = _S;
	}
}

#include <stdlib.h>

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not
// defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0054ac90
void fn_0054ac90()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0054ac9c
void fn_0054ac9c()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0054aca8
void fn_0054aca8()
{
	atexit(fn_004bd431);
}
