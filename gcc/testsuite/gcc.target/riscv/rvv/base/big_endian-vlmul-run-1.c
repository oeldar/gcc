/* { dg-do run { target riscv_v } } */
/* { dg-additional-options "-std=gnu99 -O2 -mrvv-vector-bits=scalable" } */

#include <riscv_vector.h>

/* The first argument occupies the result registers, so the extension
   and truncation have to move elements from a different group.  */
__attribute__ ((noipa)) static vuint16m8_t
extend (vuint16m8_t unused, vuint16m4_t src)
{
  return __riscv_vlmul_ext_v_u16m4_u16m8 (src);
}

__attribute__ ((noipa)) static vuint16m4_t
truncate (vuint16m8_t unused, vuint16m8_t src)
{
  return __riscv_vlmul_trunc_v_u16m8_u16m4 (src);
}

int
main (void)
{
  const uint16_t in[16] = {
    0x0102, 0x0304, 0x0506, 0x0708, 0x091a, 0x0b2c, 0x0d3e, 0x0f40,
    0x2152, 0x2364, 0x2576, 0x2788, 0x29ba, 0x2bcc, 0x2dde, 0x2fe0
  };
  uint16_t out[16];
  size_t vlmax = __riscv_vsetvlmax_e16m8 ();
  vuint16m8_t fill = __riscv_vmv_v_x_u16m8 (0xabcd, vlmax);

  vuint16m4_t narrow = __riscv_vle16_v_u16m4 (in, 16);
  vuint16m8_t wide = extend (fill, narrow);
  __riscv_vse16_v_u16m8 (out, wide, 16);
  for (int i = 0; i < 16; ++i)
    if (out[i] != in[i])
      return 1;

  wide = __riscv_vle16_v_u16m8_tu (fill, in, 16);
  narrow = truncate (fill, wide);
  __riscv_vse16_v_u16m4 (out, narrow, 16);
  for (int i = 0; i < 16; ++i)
    if (out[i] != in[i])
      return 2;

  return 0;
}
