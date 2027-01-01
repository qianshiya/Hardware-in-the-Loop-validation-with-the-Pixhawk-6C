/*
 * File: cpp_code.h
 *
 * Code generated for Simulink model 'cpp_code'.
 *
 * Model version                  : 1.2
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Sun Sep 20 19:58:53 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef cpp_code_h_
#define cpp_code_h_
#ifndef cpp_code_COMMON_INCLUDES_
#define cpp_code_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                 /* cpp_code_COMMON_INCLUDES_ */

#include "cpp_code_types.h"
#include "rtGetInf.h"
#include "rtGetNaN.h"
#include <string.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmGetStopRequested
#define rtmGetStopRequested(rtm)       ((rtm)->Timing.stopRequestedFlag)
#endif

#ifndef rtmSetStopRequested
#define rtmSetStopRequested(rtm, val)  ((rtm)->Timing.stopRequestedFlag = (val))
#endif

#ifndef rtmGetStopRequestedPtr
#define rtmGetStopRequestedPtr(rtm)    (&((rtm)->Timing.stopRequestedFlag))
#endif

#ifndef rtmGetT
#define rtmGetT(rtm)                   (rtmGetTPtr((rtm))[0])
#endif

#ifndef rtmGetTPtr
#define rtmGetTPtr(rtm)                ((rtm)->Timing.t)
#endif

#ifndef rtmGetTStart
#define rtmGetTStart(rtm)              ((rtm)->Timing.tStart)
#endif

/* Block signals (default storage) */
typedef struct {
  real_T Integrator6;                  /* '<S432>/Integrator6' */
  real_T Integrator8;                  /* '<S432>/Integrator8' */
  real_T Integrator10;                 /* '<S432>/Integrator10' */
  real_T Integrator6_p;                /* '<S431>/Integrator6' */
  real_T Integrator8_c;                /* '<S431>/Integrator8' */
  real_T Integrator10_g;               /* '<S431>/Integrator10' */
  real_T TmpSignalConversionAtStateSpace[2];
  real_T TmpSignalConversionAtStateSpa_h[2];
  real_T TmpSignalConversionAtStateSp_hl[2];
  real_T TransferFcn;                  /* '<S229>/Transfer Fcn' */
  real_T TransferFcn_l;                /* '<S230>/Transfer Fcn' */
  real_T TransferFcn_a;                /* '<S231>/Transfer Fcn' */
  real_T TransferFcn_b;                /* '<S232>/Transfer Fcn' */
  real_T TransferFcn_d;                /* '<S233>/Transfer Fcn' */
  real_T TransferFcn_g;                /* '<S234>/Transfer Fcn' */
  real_T Sum1;                         /* '<S24>/Sum1' */
  real_T FilterCoefficient;            /* '<S154>/Filter Coefficient' */
  real_T Sum;                          /* '<S24>/Sum' */
  real_T FilterCoefficient_o;          /* '<S102>/Filter Coefficient' */
  real_T Sum2;                         /* '<S24>/Sum2' */
  real_T FilterCoefficient_k;          /* '<S206>/Filter Coefficient' */
  real_T TransferFcn_m;                /* '<S424>/Transfer Fcn' */
  real_T TransferFcn_j;                /* '<S425>/Transfer Fcn' */
  real_T TransferFcn_bx;               /* '<S426>/Transfer Fcn' */
  real_T TransferFcn_k;                /* '<S427>/Transfer Fcn' */
  real_T TransferFcn_e;                /* '<S428>/Transfer Fcn' */
  real_T TransferFcn_h;                /* '<S429>/Transfer Fcn' */
  real_T FilterCoefficient_l;          /* '<S284>/Filter Coefficient' */
  real_T IntegralGain;                 /* '<S278>/Integral Gain' */
  real_T FilterCoefficient_f;          /* '<S336>/Filter Coefficient' */
  real_T IntegralGain_k;               /* '<S330>/Integral Gain' */
  real_T FilterCoefficient_h;          /* '<S388>/Filter Coefficient' */
  real_T IntegralGain_c;               /* '<S382>/Integral Gain' */
  real_T ddW[3];                       /* '<S6>/MATLAB Function' */
  real_T ddTheta[3];                   /* '<S6>/MATLAB Function' */
  real_T e[3];                         /* '<S405>/MATLAB Function' */
  real_T dx_hat[4];                    /* '<S417>/MATLAB Function' */
  real_T dx_hat_p[4];                  /* '<S414>/MATLAB Function' */
  real_T dx_hat_j[4];                  /* '<S411>/MATLAB Function' */
  real_T e_m[3];                       /* '<S222>/MATLAB Function' */
  real_T estimatedExtendedStateDerivativ[3];
                                    /* '<S51>/Linear extended state observer' */
  real_T estimatedExtendedStateDerivat_e[3];
                                    /* '<S40>/Linear extended state observer' */
  real_T estimatedExtendedStateDerivat_o[3];
                                    /* '<S29>/Linear extended state observer' */
  real_T dx[3];                        /* '<S18>/MATLAB Function' */
  real_T dx_a[3];                      /* '<S16>/MATLAB Function' */
} B_cpp_code_T;

