#ifndef TMETACLIENTNEWSCTLRC_H
#define TMETACLIENTNEWSCTLRC_H

// tMetaClientNewsCtlrC (name from RTTI). Only what the matched code uses is declared.
// HYPOTHESIS: bases are left out until a function needs them; the class is single
// inheritance so that a pointer to its members is the 4 bytes the code passes.

#include <vector>
#include "Common/Thread/Optex.h"
#include "unsorted/fn_005717f7_vector.h"

class tNewsStory;

class tMetaClientNewsCtlrC
{
public:
	// HYPOTHESIS: tMenuItem and eType are named by the analysis of the callback instance at
	// 0x005de6a6; the enumerators are not known yet.
	class tMenuItem
	{
	public:
		enum eType
		{
		};
	};

	// The parameter name is from the constructor's validate( relay ); its type is not known.
	tMetaClientNewsCtlrC( void* relay );
	virtual ~tMetaClientNewsCtlrC();

protected:
	void fn_005dd45c( fn_005717f7_vector& stories );
	void fn_005dd92c();

	// HYPOTHESIS: member types follow the constructor (+0x04 checked non-null, +0x08 receives
	// two menu item types, +0x18 an optex). The four vectors are all destroyed through
	// 0x00571a7a, the folded vector destructor, so they are declared as its type.
	void*							fRelay;
	fn_005717f7_vector				fMenuTypes;
	tOptex							fOptex;
	fn_005717f7_vector				fStories;
	fn_005717f7_vector				fMenuItems;
	fn_005717f7_vector				fSubscriptions;
};

#endif
