/* { dg-do run { target riscv_v } } */
/* { dg-additional-options "-std=gnu99 -O2 -mrvv-vector-bits=scalable" } */

#include <riscv_vector.h>

typedef uint16_t v8hi __attribute__ ((vector_size (16)));
typedef uint8_t v16qi __attribute__ ((vector_size (16)));

/* The C cast preserves the byte order in memory.  The RVV intrinsic
   preserves the bits in the registers.  */
__attribute__ ((noipa)) uint8_t
cast_byte (const v8hi *p)
{
  return ((v16qi) (*p + 1))[0];
}

__attribute__ ((noipa)) uint8_t
intrinsic_byte (const uint16_t *p)
{
  vuint16m1_t x = __riscv_vle16_v_u16m1 (p, 8);
  x = __riscv_vadd_vx_u16m1 (x, 1, 8);
  vuint8m1_t y = __riscv_vreinterpret_v_u16m1_u8m1 (x);
  return __riscv_vmv_x_s_u8m1_u8 (y);
}

int
main (void)
{
  v8hi v = { 0x1233, 1, 2, 3, 4, 5, 6, 7 };
  uint16_t in[8] = { 0x1233, 1, 2, 3, 4, 5, 6, 7 };
  uint16_t first = 0x1234;
  uint8_t byte;

  __builtin_memcpy (&byte, &first, 1);
  if (cast_byte (&v) != byte || intrinsic_byte (in) != 0x34)
    __builtin_abort ();
  return 0;
}
