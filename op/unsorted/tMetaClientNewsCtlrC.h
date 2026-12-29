#ifndef TMETACLIENTNEWSCTLRC_H
#define TMETACLIENTNEWSCTLRC_H

// tMetaClientNewsCtlrC (name from RTTI). Only what the matched code uses is declared.
// HYPOTHESIS: bases are left out until a function needs them; the class is single
// inheritance so that a pointer to its members is the 4 bytes the code passes.

#include <string>
#include <vector>
#include "Common/Thread/Optex.h"
#include "unsorted/fn_005717f7_vector.h"

class tNewsStory;
namespace nAsyncClientNewsProcedure { class tGetNewsResponse; }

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

		// HYPOTHESIS: the parameter types; the constructor only passes them to its members.
		tMenuItem( eType type, const char* label );
		virtual ~tMenuItem();
		// HYPOTHESIS: 0x005ddfb4 returns a copy of a string at +0x08; its name is not known.
		std::string fn_005ddfb4();

	protected:
		// HYPOTHESIS: the members. The derived class's constructor shows only that the base ends
		// at +0x18.
		eType			fType;
		std::string		fUnknown08;
	};

	// Name from RTTI. HYPOTHESIS: the member types.
	class tSubscription : public tMenuItem
	{
	public:
		tSubscription( tMenuItem::eType type, void* param_2, const char* label, void* param_4 );
		// HYPOTHESIS: overrides the base's 0x005ddfb4 (the vftable analysis gives both the same
		// slot); both keep their address names, and so are not declared virtual, until the
		// method's own name is known.
		std::string fn_005de014();

	protected:
		void*			fParam0c;
		void*			fParam10;
	};

	// The parameter name is from the constructor's validate( relay ); its type is not known.
	tMetaClientNewsCtlrC( void* relay );
	virtual ~tMetaClientNewsCtlrC();

	// HYPOTHESIS: a member of this class: it lies between fn_005dd45c and fn_005dd92c, and
	// tMetaClientNewsPanel's slot 15 (0x005df479) jumps to it with the controller at +0xd8 of
	// the panel in ecx and no argument.
	bool fn_005dd4bb();
	// tMetaClientNewsPanel's slot 14 (0x005df3bc) calls each with the controller in ecx and one
	// pointer. HYPOTHESIS: the pointer's type.
	void fn_005ddcbb( long* param_1 );
	void fn_005ddcde( long* param_1 );
	void fn_005ddd1d( long* param_1 );
	void fn_005ddd3f( long* param_1 );
	void fn_005ddd7e( long* param_1 );
	void fn_005ddda0( long* param_1 );
	// HYPOTHESIS: members of this class by their use of its subscriptions at +0x4c; the
	// parameters' meanings are not known.
	void fn_005ddb4f( int param_1 );
	bool fn_005ddbac( tNewsStory* story );

	// tMetaClientNewsPanel's slot 19 (0x005df35f) calls the protected fn_005dd92c on its
	// controller at +0xd8.
	friend class tMetaClientNewsPanel;
	// HYPOTHESIS: 0x005dd5a9 is claimed on the placeholder its caller declares.
	friend class fn_005dd5a9_class;
	// HYPOTHESIS: 0x005dda37 is claimed on the placeholder 0x005dda1c is claimed on.
	friend class fn_005dda1c_owner;
	// HYPOTHESIS: the news response's callback (0x005dc753) calls the protected fn_005dd3e8 for each
	// story it receives.
	friend class nAsyncClientNewsProcedure::tGetNewsResponse;

protected:
	void fn_005dd45c( fn_005717f7_vector& stories );
	void fn_005dd92c();
	void fn_005dd538();
	// HYPOTHESIS: a member of this class: it fills the subscriptions at +0x4c with the sort items
	// and the news subscriptions, then calls fn_005dd991.
	void fn_005dd61e();
	void fn_005dd991();
	void fn_005ddc0c();
	void fn_005dddd1();
	void fn_005dddf4( tNewsStory* story );
	// HYPOTHESIS: a member of this class: 0x005dddf4 calls it on itself with the story's dword at
	// +0x7c and passes the result on as the text's value.
	int fn_005ddf18( long param_1 );
	// The callbacks fn_005dd991 applies to the menu items and to the menu item types.
	void fn_005dde77( tMenuItem* item );
	void fn_005ddef3( tMenuItem::eType type );
	// HYPOTHESIS: queues a copy of the story, which fn_005dd4bb later moves to the stories.
	void fn_005dd3e8( const tNewsStory& story );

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
