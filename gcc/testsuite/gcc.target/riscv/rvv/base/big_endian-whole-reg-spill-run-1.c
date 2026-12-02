/* { dg-do run { target riscv_v } } */
/* { dg-additional-options "-std=gnu99 -O2 -mrvv-vector-bits=scalable" } */

#include <riscv_vector.h>

/* Does nothing, but the compiler must assume that it clobbers all
   call-clobbered registers, including the vector registers.  */
__attribute__ ((noipa)) static void
clobber_vregs (void)
{
  __asm__ __volatile__ ("" ::: "memory");
}

__attribute__ ((noipa)) static void
copy_across_call (uint16_t *out, const uint16_t *in)
{
  /* Keep a multi-register vector live across a call using the standard
     calling convention.  The spill and reload must preserve each
     16-bit element in big-endian mode.  */
  vuint16m4_t v = __riscv_vle16_v_u16m4 (in, 16);
  clobber_vregs ();
  __riscv_vse16_v_u16m4 (out, v, 16);
}

__attribute__ ((noipa)) static void
copy_tuple_across_call (uint16_t *out, const uint16_t *in)
{
  /* Likewise for a tuple.  */
  vuint16m2x2_t t = __riscv_vlseg2e16_v_u16m2x2 (in, 8);
  clobber_vregs ();
  __riscv_vsseg2e16_v_u16m2x2 (out, t, 8);
}

__attribute__ ((noipa)) static void
store_vector (vuint16m1_t *out, const uint16_t *in)
{
  /* A plain move to memory must store the elements in memory order.  */
  *out = __riscv_vle16_v_u16m1 (in,  8);
}

int
main (void)
{
  const uint16_t in[16] = {
    0x0102, 0x0304, 0x0506, 0x0708, 0x091a, 0x0b2c, 0x0d3e, 0x0f40,
    0x2152, 0x2364, 0x2576, 0x2788, 0x29ba, 0x2bcc, 0x2dde, 0x2fe0
  };
  uint16_t out[16];

  copy_across_call (out, in);
  for (int i = 0; i < 16; ++i)
    if (out[i] != in[i])
      __builtin_abort ();

  copy_tuple_across_call (out, in);
  for (int i = 0; i < 16; ++i)
    if (out[i] != in[i])
      __builtin_abort ();

  vuint16m1_t mem;
  store_vector (&mem, in);
  for (int i = 0; i < 8; ++i)
    if (((uint16_t *) &mem)[i] != in[i])
      __builtin_abort ();

  return 0;
}
