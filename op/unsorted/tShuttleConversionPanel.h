//	tShuttleConversionPanel.h: the shuttle conversion panel.
// Evidence:  class (RTTI .?AVtShuttleConversionPanel@@, parent tArea3Panel, vtable 0x007a00e8;
//            original file unknown)

#ifndef tShuttleConversionPanel_h
#define tShuttleConversionPanel_h 1

#include "unsorted/tArea3Panel.h"

class tSeqScene;
class tFighterRearmEntry;

class tShuttleConversionPanel : public tArea3Panel
{
public:
	tShuttleConversionPanel();
	virtual ~tShuttleConversionPanel();
	virtual void vfunction2();
	virtual void vfunction3(int *param_1);
	virtual void vfunction4();
	void fn_0048e20c();
	void fn_0048ea58();
	void fn_0048edb8();
	void fn_0048edf6();
	// Called by vfunction4: one for each of the panel's two forms.
	void fn_0048e372();
	void fn_0048ea58();

	// HYPOTHESIS: member types; only the offsets and widths are shown by the constructor.
	int m_08;
	double m_10;
	// HYPOTHESIS: tSeqScene: the destructor zeroes +0xf8 and deletes each through slot 3.
	// They are more likely tShuttleConversionEntry (0x0048e05c calls 0x0048e1fa on them), whose
	// declaration is still inside its own unit.
	tSeqScene *m_18;
	tSeqScene *m_1c;
	tSeqScene *m_20;
	tSeqScene *m_24;
	bool m_28;
	tFighterRearmEntry *m_2c[4];	// 0x0048ea58 makes and deletes them
	char m_3c[4];
	// HYPOTHESIS: the y and x of four rows (+0x40, +0x48) and of four others (+0x50, +0x58).
	unsigned short m_40[4];
	unsigned short m_48[4];
	unsigned short m_50[4];
	unsigned short m_58[4];
	bool m_60;
};

// HYPOTHESIS: 0x68, the end of the constructor's last store rounded to the double's alignment.
typedef char tShuttleConversionPanel_size_is_0x68[sizeof(tShuttleConversionPanel) == 0x68 ? 1 : -1];

#endif	// tShuttleConversionPanel_h
