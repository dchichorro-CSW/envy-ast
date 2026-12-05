/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: cortex_m4f.c
* Description: Source of the database case target_from_compiler_name, compiled
*              by arm-none-eabi-gcc for a Cortex-M4F.
********************************************************************************
*/

/* Parsed for the target its compiler's name states -- arm-none-eabi, here a Cortex-M4F
   in Thumb state with the hardware floating-point calling convention -- this unit reads
   cleanly. Only such a target defines all four macros; parsed for any other machine, the
   host among them, the unit stops at the #error, and the driver rejects its '-mcpu=',
   '-mfloat-abi=' and '-mfpu=' besides. */
#if !defined(__ARM_ARCH_7EM__) || !defined(__thumb__) || !defined(__ARM_FP) || \
    !defined(__ARM_PCS_VFP)
#error "not parsed for the Cortex-M4F its command states"
#endif

/* And what only an ARM target accepts: r0 is no register of x86, whose parser rejects
   the clobber list -- the kind of construct that stopped FreeRTOS's Cortex-M4F port
   when its unit was parsed for the host. */
static void interrupts_off(void)
{
    __asm volatile ("cpsid i" : : : "r0", "memory");
}

void board_init(void)           //@ R042
{
    interrupts_off();
}
