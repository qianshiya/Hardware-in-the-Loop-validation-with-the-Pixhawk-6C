px4_add_module(
  MODULE examples__paper47
  MAIN paper47
  STACK_MAIN 12300
  SRCS paper47.c model/cpp_code.c model/cpp_code_data.c model/rtGetInf.c model/rtGetNaN.c model/rt_nonfinite.c
  COMPILE_FLAGS -Wno-error -fno-fast-math -fno-finite-math-only -ffp-contract=off
)
