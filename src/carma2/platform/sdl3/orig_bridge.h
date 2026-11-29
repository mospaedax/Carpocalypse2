#ifndef ORIG_BRIDGE_H
#define ORIG_BRIDGE_H

/* See orig_bridge.c. In normal builds the swap macro expands to nothing. */
#if defined(C2_ORIG_BRIDGE) && defined(_WIN32) && defined(__i386__)
int C2OrigSwapped(const char* pName);
void C2OrigEnter(void);
void C2OrigLeave(void);

/* At the top of a ported function: run the original instead when listed in
 * orig_swap.txt. TYPE is the function pointer type with the original calling
 * convention; CALL is the argument list. */
#define C2_ORIG_SWAP_VOID(NAME, ADDR, TYPE, CALL)          \
    if (C2OrigSwapped(#NAME)) {                           \
        C2OrigEnter();                                    \
        ((TYPE)(ADDR))CALL;                               \
        C2OrigLeave();                                    \
        return;                                           \
    }
#define C2_ORIG_SWAP_RET(NAME, ADDR, TYPE, RTYPE, CALL)    \
    if (C2OrigSwapped(#NAME)) {                           \
        RTYPE c2_orig_result;                             \
        C2OrigEnter();                                    \
        c2_orig_result = ((TYPE)(ADDR))CALL;              \
        C2OrigLeave();                                    \
        return c2_orig_result;                            \
    }
#else
#define C2_ORIG_SWAP_VOID(NAME, ADDR, TYPE, CALL)
#define C2_ORIG_SWAP_RET(NAME, ADDR, TYPE, RTYPE, CALL)
#endif

#endif