/* Continuous states (default storage) */
typedef struct {
  real_T Integrator_CSTATE[4];         /* '<S411>/Integrator' */
  real_T Integrator_CSTATE_j[4];       /* '<S414>/Integrator' */
  real_T Integrator_CSTATE_k[4];       /* '<S417>/Integrator' */
  real_T TransferFcn1_CSTATE;          /* '<S428>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_j;        /* '<S424>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_a;        /* '<S426>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_c;        /* '<S429>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_l;        /* '<S425>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_n;        /* '<S427>/Transfer Fcn1' */
  real_T Integrator7_CSTATE;           /* '<S432>/Integrator7' */
  real_T Integrator9_CSTATE;           /* '<S432>/Integrator9' */
  real_T Integrator11_CSTATE;          /* '<S432>/Integrator11' */
  real_T StateSpace_CSTATE[4];         /* '<S237>/State-Space' */
  real_T StateSpace_CSTATE_a[4];       /* '<S235>/State-Space' */
  real_T StateSpace_CSTATE_a3[4];      /* '<S236>/State-Space' */
  real_T TransferFcn1_CSTATE_n0;       /* '<S233>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_m;        /* '<S231>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_i;        /* '<S229>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_az;       /* '<S234>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_b;        /* '<S232>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_b5;       /* '<S230>/Transfer Fcn1' */
  real_T Integrator_CSTATE_g[3];       /* '<S16>/Integrator' */
  real_T Integrator_CSTATE_f[3];       /* '<S18>/Integrator' */
  real_T IntegratorLimited_CSTATE;     /* '<S431>/Integrator Limited' */
  real_T IntegratorLimited2_CSTATE;    /* '<S431>/Integrator Limited2' */
  real_T IntegratorLimited1_CSTATE;    /* '<S431>/Integrator Limited1' */
  real_T Integrator6_CSTATE;           /* '<S432>/Integrator6' */
  real_T Integrator8_CSTATE;           /* '<S432>/Integrator8' */
  real_T Integrator10_CSTATE;          /* '<S432>/Integrator10' */
  real_T Integrator6_CSTATE_p;         /* '<S431>/Integrator6' */
  real_T Integrator8_CSTATE_e;         /* '<S431>/Integrator8' */
  real_T Integrator10_CSTATE_e;        /* '<S431>/Integrator10' */
  real_T Integrator_CSTATE_o[3];       /* '<S29>/Integrator' */
  real_T Integrator_CSTATE_jt[3];      /* '<S40>/Integrator' */
  real_T Integrator_CSTATE_d[3];       /* '<S51>/Integrator' */
  real_T TransferFcn_CSTATE[13];       /* '<S229>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_p[13];     /* '<S230>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_e[13];     /* '<S231>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_l[13];     /* '<S232>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_py[13];    /* '<S233>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_a[13];     /* '<S234>/Transfer Fcn' */
  real_T Filter_CSTATE;                /* '<S146>/Filter' */
  real_T Filter_CSTATE_k;              /* '<S94>/Filter' */
  real_T Filter_CSTATE_a;              /* '<S198>/Filter' */
  real_T TransferFcn_CSTATE_k[13];     /* '<S424>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_f[13];     /* '<S425>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_k5[13];    /* '<S426>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_kc[13];    /* '<S427>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_o[13];     /* '<S428>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_c[13];     /* '<S429>/Transfer Fcn' */
  real_T Filter_CSTATE_f;              /* '<S276>/Filter' */
  real_T Filter_CSTATE_c;              /* '<S328>/Filter' */
  real_T Filter_CSTATE_m;              /* '<S380>/Filter' */
  real_T Integrator_CSTATE_a;          /* '<S99>/Integrator' */
  real_T Integrator_CSTATE_p;          /* '<S151>/Integrator' */
  real_T Integrator_CSTATE_m;          /* '<S203>/Integrator' */
  real_T Integrator_CSTATE_c;          /* '<S281>/Integrator' */
  real_T Integrator_CSTATE_pe;         /* '<S333>/Integrator' */
  real_T Integrator_CSTATE_h;          /* '<S385>/Integrator' */
} X_cpp_code_T;

/* State derivatives (default storage) */
typedef struct {
  real_T Integrator_CSTATE[4];         /* '<S411>/Integrator' */
  real_T Integrator_CSTATE_j[4];       /* '<S414>/Integrator' */
  real_T Integrator_CSTATE_k[4];       /* '<S417>/Integrator' */
  real_T TransferFcn1_CSTATE;          /* '<S428>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_j;        /* '<S424>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_a;        /* '<S426>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_c;        /* '<S429>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_l;        /* '<S425>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_n;        /* '<S427>/Transfer Fcn1' */
  real_T Integrator7_CSTATE;           /* '<S432>/Integrator7' */
  real_T Integrator9_CSTATE;           /* '<S432>/Integrator9' */
  real_T Integrator11_CSTATE;          /* '<S432>/Integrator11' */
  real_T StateSpace_CSTATE[4];         /* '<S237>/State-Space' */
  real_T StateSpace_CSTATE_a[4];       /* '<S235>/State-Space' */
  real_T StateSpace_CSTATE_a3[4];      /* '<S236>/State-Space' */
  real_T TransferFcn1_CSTATE_n0;       /* '<S233>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_m;        /* '<S231>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_i;        /* '<S229>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_az;       /* '<S234>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_b;        /* '<S232>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_b5;       /* '<S230>/Transfer Fcn1' */
  real_T Integrator_CSTATE_g[3];       /* '<S16>/Integrator' */
  real_T Integrator_CSTATE_f[3];       /* '<S18>/Integrator' */
  real_T IntegratorLimited_CSTATE;     /* '<S431>/Integrator Limited' */
  real_T IntegratorLimited2_CSTATE;    /* '<S431>/Integrator Limited2' */
  real_T IntegratorLimited1_CSTATE;    /* '<S431>/Integrator Limited1' */
  real_T Integrator6_CSTATE;           /* '<S432>/Integrator6' */
  real_T Integrator8_CSTATE;           /* '<S432>/Integrator8' */
  real_T Integrator10_CSTATE;          /* '<S432>/Integrator10' */
  real_T Integrator6_CSTATE_p;         /* '<S431>/Integrator6' */
  real_T Integrator8_CSTATE_e;         /* '<S431>/Integrator8' */
  real_T Integrator10_CSTATE_e;        /* '<S431>/Integrator10' */
  real_T Integrator_CSTATE_o[3];       /* '<S29>/Integrator' */
  real_T Integrator_CSTATE_jt[3];      /* '<S40>/Integrator' */
  real_T Integrator_CSTATE_d[3];       /* '<S51>/Integrator' */
  real_T TransferFcn_CSTATE[13];       /* '<S229>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_p[13];     /* '<S230>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_e[13];     /* '<S231>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_l[13];     /* '<S232>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_py[13];    /* '<S233>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_a[13];     /* '<S234>/Transfer Fcn' */
  real_T Filter_CSTATE;                /* '<S146>/Filter' */
  real_T Filter_CSTATE_k;              /* '<S94>/Filter' */
  real_T Filter_CSTATE_a;              /* '<S198>/Filter' */
  real_T TransferFcn_CSTATE_k[13];     /* '<S424>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_f[13];     /* '<S425>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_k5[13];    /* '<S426>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_kc[13];    /* '<S427>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_o[13];     /* '<S428>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_c[13];     /* '<S429>/Transfer Fcn' */
  real_T Filter_CSTATE_f;              /* '<S276>/Filter' */
  real_T Filter_CSTATE_c;              /* '<S328>/Filter' */
  real_T Filter_CSTATE_m;              /* '<S380>/Filter' */
  real_T Integrator_CSTATE_a;          /* '<S99>/Integrator' */
  real_T Integrator_CSTATE_p;          /* '<S151>/Integrator' */
  real_T Integrator_CSTATE_m;          /* '<S203>/Integrator' */
  real_T Integrator_CSTATE_c;          /* '<S281>/Integrator' */
  real_T Integrator_CSTATE_pe;         /* '<S333>/Integrator' */
  real_T Integrator_CSTATE_h;          /* '<S385>/Integrator' */
} XDot_cpp_code_T;

