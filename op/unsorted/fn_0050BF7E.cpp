extern double g_00c7c150;

void fn_0050bfaa( void );

struct fn_0050bf7e_Self
{
	bool	m00;
	float	m04;
	float	m08;
};

// FUNCTION: STARFLEETOP 0x0050bf7e
void __fastcall fn_0050bf7e( fn_0050bf7e_Self *self, int unused, float v )
{
	if (v != 0.0f)
	{
		float t = g_00c7c150;
		float u = v;
		self->m04 = t;
		self->m08 = u;
		self->m00 = 1;
	}
	else
	{
		fn_0050bfaa();
	}
}

// FUNCTION: STARFLEETOP 0x0050bfae
bool __fastcall fn_0050bfae( fn_0050bf7e_Self *self )
{
	double g = g_00c7c150;
	double d = g - self->m04;
	if (d > self->m08)
	{
		self->m00 = 0;
		return true;
	}
	self->m00 = 1;
	return false;
}
