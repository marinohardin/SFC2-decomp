//	fn_0059a17e_object.h
//
//	The object whose text 0x0059a17e waits for; shared by unsorted/fn_0059A000.cpp, which claims
//	it, and unsorted/fn_00599000.cpp.
//
#if !defined( fn_0059a17e_object_h )
#define fn_0059a17e_object_h

#include <string>
#include "Common/Thread/ThreadEvent.h"

// HYPOTHESIS: the class is not named by the exe; an event at +0x08, a string at +0x14 and the
// timeout of the wait at +0x24.
class fn_0059a17e_object
{
public:
	std::string fn_0059a17e();

	char	pad00[0x08];
	tThreadEvent	m_08;
	std::string	m_14;
	int32u	m_24;
};

#endif
