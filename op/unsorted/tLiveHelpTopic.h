//	tLiveHelpTopic.h: name from the RTTI; original file unknown.

#ifndef tLiveHelpTopic_h
#define tLiveHelpTopic_h 1

#include "Common/Callback.h"
#include "unsorted/tHelpTopic.h"

// Vftable 0x007b5fd4, three slots; no destructor is in it, so none is declared.
// HYPOTHESIS: the object at +0x24 is a tCallback<long>: its second virtual takes one dword, and
// the exe's RTTI has tMemberCallback<tMetaClientHelpListPanel, long>.
class tLiveHelpTopic : public tHelpTopic
{
public:
	// 0x00604e08 (ret 0x28): takes both strings by value and hands them to tHelpTopic's.
	tLiveHelpTopic( std::string param_1, std::string param_2, tCallback<long>* callback, long param_4 );
	virtual int	vfunction1( void );	// 0x004392a0, a shared body: returns 1
	virtual void	fn_00604ee5( tCallback<long>* callback );
	virtual void	fn_00604eef( void );

private:
	tCallback<long>*	m24;
	long	m28;
};

#endif	// tLiveHelpTopic_h
