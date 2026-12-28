//	fn_0052bd86_owner.h: the class of 0x0052bd86 and the record it fills.
// Evidence:  calls (original names and file unknown)

#ifndef fn_0052bd86_owner_h
#define fn_0052bd86_owner_h 1

#include <string>
#include "Tiger/tstring.h"

// HYPOTHESIS: the owner and the destination are unknown (a record holding two strings, built
// from an object holding two tStrings); the shape is the only evidence.
struct fn_0052bd86_record
{
	int m_0;
	std::string m_4;
	int m_14;
	std::string m_18;
	int m_28;
};

class fn_0052bd86_owner
{
public:
	void fn_0052bd86(fn_0052bd86_record *record);

	char pad00[0x4];
	int m_4;
	tString m_8;
	int m_30;
	tString m_34;
	int m_5c;
};

#endif	// fn_0052bd86_owner_h
