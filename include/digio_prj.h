#ifndef PinMode_PRJ_H_INCLUDED
#define PinMode_PRJ_H_INCLUDED

#include "hwdefs.h"

//Since there are various HW variants we first declare all possible pins...

#define DIG_IO_LIST \
    DIG_IO_ENTRY(cruise_in,,,)     \
    DIG_IO_ENTRY(start_in,,,)      \
    DIG_IO_ENTRY(brake_in,,,)      \
    DIG_IO_ENTRY(mprot_in,,,)      \
    DIG_IO_ENTRY(fwd_in,,,)        \
    DIG_IO_ENTRY(rev_in,,,)        \
    DIG_IO_ENTRY(emcystop_in,,,)   \
    DIG_IO_ENTRY(bk_in,,,)         \
    DIG_IO_ENTRY(bms_in,,,)        \
    DIG_IO_ENTRY(ocur_in,,,)       \
    DIG_IO_ENTRY(desat_in,,,)      \
    DIG_IO_ENTRY(dcsw_out,,,)      \
    DIG_IO_ENTRY(fan_out,,,)       \
    DIG_IO_ENTRY(vtg_out,,,)       \
    DIG_IO_ENTRY(prec_out,,,)      \
    DIG_IO_ENTRY(led_out,,,)       \
    DIG_IO_ENTRY(err_out,,,)       \
    DIG_IO_ENTRY(temp0_out,,,)     \
    DIG_IO_ENTRY(speed_out,,,)     \
    DIG_IO_ENTRY(brk_out,,,)       \
    DIG_IO_ENTRY(cs1_hi,,,)        \
    DIG_IO_ENTRY(cs2_hi,,,)        \
    DIG_IO_ENTRY(cs3_hi,,,)        \
    DIG_IO_ENTRY(cs1_lo,,,)        \
    DIG_IO_ENTRY(cs2_lo,,,)        \
    DIG_IO_ENTRY(cs3_lo,,,)        \
    DIG_IO_ENTRY(v5_ctrl,,,)       \
    DIG_IO_ENTRY(intb_in,,,)       \
    DIG_IO_ENTRY(inta_in,,,)       \
    DIG_IO_ENTRY(gate_cs_hi,,,)    \
    DIG_IO_ENTRY(gate_sd_hi,,,)    \
    DIG_IO_ENTRY(gate_ps_en,,,)    \
    DIG_IO_ENTRY(lin_wake,,,)      \
    DIG_IO_ENTRY(lin_nslp,,,)      \
    DIG_IO_ENTRY(t15_ign,,,)      \
    DIG_IO_ENTRY(hv_disch_en,,,)      \
    DIG_IO_ENTRY(main_psu_en,,,)      \
    DIG_IO_ENTRY(gate_psu_stat,,,)    \

//...Then we assign the physical GPIOs per variant

#define DIG_IO_LIST_STD \
    DIG_IO_ENTRY(cruise_in,   GPIOB, GPIO5,  PinMode::INPUT_FLT)   \
    DIG_IO_ENTRY(start_in,    GPIOB, GPIO6,  PinMode::INPUT_FLT)   \
    DIG_IO_ENTRY(brake_in,    GPIOA, GPIO2,  PinMode::INPUT_FLT)   \
    DIG_IO_ENTRY(mprot_in,    GPIOA, GPIO3,  PinMode::INPUT_PU)    \
    DIG_IO_ENTRY(fwd_in,      GPIOA, GPIO4,  PinMode::INPUT_FLT)   \
    DIG_IO_ENTRY(rev_in,      GPIOC, GPIO6,  PinMode::INPUT_FLT)   \
    DIG_IO_ENTRY(emcystop_in, GPIOC, GPIO7,  PinMode::INPUT_FLT)   \
    DIG_IO_ENTRY(bk_in,       GPIOB, GPIO12, PinMode::INPUT_FLT)   \
    DIG_IO_ENTRY(bms_in,      GPIOC, GPIO8,  PinMode::INPUT_PD)    \
    DIG_IO_ENTRY(ocur_in,     GPIOA, GPIO1,  PinMode::INPUT_FLT)   \
    DIG_IO_ENTRY(desat_in,    GPIOC, GPIO9,  PinMode::INPUT_FLT)   \
    DIG_IO_ENTRY(t15_ign,     GPIOC, GPIO14, PinMode::INPUT_PU) /* non-existant */ \
    DIG_IO_ENTRY(dcsw_out,    GPIOC, GPIO13, PinMode::OUTPUT)      \
    DIG_IO_ENTRY(fan_out,     GPIOA, GPIO0,  PinMode::OUTPUT)  /* map to unused pin by default */    \
    DIG_IO_ENTRY(vtg_out,     GPIOC, GPIO11, PinMode::OUTPUT)      \
    DIG_IO_ENTRY(prec_out,    GPIOB, GPIO1,  PinMode::OUTPUT)      \
    DIG_IO_ENTRY(led_out,     GPIOC, GPIO12, PinMode::OUTPUT)      \
    DIG_IO_ENTRY(err_out,     GPIOC, GPIO10, PinMode::OUTPUT)      \
    DIG_IO_ENTRY(temp0_out,   GPIOC, GPIO10, PinMode::OUTPUT)      \
    DIG_IO_ENTRY(speed_out,   GPIOB, GPIO9,  PinMode::OUTPUT)      \
    DIG_IO_ENTRY(brk_out,     GPIOC, GPIO5,  PinMode::OUTPUT)      \
    DIG_IO_ENTRY(hv_disch_en, GPIOC, GPIO15, PinMode::OUTPUT) /* non-existant */    \
    DIG_IO_ENTRY(main_psu_en, GPIOC, GPIO15, PinMode::OUTPUT) /* non-existant */    \
    DIG_IO_ENTRY(gate_psu_stat, GPIOC, GPIO15, PinMode::INPUT_PD) /* non-existant */ \

