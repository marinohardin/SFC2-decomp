// HYPOTHESIS: 0x00739f20 takes and returns a double (an exponential, from its use here).
double fn_00739f20(double x);

// HYPOTHESIS: parameter names and meaning; the shape is a logistic curve of x / scale.
// FUNCTION: STARFLEETOP 0x0059e7f6
double __stdcall fn_0059e7f6(double x, double scale)
{
    return 1.0 / (fn_00739f20(-(x / scale)) + 1.0);
}
