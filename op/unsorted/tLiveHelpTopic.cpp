// Unit:      unsorted/tLiveHelpTopic.cpp
// Functions: 0x00604ee5 to 0x00604eef, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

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

// FUNCTION: STARFLEETOP 0x00604ee5
void tLiveHelpTopic::fn_00604ee5( tCallback<long>* callback )
{
	m24 = callback;
}

// FUNCTION: STARFLEETOP 0x00604eef
void tLiveHelpTopic::fn_00604eef( void )
{
	m24->Callback( m28 );
}