#define DIG_IO_LIST_MG \
    DIG_IO_ENTRY(cruise_in,   GPIOB, GPIO2,  PinMode::INPUT_PD)     /* non-existant */  \
    DIG_IO_ENTRY(start_in,    GPIOD, GPIO7,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(brake_in,    GPIOE, GPIO4,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(mprot_in,    GPIOE, GPIO5,  PinMode::INPUT_PU)     /* non-existant */  \
    DIG_IO_ENTRY(fwd_in,      GPIOA, GPIO4,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(rev_in,      GPIOA, GPIO3,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(emcystop_in, GPIOC, GPIO7,  PinMode::INPUT_FLT)    /* non-existant */  \
    DIG_IO_ENTRY(bk_in,       GPIOB, GPIO12, PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(bms_in,      GPIOC, GPIO8,  PinMode::INPUT_PD)     /* non-existant */  \
    DIG_IO_ENTRY(ocur_in,     GPIOE, GPIO3,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(desat_in,    GPIOC, GPIO9,  PinMode::INPUT_FLT)    /* non-existant */  \
    DIG_IO_ENTRY(t15_ign,     GPIOC, GPIO15, PinMode::INPUT_FLT)    /* non-existant */  \
    DIG_IO_ENTRY(dcsw_out,    GPIOC, GPIO10, PinMode::OUTPUT)       /* non-existant */  \
    DIG_IO_ENTRY(fan_out,     GPIOC, GPIO15, PinMode::OUTPUT)       /* non-existant */  \
    DIG_IO_ENTRY(vtg_out,     GPIOC, GPIO14, PinMode::OUTPUT)       /* non-existant */  \
    DIG_IO_ENTRY(prec_out,    GPIOD, GPIO15, PinMode::OUTPUT)       /* non-existant */  \
    DIG_IO_ENTRY(led_out,     GPIOC, GPIO12, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(err_out,     GPIOD, GPIO14, PinMode::OUTPUT)       /* non-existant */  \
    DIG_IO_ENTRY(temp0_out,   GPIOD, GPIO13, PinMode::OUTPUT)       /* non-existant */  \
    DIG_IO_ENTRY(speed_out,   GPIOD, GPIO12, PinMode::OUTPUT)       /* non-existant */  \
    DIG_IO_ENTRY(brk_out,     GPIOD, GPIO11, PinMode::OUTPUT)       /* non-existant */  \
    DIG_IO_ENTRY(cs1_hi,      GPIOE, GPIO10, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(cs2_hi,      GPIOE, GPIO11, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(cs3_hi,      GPIOE, GPIO12, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(cs1_lo,      GPIOE, GPIO13, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(cs2_lo,      GPIOE, GPIO14, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(cs3_lo,      GPIOE, GPIO15, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(v5_ctrl,     GPIOD, GPIO6,  PinMode::OUTPUT)       \
    DIG_IO_ENTRY(intb_in,     GPIOE, GPIO8,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(inta_in,     GPIOE, GPIO9,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(hv_disch_en, GPIOC, GPIO15, PinMode::OUTPUT)       /* non-existant */  \
    DIG_IO_ENTRY(main_psu_en, GPIOC, GPIO15, PinMode::OUTPUT)       /* non-existant */  \
    DIG_IO_ENTRY(gate_psu_stat, GPIOC, GPIO15, PinMode::INPUT_PD)   /* non-existant */  \

#define DIG_IO_LIST_TESLAM3 \
    DIG_IO_ENTRY(cruise_in,   GPIOB, GPIO2,  PinMode::INPUT_PD)     /* non-existant */ \
    DIG_IO_ENTRY(start_in,    GPIOD, GPIO7,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(brake_in,    GPIOE, GPIO4,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(mprot_in,    GPIOE, GPIO5,  PinMode::INPUT_PU)     /* non-existant */ \
    DIG_IO_ENTRY(fwd_in,      GPIOA, GPIO4,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(rev_in,      GPIOA, GPIO3,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(emcystop_in, GPIOC, GPIO7,  PinMode::INPUT_FLT)    /* non-existant */ \
    DIG_IO_ENTRY(bk_in,       GPIOB, GPIO12, PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(bms_in,      GPIOC, GPIO8,  PinMode::INPUT_PD)     /* non-existant */ \
    DIG_IO_ENTRY(ocur_in,     GPIOE, GPIO3,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(desat_in,    GPIOC, GPIO9,  PinMode::INPUT_FLT)    /* non-existant */ \
    DIG_IO_ENTRY(t15_ign,     GPIOA, GPIO2,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(dcsw_out,    GPIOC, GPIO13, PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(fan_out,     GPIOD, GPIO0,  PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(vtg_out,     GPIOD, GPIO1,  PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(prec_out,    GPIOD, GPIO15, PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(led_out,     GPIOC, GPIO12, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(err_out,     GPIOD, GPIO14, PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(temp0_out,   GPIOD, GPIO13, PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(speed_out,   GPIOD, GPIO12, PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(brk_out,     GPIOD, GPIO11, PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(gate_cs_hi,  GPIOE, GPIO10, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(gate_sd_hi,  GPIOE, GPIO11, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(hv_disch_en, GPIOE, GPIO12, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(gate_ps_en,  GPIOE, GPIO13, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(lin_nslp,    GPIOC, GPIO15, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(lin_wake,    GPIOC, GPIO14, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(main_psu_en, GPIOA, GPIO15, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(gate_psu_stat, GPIOE, GPIO2,  PinMode::INPUT_FLT)  /* UVLO_IN on Tesla M3 */ \

/* Jaguar I-Pace Front Drive Unit logic board rev 2 (FDU_V2).
 * Start and cruise sit on PB6/PB5, which is why this board must never run
 * the Tesla SPI gate-driver setup. PC10 is LINK DISCH, not LIN TX or err_out.
 * PE3 is not connected, so ocur_in is mapped to an unused pulled-down pin.
 */
#define DIG_IO_LIST_IPACE \
    DIG_IO_ENTRY(cruise_in,   GPIOB, GPIO5,  PinMode::INPUT_FLT)    /* CRUISE_IN */ \
    DIG_IO_ENTRY(start_in,    GPIOB, GPIO6,  PinMode::INPUT_FLT)    /* START_IN */ \
    DIG_IO_ENTRY(brake_in,    GPIOE, GPIO4,  PinMode::INPUT_FLT)    /* BRAKE_IN */ \
    DIG_IO_ENTRY(mprot_in,    GPIOE, GPIO5,  PinMode::INPUT_PU)     /* not fitted, keep high */ \
    DIG_IO_ENTRY(fwd_in,      GPIOA, GPIO4,  PinMode::INPUT_FLT)    /* FWD_IN */ \
    DIG_IO_ENTRY(rev_in,      GPIOA, GPIO3,  PinMode::INPUT_FLT)    /* REV_IN */ \
    DIG_IO_ENTRY(emcystop_in, GPIOC, GPIO7,  PinMode::INPUT_FLT)    /* DESAT_IN / ESTOP, pulled high */ \
    DIG_IO_ENTRY(bk_in,       GPIOB, GPIO12, PinMode::INPUT_FLT)    /* BKIN from the fault NAND */ \
    DIG_IO_ENTRY(bms_in,      GPIOC, GPIO8,  PinMode::INPUT_PD)     /* BMS_IN tied low by R62 */ \
    DIG_IO_ENTRY(ocur_in,     GPIOC, GPIO15, PinMode::INPUT_PD)     /* PE3 is floating, do not use it */ \
    DIG_IO_ENTRY(desat_in,    GPIOC, GPIO9,  PinMode::INPUT_FLT)    /* DESAT_IN pulled high by R61 */ \
    DIG_IO_ENTRY(t15_ign,     GPIOA, GPIO2,  PinMode::INPUT_FLT)    /* T15_OUT ignition sense */ \
    DIG_IO_ENTRY(dcsw_out,    GPIOC, GPIO11, PinMode::OUTPUT)       /* PC11 is not connected */ \
    DIG_IO_ENTRY(fan_out,     GPIOC, GPIO11, PinMode::OUTPUT)       /* PA0 is coolant temperature */ \
    DIG_IO_ENTRY(vtg_out,     GPIOC, GPIO11, PinMode::OUTPUT)       /* unused on FDU_V2 */ \
    DIG_IO_ENTRY(prec_out,    GPIOC, GPIO11, PinMode::OUTPUT)       /* unused on FDU_V2 */ \
    DIG_IO_ENTRY(led_out,     GPIOC, GPIO12, PinMode::OUTPUT)       /* ACT LED, active low */ \
    DIG_IO_ENTRY(err_out,     GPIOC, GPIO11, PinMode::OUTPUT)       /* PC10 is LINK DISCH, not error */ \
    DIG_IO_ENTRY(temp0_out,   GPIOC, GPIO11, PinMode::OUTPUT)       /* unused on FDU_V2 */ \
    DIG_IO_ENTRY(speed_out,   GPIOC, GPIO11, PinMode::OUTPUT)       /* unused on FDU_V2 */ \
    DIG_IO_ENTRY(brk_out,     GPIOC, GPIO11, PinMode::OUTPUT)       /* PC5 is the board-detect pin */ \
    DIG_IO_ENTRY(hv_disch_en, GPIOC, GPIO10, PinMode::OUTPUT)       /* LINK DISCH, active low at the pin */ \
    DIG_IO_ENTRY(main_psu_en, GPIOA, GPIO15, PinMode::OUTPUT)       /* MAIN_PSU_EN power hold */ \
    DIG_IO_ENTRY(gate_psu_stat, GPIOE, GPIO2, PinMode::INPUT_FLT)   /* GATE PSU STAT IN, 3V = OK */ \

#define DIG_IO_BLUEPILL \
    DIG_IO_ENTRY(brake_in,    GPIOB, GPIO9,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(rev_in,      GPIOB, GPIO8,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(fwd_in,      GPIOB, GPIO7,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(start_in,    GPIOB, GPIO6,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(cruise_in,   GPIOB, GPIO5,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(mprot_in,    GPIOB, GPIO1,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(emcystop_in, GPIOB, GPIO1,  PinMode::INPUT_FLT)    \
    DIG_IO_ENTRY(bk_in,       GPIOB, GPIO12, PinMode::INPUT_PU)     \
    DIG_IO_ENTRY(bms_in,      GPIOD, GPIO15, PinMode::INPUT_FLT)    /* non-existant */ \
    DIG_IO_ENTRY(ocur_in,     GPIOD, GPIO15, PinMode::INPUT_FLT)    /* non-existant */ \
    DIG_IO_ENTRY(desat_in,    GPIOD, GPIO15, PinMode::INPUT_FLT)    /* non-existant */ \
    DIG_IO_ENTRY(t15_ign,     GPIOD, GPIO13, PinMode::INPUT_PU)     /* non-existant */ \
    DIG_IO_ENTRY(dcsw_out,    GPIOC, GPIO15, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(fan_out,     GPIOA, GPIO0,  PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(vtg_out,     GPIOD, GPIO14, PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(prec_out,    GPIOB, GPIO4,  PinMode::OUTPUT)       \
    DIG_IO_ENTRY(led_out,     GPIOC, GPIO13, PinMode::OUTPUT)       \
    DIG_IO_ENTRY(err_out,     GPIOD, GPIO14, PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(temp0_out,   GPIOD, GPIO14, PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(speed_out,   GPIOD, GPIO14, PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(brk_out,     GPIOD, GPIO14, PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(hv_disch_en, GPIOD, GPIO14, PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(main_psu_en, GPIOD, GPIO14, PinMode::OUTPUT)       /* non-existant */ \
    DIG_IO_ENTRY(gate_psu_stat, GPIOD, GPIO14, PinMode::INPUT_PD)   /* non-existant */ \

/*    DIG_IO_ENTRY(test1_out,   GPIOB, GPIO3,  PinMode::OUTPUT)     \
    DIG_IO_ENTRY(test2_out,   GPIOA, GPIO13, PinMode::OUTPUT)     \
    DIG_IO_ENTRY(test3_out,   GPIOA, GPIO14, PinMode::OUTPUT)     \
    DIG_IO_ENTRY(test4_out,   GPIOA, GPIO15, PinMode::OUTPUT)     \*/

#define temp1_out bms_in  //is configured to output dynamically on Tesla hardware
#define spi_cs_out vtg_out

#endif // PinMode_PRJ_H_INCLUDED
