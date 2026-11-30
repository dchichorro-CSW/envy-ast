/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: anchored.c
* Description: Source file of the whole-program case c_usage_anchored.
********************************************************************************
*/

/* R058 / R084 / R085 compliant, and a permanent guard against a false positive the
   embedded reference projects exposed.

   Nothing in this program refers to either object below, and a plain reading of
   Rule 2.8 calls both unused. Both are wrong to report:

     - 'used' exists precisely to tell the compiler to keep a definition that nothing
       references. Reporting it contradicts a stated intention. Firmware pins its
       build-metadata block this way.
     - an object placed in a named section is there so a linker script, a boot ROM or
       the hardware can find it. A firmware interrupt vector table is commonly written
       like this, for the bootloader to fill in.

   Neither may produce a finding, and 8.7's "give it internal linkage" and 8.9's "move
   it into the function" are equally wrong advice for them. */

typedef void (*handler_t)(void);

extern const int build_stamp;   //@ R088 R207
__attribute__((used)) const int build_stamp = 42;    //@ R202 R207

extern handler_t vector_table[4];   //@ R088
handler_t vector_table[4] __attribute__((section(".isr_table")));   //@ R202

extern int anchored_use(void);   //@ R088 R207

int anchored_use(void)                      //@ R207
{
    return 0;
}
