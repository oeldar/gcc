/* { dg-do run { target riscv_v } } */
/* { dg-additional-options "-std=gnu99 -O2 -mrvv-vector-bits=scalable" } */

/* Initialize vectors with a repeating sequence of values that are not
   known at compile time.  This broadcasts the first element and merges
   each of the others under a mask that is built in an integer vector
   and then reinterpreted as a mask register.  On big-endian targets a
   lowpart subreg of that integer vector would select the wrong part of
   it, since the integer vector is larger than the mask.  */

#include <stdint.h>

typedef int32_t v32si __attribute__ ((vector_size (128)));
typedef int64_t v16di __attribute__ ((vector_size (128)));
typedef double v16df __attribute__ ((vector_size (128)));

__attribute__ ((noipa)) void
f_v32si (int32_t a, int32_t b, int32_t c, int32_t d, v32si *out)
{
  *out = (v32si) { a, b, c, d, a, b, c, d, a, b, c, d, a, b, c, d,
		   a, b, c, d, a, b, c, d, a, b, c, d, a, b, c, d };
}

__attribute__ ((noipa)) void
f_v16di (int64_t a, int64_t b, v16di *out)
{
  *out = (v16di) { a, b, a, b, a, b, a, b, a, b, a, b, a, b, a, b };
}

__attribute__ ((noipa)) void
f_v16df (double a, double b, v16df *out)
{
  *out = (v16df) { a, b, a, b, a, b, a, b, a, b, a, b, a, b, a, b };
}

int
main (void)
{
  int32_t w[4] = { 0x01020304, -2, 0x11112222, -0x7fffffff };
  v32si r32;
  f_v32si (w[0], w[1], w[2], w[3], &r32);
  for (int i = 0; i < 32; ++i)
    if (r32[i] != w[i % 4])
      __builtin_abort ();

  v16di r16;
  f_v16di (0x0102030405060708, -2, &r16);
  for (int i = 0; i < 16; ++i)
    if (r16[i] != (i % 2 ? -2 : 0x0102030405060708))
      __builtin_abort ();

  v16df rd;
  f_v16df (1.5, -3.25, &rd);
  for (int i = 0; i < 16; ++i)
    if (rd[i] != (i % 2 ? -3.25 : 1.5))
      __builtin_abort ();

  return 0;
}
