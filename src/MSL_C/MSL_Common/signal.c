// From zeldaret/tp (libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/signal.c,
// CC0), with pikmin2-style headers and the GameCube signal count.
#include "signal.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/critical_regions.h"

#define SIGNAL_NUM 6

typedef sig_func __signal_func_ptr;

__signal_func_ptr signal_funcs[SIGNAL_NUM];

int raise(int sig)
{
	__signal_func_ptr signal_func;

	if (sig < 1 || sig > SIGNAL_NUM) {
		return -1;
	}

	__begin_critical_region(stderr_access);
	signal_func = signal_funcs[sig - 1];

	if (signal_func != ((__signal_func_ptr)1)) {
		signal_funcs[sig - 1] = ((__signal_func_ptr)0);
	}

	__end_critical_region(stderr_access);

	if (signal_func == ((__signal_func_ptr)1) || (signal_func == ((__signal_func_ptr)0) && sig == 1)) {
		return 0;
	}

	if (signal_func == ((__signal_func_ptr)0)) {
		exit(0);
	}

	(*signal_func)(sig);
	return 0;
}
