//	unsorted/fn_005c478f_Holder.h
//
//	The functions of this class are in unsorted/fn_005C4000.cpp.

#if !defined( fn_005c478f_Holder_h )
#define fn_005c478f_Holder_h

#include <string>
#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the value read under the lock sits at
// offset 0x2f8.
class fn_005c478f_Holder
{
public:
	int FUN_005c478f();

	int		m00;
	tOptex	m04;
	char	pad[0x2f8 - 4 - sizeof(tOptex)];
	int		m2f8;
	int		m2fc;
	int		m300;
	int		m304;
	int FUN_005c47af();
	float	m308;
	int FUN_005c47cf();
	float FUN_005c47ef();
	int* FUN_005c4818();
	int* FUN_005c4835();
	fn_005c478f_Holder* FUN_005c4852();
	fn_005c478f_Holder* FUN_005c486f();
	fn_005c478f_Holder* FUN_005c488c();
	fn_005c478f_Holder* FUN_005c48a9();
	fn_005c478f_Holder* FUN_005c48c6();
	fn_005c478f_Holder* FUN_005c48e6();
	fn_005c478f_Holder* FUN_005c4906();
	fn_005c478f_Holder* FUN_005c4926();
	fn_005c478f_Holder* FUN_005c4946();
	fn_005c478f_Holder* FUN_005c4966();
	fn_005c478f_Holder* FUN_005c4986();
	fn_005c478f_Holder* FUN_005c49a6();
	fn_005c478f_Holder* FUN_005c49c6();
	fn_005c478f_Holder* FUN_005c49e6();
	fn_005c478f_Holder* FUN_005c4a06();
	fn_005c478f_Holder* FUN_005c4a26();
	fn_005c478f_Holder* FUN_005c4a46();
	fn_005c478f_Holder* FUN_005c4a66();
	fn_005c478f_Holder* FUN_005c4a86();
	fn_005c478f_Holder* FUN_005c4aa6();
	fn_005c478f_Holder* FUN_005c4ac6();
	fn_005c478f_Holder* FUN_005c4ae6();
	fn_005c478f_Holder* FUN_005c4b06();
	fn_005c478f_Holder* FUN_005c4b26();
	fn_005c478f_Holder* FUN_005c4b46();
	fn_005c478f_Holder* FUN_005c4b66();
	fn_005c478f_Holder* FUN_005c4b86();
	fn_005c478f_Holder* FUN_005c4ba6();
	fn_005c478f_Holder* FUN_005c4bc6();
	fn_005c478f_Holder* FUN_005c4be6();
	fn_005c478f_Holder* FUN_005c4c06();
	fn_005c478f_Holder* FUN_005c4c26();
	fn_005c478f_Holder* FUN_005c4c46();
	fn_005c478f_Holder* FUN_005c4c66();
	fn_005c478f_Holder* FUN_005c4c86();
	fn_005c478f_Holder* FUN_005c4ca6();
	fn_005c478f_Holder* FUN_005c4cc6();
	fn_005c478f_Holder* FUN_005c4ce6();
	float FUN_005c4d06();
	int FUN_005c4d2f();
	float FUN_005c4d4f();
	float FUN_005c4d78();
	float FUN_005c4da1();
	float FUN_005c4dca();
	float FUN_005c4df3();
	int FUN_005c4e1c();
	std::string FUN_005c4e3c();
	std::string FUN_005c4eaa();
	std::string FUN_005c4f18();
	std::string FUN_005c4f86();
	std::string FUN_005c4ff4();
};

#endif
