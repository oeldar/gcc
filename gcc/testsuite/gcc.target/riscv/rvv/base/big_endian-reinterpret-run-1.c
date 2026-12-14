/* { dg-do run { target riscv_v } } */
/* { dg-additional-options "-std=gnu99 -O2 -mrvv-vector-bits=scalable" } */

/* A cast between vectors with different element sizes, or between a vector
   and a scalar, reinterprets the bytes of the value as they are laid out in
   memory.  On big-endian targets that is not the layout of an RVV register,
   where the least significant byte of an element comes first.  Compute the
   expected values with memcpy, so that the test is valid on either
   endianness.  */

typedef short v8hi __attribute__ ((vector_size (16)));
typedef signed char v16qi __attribute__ ((vector_size (16)));
typedef int v4si __attribute__ ((vector_size (16)));
typedef long long v2di __attribute__ ((vector_size (16)));
typedef int v2si __attribute__ ((vector_size (8)));

/* Use constant indices, which can be extracted directly from a register.  */
#define EXTRACT(NAME, FROM, TO, T, I)		\
  __attribute__ ((noipa)) T			\
  NAME##_##I (FROM *p)				\
  {						\
    FROM x = *p + 1;				\
    return ((TO) x)[I];				\
  }

EXTRACT(hi_to_qi, v8hi, v16qi, signed char, 0)
EXTRACT(hi_to_qi, v8hi, v16qi, signed char, 1)
EXTRACT(hi_to_qi, v8hi, v16qi, signed char, 15)
EXTRACT(qi_to_hi, v16qi, v8hi, short, 0)
EXTRACT(qi_to_hi, v16qi, v8hi, short, 7)
EXTRACT(si_to_di, v4si, v2di, long long, 0)
EXTRACT(si_to_di, v4si, v2di, long long, 1)
EXTRACT(di_to_si, v2di, v4si, int, 0)
EXTRACT(di_to_si, v2di, v4si, int, 1)
EXTRACT(di_to_si, v2di, v4si, int, 3)

__attribute__ ((noipa)) long long
v2si_to_scalar (v2si *p)
{
  v2si x = *p + 1;
  return (long long) x;
}

__attribute__ ((noipa)) void
scalar_to_v2si (long long *p, v2si *out)
{
  v2si x = (v2si) (*p + 1);
  *out = x + 1;
}

int
main (void)
{
  v8hi hi = { 0x0102, 0x0304, 0x0506, 0x0708, 0x090a, 0x0b0c, 0x0d0e, 0x0f10 };
  v8hi hi1 = hi + 1;
  signed char hb[16];
  __builtin_memcpy (hb, &hi1, 16);
  if (hi_to_qi_0 (&hi) != hb[0]
      || hi_to_qi_1 (&hi) != hb[1]
      || hi_to_qi_15 (&hi) != hb[15])
    __builtin_abort ();

  v16qi qi = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
  v16qi qi1 = qi + 1;
  short qh[8];
  __builtin_memcpy (qh, &qi1, 16);
  if (qi_to_hi_0 (&qi) != qh[0] || qi_to_hi_7 (&qi) != qh[7])
    __builtin_abort ();

  v4si si = { 0x01020304, 0x05060708, 0x090a0b0c, 0x0d0e0f10 };
  v4si si1 = si + 1;
  long long sd[2];
  __builtin_memcpy (sd, &si1, 16);
  if (si_to_di_0 (&si) != sd[0] || si_to_di_1 (&si) != sd[1])
    __builtin_abort ();

  v2di di = { 0x0102030405060708LL, 0x090a0b0c0d0e0f10LL };
  v2di di1 = di + 1;
  int ds[4];
  __builtin_memcpy (ds, &di1, 16);
  if (di_to_si_0 (&di) != ds[0]
      || di_to_si_1 (&di) != ds[1]
      || di_to_si_3 (&di) != ds[3])
    __builtin_abort ();

  v2si s2 = { 0x01020304, 0x05060708 };
  v2si s21 = s2 + 1;
  long long s2l;
  __builtin_memcpy (&s2l, &s21, 8);
  if (v2si_to_scalar (&s2) != s2l)
    __builtin_abort ();

  long long l = 0x0102030405060708LL;
  long long l1 = l + 1;
  v2si lv, out;
  __builtin_memcpy (&lv, &l1, 8);
  lv += 1;
  scalar_to_v2si (&l, &out);
  if (out[0] != lv[0] || out[1] != lv[1])
    __builtin_abort ();

  return 0;
}
