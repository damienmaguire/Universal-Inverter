#ifndef ANAIN_PRJ_H_INCLUDED
#define ANAIN_PRJ_H_INCLUDED

#include "hwdefs.h"

#define ADC_COUNT 2

#if CONTROL == CTRL_SINE
#define NUM_SAMPLES 3
#define SAMPLE_TIME ADC_SMPR_SMP_7DOT5CYC
#elif CONTROL == CTRL_FOC
#define NUM_SAMPLES 3
#define SAMPLE_TIME ADC_SMPR_SMP_1DOT5CYC
#endif // CONTROL

#define ANA_IN_LIST \
   ANA_IN_ENTRY(throttle1, GPIOC, 1) \
   ANA_IN_ENTRY(throttle2, GPIOC, 0) \
   ANA_IN_ENTRY(udc,       GPIOC, 3) \
   ANA_IN_ENTRY(tmpm,      GPIOC, 2) \
   ANA_IN_ENTRY(tmphs,     GPIOC, 4) \
   ANA_IN_ENTRY(uaux,      GPIOA, 3) \
   ANA_IN_ENTRY(il1,       GPIOA, 5) \
   ANA_IN_ENTRY(il2,       GPIOB, 0) \
   ANA_IN_ENTRY(tmphs2,    GPIOA, 4) /* unconnected */ \
   ANA_IN_ENTRY(tmphs3,    GPIOC, 5) /* unconnected */ \


//Alternative list. Must contain exactly the same names and number of
//entries as ANA_IN_LIST but may contain different IO pins

#define ANA_IN_LIST_BLUEPILL \
   ANA_IN_ENTRY(throttle1, GPIOA, 0) \
   ANA_IN_ENTRY(throttle2, GPIOA, 1) \
   ANA_IN_ENTRY(udc,       GPIOA, 2) \
   ANA_IN_ENTRY(tmpm,      GPIOA, 3) \
   ANA_IN_ENTRY(tmphs,     GPIOA, 4) \
   ANA_IN_ENTRY(uaux,      GPIOB, 1) \
   ANA_IN_ENTRY(il1,       GPIOA, 5) \
   ANA_IN_ENTRY(il2,       GPIOB, 0) \
   ANA_IN_ENTRY(tmphs2,    GPIOC, 4) /* unconnected */ \
   ANA_IN_ENTRY(tmphs3,    GPIOC, 5) /* unconnected */ \

#define ANA_IN_LIST_TESLAM3 \
   ANA_IN_ENTRY(throttle1, GPIOC, 0) /* swapped throttle inputs */ \
   ANA_IN_ENTRY(throttle2, GPIOC, 1) \
   ANA_IN_ENTRY(udc,       GPIOC, 3) \
   ANA_IN_ENTRY(tmpm,      GPIOC, 2) \
   ANA_IN_ENTRY(tmphs,     GPIOC, 4) \
   ANA_IN_ENTRY(uaux,      GPIOA, 3) \
   ANA_IN_ENTRY(il1,       GPIOA, 5) \
   ANA_IN_ENTRY(il2,       GPIOB, 0) \
   ANA_IN_ENTRY(tmphs2,    GPIOA, 0) \
   ANA_IN_ENTRY(tmphs3,    GPIOA, 1) \

/* Jaguar I-Pace FDU_V2 analog map.
 * Throttle order is the standard Huebner order, not the swapped Tesla order.
 * PA0 is coolant temperature and PA1 is motor temperature 2. Those pins are
 * reused as tmphs2/tmphs3 so the analog list stays the same length, but
 * vehiclecontrol.cpp must not treat them as extra heatsink sensors.
 */
#define ANA_IN_LIST_IPACE \
   ANA_IN_ENTRY(throttle1, GPIOC, 1) /* THROTTLE 1 IN */ \
   ANA_IN_ENTRY(throttle2, GPIOC, 0) /* THROTTLE 2 IN */ \
   ANA_IN_ENTRY(udc,       GPIOC, 3) /* UDC_IN from the AMC1301 / MCP6291 amp */ \
   ANA_IN_ENTRY(tmpm,      GPIOC, 2) /* TMPM1_IN motor temperature 1 */ \
   ANA_IN_ENTRY(tmphs,     GPIOC, 4) /* TMPHS_IN isolated heatsink temperature */ \
   ANA_IN_ENTRY(uaux,      GPIOA, 3) /* PA3 is REV_IN on this board, same as Tesla */ \
   ANA_IN_ENTRY(il1,       GPIOA, 5) /* IL1_IN phase A current */ \
   ANA_IN_ENTRY(il2,       GPIOB, 0) /* IL2_IN phase B current */ \
   ANA_IN_ENTRY(tmphs2,    GPIOA, 0) /* TMPWTR_IN coolant temperature, not a heatsink */ \
   ANA_IN_ENTRY(tmphs3,    GPIOA, 1) /* TMPM2_IN motor temperature 2, not a heatsink */ \

#endif // ANAIN_PRJ_H_INCLUDED
