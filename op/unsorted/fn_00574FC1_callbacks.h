#ifndef fn_00574FC1_callbacks_h
#define fn_00574FC1_callbacks_h

// Callback receivers shared with tDataBaseHandler. Preserve the existing symbol bindings.
class fn_00574fdf_object;

class fn_00574fdf_owner
{
public:
	void fn_00574fdf(fn_00574fdf_object** out);

	char	pad00[0xd0];
	void	*m_d0;
};

#endif
