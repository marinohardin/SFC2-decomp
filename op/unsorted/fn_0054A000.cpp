// Unit:      unsorted/fn_0054A000.cpp
// Functions: 0x0054a04e to 0x0054aca8, 32 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <sstream>
#include <vector>
#include "unsorted/tClientCharacter.h"
#include "unsorted/tSpecEntry.h"
#include "Common/DynamicAllocator.h"
#include "unsorted/tCampaignInfo.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a068_owner
{
public:
	void fn_0054a068(int a1);

	char	pad00[0x138];
	int	m_138;
};

// FUNCTION: STARFLEETOP 0x0054a068
void fn_0054a068_owner::fn_0054a068(int a1)
{
	m_138 = a1;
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

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a64b_owner
{
public:
	void fn_0054a64b(int a1);

	char	pad00[0x144];
	int	m_144;
};

// FUNCTION: STARFLEETOP 0x0054a64b
void fn_0054a64b_owner::fn_0054a64b(int a1)
{
	m_144 = a1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a658_owner
{
public:
	void fn_0054a658(const std::string & a1);

	char	pad00[0x148];
	std::string	m_148;
};

// FUNCTION: STARFLEETOP 0x0054a658
void fn_0054a658_owner::fn_0054a658(const std::string & a1)
{
	m_148 = a1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a672_owner
{
public:
	void fn_0054a672(const std::string & a1);

	char	pad00[0x158];
	std::string	m_158;
};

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

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a6b5_owner
{
public:
	void fn_0054a6b5();

	char	pad00[0x140];
	int	m_140;
};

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

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a6d1_owner
{
public:
	std::string fn_0054a6d1();

	char	pad00[0x68];
	std::string	m_68;
	std::string	m_78;
	std::string	m_88;
};

// FUNCTION: STARFLEETOP 0x0054a6d1
std::string fn_0054a6d1_owner::fn_0054a6d1()
{
	return m_68 + " " + m_78 + " " + m_88;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a771_owner
{
public:
	const std::string & fn_0054a771();
};

// FUNCTION: STARFLEETOP 0x0054a771
const std::string & fn_0054a771_owner::fn_0054a771()
{
	static std::string s( "Open" );
	return s;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a7d1_owner
{
public:
	std::string fn_0054a7d1();

	char	pad00[0xa8];
	std::vector<int>	m_a8;
};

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

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054a890_owner
{
public:
	std::string fn_0054a890();
};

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
