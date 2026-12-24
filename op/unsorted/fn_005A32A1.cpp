// Unit:      unsorted/fn_005A32A1.cpp
// Functions: 0x005a32a1 to 0x005a3804, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Common/Thread/Optex.h"

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// HYPOTHESIS: the class is unknown; the layout follows its constructor. The vectors' element type
// and the types of the members set to 0 are not known.
class fn_005a32a1_Object
{
public:
	fn_005a32a1_Object();

	tOptex	field_00;
	std::vector<int>	field_14;
	std::vector<int>	field_24;
	std::vector<int>	field_34;
	std::vector<int>	field_44;
	int	field_54;
	int	field_58;
	int	field_5c;
	float	field_60;
	float	field_64;
	std::string	field_68;
	std::string	field_78;
	std::string	field_88;
	std::string	field_98;
	std::string	field_a8;
	std::string	field_b8;
	std::string	field_c8;
	std::string	field_d8;
	std::string	field_e8;
	std::string	field_f8;
	std::string	field_108;
	std::string	field_118;
	std::string	field_128;
	std::string	field_138;
	std::string	field_148;
	std::string	field_158;
	std::string	field_168;
	std::string	field_178;
	std::string	field_188;
	std::string	field_198;
	std::string	field_1a8;
	std::string	field_1b8;
	std::string	field_1c8;
	std::string	field_1d8;
	std::string	field_1e8;
	std::string	field_1f8;
	int	field_208;
	int	field_20c;
	float	field_210;
	float	field_214;
	std::vector<int>	field_218;
	std::vector<int>	field_228;
	int	field_238;
};

// FUNCTION: STARFLEETOP 0x005a32a1
fn_005a32a1_Object::fn_005a32a1_Object()
	: field_00( fn_005d4c97()->DefaultThreadObjectUse() ),
	field_54( 0 ),
	field_58( 0 ),
	field_5c( 0 ),
	field_60( 1.0f ),
	field_64( 0.5f ),
	field_208( 0 ),
	field_20c( 1 ),
	field_210( 0.0f ),
	field_214( 0.0f ),
	field_238( 0 )
{
}
