// Unit:      unsorted/fn_006E1000.cpp
// Functions: 0x006e1160 to 0x006e1f90, 37 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

// MATCH-ONLY: 0x006e1b60 calls the library's wmemmove (0x0055d15f), which VC6 expands there when it
// sees the body in <wchar.h>; so that body gets another name here and the function is declared.
#define WONAPI_REFCOUNT_VFTABLE_BY_ADDRESS	// MATCH-ONLY: see WONAPI__RefCount.h
#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#define wmemmove wmemmove_expanded
#include <wchar.h>
#undef wmemmove
extern "C" wchar_t* wmemmove( wchar_t*, const wchar_t*, size_t );
#define XSTRING_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: the destructor of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow is called, never emitted here
#define XSTRING_GROW_EXPANDED
#include <xstring>

// The specialization 0x0046eb99, defined in unsorted/fn_0046E000.cpp.
template <>
bool std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::_Grow( size_type _N, bool _Trim );

namespace std
{
// MATCH-ONLY: the header's definition for this one type, given before any use, so that VC6 folds
// the value in 0x006e1700 and 0x006e1840 as the original does; selectany keeps it one copy among
// those the other units make.
template<> __declspec(selectany) const string::size_type string::npos = (string::size_type)-1;
template<> __declspec(selectany) const wstring::size_type wstring::npos = (wstring::size_type)-1;

// MATCH-ONLY: the header's _Grow for char, which the original expands in 0x006e1a20 and calls
// (0x00403dae) everywhere else, and the header's append with it.
template<> inline bool string::_Grow_expanded( size_type _N, bool _Trim )
{
	if ( max_size() < _N )
		_Xlen();
	if ( _Trim )
		_Len = 0;
	else if ( _N < _Len )
		_Len = _N;
	if ( _Ptr != 0 && _Refcnt( _Ptr ) != 0 && _Refcnt( _Ptr ) != _FROZEN )
		if ( _N == 0 )
		{
			_Tidy( true );
			return ( false );
		}
		else
		{
			_Copy( _N );
			return ( true );
		}
	if ( _N == 0 )
	{
		if ( _Trim )
			_Tidy( true );
		else if ( _Ptr != 0 )
			_Eos( 0 );
		return ( false );
	}
	else
	{
		if ( _Trim && ( _MIN_SIZE < _Res || _Res < _N ) )
		{
			_Tidy( true );
			_Copy( _N );
		}
		else if ( !_Trim && _Res < _N )
			_Copy( _N );
		return ( true );
	}
}

template<> inline string& string::append( const char* _S, size_type _M )
{
	if ( npos - _Len <= _M )
		_Xlen();
	size_type _N;
	if ( 0 < _M && _Grow_expanded( _N = _Len + _M, false ) )
	{
		char_traits< char >::copy( _Ptr + _Len, _S, _M );
		_Eos( _N );
	}
	return ( *this );
}
}

#include <windows.h>
#define WONAPI_SMARTPTR_RELEASE_EXPANDED	// MATCH-ONLY: see unsorted/WONAPI__SocketOp.h
#include "unsorted/fn_006e1660_object.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006e0530_lock.h"
#include "unsorted/fn_006e1280_table.h"
#include "unsorted/fn_006e3730_object.h"
#include "unsorted/fn_00424ea9_map.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_006d3290_tree.h"
#include "unsorted/tObject_006e3c80.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006e1db0_object.h"

// HYPOTHESIS: the counted pointer to an operation.
class fn_006e1160_ref
{
public:
	fn_006e1160_ref(fn_006e0520_owner* object)
		: mPtr(object ? (::InterlockedIncrement(&object->mRefCount), object) : 0) {}
	~fn_006e1160_ref()
	{
		if (mPtr)
			fn_release(mPtr);
	}
	fn_006e0520_owner* operator->() const { return mPtr; }

	fn_006e0520_owner* mPtr;

private:
	static void fn_release(fn_006e0520_owner* object)
	{
		if (::InterlockedDecrement(&object->mRefCount) <= 0)
			delete object;
	}
};

