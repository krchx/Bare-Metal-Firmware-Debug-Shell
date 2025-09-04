/* src/startup.s */
 .section .vectors
 .global reset_handler

 /* Simple reset handler: set up a stack then jump to main */
reset_handler:
  /* Top of 128MB RAM (origin 0x0 length 0x08000000) */
  ldr r0, =0x08000000
  mov sp, r0
  bl main /* Branch with link to main (allows potential returns) */
  
  /* Use ARM semihosting to exit QEMU cleanly */
  mov r0, #0x18  /* SYS_EXIT */
  mov r1, #0     /* Exit code 0 */
  swi 0x123456   /* Semihosting SWI */
