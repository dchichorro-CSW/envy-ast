/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_translation_limits.c
* Description: Compliant case for MISRA C:2025 Rule 1.1 (R047).
********************************************************************************
*/

/* R047 (1.1) compliant: every construct sits inside what a conforming implementation
   guarantees. Each one is deliberately just under its limit, so that an off-by-one in the
   comparison would show up here rather than in silence.

   THIS FILE IS GENERATED, for the same reason as its non-compliant twin. */

#include <stdint.h>

/* An object of 65535 bytes. */
static uint8_t s_buffer[65535];

static uint8_t first_byte(void);
static uint8_t first_byte(void)
{
    return s_buffer[0];
}

/* A string literal of 4095 characters after concatenation. */
static const char* banner(void);
static const char* banner(void)
{
    static const char s_text[] =
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
    "xxxxxxxxxxxxxxx";

    return &s_text[0];
}

/* A definition with 127 parameters. */
static void wide(
    int32_t p0, int32_t p1, int32_t p2, int32_t p3, int32_t p4, int32_t p5,
    int32_t p6, int32_t p7, int32_t p8, int32_t p9, int32_t p10, int32_t p11,
    int32_t p12, int32_t p13, int32_t p14, int32_t p15, int32_t p16, int32_t p17,
    int32_t p18, int32_t p19, int32_t p20, int32_t p21, int32_t p22, int32_t p23,
    int32_t p24, int32_t p25, int32_t p26, int32_t p27, int32_t p28, int32_t p29,
    int32_t p30, int32_t p31, int32_t p32, int32_t p33, int32_t p34, int32_t p35,
    int32_t p36, int32_t p37, int32_t p38, int32_t p39, int32_t p40, int32_t p41,
    int32_t p42, int32_t p43, int32_t p44, int32_t p45, int32_t p46, int32_t p47,
    int32_t p48, int32_t p49, int32_t p50, int32_t p51, int32_t p52, int32_t p53,
    int32_t p54, int32_t p55, int32_t p56, int32_t p57, int32_t p58, int32_t p59,
    int32_t p60, int32_t p61, int32_t p62, int32_t p63, int32_t p64, int32_t p65,
    int32_t p66, int32_t p67, int32_t p68, int32_t p69, int32_t p70, int32_t p71,
    int32_t p72, int32_t p73, int32_t p74, int32_t p75, int32_t p76, int32_t p77,
    int32_t p78, int32_t p79, int32_t p80, int32_t p81, int32_t p82, int32_t p83,
    int32_t p84, int32_t p85, int32_t p86, int32_t p87, int32_t p88, int32_t p89,
    int32_t p90, int32_t p91, int32_t p92, int32_t p93, int32_t p94, int32_t p95,
    int32_t p96, int32_t p97, int32_t p98, int32_t p99, int32_t p100, int32_t p101,
    int32_t p102, int32_t p103, int32_t p104, int32_t p105, int32_t p106, int32_t p107,
    int32_t p108, int32_t p109, int32_t p110, int32_t p111, int32_t p112, int32_t p113,
    int32_t p114, int32_t p115, int32_t p116, int32_t p117, int32_t p118, int32_t p119,
    int32_t p120, int32_t p121, int32_t p122, int32_t p123, int32_t p124, int32_t p125,
    int32_t p126);
