//	fn_00585bde_owner.h: a class with a tOptex at +0x0 and a string at +0x14; its name is not
//	known. 0x00585bde fills the string from the settings under the tOptex. tMissionMatcherCtlrS holds
//	one at +0x1c.

#if !defined( fn_00585bde_owner_h )
#define fn_00585bde_owner_h

#include <stddef.h>
#include <string>
#include <vector>

#include "Common/Thread/Optex.h"

class fn_00585bde_owner {
public:
	// body at 0x005838ff: sets the default of every setting.
	fn_00585bde_owner();
	// body at 0x00583be7.
	~fn_00585bde_owner();

	// HYPOTHESIS: 0x00583c5c, in another unit, takes the same lock, calls 0x00585bde and then
	// 0x00583c9d on the same object.
	void fn_00583c5c();
	void fn_00583c9d();
	void fn_00585bde();
	tOptex fAccess;
	std::string fValue;
	// HYPOTHESIS: the types of the numbers follow the values the constructor stores: a float where it
	// stores a float's bits, an int elsewhere. It leaves field_fc unset.
	float field_24;
	int field_28;
	int field_2c;
	int field_30;
	int field_34;
	int field_38;
	int field_3c;
	int field_40;
	int field_44;
	int field_48;
	int field_4c;
	int field_50;
	int field_54;
	int field_58;
	int field_5c;
	int field_60;
	int field_64;
	int field_68;
	int field_6c;
	int field_70;
	int field_74;
	float field_78;
	float field_7c;
	int field_80;
	int field_84;
	int field_88;
	int field_8c;
	int field_90;
	int field_94;
	int field_98;
	int field_9c;
	int field_a0;
	int field_a4;
	int field_a8;
	int field_ac;
	int field_b0;
	int field_b4;
	int field_b8;
	int field_bc;
	int field_c0;
	int field_c4;
	int field_c8;
	int field_cc;
	int field_d0;
	int field_d4;
	int field_d8;
	int field_dc;
	int field_e0;
	int field_e4;
	int field_e8;
	int field_ec;
	int field_f0;
	int field_f4;
	int field_f8;
	int field_fc;
	int field_100;
	float field_104;
	float field_108;
	float field_10c;
	float field_110;
	int field_114;
	int field_118;
	int field_11c;
	int field_120;
	// "Metaverse" from the constructor.
	std::string field_124;
	int field_134;
	float field_138;
	float field_13c;
	float field_140;
	float field_144;
	int field_148;
	int field_14c;
	int field_150;
	int field_154;
	float field_158;
	float field_15c;
	float field_160;
	int field_164;
	int field_168;
	int field_16c;
	int field_170;
	int field_174;
	float field_178;
	float field_17c;
	float field_180;
	// Two vectors: the destructor calls 0x00402d42, std::vector<std::string>'s destructor.
	std::vector<std::string> field_184;
	std::vector<std::string> field_194;
	int field_1a4;
	int field_1a8;
	int field_1ac;
	int field_1b0;
};

// The size is the distance to the next member of tMissionMatcherCtlrS.
typedef char fn_00585bde_owner_size_is_0x1b4[ sizeof( fn_00585bde_owner ) == 0x1b4 ? 1 : -1 ];
typedef char fn_00585bde_owner_fValue_at_0x14[ offsetof( fn_00585bde_owner, fValue ) == 0x14 ? 1 : -1 ];

#endif
