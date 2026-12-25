//	tMetaClientBriefing.h: tMetaClientBriefing, the object tPanelMgr holds at +0x22c.
// Evidence:  class (RTTI; original file unknown)

#ifndef tMetaClientBriefing_h
#define tMetaClientBriefing_h 1

// HYPOTHESIS: only the constructor and the destructor are declared; the rest of the class is not
// recovered.
class tMetaClientBriefing
{
public:
	tMetaClientBriefing();	// 0x00600396
	virtual ~tMetaClientBriefing();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tMetaClientBriefing* scalar_deleting_destructor( unsigned char flags );
};

#endif	// tMetaClientBriefing_h