static void wide(
    int32_t p0, int32_t p1, int32_t p2, int32_t p3, int32_t p4, int32_t p5,
    int32_t p6, int32_t p7, int32_t p8, int32_t p9, int32_t p10, int32_t p11,
    int32_t p12, int32_t p13, int32_t p14, int32_t p15, int32_t p16, int32_t p17,
    int32_t p18, int32_t p19, int32_t p20, int32_t p21, int32_t p22, int32_t p23,
    int32_t p24, int32_t p25, int32_t p26, int32_t p27, int32_t p28, int32_t p29,
    int32_t p30, int32_t p31, int32_t p32, int32_t p33, int32_t p34, int32_t p35,
    int32_t p36, int32_t p37, int32_t p38, int32_t p39, int32_t p40, int32_t p41,
    int32_t p42, int32_t p43, int32_t p44, int32_t p45, int32_t p46, int32_t p47,
    int32_t p48, int32_t p49, int32_t p50, int32_t p51, int32_t p52, int32_t p53,
    int32_t p54, int32_t p55, int32_t p56, int32_t p57, int32_t p58, int32_t p59,
    int32_t p60, int32_t p61, int32_t p62, int32_t p63, int32_t p64, int32_t p65,
    int32_t p66, int32_t p67, int32_t p68, int32_t p69, int32_t p70, int32_t p71,
    int32_t p72, int32_t p73, int32_t p74, int32_t p75, int32_t p76, int32_t p77,
    int32_t p78, int32_t p79, int32_t p80, int32_t p81, int32_t p82, int32_t p83,
    int32_t p84, int32_t p85, int32_t p86, int32_t p87, int32_t p88, int32_t p89,
    int32_t p90, int32_t p91, int32_t p92, int32_t p93, int32_t p94, int32_t p95,
    int32_t p96, int32_t p97, int32_t p98, int32_t p99, int32_t p100, int32_t p101,
    int32_t p102, int32_t p103, int32_t p104, int32_t p105, int32_t p106, int32_t p107,
    int32_t p108, int32_t p109, int32_t p110, int32_t p111, int32_t p112, int32_t p113,
    int32_t p114, int32_t p115, int32_t p116, int32_t p117, int32_t p118, int32_t p119,
    int32_t p120, int32_t p121, int32_t p122, int32_t p123, int32_t p124, int32_t p125,
    int32_t p126)
{
    (void)p0;
    (void)p1;
    (void)p2;
    (void)p3;
    (void)p4;
    (void)p5;
    (void)p6;
    (void)p7;
    (void)p8;
    (void)p9;
    (void)p10;
    (void)p11;
    (void)p12;
    (void)p13;
    (void)p14;
    (void)p15;
    (void)p16;
    (void)p17;
    (void)p18;
    (void)p19;
    (void)p20;
    (void)p21;
    (void)p22;
    (void)p23;
    (void)p24;
    (void)p25;
    (void)p26;
    (void)p27;
    (void)p28;
    (void)p29;
    (void)p30;
    (void)p31;
    (void)p32;
    (void)p33;
    (void)p34;
    (void)p35;
    (void)p36;
    (void)p37;
    (void)p38;
    (void)p39;
    (void)p40;
    (void)p41;
    (void)p42;
    (void)p43;
    (void)p44;
    (void)p45;
    (void)p46;
    (void)p47;
    (void)p48;
    (void)p49;
    (void)p50;
    (void)p51;
    (void)p52;
    (void)p53;
    (void)p54;
    (void)p55;
    (void)p56;
    (void)p57;
    (void)p58;
    (void)p59;
    (void)p60;
    (void)p61;
    (void)p62;
    (void)p63;
    (void)p64;
    (void)p65;
    (void)p66;
    (void)p67;
    (void)p68;
    (void)p69;
    (void)p70;
    (void)p71;
    (void)p72;
    (void)p73;
    (void)p74;
    (void)p75;
    (void)p76;
    (void)p77;
    (void)p78;
    (void)p79;
    (void)p80;
    (void)p81;
    (void)p82;
    (void)p83;
    (void)p84;
    (void)p85;
    (void)p86;
    (void)p87;
    (void)p88;
    (void)p89;
    (void)p90;
    (void)p91;
    (void)p92;
    (void)p93;
    (void)p94;
    (void)p95;
    (void)p96;
    (void)p97;
    (void)p98;
    (void)p99;
    (void)p100;
    (void)p101;
    (void)p102;
    (void)p103;
    (void)p104;
    (void)p105;
    (void)p106;
    (void)p107;
    (void)p108;
    (void)p109;
    (void)p110;
    (void)p111;
    (void)p112;
    (void)p113;
    (void)p114;
    (void)p115;
    (void)p116;
    (void)p117;
    (void)p118;
    (void)p119;
    (void)p120;
    (void)p121;
    (void)p122;
    (void)p123;
    (void)p124;
    (void)p125;
    (void)p126;
}
