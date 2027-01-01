// Unit: unsorted/fn_004572B0.cpp (marker unit; original file unknown)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include <windows.h>
#include <stdio.h>
#include "Source/network/NetMsgClass.h"	// MATCH-ONLY: before tEntity.h's "class tNetMsg", for mQueueMsg's symbol
#include "Tiger/tstring.h"
#include "unsorted/tEntityShip.h"

// The class is in unsorted/fn_004572d6_Object.h; empty lines keep the line numbers.
#include "unsorted/fn_004572d6_Object.h"
#include "unsorted/tINIMgr.h"


// HYPOTHESIS: a global tMatrix at 0x0090b628; its name is not known.
// FUNCTION: STARFLEETOP 0x00457283
// FUNCTION: STARFLEETOP 0x00457294
tMatrix g_0090b628;

// HYPOTHESIS: the name of the global string.
// FUNCTION: STARFLEETOP 0x004572cc
// FUNCTION: STARFLEETOP 0x004572c0
// FUNCTION: STARFLEETOP 0x004572b0
tString g_0090b600 = "Assets/WeaponGroups/wqsb.ini";


















// FUNCTION: STARFLEETOP 0x004572d6
fn_004572d6_Object::fn_004572d6_Object()
{
	field_0 = 0;
	field_4 = false;
	field_5 = true;
	field_8[0] = 5;
	field_8[1] = 5;
	field_8[2] = 5;
	field_8[3] = 5;
	field_8[4] = 5;
	field_1c = 0;
	field_20 = false;
	field_21 = false;
	field_22 = false;
	field_23 = false;
	field_24 = false;
	field_25 = false;
	field_28 = 0;
	field_2c = 0;
	field_30 = 0;
	for (int i = 0; i < 10; i++)
		field_34[i] = 0;
	for (int j = 0; j < 10; j++)
		field_3f[j] = 0;
	field_4c = 100;
	field_50 = 100;
	field_54 = 3;
}

// HYPOTHESIS: the name of the global string and the parameter names; it is the file name handed
// to WritePrivateProfileString. __stdcall follows from the callee popping its three arguments.
extern tString g_0090b600;

// Reads the ship's red alert settings back from the INI file, from the section named after it.
// FUNCTION: STARFLEETOP 0x00457338
void fn_004572d6_Object::fn_00457338(int param_1)
{
	tString fileName(g_0090b600);
	tINIMgr ini;
	char section[64];
	char key[64];
	long value;

	ini.dc_OpenFile(fileName.mCharStr());
	sprintf(section, "%s", ((tEntityShip *)field_0)->field_87d);
	sprintf(key, "%s", "RedAlertOverride");
	field_5 = GetPrivateProfileInt(section, key, 0, fileName.mCharStr());
	if (field_5)
	{
		value = field_8[0];
		sprintf(key, "%s", "RedAlertEnginePriority");
		field_8[0] = ini.dc_ReadUnsigned((int)section, (int)key, value);
		value = field_8[1];
		sprintf(key, "%s", "RedAlertWeaponPriority");
		field_8[1] = ini.dc_ReadUnsigned((int)section, (int)key, value);
		value = field_8[2];
		sprintf(key, "%s", "RedAlertShieldPriority");
		field_8[2] = ini.dc_ReadUnsigned((int)section, (int)key, value);
		value = field_8[3];
		sprintf(key, "%s", "RedAlertTractorPriority");
		field_8[3] = ini.dc_ReadUnsigned((int)section, (int)key, value);
		value = field_8[4];
		sprintf(key, "%s", "RedAlertEWPriority");
		field_8[4] = ini.dc_ReadUnsigned((int)section, (int)key, value);
		((tEntityShip *)field_0)->field_ad4->vfunction93();
		value = field_1c;
		sprintf(key, "%s", "RedAlertShieldReinforcement");
		field_1c = ini.dc_ReadUnsigned((int)section, (int)key, value);
		sprintf(key, "%s", "RedAlertShield1");
		field_20 = ini.dc_ReadUnsigned((int)section, (int)key, 0);
		sprintf(key, "%s", "RedAlertShield2");
		field_21 = ini.dc_ReadUnsigned((int)section, (int)key, 0);
		sprintf(key, "%s", "RedAlertShield3");
		field_22 = ini.dc_ReadUnsigned((int)section, (int)key, 0);
		sprintf(key, "%s", "RedAlertShield4");
		field_23 = ini.dc_ReadUnsigned((int)section, (int)key, 0);
		sprintf(key, "%s", "RedAlertShield5");
		field_24 = ini.dc_ReadUnsigned((int)section, (int)key, 0);
		sprintf(key, "%s", "RedAlertShield6");
		field_25 = ini.dc_ReadUnsigned((int)section, (int)key, 0);
		value = field_28;
		sprintf(key, "%s", "RedAlertECM");
		field_28 = ini.dc_ReadUnsigned((int)section, (int)key, value);
		value = field_2c;
		sprintf(key, "%s", "RedAlertECCM");
		field_2c = ini.dc_ReadUnsigned((int)section, (int)key, value);
		value = field_30;
		sprintf(key, "%s", "RedAlertSpeed");
		field_30 = ini.dc_ReadUnsigned((int)section, (int)key, value);
		for (int i = 0; i < 10; i++)
		{
			sprintf(key, "%s%i", "RedAlertWeapon", i + 1);
			ini.dc_ReadString((int)section, (int)key, 0, (int)&field_34[i], 1);
		}
		for (int j = 0; j < 10; j++)
		{
			sprintf(key, "%s%i", "RedAlertProjectileType", j + 1);
			ini.dc_ReadString((int)section, (int)key, 0, (int)&field_3f[j], 1);
		}
		value = field_4c;
		sprintf(key, "%s", "RedAlertPhaserCap");
		field_4c = ini.dc_ReadUnsigned((int)section, (int)key, value);
		value = field_50;
		sprintf(key, "%s", "RedAlertESGCap");
		field_50 = ini.dc_ReadUnsigned((int)section, (int)key, value);
		value = field_54;
		sprintf(key, "%s", "RedAlertESGRadius");
		field_54 = ini.dc_ReadUnsigned((int)section, (int)key, value);
		ini.dc_FlushFile();
		ini.dc_CloseFile();
	}
}

