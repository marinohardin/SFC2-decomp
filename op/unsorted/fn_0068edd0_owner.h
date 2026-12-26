//	fn_0068edd0_owner.h: a link of a parsed page, shared by the units of 0x0068edd0 and 0x0068b200.

#if !defined( fn_0068edd0_owner_h )
#define fn_0068edd0_owner_h

class tString;

// HYPOTHESIS: a link of a parsed page. 0x0068b200 copies one string from its start (the target)
// and one from +0x28 (the browser it opens in), the pair fn_0068d830_Item::fn_0068e3f0 takes.
class fn_0068edd0_owner
{
public:
	int * fn_0068edd0();
	tString * fn_006a9ea0();	// returns this (the exe has one body for all such functions)

	char	pad00[0x28];
	int	m_28;
};

#endif // fn_0068edd0_owner_h
