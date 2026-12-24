// Unit:      unsorted/fn_00547000.cpp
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
	fn_0054715e( now.GetTime(), counter.LowPart );
}

// FUNCTION: STARFLEETOP 0x0054715e
void tNewsStory::fn_0054715e( long field0C, long field10 )
{
	fDetailTime.fField0C = field0C;
	fDetailTime.fField10 = field10;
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
template<> tAllocatedClass* tClassAllocator<tNotify>::mAllocate();
// HYPOTHESIS: the SDK's allocator idiom for the notify class; the global sits at 0x00c384e0
// and its constructor is 0x00547a2f.
// FUNCTION: STARFLEETOP 0x0054759a
tClassAllocator<tNotify> g_00c384e0;
