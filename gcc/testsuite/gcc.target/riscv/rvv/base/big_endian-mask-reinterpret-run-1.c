/* { dg-do run { target riscv_v } } */
/* { dg-additional-options "-std=gnu99 -O2 -mrvv-vector-bits=scalable" } */

#include <riscv_vector.h>

int
main (void)
{
  size_t vl = __riscv_vsetvlmax_e8m1 ();
  vuint8m1_t bytes = __riscv_vmv_v_x_u8m1 (0x03, vl);
  bytes = __riscv_vslide1up_vx_u8m1 (bytes, 0x96, vl);

  vbool8_t mask = __riscv_vreinterpret_v_u8m1_b8 (bytes);
  unsigned char out[2];
  __riscv_vsm_v_b8 (out, mask, 16);

  if (out[0] != 0x96 || out[1] != 0x03)
    __builtin_abort ();
  return 0;
}