// FUNCTION: STARFLEETOP 0x00457841
void fn_004572d6_Object::fn_00457841(const char *section, const char *key, int value)
{
	tString fileName(g_0090b600);
	char text[256];
	sprintf(text, "%i", value);
	WritePrivateProfileString(section, key, text, fileName.mCharStr());
}

#include "unsorted/tShipSystems.h"
#include "unsorted/tShieldGroup.h"
#include "unsorted/tShieldSystem.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tESG2.h"

// Writes the ship's red alert settings to the INI file, to the section named after it.
// FUNCTION: STARFLEETOP 0x004578b1
void fn_004572d6_Object::fn_004578b1(int param_1)
{
	tString fileName(g_0090b600);
	char section[64];
	char key[64];

	sprintf(section, "%s", ((tEntityShip *)field_0)->field_87d);
	sprintf(key, "%s", "RedAlertOverride");
	fn_00457841(section, key, 1);
	sprintf(key, "%s", "RedAlertEnginePriority");
	fn_00457841(section, key, field_8[0]);
	sprintf(key, "%s", "RedAlertWeaponPriority");
	fn_00457841(section, key, field_8[1]);
	sprintf(key, "%s", "RedAlertShieldPriority");
	fn_00457841(section, key, field_8[2]);
	sprintf(key, "%s", "RedAlertTractorPriority");
	fn_00457841(section, key, field_8[3]);
	sprintf(key, "%s", "RedAlertEWPriority");
	fn_00457841(section, key, field_8[4]);
	((tEntityShip *)field_0)->field_ad4->vfunction93();
	sprintf(key, "%s", "RedAlertShieldReinforcement");
	fn_00457841(section, key, field_1c);
	sprintf(key, "%s", "RedAlertShield1");
	fn_00457841(section, key, field_20);
	sprintf(key, "%s", "RedAlertShield2");
	fn_00457841(section, key, field_21);
	sprintf(key, "%s", "RedAlertShield3");
	fn_00457841(section, key, field_22);
	sprintf(key, "%s", "RedAlertShield4");
	fn_00457841(section, key, field_23);
	sprintf(key, "%s", "RedAlertShield5");
	fn_00457841(section, key, field_24);
	sprintf(key, "%s", "RedAlertShield6");
	fn_00457841(section, key, field_25);
	sprintf(key, "%s", "RedAlertECM");
	fn_00457841(section, key, field_28);
	sprintf(key, "%s", "RedAlertECCM");
	fn_00457841(section, key, field_2c);
	sprintf(key, "%s", "RedAlertSpeed");
	fn_00457841(section, key, field_30);
	for (int i = 1; i + 0x30 <= 0x3a; i++)
	{
		if (field_34[i - 1])
		{
			char text[64];
			sprintf(key, "%s%i", "RedAlertWeapon", i);
			sprintf(text, "%c", field_34[i - 1]);
			WritePrivateProfileString(section, key, text, fileName.mCharStr());
			sprintf(key, "%s%i", "RedAlertProjectileType", i);
			sprintf(text, "%c", field_3f[i - 1]);
			WritePrivateProfileString(section, key, text, fileName.mCharStr());
		}
		tBaseWeapon *weapon = (tBaseWeapon *)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction148(i + 0x30);
		if (weapon && weapon->vfunction28())
		{
			sprintf(key, "%s", "RedAlertESGCap");
			fn_00457841(section, key, field_50);
			sprintf(key, "%s", "RedAlertESGRadius");
			fn_00457841(section, key, field_54);
		}
	}
	sprintf(key, "%s", "RedAlertPhaserCap");
	fn_00457841(section, key, field_4c);
}

