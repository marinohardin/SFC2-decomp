#include "unsorted/tWeaponMgr__tWeaponCreator.h"

tWeaponMgr::tWeaponCreator* tWeaponMgr::tWeaponCreator::s_0092f27c;

// FUNCTION: STARFLEETOP 0x004ebc4b
tWeaponMgr::tWeaponCreator::tWeaponCreator()
{
	field_04 = s_0092f27c;
	s_0092f27c = this;
}

// FUNCTION: STARFLEETOP 0x004ebc62
// FUNCTION: STARFLEETOP 0x004ebc7e
tWeaponMgr::tWeaponCreator::~tWeaponCreator()
{
	tWeaponCreator* prev = 0;
	tWeaponCreator* p = s_0092f27c;
	while (p)
	{
		if (p == this)
		{
			if (prev)
				prev->field_04 = field_04;
			else
				s_0092f27c = field_04;
			return;
		}
		prev = p;
		p = p->field_04;
	}
}
