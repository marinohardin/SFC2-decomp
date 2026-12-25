//	tPanelMgr__tClearOnNextClickScene.h: names and base from the exe's RTTI.

#ifndef tPanelMgr__tClearOnNextClickScene_h
#define tPanelMgr__tClearOnNextClickScene_h 1

#include <string>
#include "unsorted/tPanelMgr.h"

// Vftable 0x007b6318, one slot, pure.
class tPanelMgr::tClearOnNextClick
{
public:
	virtual bool vfunction1() = 0;
};

// Vftable 0x007b6310, one slot; no destructor is in it. Both constructors store the base's table,
// copy the string to +0x4, then store this one.
// HYPOTHESIS: the string is this class's, not the base's.
class tPanelMgr::tClearOnNextClickScene : public tPanelMgr::tClearOnNextClick
{
public:
	tClearOnNextClickScene( const std::string& name );	// 0x0060a7ce
	tClearOnNextClickScene( const tClearOnNextClickScene& other );	// 0x0060b30e
	// 0x0060a80b: 0x004d3306 on the string's characters.
	virtual bool vfunction1();
	const std::string& fn_0060a827() const;	// HYPOTHESIS: returns this + 0x4

protected:
	std::string field_04;
};

// HYPOTHESIS: 0x14, the end of the last member; no allocation confirms it.
typedef char tPanelMgr__tClearOnNextClickScene_size_is_0x14[ sizeof( tPanelMgr::tClearOnNextClickScene ) == 0x14 ? 1 : -1 ];

#endif	// tPanelMgr__tClearOnNextClickScene_h
