// GCC double comparison wrappers
int dpcmp(double left, double right);




















































































int _dpflt(double left, double right)
{
	return dpcmp(left, right) < 0;
}








int _dpfgt(double left, double right)
{
	return dpcmp(left, right) > 0;
}