// The timers' it++, with the increment (0x0052e144) out of line.
inline fn_00424ea9_map::iterator fn_006e1160_next(fn_0060ac82_tree::iterator& it)
{
	fn_00424ea9_map::iterator old = (fn_00424ea9_map::iterator&)it;
	((fn_0052e144_Iterator&)it).fn_0052e144();
	return old;
}

// Takes one entry out of both trees and frees it, as 0x006e36a0 does.
// MATCH-ONLY: the shared members by the names they are claimed with.
inline fn_0060ac82_tree::iterator fn_006e1280_table::fn_erase(fn_0060ac82_tree::iterator where)
{
	tObject_006dbc40* entry = (*where).second;
	((fn_00424ea9_map*)&mTimers)->fn_0060ac82(fn_006e1160_next(where));
	((tObject_006e3c80*)&m14)->FUN_006e3c80(entry->m04);
	((fn_006e3730_object*)entry)->fn_006e3730(1);
	return where;
}

// Drops the entry of one operation; false when there is none.
// MATCH-ONLY: the find the trees share, by the name it is claimed with.
inline bool fn_006e1280_table::fn_remove(const fn_006e1160_ref& object)
{
	fn_006d3290_tree::iterator found = ((fn_006d3290_tree*)&m14)->fn_006d3a60((const unsigned long&)object);
	if (found == ((fn_006d3290_tree*)&m14)->end())
		return false;
	fn_erase((*(fn_005d9441_tree::iterator&)found).second);
	return true;
}

// HYPOTHESIS: the object at +0x3c of the operation below, the same as fn_006e1280_owner.
class fn_006e1160_object
{
public:
	bool fn_006e1160(int a1);

	CRITICAL_SECTION mSection;
	fn_006e1280_table m18;
};

// Drops the operation a1; false when it is not in the table.
// FUNCTION: STARFLEETOP 0x006e1160
bool fn_006e1160_object::fn_006e1160(int a1)
{
	fn_006e0530_lock lock(&mSection);
	return m18.fn_remove(fn_006e1160_ref(reinterpret_cast<fn_006e0520_owner*>(a1)));
}

// The _Min (0x006d4050) the original shares between its trees, defined in unsorted/fn_006D4000.cpp.
char **fn_006d4050(char **node);

// The timers' it++ again, with the increment expanded and its _Min out of line.
inline fn_0060ac82_tree::iterator fn_006e1280_next(fn_0060ac82_tree::iterator& it)
{
	fn_0060ac82_tree::iterator old = it;
	if (!it._Ptr->_Right->_Isnil)
		it._Ptr = (fn_0060ac82_tree::node*)fn_006d4050((char**)it._Ptr->_Right);
	else
	{
		fn_0060ac82_tree::node* _P;
		while (it._Ptr == (_P = it._Ptr->_Parent)->_Right)
			it._Ptr = _P;
		if (it._Ptr->_Right != _P)
			it._Ptr = _P;
	}
	return old;
}

// Takes every operation out of the table and calls its 0x006e0520.
// MATCH-ONLY: the table through the class that declares it as a member: with a reference to the raw
// words VC6 works out its address before the loop's first test.
// FUNCTION: STARFLEETOP 0x006e1280
void fn_006e1280_owner::fn_006e1280()
{
	fn_006e0530_lock lock(&mSection);
	fn_0060ac82_tree::iterator it = ((fn_006e1160_object*)this)->m18.mTimers.begin();
	while (it != ((fn_006e1160_object*)this)->m18.mTimers.end())
	{
		tObject_006dbc40* entry = (*it).second;
		fn_006e1160_ref object((fn_006e0520_owner*)entry->m00);
		((fn_006e1160_object*)this)->m18.fn_erase(fn_006e1280_next(it));
		object->fn_006e0520();
	}
}

