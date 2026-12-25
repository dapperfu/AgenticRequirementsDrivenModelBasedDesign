#include "dk_rt.h"
#include "DevkitBench.h"
#if DK_RT_TICK_HZ != 1000U
#error "ert_main.c was generated for a 1000 Hz runtime tick (DK_RT_TICK_HZ)"
#endif

/* Model rates, fastest first: the step function and its period in runtime ticks. */
static const dk_rt_rate_t dk_rates[6] = {
  { DevkitBench_step0, 1U },

  { DevkitBench_step1, 5U },

  { DevkitBench_step2, 10U },

  { DevkitBench_step3, 20U },

  { DevkitBench_step4, 100U },

  { DevkitBench_step5, 1000U }
};

int main(void)
{
  dk_rt_board_init();
  DevkitBench_initialize();
  dk_rt_run(dk_rates, 6U);             /* does not return */
  return 0;
}