// HYPOTHESIS: the object slot 93 (offset 0x174) of the object at 0xad4 returns; only slot 107
// (offset 0x1ac) is called here, without arguments, for a truth value.
class fn_00457d02_System
{
public:
	virtual void vfunction0(); virtual void vfunction1(); virtual void vfunction2();
	virtual void vfunction3(); virtual void vfunction4(); virtual void vfunction5();
	virtual void vfunction6(); virtual void vfunction7(); virtual void vfunction8();
	virtual void vfunction9(); virtual void vfunction10(); virtual void vfunction11();
	virtual void vfunction12(); virtual void vfunction13(); virtual void vfunction14();
	virtual void vfunction15(); virtual void vfunction16(); virtual void vfunction17();
	virtual void vfunction18(); virtual void vfunction19(); virtual void vfunction20();
	virtual void vfunction21(); virtual void vfunction22(); virtual void vfunction23();
	virtual void vfunction24(); virtual void vfunction25(); virtual void vfunction26();
	virtual void vfunction27(); virtual void vfunction28(); virtual void vfunction29();
	virtual void vfunction30(); virtual void vfunction31(); virtual void vfunction32();
	virtual void vfunction33(); virtual void vfunction34(); virtual void vfunction35();
	virtual void vfunction36(); virtual void vfunction37(); virtual void vfunction38();
	virtual void vfunction39(); virtual void vfunction40(); virtual void vfunction41();
	virtual void vfunction42(); virtual void vfunction43(); virtual void vfunction44();
	virtual void vfunction45(); virtual void vfunction46(); virtual void vfunction47();
	virtual void vfunction48(); virtual void vfunction49(); virtual void vfunction50();
	virtual void vfunction51(); virtual void vfunction52(); virtual void vfunction53();
	virtual void vfunction54(); virtual void vfunction55(); virtual void vfunction56();
	virtual void vfunction57(); virtual void vfunction58(); virtual void vfunction59();
	virtual void vfunction60(); virtual void vfunction61(); virtual void vfunction62();
	virtual void vfunction63(); virtual void vfunction64(); virtual void vfunction65();
	virtual void vfunction66(); virtual void vfunction67(); virtual void vfunction68();
	virtual void vfunction69(); virtual void vfunction70(); virtual void vfunction71();
	virtual void vfunction72(); virtual void vfunction73(); virtual void vfunction74();
	virtual void vfunction75(); virtual void vfunction76(); virtual void vfunction77();
	virtual void vfunction78(); virtual void vfunction79(); virtual void vfunction80();
	virtual void vfunction81(); virtual void vfunction82(); virtual void vfunction83();
	virtual void vfunction84(); virtual void vfunction85(); virtual void vfunction86();
	virtual void vfunction87(); virtual void vfunction88(); virtual void vfunction89();
	virtual void vfunction90(); virtual void vfunction91(); virtual void vfunction92();
	virtual void vfunction93(); virtual void vfunction94(); virtual void vfunction95();
	virtual void vfunction96(); virtual void vfunction97(); virtual void vfunction98();
	virtual void vfunction99(); virtual void vfunction100(); virtual void vfunction101();
	virtual void vfunction102(); virtual void vfunction103(); virtual void vfunction104();
	virtual void vfunction105(); virtual void vfunction106();
	virtual bool vfunction107();
};

