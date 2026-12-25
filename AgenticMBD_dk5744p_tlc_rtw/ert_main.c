#include "dk_rt.h"
#include "AgenticMBD.h"
#if DK_RT_TICK_HZ != 1000U
#error "ert_main.c was generated for a 1000 Hz runtime tick (DK_RT_TICK_HZ)"
#endif

/* Model rates, fastest first: the step function and its period in runtime ticks. */
static const dk_rt_rate_t dk_rates[6] = {
  { AgenticMBD_step0, 1U },

  { AgenticMBD_step1, 5U },

  { AgenticMBD_step2, 10U },

  { AgenticMBD_step3, 20U },

  { AgenticMBD_step4, 100U },

  { AgenticMBD_step5, 1000U }
};

int main(void)
{
  dk_rt_board_init();
  AgenticMBD_initialize();
  dk_rt_run(dk_rates, 6U);             /* does not return */
  return 0;
}