// HYPOTHESIS: an asynchronous operation (state at +0x30, 0x186a0 while it runs) with a fourth
// virtual; its class is not known.
class fn_006e13c0_owner
{
public:
	virtual ~fn_006e13c0_owner();
	virtual void fn_vfunction1();
	virtual void fn_vfunction2();
	virtual void fn_vfunction3(int a1, int a2);
	void fn_006e13c0(int a1, int a2);

	char				pad04[0x2c];
	int					m30;
	char				pad34[0x8];
	fn_006e1160_object	m3c;
};

// FUNCTION: STARFLEETOP 0x006e13c0
void fn_006e13c0_owner::fn_006e13c0(int a1, int a2)
{
	if (m30 == 0x186a0 && m3c.fn_006e1160(a1))
		fn_vfunction3(a1, a2);
}

#include "unsorted/WONAPI__AsyncOpWithTracker.h"
#include "unsorted/fn_006deec0_owner.h"

// What an operation calls when it is done. Name and argument from the exe's RTTI.
// HYPOTHESIS: the members' names; the count is at +4, as fn_0046de63_Object has it.
// Its base: 0x006e1520 ends by storing the vftable at 0x007b4a74, not this class's (0x007b9d44).
#include "unsorted/tWONMemberCallback.h"
namespace WONAPI { template< class T > class CompletionBase : public WONAPI::RefCount
	{
	public:
		CompletionBase() : mRefCount( 0 ) {}
		virtual ~CompletionBase() {}
		virtual void fn_vfunction1( T op ) = 0;

		CompletionBase* fn_addref()
		{
			::InterlockedIncrement( &mRefCount );
			return this;
		}
		void fn_release()
		{
			if( ::InterlockedDecrement( &mRefCount ) <= 0 )
				delete this;
		}

		LONG mRefCount;
	};
}

// The completion a tracker gives to each operation it starts.
// HYPOTHESIS: the members' names and the meaning of the second, which the tracker's table takes too.
namespace WONAPI { class AsyncOpWithTracker::TrackerCompletion : public WONAPI::CompletionBase< WONAPI::SmartPtr< WONAPI::AsyncOp > >
	{
	public:
		TrackerCompletion( WONAPI::AsyncOpWithTracker* tracker, int param_2 ) :
			mTracker( tracker ),
			m0c( param_2 )
		{
		}
		virtual void fn_vfunction1( WONAPI::SmartPtr< WONAPI::AsyncOp > op );	// 0x006e1490

	private:
		WONAPI::SmartPtr< WONAPI::AsyncOpWithTracker > mTracker;
		int m0c;
	};
}

// HYPOTHESIS: the counted pointer to a completion, at +0x20 of an operation.
class fn_006e13f0_ref
{
public:
	typedef WONAPI::CompletionBase< WONAPI::SmartPtr< WONAPI::AsyncOp > > iCompletion;

	void set( iCompletion* completion )
	{
		if( mPtr != completion )
		{
			if( mPtr )
				mPtr->fn_release();
			mPtr = completion ? completion->fn_addref() : 0;
		}
	}

	iCompletion* mPtr;
};

// Gives the operation a1 a completion that reports to this one, and puts it into the table.
// FUNCTION: STARFLEETOP 0x006e13f0
int fn_006deec0_owner::fn_006e13f0(int a1, int a2)
{
	fn_006e0520_owner* op = reinterpret_cast<fn_006e0520_owner*>(a1);
	((fn_006e13f0_ref&)op->m20).set(new WONAPI::AsyncOpWithTracker::TrackerCompletion(reinterpret_cast<WONAPI::AsyncOpWithTracker*>(this), a2));
	return reinterpret_cast<int>(reinterpret_cast<fn_006e1280_owner*>(pad00 + 0x3c)->fn_006e0fd0(op, a2));
}

// Tells the tracker that one of its operations is done.
// FUNCTION: STARFLEETOP 0x006e1490
void WONAPI::AsyncOpWithTracker::TrackerCompletion::fn_vfunction1( WONAPI::SmartPtr< WONAPI::AsyncOp > op )
{
	reinterpret_cast<fn_006e13c0_owner*>(mTracker.get())->fn_006e13c0(reinterpret_cast<int>(op.get()), m0c);
}

