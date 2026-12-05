/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: arm_default.c
* Description: Source of the database case target_from_compiler_name, compiled
*              by arm-none-eabi-gcc named by its full path, with no option that
*              names a target.
********************************************************************************
*/

/* Nothing on this unit's command line names a target: the compiler's name alone does,
   spelled as a CMake toolchain file writes it, the whole Windows path to the .exe. So no
   driver error would stop a parse for the host here -- it simply reads the wrong machine,
   and the #error is what says so. Parsed for arm-none-eabi, both macros are defined. */
#if !defined(__arm__) || !defined(__ARM_EABI__)
#error "not parsed for the arm-none-eabi target its compiler's name states"
#endif

extern void board_init(void);   //@ R088

void reset_handler(void)        //@ R042
{
    board_init();
}
