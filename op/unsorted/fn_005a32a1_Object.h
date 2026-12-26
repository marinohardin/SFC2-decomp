//	unsorted/fn_005a32a1_Object.h
//
//	The member at tDataValidatorS +0xd8. Its functions are in unsorted/fn_005A32A1.cpp.

#if !defined( fn_005a32a1_Object_h )
#define fn_005a32a1_Object_h

#include <string>
#include <vector>

#include "Common/Thread/Optex.h"
#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: the class is unknown; the layout follows its constructor (0x005a32a1) and its
// destructor (0x005a359f). The latter ends three of the vectors through 0x00402d42, the string
// vector's destructor, and three through 0x00571a7a, the pointer-sized elements' one; the element
// type of those and the types of the members set to 0 are not known.
class fn_005a32a1_Object
{
public:
	fn_005a32a1_Object();
	~fn_005a32a1_Object();
	// HYPOTHESIS: no argument and no result; called under tDataValidatorS's lock.
	void	fn_005a37c3();
	// HYPOTHESIS: no argument and no result, from the call in fn_005a37c3; not yet written.
	void	fn_005a3804();

	tOptex	field_00;
	std::vector<std::string>	field_14;
	fn_005717f7_vector	field_24;
	std::vector<std::string>	field_34;
	fn_005717f7_vector	field_44;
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
	std::vector<std::string>	field_218;
	fn_005717f7_vector	field_228;
	int	field_238;
};
typedef char fn_005a32a1_Object_size_is_0x23c[sizeof(fn_005a32a1_Object) == 0x23c ? 1 : -1];

#endif
