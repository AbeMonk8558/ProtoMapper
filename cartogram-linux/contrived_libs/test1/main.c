typedef struct {
    double x;
    double y;
} TESTPOINT;

__declspec(dllexport) int test_func_add(int a, int b)
{
    return a + b;
}

__declspec(dllexport) unsigned long test_func_ptr(void* ptr_to_anything)
{

    return (unsigned long)ptr_to_anything;
}

__declspec(dllexport) int test_func_access_ptr(TESTPOINT* ptr)
{
    int i = (int)ptr->x;
    return i;
}