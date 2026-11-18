/* { dg-do compile } */
/* { dg-options "-O2 -march=rv32gc -mabi=ilp32 -mbig-endian -fno-pie -no-pie" } */
/* { dg-skip-if "" { *-*-* } { "-flto" } } */

extern void f (int, int, int, int, int, int, int, unsigned long long);

void
call_split_constant (void)
{

  f (0, 0, 0, 0, 0, 0, 0, 1ULL);
}

/* Only a7 is available.  It holds the low word of 1ULL, while the
   high word goes at the start of the outgoing stack arguments.  */
/* { dg-final { scan-assembler {\mli[ \t]+a7,1\M} } } */
/* { dg-final { scan-assembler {\msw[ \t]+zero,0\(sp\)} } } */
