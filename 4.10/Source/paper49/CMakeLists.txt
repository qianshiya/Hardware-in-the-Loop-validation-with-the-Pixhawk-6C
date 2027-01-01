px4_add_module(
  MODULE examples__paper49
  MAIN paper49
  STACK_MAIN 14800
  SRCS paper49.c engine.c model/Bench49.c model/Bench49_data.c model/rtGetInf.c model/rtGetNaN.c model/rt_nonfinite.c
  COMPILE_FLAGS -Wno-error -fno-fast-math -fno-finite-math-only -ffp-contract=off -Drt_powd_snf=p49_rt_powd_snf -Drt_atan2d_snf=p49_rt_atan2d_snf -DLastelementofestimatedextendeds=p49_Lastelementofestimatedextendeds -DExtendedstatefeedbackrobustcont=p49_Extendedstatefeedbackrobustcont -DrtInf=p49_rtInf -DrtMinusInf=p49_rtMinusInf -DrtNaN=p49_rtNaN -DrtInfF=p49_rtInfF -DrtMinusInfF=p49_rtMinusInfF -DrtNaNF=p49_rtNaNF -DrtIsInf=p49_rtIsInf -DrtIsInfF=p49_rtIsInfF -DrtIsNaN=p49_rtIsNaN -DrtIsNaNF=p49_rtIsNaNF -DrtGetInf=p49_rtGetInf -DrtGetInfF=p49_rtGetInfF -DrtGetMinusInf=p49_rtGetMinusInf -DrtGetMinusInfF=p49_rtGetMinusInfF -DrtGetNaN=p49_rtGetNaN -DrtGetNaNF=p49_rtGetNaNF -Drt_InitInfAndNaN=p49_rt_InitInfAndNaN
)
