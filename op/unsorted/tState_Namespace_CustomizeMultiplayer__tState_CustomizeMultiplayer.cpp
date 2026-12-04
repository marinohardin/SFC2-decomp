//	tState_Namespace_CustomizeMultiplayer__tState_CustomizeMultiplayer.cpp: tState_Namespace_CustomizeMultiplayer::tState_CustomizeMultiplayer.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"
#include "unsorted/tState_Skirmish.h"

namespace tState_Namespace_CustomizeMultiplayer
{

// HYPOTHESIS: the class of the object at 0x114 is not known; only its virtual at slot 69
// (vtable offset 0x114) is called, so the slots before it are placeholders.
class fn_00462da4_Object
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual void v53();
	virtual void v54();
	virtual void v55();
	virtual void v56();
	virtual void v57();
	virtual void v58();
	virtual void v59();
	virtual void v60();
	virtual void v61();
	virtual void v62();
	virtual void v63();
	virtual void v64();
	virtual void v65();
	virtual void v66();
	virtual void v67();
	virtual void v68();
	virtual void vfunction70( int param_1 );
};

class tState_CustomizeMultiplayer : public tGameState
{
public:
	virtual void vfunction6( int param_1 );
	virtual char *vfunction13();
	void fn_004625f8( int param_1 );
	void fn_00462da4( int param_1 );

	// HYPOTHESIS: members not named here are not recovered; the object at 0x11c is of the class
	// whose method 0x0046b995 tState_Skirmish also calls from this slot.
	char				fUnknown_000c[0x108];
	fn_00462da4_Object *field_0x114;
	char				fUnknown_0118[0x4];
	fn_0046b650_Object	field_0x11c;
	char				fUnknown_0168[0x1c];
	int					field_0x184;
};

// FUNCTION: STARFLEETOP 0x00461c61
char *tState_CustomizeMultiplayer::vfunction13()
{
	return "CustomizeMultiplayer";
}

// FUNCTION: STARFLEETOP 0x00462064
void tState_CustomizeMultiplayer::vfunction6( int param_1 )
{
	field_0x11c.fn_0046b995();
}

// HYPOTHESIS: a non-virtual member of this class (it lies among its members and uses its offsets).
// FUNCTION: STARFLEETOP 0x00462da4
void tState_CustomizeMultiplayer::fn_00462da4( int param_1 )
{
	field_0x184 = param_1;
	field_0x114->vfunction70( param_1 );
	fn_004625f8( field_0x184 );
}

}	// namespace tState_Namespace_CustomizeMultiplayer
