//	tTaskPrepareMatchedMission.h
//
//	tTaskPrepareMatchedMission, the mission server's task that prepares a matched mission. Its
//	functions are in TaskPrepareMatchedMission.cpp, unsorted/tTaskPrepareMatchedMission.cpp and
//	unsorted/fn_00581AAF.cpp.
//
//	Name from the exe's RTTI (.?AVtTaskPrepareMatchedMission@@, no base). Its vtable 0x007b30d8
//	holds only the scalar deleting destructor (0x00581a8c); the destructor 0x00581aa8 only sets
//	the vtable. The constructor 0x00581a65 takes four words and stores them at +0x04 to +0x10.

#if !defined( tTaskPrepareMatchedMission_h )
#define tTaskPrepareMatchedMission_h

#include "Common/BaseTypes.h"

#include <string>
#include <vector>

class tMetaLocationSpec;
class tMetaMapHex;
class tServCharacter;

class tTaskPrepareMatchedMission
{
public:
	// HYPOTHESIS: the argument types are not recovered; the constructor stores the third at
	// +0x04, the first at +0x08, the second at +0x0c and the fourth at +0x10.
	tTaskPrepareMatchedMission( int32 param_1, int32 param_2, int32 param_3, int32 param_4 );
	virtual ~tTaskPrepareMatchedMission();

	// HYPOTHESIS: a member of this class by its place after the destructor and by its use of the
	// members at +0x08, +0x0c and +0x10.
	void fn_00581ac0( std::vector< tServCharacter >& characters );
	std::string fn_00581b70();
	// Counts the bits set in both masks; 0x00581c65 loads ecx with this for it.
	int fn_00581c46( unsigned int a, unsigned int b );
	// HYPOTHESIS: the result's type; 0x00581eb2 stores it in the matched mission at +0x2c.
	int32u fn_00581c65();
	std::string fn_00581e15();
	void fn_005822ae( tMetaLocationSpec& location, tMetaMapHex& hex );
	void fn_00582776();
	// HYPOTHESIS: the signature, from the call in 0x0057eec5, which passes the high half of the
	// team's first mask and the character's race.
	void fn_00582842( int32u param_1, int param_2 );

private:
	int32 field_04;
	int32 field_08;
	int32 field_0c;
	int32 field_10;
};

typedef char tTaskPrepareMatchedMission_size_is_0x14[sizeof(tTaskPrepareMatchedMission) == 0x14 ? 1 : -1];

#endif
