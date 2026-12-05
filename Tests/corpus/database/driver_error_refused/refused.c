/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: refused.c
* Description: Source of the database case driver_error_refused, whose command
*              the compiler driver rejects.
********************************************************************************
*/

//@refused unsupported option '-mcpu=' for target 'x86_64-pc-windows-msvc'

/* This unit's command asks a Cortex-M CPU of an x86-64 target, and the driver rejects
   the option. Clang's tooling would parse the unit anyway, the option dropped, and the
   octal constant below would then be reported under Rule 7.1. That nothing is reported
   here is what shows the unit was refused rather than read. */
static int mode_bits(void)
{
    return 0644;
}
