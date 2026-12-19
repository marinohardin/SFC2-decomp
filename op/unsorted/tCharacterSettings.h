//	tCharacterSettings.h
//
//	Name from the exe's RTTI. Destructor 0x0059b763 (deleting destructor 0x0059b747), defined in
//	unsorted/tCharacterSettings.cpp.
//
#if !defined( tCharacterSettings_h )
#define tCharacterSettings_h

#pragma once

#include <string>
#include <vector>

#include "Common/Thread/Optex.h"
#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: member types follow the destructor calls; member names are not recovered.
class tCharacterSettings
{
public:
	tCharacterSettings();
	virtual ~tCharacterSettings();

	tOptex field_04;
	long field_18;
	long field_1c[3];
	std::vector<std::string> field_28;
	std::vector<std::string> field_38;
	std::vector<std::string> field_48;
	std::vector<std::string> field_58;
	std::vector<std::string> field_68;
	std::vector<std::string> field_78;
	std::vector<std::string> field_88;
	std::vector<std::string> field_98;
	std::vector<std::string> field_a8;
	std::vector<std::string> field_b8;
	std::vector<std::string> field_c8;
	std::vector<std::string> field_d8;
	std::vector<std::string> field_e8;
	std::vector<std::string> field_f8;
	std::vector<std::string> field_108;
	std::vector<std::string> field_118;
	std::vector<std::string> field_128;
	std::vector<std::string> field_138;
	long field_148;
	long field_14c;
	long field_150;
	fn_005717f7_vector field_154;
	std::vector<std::string> field_164;
	long field_174;
	long field_178;
};

// HYPOTHESIS: 0x17c from the final constructor write at +0x178; no allocation
// confirms it yet.
typedef char tCharacterSettings_size_is_0x17c[ sizeof( tCharacterSettings ) == 0x17c ? 1 : -1 ];

#endif
