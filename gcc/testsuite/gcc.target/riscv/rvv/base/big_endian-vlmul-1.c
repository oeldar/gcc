/* { dg-do compile } */
/* { dg-options "-march=rv64gcv -mabi=lp64d -mbig-endian -O2" } */
/* { dg-final { check-function-bodies "**" "" } } */

/* On big-endian, vlmul_ext and vlmul_trunc must not use the generic
   lowpart, which selects the last bytes of the larger mode: the source and
   the result both start at v8, so nothing needs to be moved.  */

#include <riscv_vector.h>

/*
** ext_i16m4_i16m8:
**	ret
*/
vint16m8_t
ext_i16m4_i16m8 (vint16m4_t a)
{
  return __riscv_vlmul_ext_v_i16m4_i16m8 (a);
}

/*
** trunc_i16m8_i16m4:
**	ret
*/
vint16m4_t
trunc_i16m8_i16m4 (vint16m8_t a)
{
  return __riscv_vlmul_trunc_v_i16m8_i16m4 (a);
}