/* State disabled  */
typedef struct {
  boolean_T Integrator_CSTATE[4];      /* '<S411>/Integrator' */
  boolean_T Integrator_CSTATE_j[4];    /* '<S414>/Integrator' */
  boolean_T Integrator_CSTATE_k[4];    /* '<S417>/Integrator' */
  boolean_T TransferFcn1_CSTATE;       /* '<S428>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_j;     /* '<S424>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_a;     /* '<S426>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_c;     /* '<S429>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_l;     /* '<S425>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_n;     /* '<S427>/Transfer Fcn1' */
  boolean_T Integrator7_CSTATE;        /* '<S432>/Integrator7' */
  boolean_T Integrator9_CSTATE;        /* '<S432>/Integrator9' */
  boolean_T Integrator11_CSTATE;       /* '<S432>/Integrator11' */
  boolean_T StateSpace_CSTATE[4];      /* '<S237>/State-Space' */
  boolean_T StateSpace_CSTATE_a[4];    /* '<S235>/State-Space' */
  boolean_T StateSpace_CSTATE_a3[4];   /* '<S236>/State-Space' */
  boolean_T TransferFcn1_CSTATE_n0;    /* '<S233>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_m;     /* '<S231>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_i;     /* '<S229>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_az;    /* '<S234>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_b;     /* '<S232>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_b5;    /* '<S230>/Transfer Fcn1' */
  boolean_T Integrator_CSTATE_g[3];    /* '<S16>/Integrator' */
  boolean_T Integrator_CSTATE_f[3];    /* '<S18>/Integrator' */
  boolean_T IntegratorLimited_CSTATE;  /* '<S431>/Integrator Limited' */
  boolean_T IntegratorLimited2_CSTATE; /* '<S431>/Integrator Limited2' */
  boolean_T IntegratorLimited1_CSTATE; /* '<S431>/Integrator Limited1' */
  boolean_T Integrator6_CSTATE;        /* '<S432>/Integrator6' */
  boolean_T Integrator8_CSTATE;        /* '<S432>/Integrator8' */
  boolean_T Integrator10_CSTATE;       /* '<S432>/Integrator10' */
  boolean_T Integrator6_CSTATE_p;      /* '<S431>/Integrator6' */
  boolean_T Integrator8_CSTATE_e;      /* '<S431>/Integrator8' */
  boolean_T Integrator10_CSTATE_e;     /* '<S431>/Integrator10' */
  boolean_T Integrator_CSTATE_o[3];    /* '<S29>/Integrator' */
  boolean_T Integrator_CSTATE_jt[3];   /* '<S40>/Integrator' */
  boolean_T Integrator_CSTATE_d[3];    /* '<S51>/Integrator' */
  boolean_T TransferFcn_CSTATE[13];    /* '<S229>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_p[13];  /* '<S230>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_e[13];  /* '<S231>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_l[13];  /* '<S232>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_py[13]; /* '<S233>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_a[13];  /* '<S234>/Transfer Fcn' */
  boolean_T Filter_CSTATE;             /* '<S146>/Filter' */
  boolean_T Filter_CSTATE_k;           /* '<S94>/Filter' */
  boolean_T Filter_CSTATE_a;           /* '<S198>/Filter' */
  boolean_T TransferFcn_CSTATE_k[13];  /* '<S424>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_f[13];  /* '<S425>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_k5[13]; /* '<S426>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_kc[13]; /* '<S427>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_o[13];  /* '<S428>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_c[13];  /* '<S429>/Transfer Fcn' */
  boolean_T Filter_CSTATE_f;           /* '<S276>/Filter' */
  boolean_T Filter_CSTATE_c;           /* '<S328>/Filter' */
  boolean_T Filter_CSTATE_m;           /* '<S380>/Filter' */
  boolean_T Integrator_CSTATE_a;       /* '<S99>/Integrator' */
  boolean_T Integrator_CSTATE_p;       /* '<S151>/Integrator' */
  boolean_T Integrator_CSTATE_m;       /* '<S203>/Integrator' */
  boolean_T Integrator_CSTATE_c;       /* '<S281>/Integrator' */
  boolean_T Integrator_CSTATE_pe;      /* '<S333>/Integrator' */
  boolean_T Integrator_CSTATE_h;       /* '<S385>/Integrator' */
} XDis_cpp_code_T;

#ifndef ODE4_INTG
#define ODE4_INTG

/* ODE4 Integration Data */
typedef struct {
  real_T *y;                           /* output */
  real_T *f[4];                        /* derivatives */
} ODE4_IntgData;

#endif

