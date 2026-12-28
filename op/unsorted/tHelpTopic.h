//	tHelpTopic.h: names and bases from the exe's RTTI.

#ifndef tHelpTopic_h
#define tHelpTopic_h 1

#include <string>

// Vftable 0x007b5fcc, one slot, pure.
class tHelpItem
{
public:
	virtual int vfunction1() = 0;	// HYPOTHESIS: the return type, from the overrides
};

// Vftable 0x007b5fc4, one slot; no destructor is in it, so none is declared.
// HYPOTHESIS: the parameter names; that both strings are this class's, not tHelpItem's.
class tHelpTopic : public tHelpItem
{
public:
	tHelpTopic( const std::string& param_1, const std::string& param_2 );	// 0x00604e68
#ifdef THELPTOPIC_EXPANDED_CONSTRUCTOR
	// MATCH-ONLY: the constructor above as 0x0060497b expands it, while tLiveHelpTopic's in the same
	// unit calls it. The third parameter, unused, only tells the two apart.
	__forceinline tHelpTopic( const std::string& param_1, const std::string& param_2, int ) :
		field_04( param_1 ),
		field_14( param_2 )
	{
	}
#endif
	virtual int vfunction1();	// 0x00402fa5, a shared body: returns 0

	// HYPOTHESIS: public, since 0x0060556c passes the address of +0x4 on.
	std::string field_04;

	// HYPOTHESIS: public, since 0x00605a2e reads it too.
	std::string field_14;
};

// 0x24: tLiveHelpTopic's first member is there.
typedef char tHelpTopic_size_is_0x24[ sizeof( tHelpTopic ) == 0x24 ? 1 : -1 ];

#endif	// tHelpTopic_h
