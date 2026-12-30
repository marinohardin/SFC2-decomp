//	fn_00607d61_class.h: the object 0x00607d61 returns, as tMessageDialog sees it; shared with the unit of 0x0060a617 and 0x0060a66b.

#if !defined( fn_00607d61_class_h )
#define fn_00607d61_class_h

class fn_00607d61_class
{
public:
	char dc_IsExitDialogOpen();
	int dc_GetCurrentPanelNumber();
	void dc_SelectPanel( int panelNumber );
};

#endif // fn_00607d61_class_h
