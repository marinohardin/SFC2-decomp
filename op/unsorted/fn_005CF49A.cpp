// Unit:      unsorted/fn_005CF49A.cpp
// Functions: 0x005cf49a to 0x005cf4df, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DateAndTime.h"
#include "Common/Exceptions/BaseException.h"
#include "unsorted/tMetaMessage.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005cf4df_owner
{
public:
	void fn_005cf4df(int a1);

	char	pad00[0x30];
	int	m_30;
};

// HYPOTHESIS: the casts. The time's getter shares its code with tBaseException::GetFile, and the
// setter at 0x005cf4df is claimed under a placeholder class.
// FUNCTION: STARFLEETOP 0x005cf49a
void tMetaMessage::fn_005cf49a()
{
	tDateAndTime now;
	( (fn_005cf4df_owner*)this )->fn_005cf4df(
		(int)( (nException::tBaseException*)&now )->tBaseException::GetFile() );
}

// FUNCTION: STARFLEETOP 0x005cf4df
void fn_005cf4df_owner::fn_005cf4df(int a1)
{
	m_30 = a1;
}