/* Constant parameters (default storage) */
typedef struct {
  /* Expression: c_Theta_1
   * Referenced by: '<S25>/Constant4'
   */
  real_T Constant4_Value[9];

  /* Expression: c_Theta_2
   * Referenced by: '<S25>/Constant5'
   */
  real_T Constant5_Value[9];

  /* Pooled Parameter (Expression: [0 4*w_Theta_o;1/5.445e-3 6*w_Theta_o^2; 0 4*w_Theta_o^3;0 w_Theta_o^4];)
   * Referenced by:
   *   '<S235>/State-Space'
   *   '<S237>/State-Space'
   */
  real_T pooled19[5];

  /* Computed Parameter: StateSpace_B_pr
   * Referenced by: '<S236>/State-Space'
   */
  real_T StateSpace_B_pr[5];

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S229>/Transfer Fcn'
   *   '<S231>/Transfer Fcn'
   *   '<S233>/Transfer Fcn'
   *   '<S424>/Transfer Fcn'
   *   '<S426>/Transfer Fcn'
   *   '<S428>/Transfer Fcn'
   */
  real_T pooled24[13];

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S229>/Transfer Fcn'
   *   '<S231>/Transfer Fcn'
   *   '<S233>/Transfer Fcn'
   *   '<S424>/Transfer Fcn'
   *   '<S426>/Transfer Fcn'
   *   '<S428>/Transfer Fcn'
   */
  real_T pooled25[13];

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S230>/Transfer Fcn'
   *   '<S232>/Transfer Fcn'
   *   '<S234>/Transfer Fcn'
   *   '<S425>/Transfer Fcn'
   *   '<S427>/Transfer Fcn'
   *   '<S429>/Transfer Fcn'
   */
  real_T pooled27[13];

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S230>/Transfer Fcn'
   *   '<S232>/Transfer Fcn'
   *   '<S234>/Transfer Fcn'
   *   '<S425>/Transfer Fcn'
   *   '<S427>/Transfer Fcn'
   *   '<S429>/Transfer Fcn'
   */
  real_T pooled28[13];

  /* Pooled Parameter (Mixed Expressions)
   * Referenced by:
   *   '<S235>/State-Space'
   *   '<S236>/State-Space'
   *   '<S237>/State-Space'
   */
  uint32_T pooled36[5];
} ConstP_cpp_code_T;

/* Real-time Model Data Structure */
struct tag_RTM_cpp_code_T {
  const char_T *errorStatus;
  RTWSolverInfo solverInfo;
  X_cpp_code_T *contStates;
  int_T *periodicContStateIndices;
  real_T *periodicContStateRanges;
  real_T *derivs;
  XDis_cpp_code_T *contStateDisabled;
  boolean_T zCCacheNeedsReset;
  boolean_T derivCacheNeedsReset;
  boolean_T CTOutputIncnstWithState;
  real_T odeY[231];
  real_T odeF[4][231];
  ODE4_IntgData intgData;

  /*
   * Sizes:
   * The following substructure contains sizes information
   * for many of the model attributes such as inputs, outputs,
   * dwork, sample times, etc.
   */
  struct {
    int_T numContStates;
    int_T numPeriodicContStates;
    int_T numSampTimes;
  } Sizes;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    uint32_T clockTick0;
    time_T stepSize0;
    uint32_T clockTick1;
    struct {
      uint16_T TID[4];
    } TaskCounters;

    time_T tStart;
    SimTimeStep simTimeStep;
    boolean_T stopRequestedFlag;
    time_T *t;
    time_T tArray[4];
  } Timing;
};

/* Block signals (default storage) */
extern B_cpp_code_T cpp_code_B;

/* Continuous states (default storage) */
extern X_cpp_code_T cpp_code_X;

/* Disabled states (default storage) */
extern XDis_cpp_code_T cpp_code_XDis;

/* Constant parameters (default storage) */
extern const ConstP_cpp_code_T cpp_code_ConstP;

/* Model entry point functions */
extern void cpp_code_initialize(void);
extern void cpp_code_step(void);
extern void cpp_code_terminate(void);

