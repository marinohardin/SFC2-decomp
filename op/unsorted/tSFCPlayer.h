//	tSFCPlayer.h: tSFCPlayer, a player in the game. Its functions are in unsorted/tSFCPlayer.cpp.
// Evidence:  class (RTTI: vftable 0x007a55c4; original file unknown)

#ifndef tSFCPlayer_h
#define tSFCPlayer_h 1

#include <set>
#include "Tiger/tstring.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/sfcstreams.h"
#include "unsorted/tObject_00583828.h"
#include "unsorted/tShipSystemMask.h"

class tNotifiee;

class tSFCPlayer
{
	public:
		tSFCPlayer();
		virtual ~tSFCPlayer();

		void fn_004d0b28();
		void fn_004d0c48();
		void fn_004d0c5d();
		void fn_004d0cb6();
		// HYPOTHESIS: the slots up to vfunction70 in the exe's order (vfunctionN is slot N-1); the
		// ones with no definition in unsorted/tSFCPlayer.cpp are placeholders, and the slots after 70 are not declared
		// as virtual yet.
		virtual void vfunction2(tSFCStream &s, unsigned mode);
		virtual void vfunction3(char *param_1, int param_2);
		virtual void vfunction4(char *param_1, int param_2, unsigned param_3, int param_4, int param_5);
		virtual void vfunction5(tString *param_1);
		virtual void *vfunction6();
		virtual void vfunction7(int param_1);
		virtual int vfunction8();
		virtual void vfunction9(unsigned param_1);
		virtual int vfunction10();
		virtual void vfunction11(int param_1, unsigned param_2, int param_3);
		virtual unsigned vfunction12(int param_1);
		virtual unsigned vfunction13(tString *param_1);
		virtual int vfunction14(unsigned param_1);
		virtual int vfunction15(int param_1);
		virtual void vfunction16(unsigned param_1);
		virtual void vfunction17(int param_1, unsigned param_2);
		virtual void vfunction18(int param_1);
		virtual void vfunction19(char *param_1, unsigned param_2);
		virtual char *vfunction20(unsigned param_1);
		virtual void vfunction21(unsigned param_1);
		virtual int vfunction22(unsigned param_1);
			void fn_004d08e2(tString *param_1, unsigned param_2);
		virtual void vfunction23(int param_1, int param_2);
		virtual int vfunction24(int param_1);
		virtual void vfunction25(int param_1, unsigned param_2);
		virtual int vfunction26(unsigned param_1);
		virtual void vfunction27(int param_1);
		virtual int vfunction28();
		virtual void vfunction29(unsigned char param_1);
		virtual char vfunction30();
		virtual void vfunction31(int param_1);
		virtual int vfunction32();
		virtual void vfunction33(int param_1);
		virtual int vfunction34();
		virtual void vfunction35(bool param_1);
		virtual char vfunction36();
		virtual int vfunction37(char *param_1);
		virtual int vfunction38();
		virtual void vfunction39(int param_1);
		virtual int vfunction40();
		virtual void vfunction41(int param_1);
		virtual int vfunction42();
		virtual void vfunction43(int param_1);
		virtual int vfunction44();
		virtual void vfunction45(int param_1);
		virtual int vfunction46();
		virtual void vfunction47(int param_1);
		virtual int vfunction48();
		virtual void vfunction49();
		virtual void vfunction50(int *param_1);
		virtual void vfunction51(int *param_1);
		virtual void vfunction52(int param_1);
		int fn_004d11e9(int param_1);
		virtual int vfunction53();
		virtual void vfunction54(int param_1);
		virtual char vfunction55();
		virtual void vfunction56(bool param_1);
		virtual bool vfunction57();
		virtual bool vfunction58();
		virtual int vfunction59();
		virtual void vfunction60(int param_1);
		virtual void vfunction61(int param_1);
		virtual int vfunction62();
		virtual void vfunction63(int param_1);
		virtual char vfunction64();
		virtual void vfunction65(float param_1, float param_2, float param_3);
		virtual void vfunction66(float *param_1);
		virtual void vfunction67(int param_1);
		virtual int vfunction68();
		virtual void vfunction69();
		virtual void vfunction70(char *param_1);
		virtual bool vfunction71(char *param_1);
		virtual bool vfunction72(unsigned param_1, int param_2);
		virtual void vfunction73();
		virtual void vfunction74(int param_1, int param_2, int param_3);
		virtual int vfunction75(int param_1, int param_2);
		virtual void vfunction76();
		virtual void vfunction77(int param_1, int param_2, int param_3);
		virtual int vfunction78(int param_1, int param_2);
		virtual char vfunction79();
		virtual char vfunction80();
		virtual void vfunction81(int param_1, unsigned param_2);
		virtual int vfunction82(unsigned param_1);
		virtual void vfunction83(int param_1, unsigned param_2);
		virtual int vfunction84(unsigned param_1);
		virtual void vfunction85(int param_1, unsigned param_2);
		virtual tShipSystemMask *vfunction86(unsigned param_1);
		virtual void vfunction87();
		virtual int vfunction88();
		virtual void vfunction89(int param_1);
		virtual void vfunction90(int param_1);
		virtual int vfunction91();
		virtual void vfunction92(int param_1);
		virtual int vfunction93();
		virtual void vfunction94(tShipSystemMask *param_1);
		virtual int vfunction95(int param_1);
		virtual int vfunction96(int param_1);
		virtual int vfunction97(int param_1, int param_2);
		virtual int vfunction98();
		virtual void vfunction99(tShipSystemMask *param_1, int param_2, int param_3, int param_4);
		virtual void vfunction100(unsigned param_1, int param_2, int param_3, int param_4);
		virtual void vfunction101(tShipSystemMask *param_1);
		virtual void vfunction102(unsigned param_1);
		virtual void vfunction103(int param_1);
		virtual int vfunction104();
		virtual void vfunction105(int param_1);
		virtual int vfunction106();
		virtual void vfunction107(int param_1);
		virtual void vfunction108();
		virtual void vfunction109();
		virtual void vfunction110();
		virtual void vfunction111(int *param_1);
		virtual void vfunction112(int param_1);
		virtual void vfunction113(int param_1, unsigned param_2, int param_3, tString *param_4, tString *param_5);
		virtual void vfunction114(fn_004e2b02_ship_type *param_1);
		virtual void vfunction115(char param_1);
		void fn_004d1220();

