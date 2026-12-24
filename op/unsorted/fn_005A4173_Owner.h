//	unsorted/fn_005A4173_Owner.h
//
//	The functions of this class are in unsorted/fn_005A4000.cpp.

#if !defined( fn_005A4173_Owner_h )
#define fn_005A4173_Owner_h

#include "Common/Thread/Optex.h"
#include <string>

// HYPOTHESIS: class and member names are not recovered; the object is a tOptex
// with a member at +0x238 read under the lock.
class fn_005A4173_Owner : public tOptex
{
public:
	int		fn_005A4173();
	int		fn_005A418e();

	int		fn_005A41a9();

	int*		fn_005A4208();
	int*		fn_005A4220();
	int*		fn_005A4257();
	int*		fn_005A426f();

	int			fValue14;
	char		pad0[0x24 - sizeof(tOptex) - 4];
	int			fValue24;
	char		pad4[0x34 - 0x28];
	int			fValue34;
	char		pad5[0x44 - 0x38];
	int			fValue44;
	char		pad3[0x60 - 0x48];
	float		fValue60;
	float		fValue64;
	std::string	fString68;
	std::string	fString78;
	std::string	fString88;
	std::string	fString98;
	std::string	fStringA8;
	std::string	fStringB8;
	std::string	fStringC8;
	std::string	fStringD8;
	std::string	fStringE8;
	std::string	fStringF8;
	std::string	fString108;
	std::string	fString118;
	std::string	fString128;
	std::string	fString138;
	std::string	fString148;
	std::string	fString158;
	std::string	fString168;
	std::string	fString178;
	std::string	fString188;
	std::string	fString198;
	std::string	fString1A8;
	std::string	fString1B8;
	std::string	fString1C8;
	std::string	fString1D8;
	std::string	fString1E8;
	std::string	fString1F8;
	int		fValue208;
	int		fValue20c;
	float		fValue210;
	float		fValue214;
	char		pad2[0x238 - 0x218];
	int		fValue;

	float		fn_005A41c4();
	float		fn_005A41e6();
	float		fn_005A4238();
	float		fn_005A4287();
	std::string	fn_005A42a6();
	std::string	fn_005A4309();
	std::string	fn_005A436c();
	std::string	fn_005A43d5();
	std::string	fn_005A443e();
	std::string	fn_005A44a7();
	std::string	fn_005A4510();
	std::string	fn_005A4579();
	std::string	fn_005A45e2();
	std::string	fn_005A464b();
	std::string	fn_005A46b4();
	std::string	fn_005A4a65();
	std::string	fn_005A471d();
	std::string	fn_005A4786();
	std::string	fn_005A47ef();
	std::string	fn_005A4858();
	std::string	fn_005A48c1();
	std::string	fn_005A492a();
	std::string	fn_005A4993();
	std::string	fn_005A49fc();
	std::string	fn_005A4ace();
	std::string	fn_005A4b37();
	std::string	fn_005A4ba0();
	std::string	fn_005A4c09();
	std::string	fn_005A4c72();
	std::string	fn_005A4cdb();
};

#endif
