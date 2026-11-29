/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_proto_variadic.c
* Description: Compliant case for MISRA C:2025 Rule 8.2 (R034).
********************************************************************************
*/

/* R034 compliant: a named fixed parameter before an ellipsis is prototype form;
   the ellipsis is not a parameter that needs a name. Declared only, so it uses no
   <stdarg.h> facilities and stays clear of Rule 17.1. */
static int log_line(const char *format, ...); //@ R207

static int wrap(const char *format);        //@ R207
static int wrap(const char *format)         //@ R207
{
    return log_line(format, 0);
}
