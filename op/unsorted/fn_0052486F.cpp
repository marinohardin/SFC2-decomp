// HYPOTHESIS: the owning class is unknown; a constructor that clears a byte at offset 0.
struct fn_0052486f_Owner {
	char m00;
	fn_0052486f_Owner();
	bool fn_00524875();
	void fn_00524883();
};

// FUNCTION: STARFLEETOP 0x0052486f
fn_0052486f_Owner::fn_0052486f_Owner()
{
	m00 = 0;
}

// FUNCTION: STARFLEETOP 0x00524875
bool fn_0052486f_Owner::fn_00524875()
{
	if (m00 != 0) {
		m00 = 0;
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00524883
void fn_0052486f_Owner::fn_00524883()
{
	m00 = 1;
}
