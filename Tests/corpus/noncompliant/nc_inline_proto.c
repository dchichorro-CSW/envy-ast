/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_inline_proto.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.10 (R032).
********************************************************************************
*/

/* R032 non-compliant: an inline function declared without static (the rule is
   checked on declarations too, not only definitions). */
inline int helper(int a, int b);   //@ R032 R088 R207 R207 R207
