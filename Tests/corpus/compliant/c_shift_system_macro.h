/* A vendor header, made a system header the way a compiler's search path would make it.
   Its macros shift narrow constants, as CTL_CODE, FIONBIO and _IOW do. */
#ifndef C_SHIFT_SYSTEM_MACRO_H
#define C_SHIFT_SYSTEM_MACRO_H

#pragma clang system_header

#define VENDOR_FACILITY 7
#define VENDOR_CODE(x) (((x) & 0x0000FFFF) | (VENDOR_FACILITY << 16))
#define VENDOR_BIT(n) (1U << (n))
#define VENDOR_TAG(c) ((uint32_t)((c) << 8))

#endif