// The deleting destructor and the compiler's implicit destructor.
// FUNCTION: STARFLEETOP 0x006e1500 ??_GTrackerCompletion@AsyncOpWithTracker@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006e1520 ??1TrackerCompletion@AsyncOpWithTracker@WONAPI@@UAE@XZ

// FUNCTION: STARFLEETOP 0x006e1580
void WONAPI::AsyncOpWithTracker::fn_006e1580()
{
	reinterpret_cast<fn_006e1280_owner*>(&field_3c)->fn_006e1280();
}

// The exe's type information names the class and its base.
// MATCH-ONLY: RefCount with its count at +4, which tWONMemberCallback.h declares only behind a switch
// that the other classes here cannot take: 0x006e15b0 clears it before it stores its own vftable.
class fn_006e15b0_count : public WONAPI::RefCount
{
public:
	fn_006e15b0_count() : mRefCount(0) {}

	long mRefCount;
};

// HYPOTHESIS: the members' names. The units that make one see the class as tObject_006e15b0.
namespace WONAPI { class ByteBuffer : public fn_006e15b0_count
{
public:
	ByteBuffer(const void* data, unsigned long length, bool owned);
	virtual ~ByteBuffer();

	char* mData;
	unsigned long mLength;
}; }

// Keeps the data itself when it is handed over as owned, and a copy of it otherwise.
// FUNCTION: STARFLEETOP 0x006e15b0
WONAPI::ByteBuffer::ByteBuffer(const void* data, unsigned long length, bool owned)
{
	if (owned) {
		mData = (char*)data;
		mLength = length;
	} else {
		mData = new char[length];
		mLength = length;
		if (length > 0)
			memcpy(mData, data, length);
	}
}

// FUNCTION: STARFLEETOP 0x006e1590
// FUNCTION: STARFLEETOP 0x006e1640
WONAPI::ByteBuffer::~ByteBuffer()
{
	delete[] mData;
}

// HYPOTHESIS: the constructor writes three 16-bit values; the class's two dwords hold them.
// FUNCTION: STARFLEETOP 0x006e1660
fn_006e1660_object::fn_006e1660_object(unsigned short param_1, unsigned short param_2)
{
	unsigned short* words = reinterpret_cast<unsigned short*>(this);
	words[1] = param_1;
	words[2] = param_2;
	words[0] = param_1;
}

// HYPOTHESIS: the table of the running hash, by the byte that leaves the first word.
extern const unsigned short g_00889068[];

// HYPOTHESIS: the original loads the high byte of the first word before the byte of data; this
// build loads them the other way round, whichever side of the exclusive or each is written on.
// FUNCTION: STARFLEETOP 0x006e1680
void fn_006e1660_object::fn_006e1680(const void *data, unsigned int size)
{
	const unsigned char* bytes = static_cast<const unsigned char*>(data);
	unsigned short* words = reinterpret_cast<unsigned short*>(this);
	unsigned char* first = reinterpret_cast<unsigned char*>(this);
	for (; size != 0; --size)
		words[0] = g_00889068[first[1] ^ *bytes++] ^ (first[0] << 8);
}

#include <exception>
#define fn_006e19b0_object_ALL_MEMBERS	// MATCH-ONLY: see the header
#include "unsorted/fn_006e19b0_object.h"
#define tRef_006e15b0_CONSTRUCTOR	// MATCH-ONLY: see the header
#include "unsorted/tObject_006e3240.h"

// FUNCTION: STARFLEETOP 0x006e16c0
WONAPI::fn_006e16c0_object::fn_006e16c0_object( const void* data, long size )
{
	reinterpret_cast<fn_006e19b0_object*>(this)->fn_006e16e0(data, size);
}

#include "unsorted/WONAPI__ReadBufferException.h"
// The class is in the header above; empty lines keep the line numbers.









