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
	// The types of the numbers are those of the tSettings::GetValue that 0x00583c9d calls for each:
	// float or long. The constructor leaves field_fc unset.
	float field_24;
	long field_28;
	long field_2c;
	long field_30;
	long field_34;
	long field_38;
	long field_3c;
	long field_40;
	long field_44;
	long field_48;
	long field_4c;
	long field_50;
	long field_54;
	long field_58;
	long field_5c;
	long field_60;
	long field_64;
	long field_68;
	long field_6c;
	long field_70;
	long field_74;
	float field_78;
	float field_7c;
	long field_80;
	long field_84;
	long field_88;
	long field_8c;
	long field_90;
	long field_94;
	long field_98;
	long field_9c;
	long field_a0;
	long field_a4;
	long field_a8;
	long field_ac;
	long field_b0;
	long field_b4;
	long field_b8;
	long field_bc;
	long field_c0;
	long field_c4;
	long field_c8;
	long field_cc;
	long field_d0;
	long field_d4;
	long field_d8;
	long field_dc;
	long field_e0;
	long field_e4;
	long field_e8;
	long field_ec;
	long field_f0;
	long field_f4;
	long field_f8;
	long field_fc;
	long field_100;
	float field_104;
	float field_108;
	float field_10c;
	float field_110;
	long field_114;
	long field_118;
	long field_11c;
	long field_120;
	// "Metaverse" from the constructor.
	std::string field_124;
	long field_134;
	float field_138;
	float field_13c;
	float field_140;
	float field_144;
	long field_148;
	long field_14c;
	long field_150;
	long field_154;
	float field_158;
	float field_15c;
	float field_160;
	long field_164;
	long field_168;
	long field_16c;
	long field_170;
	long field_174;
	float field_178;
	float field_17c;
	float field_180;
	// Two vectors: the destructor calls 0x00402d42, std::vector<std::string>'s destructor.
	std::vector<std::string> field_184;
	std::vector<std::string> field_194;
	long field_1a4;
	long field_1a8;
	long field_1ac;
	long field_1b0;
};

// The size is the distance to the next member of tMissionMatcherCtlrS.
typedef char fn_00585bde_owner_size_is_0x1b4[ sizeof( fn_00585bde_owner ) == 0x1b4 ? 1 : -1 ];
typedef char fn_00585bde_owner_fValue_at_0x14[ offsetof( fn_00585bde_owner, fValue ) == 0x14 ? 1 : -1 ];

#endif
