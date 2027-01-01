px4_add_module(
  MODULE examples__paper410
  MAIN paper410
  STACK_MAIN 20000
  SRCS paper410.c engine.c model/R44circlenoise.c model/R44circlenoise_data.c model/rtGetInf.c model/rtGetNaN.c model/rt_nonfinite.c
  COMPILE_FLAGS -Wno-error -fno-strict-aliasing -Drt_urand_Upu32_Yd_f_pw_snf=p410_urand -Drt_nrand_Upu32_Yd_f_pw_snf=p410_nrand -DplantScale44=scale410 -Dc_Theta_2=theta410 -fno-fast-math -fno-finite-math-only -ffp-contract=off -Drt_powd_snf=p410_rt_powd_snf -Drt_atan2d_snf=p410_rt_atan2d_snf -DLastelementofestimatedextendeds=p410_Lastelementofestimatedextendeds -DExtendedstatefeedbackrobustcont=p410_Extendedstatefeedbackrobustcont -DrtInf=p410_rtInf -DrtMinusInf=p410_rtMinusInf -DrtNaN=p410_rtNaN -DrtInfF=p410_rtInfF -DrtMinusInfF=p410_rtMinusInfF -DrtNaNF=p410_rtNaNF -DrtIsInf=p410_rtIsInf -DrtIsInfF=p410_rtIsInfF -DrtIsNaN=p410_rtIsNaN -DrtIsNaNF=p410_rtIsNaNF -DrtGetInf=p410_rtGetInf -DrtGetInfF=p410_rtGetInfF -DrtGetMinusInf=p410_rtGetMinusInf -DrtGetMinusInfF=p410_rtGetMinusInfF -DrtGetNaN=p410_rtGetNaN -DrtGetNaNF=p410_rtGetNaNF -Drt_InitInfAndNaN=p410_rt_InitInfAndNaN
)