// MATCH-ONLY: the string of the message, one level of expansion deeper: the original calls _Eos
// (0x00619b70) there, and VC6 expands it when the string is made directly.
class fn_006e1700_text : public std::string
{
public:
	fn_006e1700_text( const char* text ) :
		std::basic_string< char, std::char_traits< char >, std::allocator< char > >( text )
	{
	}
};

// Starts reading a block of bytes.
// HYPOTHESIS: only the name of the callee differs. 0x006e1d10 zeroes the first dword and the table
// knows it as the default constructor closure of CryptoPP::member_ptr, which source cannot call.
// FUNCTION: STARFLEETOP 0x006e16e0
void fn_006e19b0_object::fn_006e16e0(const void* data, long size)
{
	m04 = static_cast<const char*>(data);
	m08 = size;
	fn_006e1d10();
}

// Takes the next bytes of the data and returns where they are.
// FUNCTION: STARFLEETOP 0x006e1700
const void* fn_006e19b0_object::fn_006e1700(unsigned long size)
{
	unsigned long end = m08;
	if (end - m00 < size)
		throw WONAPI::ReadBufferException(fn_006e1700_text("Attempt to read past end of buffer."));
	const void* data = m04 + m00;
	m00 += size;
	return data;
}

// The compiler's implicit copy constructor, which the throw above names.
// FUNCTION: STARFLEETOP 0x006e1840 ??0ReadBufferException@WONAPI@@QAE@ABV01@@Z

// Reads a byte as a yes or no.
// FUNCTION: STARFLEETOP 0x006e19a0
int fn_006e19b0_object::fn_006e19a0()
{
	return fn_006e19b0() != 0;
}

// FUNCTION: STARFLEETOP 0x006e19b0
unsigned char fn_006e19b0_object::fn_006e19b0()
{
	return *static_cast<const unsigned char*>(fn_006e1700(1));
}

// FUNCTION: STARFLEETOP 0x006e19c0
short fn_006e19b0_object::fn_006e19c0()
{
	return *static_cast<const short*>(fn_006e1700(2));
}

// FUNCTION: STARFLEETOP 0x006e19d0
unsigned long fn_006e19b0_object::fn_006e19d0()
{
	return *static_cast<const unsigned long*>(fn_006e1700(4));
}

// Reads a number of one, two or four bytes, with its sign.
// FUNCTION: STARFLEETOP 0x006e19e0
long fn_006e19b0_object::fn_006e19e0(unsigned char width)
{
	switch (width)
	{
	case 1:
		return static_cast<char>(fn_006e19b0());
	case 2:
		return static_cast<short>(fn_006e19c0());
	case 4:
		return fn_006e19d0();
	}
	return 0;
}

// Replaces the text by the next length characters of the data.
// FUNCTION: STARFLEETOP 0x006e1a20
void fn_006e19b0_object::fn_006e1a20(std::string& text, long length)
{
	text.erase();
	text.append(static_cast<const char*>(fn_006e1700(length)), length);
}

// FUNCTION: STARFLEETOP 0x006e1b40
void fn_006e19b0_object::fn_006e1b40(std::string& text, unsigned char width)
{
	fn_006e1a20(text, fn_006e19e0(width));
}

// The same for a wide text; the length is in characters.
// FUNCTION: STARFLEETOP 0x006e1b60
void fn_006e19b0_object::fn_006e1b60(std::wstring& text, long length)
{
	text.erase();
	text.append(static_cast<const wchar_t*>(fn_006e1700(length * sizeof(wchar_t))), length);
}

// HYPOTHESIS: as 0x006e1b40.
// FUNCTION: STARFLEETOP 0x006e1c40
void fn_006e19b0_object::fn_006e1c40(std::wstring& text, unsigned char width)
{
	fn_006e1b60(text, fn_006e19e0(width));
}

// Reads a length and hands out a copy of that many bytes.
// HYPOTHESIS: as 0x006e1b40, and nothing else. An int width and the new object in a variable give
// the same.
// FUNCTION: STARFLEETOP 0x006e1c60
tRef_006e15b0 fn_006e19b0_object::fn_006e1c60(unsigned char width)
{
	long length = fn_006e19e0(width);
	return new tObject_006e15b0(fn_006e1700(length), length, false);
}

