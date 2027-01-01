// Unit:      unsorted/tNewsStory_0054710C.cpp
// Functions with no unit or class evidence on the 4 KB page 0x00547000; original file unknown.

#include "Common/DynamicAllocator.h"
#include "Common/DateAndTime.h"
#include "unsorted/tNewsStory.h"
#include "unsorted/tNotify.h"

// HYPOTHESIS: a member of this class, since it hands its own this to 0x0054715e; it stamps the
// detail time with the current date and the performance counter's low word.
// FUNCTION: STARFLEETOP 0x0054710c
void tNewsStory::fn_0054710c()
{
	tDateAndTime now;
	LARGE_INTEGER counter;
	QueryPerformanceCounter( &counter );
	// MATCH-ONLY: tDateAndTime::GetTime is folded with tBaseException::GetFile (0x006fd600), the name
	// the address is claimed under.
	fn_0054715e( (long)( (nException::tBaseException*)&now )->tBaseException::GetFile(), counter.LowPart );
}

// FUNCTION: STARFLEETOP 0x0054715e
void tNewsStory::fn_0054715e( long field0C, long field10 )
{
	fDetailTime.fField0C = field0C;
	fDetailTime.fField10 = field10;
}

#include "unsorted/fn_00402fe2_sstream.h"
#include <vector>

#include "Common/Log/LogStream.h"

// MATCH-ONLY: the append operator+ uses, written as the unit that claims it (0x0040ed42) writes it.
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
#include "Common/Settings.h"
#include "unsorted/fn_00402d77_Obj.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// The copy unsorted/fn_00402000.cpp defines (0x00402d42).
template<> std::vector<std::string>::~vector();

// MATCH-ONLY: the casts name the push_back the original calls (0x00402d77), claimed on a
// placeholder class.
// FUNCTION: STARFLEETOP 0x0054716f
unsigned long tNewsStory::fn_0054716f() const
{
	std::stringstream key;
	key << "News/Channel/Color";

	switch( fField4a )
	{
	default:
		nLog::error << "NewsStory asked for a category that does not exsist" << nLog::report;
		throw;
	case 2:
		key << "/PlayerSpecific";
		break;
	case 1:
		key << "/Empire";
		break;
	case 0:
		key << "/System";
		break;
	}

	switch( fField49 )
	{
	default:
		nLog::error << "NewsStory asked for an urgency that does not exist" << nLog::report;
		throw;
	case 5:
		key << "/VeryLow";
		break;
	case 4:
		key << "/Low";
		break;
	case 3:
		key << "/Med";
		break;
	case 2:
		key << "/High";
		break;
	case 1:
		key << "/Top";
		break;
	case 0:
		key << "/Ultra";
		break;
	}

	std::vector<std::string> names;
	((fn_00402d77_Obj*)&names)->fn_00402d77( key.str() + "/Red" );
	((fn_00402d77_Obj*)&names)->fn_00402d77( key.str() + "/Green" );
	((fn_00402d77_Obj*)&names)->fn_00402d77( key.str() + "/Blue" );

	float red;
	float green;
	float blue;
	fn_005d481f()->GetValue( names[0], &red );
	fn_005d481f()->GetValue( names[1], &green );
	fn_005d481f()->GetValue( names[2], &blue );

	int value = red * 255.0f;
	int r = max( 0, min( 255, value ) );
	value = green * 255.0f;
	int g = max( 0, min( 255, value ) );
	value = blue * 255.0f;
	int b = max( 0, min( 255, value ) );

	return RGB( r, g, b );
}

// FUNCTION: STARFLEETOP 0x00547448
char tNewsStory::fn_00547448() const
{
	return fField49;
}

// FUNCTION: STARFLEETOP 0x0054744c
char tNewsStory::fn_0054744c() const
{
	return fField4a;
}

// HYPOTHESIS: the selector returns a const std::string&; the type the header declares here is
// the stand-in the sorting predicates compare through.
// FUNCTION: STARFLEETOP 0x00547450
fn_0040651e_type* tNewsStory::fn_00547450( int ascii ) const
{
	return (fn_0040651e_type*)&fIdiom.fn_005d392a( ascii );
}

template<> tAllocatedClass* tClassAllocator<tNewsStory>::mAllocate();
template<> void tClassAllocator<tNewsStory>::mAssignAllocID( iAllocatorID allocID );

// HYPOTHESIS: the SDK's allocator idiom for the news story class (its global is in
// unsorted/fn_00546000.cpp).
// FUNCTION: STARFLEETOP 0x00547492
template<>
tClassAllocator<tNewsStory>::tClassAllocator()
{
	tDynamicAllocator::Instance()->mAddToAllocList( typeid( tNewsStory ), this );
}

// MATCH-ONLY: the SDK's template mAllocate, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x005474ce
template<>
tAllocatedClass* tClassAllocator<tNewsStory>::mAllocate()
{
	tNewsStory* pClass = new tNewsStory();

	pClass->mSetAllocatorID( fAllocID );

	return pClass;
}

// MATCH-ONLY: the SDK's template mAssignAllocID, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x0054751a
template<>
void tClassAllocator<tNewsStory>::mAssignAllocID( iAllocatorID allocID )
{
	fAllocID = allocID;
}
#include <stdlib.h>

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not
// defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00547564
void fn_00547564()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x00547570
void fn_00547570()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0054757c
void fn_0054757c()
{
	atexit(fn_004bd431);
}

template<> tAllocatedClass* tClassAllocator<tNotify>::mAllocate(); template<> void tClassAllocator<tNotify>::mAssignAllocID( iAllocatorID allocID );
// HYPOTHESIS: the SDK's allocator idiom for the notify class; the global sits at 0x00c384e0
// and its constructor is 0x00547a2f.
// FUNCTION: STARFLEETOP 0x005475b0
// FUNCTION: STARFLEETOP 0x005475a4
// FUNCTION: STARFLEETOP 0x0054759a
tClassAllocator<tNotify> g_00c384e0;
