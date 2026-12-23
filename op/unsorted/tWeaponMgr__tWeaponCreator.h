//	tWeaponMgr__tWeaponCreator.h: tWeaponMgr::tWeaponCreator, the base of the weapon creators,
//	and the creator classes that derive from it.
// Evidence:  class (RTTI; original file unknown). tWeaponMgr::tWeaponCreator's vftable 0x007a976c
//            holds its scalar deleting destructor 0x004ebc62 and two _purecall slots; its
//            constructor 0x004ebc4b and destructor 0x004ebc7e link and unlink the object in a list
//            whose head is 0x0092f27c. Every creator's constructor calls 0x004ebc4b and then stores
//            its own vftable, whose slot 0 is the creators' shared deleting destructor 0x004ebb71.

#ifndef tWeaponMgr__tWeaponCreator_h
#define tWeaponMgr__tWeaponCreator_h 1

class tBaseWeapon;

// HYPOTHESIS: the table of weapon type names at 0x00841ddc, 54 entries ("DroA" is entry 31);
// 0x00401c40 passes it with its count to 0x00401c57. A creator's vfunction3 returns the entry
// whose index its vfunction2 passes to the new weapon's vfunction12.
extern char* g_00841ddc[];

// HYPOTHESIS: the weapon manager is the object at 0x0092f278, which the callers of 0x004ebbd0
// (0x00444eef, 0x00448f70) load into ecx; only that function and the nested class are known.
class tWeaponMgr
{
public:
	tBaseWeapon* fn_004ebbd0( int param_1, char* name, int param_3, int param_4, int param_5, int param_6 );

	class tWeaponCreator
	{
	public:
		tWeaponCreator();
		virtual ~tWeaponCreator();
		// HYPOTHESIS: 0x004ebbd0 walks the list, compares vfunction3's result with its second
		// argument through 0x0040f9ea, and calls vfunction2 of the match with its first and
		// sixth arguments; it then treats the result as a tBaseWeapon.
		virtual tBaseWeapon* vfunction2(int param_1, int param_2) = 0;
		virtual char* vfunction3() = 0;

		// The next creator in the list.
		tWeaponCreator* field_04;
		static tWeaponCreator* s_0092f27c;
	};
};

extern tWeaponMgr g_0092f278;

// The creators. Each is a global object of its own class; its constructor only registers it,
// its destructor is the base's (the derived ones are folded into 0x004d984c, a jump to
// 0x004ebc7e), vfunction2 creates the weapon and vfunction3 returns its type name.

class tDroneRackA_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tDroneRackA_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDroneRackB_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tDroneRackB_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDroneRackC_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tDroneRackC_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDroneRackD_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tDroneRackD_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDroneRackE_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tDroneRackE_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDroneRackF_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tDroneRackF_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDroneRackG_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tDroneRackG_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDroneRackFighter1 : public tWeaponMgr::tWeaponCreator
{
public:
	tDroneRackFighter1();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDroneRackFighter4 : public tWeaponMgr::tWeaponCreator
{
public:
	tDroneRackFighter4();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDroneRackMIRV_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tDroneRackMIRV_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPlasmaR_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPlasmaR_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPlasmaS_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPlasmaS_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPlasmaG_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPlasmaG_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPlasmaI_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPlasmaI_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPlasmaX_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPlasmaX_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPlasmaE_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPlasmaE_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPlasmaF_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPlasmaF_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPlasmaDRackTube12 : public tWeaponMgr::tWeaponCreator
{
public:
	tPlasmaDRackTube12();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tTRBeamLight_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tTRBeamLight_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tTRBeamHeavy_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tTRBeamHeavy_Creator();
	virtual ~tTRBeamHeavy_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPhaserA_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPhaserA_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPhaserB_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPhaserB_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tESGLance_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tESGLance_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tHeavyPhaser_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tHeavyPhaser_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tMediumPhaser_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tMediumPhaser_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tLightPhaser_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tLightPhaser_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tXtraHeavyPhaser_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tXtraHeavyPhaser_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPh1_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPh1_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPh2_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPh2_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPh3_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPh3_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPhG_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPhG_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPhG2_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPhG2_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPhX_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPhX_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tAntiDroneRack6 : public tWeaponMgr::tWeaponCreator
{
public:
	tAntiDroneRack6();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tAntiDroneRack12 : public tWeaponMgr::tWeaponCreator
{
public:
	tAntiDroneRack12();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tAntiDroneRack30 : public tWeaponMgr::tWeaponCreator
{
public:
	tAntiDroneRack30();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDisruptor2_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tDisruptor2_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDisruptor3_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tDisruptor3_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDisruptor4_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tDisruptor4_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tHeavyDisruptor_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tHeavyDisruptor_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tMauler_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tMauler_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tPPD_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tPPD_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDisruptor1_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tDisruptor1_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tDisruptorF_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tDisruptorF_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tStandard_Fusion_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tStandard_Fusion_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tStandard_Fusion_Fighter_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tStandard_Fusion_Fighter_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tHeavy_Photon_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tHeavy_Photon_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tStandard_Hellbore_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tStandard_Hellbore_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tStandard_Hellbore_Fighter_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tStandard_Hellbore_Fighter_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tStandard_Photon_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tStandard_Photon_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tStandard_Photon_Fighter_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tStandard_Photon_Fighter_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

class tESG_Creator : public tWeaponMgr::tWeaponCreator
{
public:
	tESG_Creator();
	virtual tBaseWeapon* vfunction2(int param_1, int param_2);
	virtual char* vfunction3();
};

// MATCH-ONLY: the creators' shared deleting destructor 0x004ebb71 needs a definition of the
// derived destructor to stand on.
// FUNCTION: STARFLEETOP 0x004ebb71
inline tTRBeamHeavy_Creator::~tTRBeamHeavy_Creator()
{
}

#endif	// tWeaponMgr__tWeaponCreator_h