// FUNCTION: STARFLEETOP 0x006e1d10
void fn_006e19b0_object::fn_006e1d10()
{
	m00 = 0;
}

// The registry's root keys by number.
// FUNCTION: STARFLEETOP 0x006e1d20
HKEY __stdcall fn_006e1d20(int root)
{
	switch (root)
	{
	case 0:
		return HKEY_CLASSES_ROOT;
	case 1:
		return HKEY_CURRENT_USER;
	case 2:
		return HKEY_LOCAL_MACHINE;
	case 3:
		return HKEY_USERS;
	case 4:
		return HKEY_PERFORMANCE_DATA;
	case 5:
		return HKEY_CURRENT_CONFIG;
	case 6:
		return HKEY_DYN_DATA;
	}
	return 0;
}

#include "unsorted/WONAPI__RegKey.h"

// MATCH-ONLY: the library's destructor, which 0x006e1e30 expands; the switch above only declares it,
// for the functions that call it.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::~basic_string()
{
	_Tidy( true );
}

// MATCH-ONLY: the open by the name it is claimed with.
// FUNCTION: STARFLEETOP 0x006e1db0
WONAPI::RegKey::RegKey( int root, const std::string& path, bool create, bool keep ) :
	m08( false ),
	m1c( 0 ),
	m20( 0 ),
	m24( 0 ),
	m28( 0 )
{
	reinterpret_cast<fn_006e1db0_object*>(this)->fn_006e1f60(root, path, create, keep);
}

// FUNCTION: STARFLEETOP 0x006e1d90
// FUNCTION: STARFLEETOP 0x006e1e30
WONAPI::RegKey::~RegKey()
{
	if (m08)
		::RegCloseKey(m04);
	delete[] m1c;
}

// FUNCTION: STARFLEETOP 0x006e1e90
void fn_006e1db0_object::fn_006e1e90()
{
	if (m08)
	{
		::RegCloseKey(m04);
		m08 = 0;
	}
}

// Reads the value into the object's buffer, which grows when it is too small.
// FUNCTION: STARFLEETOP 0x006e1eb0
unsigned long fn_006e1db0_object::fn_006e1eb0(const std::string &name, unsigned long &size)
{
	DWORD type;
	DWORD length;
	if (::RegQueryValueExA(m04, name.c_str(), 0, &type, 0, &length) != ERROR_SUCCESS)
		return 0;
	size = length;
	if (m20 < length)
	{
		delete [] m1c;
		m20 = length;
		m1c = new char[length];
	}
	return ::RegQueryValueExA(m04, name.c_str(), 0, &type, reinterpret_cast<BYTE*>(m1c), &length) == ERROR_SUCCESS ? type : 0;
}

// Opens the key under the root key of the number given.
// FUNCTION: STARFLEETOP 0x006e1f60
bool fn_006e1db0_object::fn_006e1f60(int root, const std::string &path, bool create, bool keep)
{
	return fn_006e1f90(fn_006e1d20(root), path, create, keep);
}

// Closes the key and opens the one named by path; create makes it when it does not exist.
// FUNCTION: STARFLEETOP 0x006e1f90
bool fn_006e1db0_object::fn_006e1f90(HKEY root, const std::string &path, bool create, bool keep)
{
	fn_006e1e90();
	if (path.size() > 0)
	{
		if (create)
		{
			char className[1];	// HYPOTHESIS: passed without a value, as the original does
			DWORD disposition;
			DWORD options = keep ? REG_OPTION_NON_VOLATILE : REG_OPTION_VOLATILE;
			m08 = ::RegCreateKeyExA(root, path.c_str(), 0, className, options, KEY_ALL_ACCESS, 0, &m04, &disposition) == ERROR_SUCCESS;
		}
		else
			m08 = ::RegOpenKeyExA(root, path.c_str(), 0, KEY_ALL_ACCESS, &m04) == ERROR_SUCCESS;
		if (m08)
			m0c = path;
	}
	return m08;
}
