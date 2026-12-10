// Unit: unsorted/tCharacterSettings.cpp

#include <string>
#include <vector>

#include "Common/Thread/Optex.h"
#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: member types follow the destructor calls; member names are not recovered.
class tCharacterSettings
{
public:
	virtual ~tCharacterSettings();

	tOptex field_04;
	long field_18[4];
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
	long field_148[3];
	fn_005717f7_vector field_154;
	std::vector<std::string> field_164;
};

// FUNCTION: STARFLEETOP 0x0059b747
// FUNCTION: STARFLEETOP 0x0059b763
tCharacterSettings::~tCharacterSettings()
{
	field_04.Enter();
	field_04.Leave();
}