	private:
		// HYPOTHESIS: true when the set of a hull and class holds a name; vfunction71 inlines it.
		bool fn_004d0f61_inline(char *name, int ihull, int iclass);

		bool m_04;
		char m_05;
		tString m_08;
		int m_30;
		float m_34;
		float m_38;
		float m_3c;
		int m_40[6];
		int m_58[6];
		char m_70[6][0x20];
		tString m_130[6];
		int m_220[6];
		tShipSystemMask m_238[6];
		int m_7d8[6];
		int m_7f0[6];
		int m_808;
		int m_80c[6];
		int m_824[6];
		char m_83c[6][0x20];
		tString m_8fc[6];
		int m_9ec[6];
		tShipSystemMask m_a04[6];
		int m_fa4;
		int m_fa8[4][0x14];
		int m_10e8[16];
		int m_1128;
		int m_112c;
		int m_1130;
		int m_1134;
		int m_1138[4][6];
		std::set<tNotifiee *> m_1198[0x12][0x18];
		int m_3358[6];
		int m_3370[6];
		int m_3388[0x24];
		tString m_3418[0x24];
		tString m_39b8[0x24];
		tShipSystemMask m_3f58[0x24];
		char pad_6118[0x61a8 - 0x6118];
		std::set<tNotifiee *> m_61a8[0x12][0x18];
		// HYPOTHESIS: the serialization walks 18 rows of 20 ints from here, which reaches over the
		// members that follow; only the rows up to the next member are declared.
		int m_8368[4][0x14];
		int m_84a8;
		int m_84ac;
		int m_84b0;
		bool m_84b4;
		char pad_84b5[0x84b8 - 0x84b5];
		int m_84b8;
		int m_84bc;
		int m_84c0;
		int m_84c4;
		int m_84c8;
		int m_84cc[16];
		int m_850c;
		int m_8510;
		bool m_8514;
		int m_8518;
		int m_851c;
		int m_8520;
		int m_8524;
		int m_8528;
		int m_852c;
		int m_8530;
		int m_8534;
		int m_8538;
		int m_853c;
		char m_8540;
		char pad_8541[0x8544 - 0x8541];
		int m_8544[4][6];

		tObject_00583828 m_85a4;
		tObject_00583828 m_85bc;
};

#endif	// tSFCPlayer_h
