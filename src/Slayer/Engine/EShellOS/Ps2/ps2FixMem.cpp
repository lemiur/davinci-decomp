// Exercise the scalar and array allocation operators.









template <class T>
class FixMemTemplate
{
public:
	void FixMem();
};
// FixMemTemplate<unsigned char>::FixMem -- Exercise both scalar and array allocation paths.
template <class T> void FixMemTemplate<T>::FixMem()
{
	T *cat = new T;
	delete cat;
	T *dog = new T[3];
	delete[] dog;
}
#pragma optimization_level 0 // FixMem is unoptimized. The template uses the normal level.
void FixMem()
{
	FixMemTemplate<unsigned char> fixIt;
	fixIt.FixMem();


	unsigned char *cat = new unsigned char;
	delete cat;
	unsigned char *dog = new unsigned char[3];
	delete[] dog;
}

#pragma optimization_level 4
