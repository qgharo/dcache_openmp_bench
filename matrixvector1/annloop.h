/**
 * Macros for annotating a loop when performing EFR analysis. 
 */

/**
 * Wrapper to string-ify __LINE__
 *
 * Usage: _LINE(__LINE__)
 *
 * To produce the string "on_line_64" at line 64:
 *
 * 63:
 * 64: printf("%s", _LINE(__LINE__));
 * 65: 
 */
#define XLINE(LINE) #LINE
#define _LINE(L) XLINE(L)

/**
 * Add a loop bound to an instruction.
 *
 * Usage:
 *
 * for (int i=0; i<10; i++) {
 *     LOOP_BOUND(10); 
 * }
 *
 */
#define LOOP_BOUND(bound)			\
  asm volatile (					       \
	".global _line_" _LINE(__LINE__) "_bound_" #bound "\n" \
        "_line_" _LINE(__LINE__) "_bound_" #bound ":\n"	       \
  )