#include "unsorted/fn_00457d02_Object.h"








// HYPOTHESIS: asks the object slot 93 of the ship's object at 0xad4 returns, or answers no
// when there is none.
// FUNCTION: STARFLEETOP 0x00457d02
bool fn_00457d02_Object::fn_00457d02()
{
	fn_00457d02_System *system = (fn_00457d02_System *)field_0->field_ad4->vfunction93();
	if (!system)
		return false;
	return system->vfunction107();
}

// Fills the record from the ship's systems: the officers, the shields, the sensors and a letter
// for the state and the load of each of the first ten weapons.
// FUNCTION: STARFLEETOP 0x00457d23
void fn_004572d6_Object::fn_00457d23(int param_1)
{
	field_8[0] = (unsigned char)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction159(1);
	field_8[1] = (unsigned char)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction159(0);
	field_8[2] = (unsigned char)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction159(4);
	field_8[3] = (unsigned char)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction159(3);
	field_8[4] = (unsigned char)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction159(2);
	field_1c = (long)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction32()->m18;

	tShieldGroup *shields = (tShieldGroup *)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction94();
	if (shields)
	{
		field_20 = shields->field_5c->vfunction108();
		field_21 = shields->field_60->vfunction108();
		field_22 = shields->field_64->vfunction108();
		field_23 = shields->field_68->vfunction108();
		field_24 = shields->field_6c->vfunction108();
		field_25 = shields->field_70->vfunction108();
	}

	tSensorGroupSystem *sensors = (tSensorGroupSystem *)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction85();
	if (sensors)
	{
		field_28 = (long)sensors->fn_0043e75a();
		field_2c = (long)sensors->fn_0043e761();
	}
	field_30 = (long)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction28()->m18;

	for (int i = 0; i + 0x31 <= 0x3a; i++)
	{
		tBaseWeapon *weapon = (tBaseWeapon *)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction148(i + 0x31);
		if (weapon)
		{
			if (!weapon->vfunction64())
				field_34[i] = 'O';
			else
			{
				if (weapon->fWeaponType == 0x1e)
					field_54 = ((tESG2 *)weapon)->vfunction151();
				switch ((unsigned char)weapon->vfunction66())
				{
				case 0:
					field_34[i] = 'N';
					break;
				case 1:
					field_34[i] = 'V';
					break;
				case 2:
					field_34[i] = 'U';
					break;
				case 3:
					field_34[i] = 'P';
					break;
				case 7:
					field_34[i] = 'Z';
					break;
				case 8:
					field_34[i] = 'E';
					break;
				case 10:
					field_34[i] = 'D';
					break;
				}
				if (weapon->fWeaponType >= 0 && weapon->fWeaponType <= 4)
				{
					switch (weapon->fProjectileType)
					{
					case 0:
						field_3f[i] = 'R';
						break;
					case 1:
						field_3f[i] = 'S';
						break;
					case 2:
						field_3f[i] = 'G';
						break;
					case 3:
						field_3f[i] = 'F';
						break;
					default:
						field_3f[i] = 'N';
						break;
					}
				}
			}
		}
		else
		{
			field_34[i] = 0;
			field_3f[i] = 0;
		}
	}

	field_4c = (long)(((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction113() * 100.0f);
	field_50 = (long)(((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction126()->m18 * 100.0f);
}

#include "unsorted/tNetMsg_kAdjustSpeed.h"
#include "unsorted/tNetControl.h"
#include "unsorted/c_0046aa10_msg.h"

long fn_004d33a8(long arg1, long arg2);

// Gives the record back to the ship's systems: the officers, the shields, the sensors, the speed,
// and the state and the load of each of the first ten weapons; then posts the message 0x1011d.
// FUNCTION: STARFLEETOP 0x00457fb4
void fn_004572d6_Object::fn_00457fb4(int param_1)
{
	((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction158(1, (char)field_8[0]);
	fn_004d33a8(0x10062, 5 - field_8[0]);
	((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction158(0, (char)field_8[1]);
	fn_004d33a8(0x10063, 5 - field_8[1]);
	((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction158(4, (char)field_8[2]);
	fn_004d33a8(0x10064, 5 - field_8[2]);
	((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction158(3, (char)field_8[3]);
	fn_004d33a8(0x10065, 5 - field_8[3]);
	((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction158(2, (char)field_8[4]);
	fn_004d33a8(0x10066, 5 - field_8[4]);
	((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction107((float)field_1c);

	tShieldGroup *shields = (tShieldGroup *)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction94();
	if (shields)
	{
		if (field_20)
			shields->field_5c->vfunction101();
		else
			shields->field_5c->vfunction102();
		if (field_21)
			shields->field_60->vfunction101();
		else
			shields->field_60->vfunction102();
		if (field_22)
			shields->field_64->vfunction101();
		else
			shields->field_64->vfunction102();
		if (field_23)
			shields->field_68->vfunction101();
		else
			shields->field_68->vfunction102();
		if (field_24)
			shields->field_6c->vfunction101();
		else
			shields->field_6c->vfunction102();
		if (field_25)
			shields->field_70->vfunction101();
		else
			shields->field_70->vfunction102();
	}

	tSensorGroupSystem *sensors = (tSensorGroupSystem *)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction85();
	if (sensors)
	{
		sensors->fn_0043e642(field_28);
		sensors->fn_0043e6ce(field_2c);
	}

	if (field_30 > 0)
	{
		tNetMsg_kAdjustSpeed msg;
		msg.field_0x4 = (float)field_30;
		gNetControl.mQueueMsg(&msg, tNetMsg::kAdjustSpeedAbs, ((tEntityShip *)field_0)->fID, 300.0);
	}

	int state = 0;
	for (int i = 0x31; i <= 0x3a; i++)
	{
		tBaseWeapon *weapon = (tBaseWeapon *)((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction148(i);
		if (weapon)
		{
			switch (field_34[i - 0x31])
			{
			case 'D':
			case 'd':
				state = 2;
				break;
			case 'Z':
			case 'z':
				weapon->vfunction62();
				if (weapon->fWeaponType == 0x13)
					weapon->vfunction65(7);
			case 'E':
			case 'e':
				state = 1;
				break;
			case 'V':
			case 'v':
				weapon->vfunction62();
				weapon->vfunction65(1);
				break;
			case 'P':
			case 'p':
				weapon->vfunction62();
				if (weapon->fWeaponType == 0xf)
					weapon->vfunction65(3);
				break;
			case 'U':
			case 'u':
				weapon->vfunction62();
				if (weapon->fWeaponType == 0x1d)
					weapon->vfunction65(2);
				break;
			case 'O':
			case 'o':
				weapon->vfunction63();
				break;
			case 'N':
			case 'n':
				weapon->vfunction62();
				weapon->vfunction65(0);
				if (weapon->fWeaponType == 0x1e)
					((tESG2 *)weapon)->vfunction153(field_54);
				break;
			}
			if (weapon->vfunction30())
			{
				weapon->vfunction62();
				switch (weapon->fWeaponType)
				{
				case 0:
				case 1:
				case 2:
				case 4:
					if (state == 1)
						weapon->vfunction65(8);
					else if (state == 2)
						weapon->vfunction65(10);
					else
						weapon->vfunction65(0);
					break;
				}

				int load = 0;
				switch (field_3f[i - 0x31])
				{
				case 'F':
				case 'f':
					load = 4;
					break;
				case 'S':
				case 's':
					load = 2;
					break;
				case 'R':
				case 'r':
					load = 1;
					break;
				case 'G':
				case 'g':
					load = 3;
					break;
				}
				switch (weapon->fWeaponType)
				{
				case 0:
					if (load == 1)
						weapon->vfunction125(0);
				case 1:
					if (load == 2)
						weapon->vfunction125(1);
				case 2:
					if (load == 3)
						weapon->vfunction125(2);
				case 3:
				case 4:
					if (load == 4)
						weapon->vfunction125(3);
					break;
				}
			}
		}
	}

	((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction114(field_4c * 0.01f);
	((tShipSystems *)((tEntityShip *)field_0)->field_ad4)->vfunction127(field_50 * 0.01f);

	c_0046aa10_message msg;
	msg.id = 0x1011d;
	fn_0046aa2b(&msg);
	field_4 = true;
}
