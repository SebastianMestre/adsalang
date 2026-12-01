#include <assert.h>

extern "C" void register_test(char const* file, char const* test);

#define TEST(name) \
__attribute__((constructor)) static void ASDATEST_REGISTER##name() { \
	register_test(__FILE__, #name); \
} \
extern "C" void name()
