//	tLiveHelpTopic.h: name from the RTTI; original file unknown.

#ifndef tLiveHelpTopic_h
#define tLiveHelpTopic_h 1

#include "Common/Callback.h"

// HYPOTHESIS: only the two members these functions reach are declared; the bytes before them
// (the base tHelpTopic among them) are not recovered.
// HYPOTHESIS: the object at +0x24 is a tCallback<long>: its second virtual takes one dword, and
// the exe's RTTI has tMemberCallback<tMetaClientHelpListPanel, long>.
class tLiveHelpTopic
{
public:
	virtual void	fn_00604ee5( tCallback<long>* callback );
	virtual void	fn_00604eef( void );

private:
	unsigned char	m04[ 0x20 ];
	tCallback<long>*	m24;
	long	m28;
};

#endif	// tLiveHelpTopic_h