/* Real-time Model object */
extern RT_MODEL_cpp_code_T *const cpp_code_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S1>/Output' : Unused code path elimination
 * Block '<S1>/White Noise' : Unused code path elimination
 * Block '<Root>/Scope' : Unused code path elimination
 * Block '<Root>/Scope1' : Unused code path elimination
 * Block '<Root>/Scope2' : Unused code path elimination
 * Block '<Root>/Scope3' : Unused code path elimination
 * Block '<Root>/Sum' : Unused code path elimination
 * Block '<Root>/To Workspace' : Unused code path elimination
 * Block '<Root>/To Workspace1' : Unused code path elimination
 * Block '<Root>/To Workspace17' : Unused code path elimination
 * Block '<Root>/To Workspace2' : Unused code path elimination
 * Block '<Root>/To Workspace3' : Unused code path elimination
 * Block '<Root>/To Workspace4' : Unused code path elimination
 * Block '<S4>/Scope' : Unused code path elimination
 * Block '<S5>/Scope' : Unused code path elimination
 * Block '<S104>/Proportional Gain' : Unused code path elimination
 * Block '<S108>/Sum' : Unused code path elimination
 * Block '<S156>/Proportional Gain' : Unused code path elimination
 * Block '<S160>/Sum' : Unused code path elimination
 * Block '<S208>/Proportional Gain' : Unused code path elimination
 * Block '<S212>/Sum' : Unused code path elimination
 * Block '<S25>/Scope1' : Unused code path elimination
 * Block '<S25>/To Workspace2' : Unused code path elimination
 * Block '<S25>/To Workspace3' : Unused code path elimination
 * Block '<S25>/To Workspace4' : Unused code path elimination
 * Block '<S286>/Proportional Gain' : Unused code path elimination
 * Block '<S290>/Sum' : Unused code path elimination
 * Block '<S338>/Proportional Gain' : Unused code path elimination
 * Block '<S342>/Sum' : Unused code path elimination
 * Block '<S390>/Proportional Gain' : Unused code path elimination
 * Block '<S394>/Sum' : Unused code path elimination
 * Block '<S411>/Scope' : Unused code path elimination
 * Block '<S414>/Scope' : Unused code path elimination
 * Block '<S417>/Scope' : Unused code path elimination
 * Block '<S243>/Scope' : Unused code path elimination
 * Block '<S96>/Integral Gain' : Eliminated nontunable gain of 1
 * Block '<S148>/Integral Gain' : Eliminated nontunable gain of 1
 * Block '<S200>/Integral Gain' : Eliminated nontunable gain of 1
 * Block '<S229>/Gain' : Eliminated nontunable gain of 1
 * Block '<S230>/Gain' : Eliminated nontunable gain of 1
 * Block '<S231>/Gain' : Eliminated nontunable gain of 1
 * Block '<S232>/Gain' : Eliminated nontunable gain of 1
 * Block '<S233>/Gain' : Eliminated nontunable gain of 1
 * Block '<S234>/Gain' : Eliminated nontunable gain of 1
 * Block '<S424>/Gain' : Eliminated nontunable gain of 1
 * Block '<S425>/Gain' : Eliminated nontunable gain of 1
 * Block '<S426>/Gain' : Eliminated nontunable gain of 1
 * Block '<S427>/Gain' : Eliminated nontunable gain of 1
 * Block '<S428>/Gain' : Eliminated nontunable gain of 1
 * Block '<S429>/Gain' : Eliminated nontunable gain of 1
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'cpp_code'
 * '<S1>'   : 'cpp_code/Band-Limited White Noise'
 * '<S2>'   : 'cpp_code/Subsystem7'
 * '<S3>'   : 'cpp_code/zero'
 * '<S4>'   : 'cpp_code/Circle'
 * '<S5>'   : 'cpp_code/Proposed'
 * '<S6>'   : 'cpp_code/Plant'
 * '<S7>'   : 'cpp_code/Circle/Circle'
 * '<S8>'   : 'cpp_code/Proposed/Subsystem'
 * '<S9>'   : 'cpp_code/Proposed/Subsystem1'
 * '<S10>'  : 'cpp_code/Proposed/Subsystem2'
 * '<S11>'  : 'cpp_code/Proposed/InnerLoop'
 * '<S12>'  : 'cpp_code/Proposed/OuterLoop'
 * '<S13>'  : 'cpp_code/Proposed/Subsystem/Subsystem'
 * '<S14>'  : 'cpp_code/Proposed/Subsystem/Subsystem/Subsystem2'
 * '<S15>'  : 'cpp_code/Proposed/Subsystem/Subsystem/Subsystem3'
 * '<S16>'  : 'cpp_code/Proposed/Subsystem/Subsystem/Subsystem2/Subsystem1'
 * '<S17>'  : 'cpp_code/Proposed/Subsystem/Subsystem/Subsystem2/Subsystem1/MATLAB Function'
 * '<S18>'  : 'cpp_code/Proposed/Subsystem/Subsystem/Subsystem3/Subsystem1'
 * '<S19>'  : 'cpp_code/Proposed/Subsystem/Subsystem/Subsystem3/Subsystem1/MATLAB Function'
 * '<S20>'  : 'cpp_code/Proposed/Subsystem1/Subsystem'
 * '<S21>'  : 'cpp_code/Proposed/Subsystem2/ControlEffectiveness'
 * '<S22>'  : 'cpp_code/Proposed/Subsystem2/RotorAllocation'
 * '<S23>'  : 'cpp_code/Proposed/InnerLoop/ADRC'
 * '<S24>'  : 'cpp_code/Proposed/InnerLoop/PID'
 * '<S25>'  : 'cpp_code/Proposed/InnerLoop/Subsystem1'
 * '<S26>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller'
 * '<S27>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller1'
 * '<S28>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller2'
 * '<S29>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller/Linear extended state observer'
 * '<S30>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller/Observer output'
 * '<S31>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller/State feedback robust controller'
 * '<S32>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller/Linear extended state observer/Linear extended state observer'
 * '<S33>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller/Observer output/Only estimated total disturbance'
 * '<S34>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller/Observer output/Only estimated total disturbance/Last element of estimated extended state'
 * '<S35>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller/State feedback robust controller/Dead time'
 * '<S36>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller/State feedback robust controller/Extended state feedback robust controller'
 * '<S37>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller/State feedback robust controller/Saturation'
 * '<S38>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller/State feedback robust controller/Dead time/Dead time off'
 * '<S39>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller/State feedback robust controller/Saturation/Saturation off'
 * '<S40>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller1/Linear extended state observer'
 * '<S41>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller1/Observer output'
 * '<S42>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller1/State feedback robust controller'
 * '<S43>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller1/Linear extended state observer/Linear extended state observer'
 * '<S44>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller1/Observer output/Only estimated total disturbance'
 * '<S45>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller1/Observer output/Only estimated total disturbance/Last element of estimated extended state'
 * '<S46>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller1/State feedback robust controller/Dead time'
 * '<S47>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller1/State feedback robust controller/Extended state feedback robust controller'
 * '<S48>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller1/State feedback robust controller/Saturation'
 * '<S49>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller1/State feedback robust controller/Dead time/Dead time off'
 * '<S50>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller1/State feedback robust controller/Saturation/Saturation off'
 * '<S51>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller2/Linear extended state observer'
 * '<S52>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller2/Observer output'
 * '<S53>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller2/State feedback robust controller'
 * '<S54>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller2/Linear extended state observer/Linear extended state observer'
 * '<S55>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller2/Observer output/Only estimated total disturbance'
 * '<S56>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller2/Observer output/Only estimated total disturbance/Last element of estimated extended state'
 * '<S57>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller2/State feedback robust controller/Dead time'
 * '<S58>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller2/State feedback robust controller/Extended state feedback robust controller'
 * '<S59>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller2/State feedback robust controller/Saturation'
 * '<S60>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller2/State feedback robust controller/Dead time/Dead time off'
 * '<S61>'  : 'cpp_code/Proposed/InnerLoop/ADRC/ADRC controller2/State feedback robust controller/Saturation/Saturation off'
 * '<S62>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller'
 * '<S63>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1'
 * '<S64>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2'
 * '<S65>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Anti-windup'
 * '<S66>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/D Gain'
 * '<S67>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/External Derivative'
 * '<S68>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Filter'
 * '<S69>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Filter ICs'
 * '<S70>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/I Gain'
 * '<S71>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Ideal P Gain'
 * '<S72>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Ideal P Gain Fdbk'
 * '<S73>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Integrator'
 * '<S74>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Integrator ICs'
 * '<S75>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/N Copy'
 * '<S76>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/N Gain'
 * '<S77>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/P Copy'
 * '<S78>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Parallel P Gain'
 * '<S79>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Reset Signal'
 * '<S80>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Saturation'
 * '<S81>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Saturation Fdbk'
 * '<S82>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Sum'
 * '<S83>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Sum Fdbk'
 * '<S84>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Tracking Mode'
 * '<S85>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Tracking Mode Sum'
 * '<S86>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Tsamp - Integral'
 * '<S87>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Tsamp - Ngain'
 * '<S88>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/postSat Signal'
 * '<S89>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/preInt Signal'
 * '<S90>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/preSat Signal'
 * '<S91>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Anti-windup/Passthrough'
 * '<S92>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/D Gain/Internal Parameters'
 * '<S93>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/External Derivative/Error'
 * '<S94>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Filter/Cont. Filter'
 * '<S95>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Filter ICs/Internal IC - Filter'
 * '<S96>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/I Gain/Internal Parameters'
 * '<S97>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Ideal P Gain/Passthrough'
 * '<S98>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Ideal P Gain Fdbk/Disabled'
 * '<S99>'  : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Integrator/Continuous'
 * '<S100>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Integrator ICs/Internal IC'
 * '<S101>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/N Copy/Disabled'
 * '<S102>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/N Gain/Internal Parameters'
 * '<S103>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/P Copy/Disabled'
 * '<S104>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Parallel P Gain/Internal Parameters'
 * '<S105>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Reset Signal/Disabled'
 * '<S106>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Saturation/Passthrough'
 * '<S107>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Saturation Fdbk/Disabled'
 * '<S108>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Sum/Sum_PID'
 * '<S109>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Sum Fdbk/Disabled'
 * '<S110>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Tracking Mode/Disabled'
 * '<S111>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Tracking Mode Sum/Passthrough'
 * '<S112>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Tsamp - Integral/TsSignalSpecification'
 * '<S113>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/Tsamp - Ngain/Passthrough'
 * '<S114>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/postSat Signal/Forward_Path'
 * '<S115>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/preInt Signal/Internal PreInt'
 * '<S116>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller/preSat Signal/Forward_Path'
 * '<S117>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Anti-windup'
 * '<S118>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/D Gain'
 * '<S119>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/External Derivative'
 * '<S120>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Filter'
 * '<S121>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Filter ICs'
 * '<S122>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/I Gain'
 * '<S123>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Ideal P Gain'
 * '<S124>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Ideal P Gain Fdbk'
 * '<S125>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Integrator'
 * '<S126>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Integrator ICs'
 * '<S127>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/N Copy'
 * '<S128>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/N Gain'
 * '<S129>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/P Copy'
 * '<S130>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Parallel P Gain'
 * '<S131>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Reset Signal'
 * '<S132>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Saturation'
 * '<S133>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Saturation Fdbk'
 * '<S134>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Sum'
 * '<S135>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Sum Fdbk'
 * '<S136>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Tracking Mode'
 * '<S137>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Tracking Mode Sum'
 * '<S138>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Tsamp - Integral'
 * '<S139>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Tsamp - Ngain'
 * '<S140>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/postSat Signal'
 * '<S141>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/preInt Signal'
 * '<S142>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/preSat Signal'
 * '<S143>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Anti-windup/Passthrough'
 * '<S144>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/D Gain/Internal Parameters'
 * '<S145>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/External Derivative/Error'
 * '<S146>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Filter/Cont. Filter'
 * '<S147>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Filter ICs/Internal IC - Filter'
 * '<S148>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/I Gain/Internal Parameters'
 * '<S149>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Ideal P Gain/Passthrough'
 * '<S150>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Ideal P Gain Fdbk/Disabled'
 * '<S151>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Integrator/Continuous'
 * '<S152>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Integrator ICs/Internal IC'
 * '<S153>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/N Copy/Disabled'
 * '<S154>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/N Gain/Internal Parameters'
 * '<S155>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/P Copy/Disabled'
 * '<S156>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Parallel P Gain/Internal Parameters'
 * '<S157>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Reset Signal/Disabled'
 * '<S158>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Saturation/Passthrough'
 * '<S159>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Saturation Fdbk/Disabled'
 * '<S160>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Sum/Sum_PID'
 * '<S161>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Sum Fdbk/Disabled'
 * '<S162>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Tracking Mode/Disabled'
 * '<S163>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Tracking Mode Sum/Passthrough'
 * '<S164>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Tsamp - Integral/TsSignalSpecification'
 * '<S165>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/Tsamp - Ngain/Passthrough'
 * '<S166>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/postSat Signal/Forward_Path'
 * '<S167>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/preInt Signal/Internal PreInt'
 * '<S168>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller1/preSat Signal/Forward_Path'
 * '<S169>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Anti-windup'
 * '<S170>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/D Gain'
 * '<S171>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/External Derivative'
 * '<S172>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Filter'
 * '<S173>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Filter ICs'
 * '<S174>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/I Gain'
 * '<S175>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Ideal P Gain'
 * '<S176>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Ideal P Gain Fdbk'
 * '<S177>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Integrator'
 * '<S178>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Integrator ICs'
 * '<S179>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/N Copy'
 * '<S180>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/N Gain'
 * '<S181>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/P Copy'
 * '<S182>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Parallel P Gain'
 * '<S183>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Reset Signal'
 * '<S184>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Saturation'
 * '<S185>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Saturation Fdbk'
 * '<S186>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Sum'
 * '<S187>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Sum Fdbk'
 * '<S188>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Tracking Mode'
 * '<S189>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Tracking Mode Sum'
 * '<S190>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Tsamp - Integral'
 * '<S191>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Tsamp - Ngain'
 * '<S192>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/postSat Signal'
 * '<S193>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/preInt Signal'
 * '<S194>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/preSat Signal'
 * '<S195>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Anti-windup/Passthrough'
 * '<S196>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/D Gain/Internal Parameters'
 * '<S197>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/External Derivative/Error'
 * '<S198>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Filter/Cont. Filter'
 * '<S199>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Filter ICs/Internal IC - Filter'
 * '<S200>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/I Gain/Internal Parameters'
 * '<S201>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Ideal P Gain/Passthrough'
 * '<S202>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Ideal P Gain Fdbk/Disabled'
 * '<S203>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Integrator/Continuous'
 * '<S204>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Integrator ICs/Internal IC'
 * '<S205>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/N Copy/Disabled'
 * '<S206>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/N Gain/Internal Parameters'
 * '<S207>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/P Copy/Disabled'
 * '<S208>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Parallel P Gain/Internal Parameters'
 * '<S209>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Reset Signal/Disabled'
 * '<S210>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Saturation/Passthrough'
 * '<S211>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Saturation Fdbk/Disabled'
 * '<S212>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Sum/Sum_PID'
 * '<S213>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Sum Fdbk/Disabled'
 * '<S214>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Tracking Mode/Disabled'
 * '<S215>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Tracking Mode Sum/Passthrough'
 * '<S216>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Tsamp - Integral/TsSignalSpecification'
 * '<S217>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/Tsamp - Ngain/Passthrough'
 * '<S218>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/postSat Signal/Forward_Path'
 * '<S219>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/preInt Signal/Internal PreInt'
 * '<S220>' : 'cpp_code/Proposed/InnerLoop/PID/PID Controller2/preSat Signal/Forward_Path'
 * '<S221>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/MATLAB Function3'
 * '<S222>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem1'
 * '<S223>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem2'
 * '<S224>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem1/MATLAB Function'
 * '<S225>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem'
 * '<S226>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem1'
 * '<S227>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem2'
 * '<S228>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem4'
 * '<S229>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem1/Fractional operator'
 * '<S230>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem1/Fractional operator1'
 * '<S231>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem2/Fractional operator'
 * '<S232>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem2/Fractional operator1'
 * '<S233>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem4/Fractional operator'
 * '<S234>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem4/Fractional operator1'
 * '<S235>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem2/Subsystem1'
 * '<S236>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem2/Subsystem2'
 * '<S237>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem2/Subsystem3'
 * '<S238>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem2/Subsystem1/MATLAB Function2'
 * '<S239>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem2/Subsystem2/MATLAB Function2'
 * '<S240>' : 'cpp_code/Proposed/InnerLoop/Subsystem1/Subsystem2/Subsystem3/MATLAB Function2'
 * '<S241>' : 'cpp_code/Proposed/OuterLoop/MATLAB Function1'
 * '<S242>' : 'cpp_code/Proposed/OuterLoop/PID'
 * '<S243>' : 'cpp_code/Proposed/OuterLoop/ProposedController1'
 * '<S244>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller'
 * '<S245>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1'
 * '<S246>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2'
 * '<S247>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Anti-windup'
 * '<S248>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/D Gain'
 * '<S249>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/External Derivative'
 * '<S250>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Filter'
 * '<S251>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Filter ICs'
 * '<S252>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/I Gain'
 * '<S253>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Ideal P Gain'
 * '<S254>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Ideal P Gain Fdbk'
 * '<S255>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Integrator'
 * '<S256>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Integrator ICs'
 * '<S257>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/N Copy'
 * '<S258>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/N Gain'
 * '<S259>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/P Copy'
 * '<S260>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Parallel P Gain'
 * '<S261>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Reset Signal'
 * '<S262>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Saturation'
 * '<S263>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Saturation Fdbk'
 * '<S264>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Sum'
 * '<S265>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Sum Fdbk'
 * '<S266>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Tracking Mode'
 * '<S267>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Tracking Mode Sum'
 * '<S268>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Tsamp - Integral'
 * '<S269>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Tsamp - Ngain'
 * '<S270>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/postSat Signal'
 * '<S271>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/preInt Signal'
 * '<S272>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/preSat Signal'
 * '<S273>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Anti-windup/Passthrough'
 * '<S274>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/D Gain/Internal Parameters'
 * '<S275>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/External Derivative/Error'
 * '<S276>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Filter/Cont. Filter'
 * '<S277>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Filter ICs/Internal IC - Filter'
 * '<S278>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/I Gain/Internal Parameters'
 * '<S279>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Ideal P Gain/Passthrough'
 * '<S280>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Ideal P Gain Fdbk/Disabled'
 * '<S281>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Integrator/Continuous'
 * '<S282>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Integrator ICs/Internal IC'
 * '<S283>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/N Copy/Disabled'
 * '<S284>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/N Gain/Internal Parameters'
 * '<S285>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/P Copy/Disabled'
 * '<S286>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Parallel P Gain/Internal Parameters'
 * '<S287>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Reset Signal/Disabled'
 * '<S288>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Saturation/Passthrough'
 * '<S289>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Saturation Fdbk/Disabled'
 * '<S290>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Sum/Sum_PID'
 * '<S291>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Sum Fdbk/Disabled'
 * '<S292>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Tracking Mode/Disabled'
 * '<S293>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Tracking Mode Sum/Passthrough'
 * '<S294>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Tsamp - Integral/TsSignalSpecification'
 * '<S295>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/Tsamp - Ngain/Passthrough'
 * '<S296>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/postSat Signal/Forward_Path'
 * '<S297>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/preInt Signal/Internal PreInt'
 * '<S298>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller/preSat Signal/Forward_Path'
 * '<S299>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Anti-windup'
 * '<S300>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/D Gain'
 * '<S301>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/External Derivative'
 * '<S302>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Filter'
 * '<S303>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Filter ICs'
 * '<S304>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/I Gain'
 * '<S305>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Ideal P Gain'
 * '<S306>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Ideal P Gain Fdbk'
 * '<S307>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Integrator'
 * '<S308>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Integrator ICs'
 * '<S309>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/N Copy'
 * '<S310>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/N Gain'
 * '<S311>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/P Copy'
 * '<S312>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Parallel P Gain'
 * '<S313>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Reset Signal'
 * '<S314>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Saturation'
 * '<S315>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Saturation Fdbk'
 * '<S316>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Sum'
 * '<S317>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Sum Fdbk'
 * '<S318>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Tracking Mode'
 * '<S319>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Tracking Mode Sum'
 * '<S320>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Tsamp - Integral'
 * '<S321>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Tsamp - Ngain'
 * '<S322>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/postSat Signal'
 * '<S323>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/preInt Signal'
 * '<S324>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/preSat Signal'
 * '<S325>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Anti-windup/Passthrough'
 * '<S326>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/D Gain/Internal Parameters'
 * '<S327>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/External Derivative/Error'
 * '<S328>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Filter/Cont. Filter'
 * '<S329>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Filter ICs/Internal IC - Filter'
 * '<S330>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/I Gain/Internal Parameters'
 * '<S331>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Ideal P Gain/Passthrough'
 * '<S332>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Ideal P Gain Fdbk/Disabled'
 * '<S333>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Integrator/Continuous'
 * '<S334>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Integrator ICs/Internal IC'
 * '<S335>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/N Copy/Disabled'
 * '<S336>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/N Gain/Internal Parameters'
 * '<S337>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/P Copy/Disabled'
 * '<S338>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Parallel P Gain/Internal Parameters'
 * '<S339>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Reset Signal/Disabled'
 * '<S340>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Saturation/Passthrough'
 * '<S341>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Saturation Fdbk/Disabled'
 * '<S342>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Sum/Sum_PID'
 * '<S343>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Sum Fdbk/Disabled'
 * '<S344>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Tracking Mode/Disabled'
 * '<S345>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Tracking Mode Sum/Passthrough'
 * '<S346>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Tsamp - Integral/TsSignalSpecification'
 * '<S347>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/Tsamp - Ngain/Passthrough'
 * '<S348>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/postSat Signal/Forward_Path'
 * '<S349>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/preInt Signal/Internal PreInt'
 * '<S350>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller1/preSat Signal/Forward_Path'
 * '<S351>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Anti-windup'
 * '<S352>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/D Gain'
 * '<S353>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/External Derivative'
 * '<S354>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Filter'
 * '<S355>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Filter ICs'
 * '<S356>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/I Gain'
 * '<S357>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Ideal P Gain'
 * '<S358>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Ideal P Gain Fdbk'
 * '<S359>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Integrator'
 * '<S360>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Integrator ICs'
 * '<S361>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/N Copy'
 * '<S362>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/N Gain'
 * '<S363>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/P Copy'
 * '<S364>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Parallel P Gain'
 * '<S365>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Reset Signal'
 * '<S366>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Saturation'
 * '<S367>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Saturation Fdbk'
 * '<S368>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Sum'
 * '<S369>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Sum Fdbk'
 * '<S370>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Tracking Mode'
 * '<S371>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Tracking Mode Sum'
 * '<S372>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Tsamp - Integral'
 * '<S373>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Tsamp - Ngain'
 * '<S374>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/postSat Signal'
 * '<S375>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/preInt Signal'
 * '<S376>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/preSat Signal'
 * '<S377>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Anti-windup/Passthrough'
 * '<S378>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/D Gain/Internal Parameters'
 * '<S379>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/External Derivative/Error'
 * '<S380>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Filter/Cont. Filter'
 * '<S381>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Filter ICs/Internal IC - Filter'
 * '<S382>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/I Gain/Internal Parameters'
 * '<S383>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Ideal P Gain/Passthrough'
 * '<S384>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Ideal P Gain Fdbk/Disabled'
 * '<S385>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Integrator/Continuous'
 * '<S386>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Integrator ICs/Internal IC'
 * '<S387>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/N Copy/Disabled'
 * '<S388>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/N Gain/Internal Parameters'
 * '<S389>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/P Copy/Disabled'
 * '<S390>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Parallel P Gain/Internal Parameters'
 * '<S391>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Reset Signal/Disabled'
 * '<S392>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Saturation/Passthrough'
 * '<S393>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Saturation Fdbk/Disabled'
 * '<S394>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Sum/Sum_PID'
 * '<S395>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Sum Fdbk/Disabled'
 * '<S396>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Tracking Mode/Disabled'
 * '<S397>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Tracking Mode Sum/Passthrough'
 * '<S398>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Tsamp - Integral/TsSignalSpecification'
 * '<S399>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/Tsamp - Ngain/Passthrough'
 * '<S400>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/postSat Signal/Forward_Path'
 * '<S401>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/preInt Signal/Internal PreInt'
 * '<S402>' : 'cpp_code/Proposed/OuterLoop/PID/PID Controller2/preSat Signal/Forward_Path'
 * '<S403>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/LESO'
 * '<S404>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/MATLAB Function2'
 * '<S405>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/Subsystem3'
 * '<S406>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/OuterLoop'
 * '<S407>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/LESO/Subsystem3'
 * '<S408>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/LESO/Subsystem4'
 * '<S409>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/LESO/Subsystem5'
 * '<S410>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/LESO/Subsystem3/MATLAB Function2'
 * '<S411>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/LESO/Subsystem3/Subsystem'
 * '<S412>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/LESO/Subsystem3/Subsystem/MATLAB Function'
 * '<S413>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/LESO/Subsystem4/MATLAB Function2'
 * '<S414>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/LESO/Subsystem4/Subsystem'
 * '<S415>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/LESO/Subsystem4/Subsystem/MATLAB Function'
 * '<S416>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/LESO/Subsystem5/MATLAB Function2'
 * '<S417>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/LESO/Subsystem5/Subsystem'
 * '<S418>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/LESO/Subsystem5/Subsystem/MATLAB Function'
 * '<S419>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/Subsystem3/MATLAB Function'
 * '<S420>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem'
 * '<S421>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem1'
 * '<S422>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem2'
 * '<S423>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem4'
 * '<S424>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem1/Fractional operator'
 * '<S425>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem1/Fractional operator1'
 * '<S426>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem2/Fractional operator'
 * '<S427>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem2/Fractional operator1'
 * '<S428>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem4/Fractional operator'
 * '<S429>' : 'cpp_code/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem4/Fractional operator1'
 * '<S430>' : 'cpp_code/Plant/MATLAB Function'
 * '<S431>' : 'cpp_code/Plant/Subsystem'
 * '<S432>' : 'cpp_code/Plant/Subsystem1'
 */
#endif                                 /* cpp_code_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
