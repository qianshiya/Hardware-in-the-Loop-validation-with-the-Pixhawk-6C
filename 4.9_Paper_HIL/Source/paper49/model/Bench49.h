/*
 * File: Bench49.h
 *
 * Code generated for Simulink model 'Bench49'.
 *
 * Model version                  : 3.0
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Sun Dec 13 15:59:53 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef Bench49_h_
#define Bench49_h_
#ifndef Bench49_COMMON_INCLUDES_
#define Bench49_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                 /* Bench49_COMMON_INCLUDES_ */

#include "Bench49_types.h"
#include "rtGetNaN.h"
#include "rtGetInf.h"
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
  real_T noise49_scale;                /* '<Root>/noise49_scale' */
  real_T Integrator6;                  /* '<S432>/Integrator6' */
  real_T Integrator8;                  /* '<S432>/Integrator8' */
  real_T Integrator10;                 /* '<S432>/Integrator10' */
  real_T Integrator6_m;                /* '<S431>/Integrator6' */
  real_T Integrator8_m;                /* '<S431>/Integrator8' */
  real_T Integrator10_i;               /* '<S431>/Integrator10' */
  real_T TmpSignalConversionAtStateSpace[2];
  real_T TmpSignalConversionAtStateSpa_h[2];
  real_T TmpSignalConversionAtStateSp_hl[2];
  real_T TransferFcn;                  /* '<S229>/Transfer Fcn' */
  real_T TransferFcn_j;                /* '<S230>/Transfer Fcn' */
  real_T TransferFcn_a;                /* '<S231>/Transfer Fcn' */
  real_T TransferFcn_o;                /* '<S232>/Transfer Fcn' */
  real_T TransferFcn_d;                /* '<S233>/Transfer Fcn' */
  real_T TransferFcn_d1;               /* '<S234>/Transfer Fcn' */
  real_T Sum2;                         /* '<S24>/Sum2' */
  real_T FilterCoefficient;            /* '<S206>/Filter Coefficient' */
  real_T Sum1;                         /* '<S24>/Sum1' */
  real_T FilterCoefficient_k;          /* '<S154>/Filter Coefficient' */
  real_T Sum;                          /* '<S24>/Sum' */
  real_T FilterCoefficient_c;          /* '<S102>/Filter Coefficient' */
  real_T TransferFcn_p;                /* '<S424>/Transfer Fcn' */
  real_T TransferFcn_m;                /* '<S425>/Transfer Fcn' */
  real_T TransferFcn_n;                /* '<S426>/Transfer Fcn' */
  real_T TransferFcn_i;                /* '<S427>/Transfer Fcn' */
  real_T TransferFcn_dh;               /* '<S428>/Transfer Fcn' */
  real_T TransferFcn_ms;               /* '<S429>/Transfer Fcn' */
  real_T FilterCoefficient_km;         /* '<S284>/Filter Coefficient' */
  real_T IntegralGain;                 /* '<S278>/Integral Gain' */
  real_T FilterCoefficient_b;          /* '<S336>/Filter Coefficient' */
  real_T IntegralGain_e;               /* '<S330>/Integral Gain' */
  real_T FilterCoefficient_ka;         /* '<S388>/Filter Coefficient' */
  real_T IntegralGain_g;               /* '<S382>/Integral Gain' */
  real_T ddW[3];                       /* '<S5>/MATLAB Function' */
  real_T ddTheta[3];                   /* '<S5>/MATLAB Function' */
  real_T e[3];                         /* '<S405>/MATLAB Function' */
  real_T dx_hat[4];                    /* '<S417>/MATLAB Function' */
  real_T dx_hat_b[4];                  /* '<S414>/MATLAB Function' */
  real_T dx_hat_c[4];                  /* '<S411>/MATLAB Function' */
  real_T e_j[3];                       /* '<S222>/MATLAB Function' */
  real_T estimatedExtendedStateDerivativ[3];
                                    /* '<S51>/Linear extended state observer' */
  real_T estimatedExtendedStateDerivat_n[3];
                                    /* '<S40>/Linear extended state observer' */
  real_T estimatedExtendedStateDerivat_a[3];
                                    /* '<S29>/Linear extended state observer' */
  real_T dx[3];                        /* '<S18>/MATLAB Function' */
  real_T dx_l[3];                      /* '<S16>/MATLAB Function' */
} B_Bench49_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T NextOutput;                   /* '<S1>/White Noise' */
  uint32_T RandSeed;                   /* '<S1>/White Noise' */
} DW_Bench49_T;

/* Continuous states (default storage) */
typedef struct {
  real_T Integrator_CSTATE[4];         /* '<S411>/Integrator' */
  real_T Integrator_CSTATE_g[4];       /* '<S414>/Integrator' */
  real_T Integrator_CSTATE_m[4];       /* '<S417>/Integrator' */
  real_T TransferFcn1_CSTATE;          /* '<S428>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_f;        /* '<S424>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_f5;       /* '<S426>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_p;        /* '<S429>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_m;        /* '<S425>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_l;        /* '<S427>/Transfer Fcn1' */
  real_T Integrator7_CSTATE;           /* '<S432>/Integrator7' */
  real_T Integrator9_CSTATE;           /* '<S432>/Integrator9' */
  real_T Integrator11_CSTATE;          /* '<S432>/Integrator11' */
  real_T StateSpace_CSTATE[4];         /* '<S237>/State-Space' */
  real_T StateSpace_CSTATE_m[4];       /* '<S235>/State-Space' */
  real_T StateSpace_CSTATE_n[4];       /* '<S236>/State-Space' */
  real_T TransferFcn1_CSTATE_k;        /* '<S233>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_pg;       /* '<S231>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_kg;       /* '<S229>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_d;        /* '<S234>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_ft;       /* '<S232>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_ks;       /* '<S230>/Transfer Fcn1' */
  real_T Integrator_CSTATE_n[3];       /* '<S18>/Integrator' */
  real_T Integrator_CSTATE_a[3];       /* '<S16>/Integrator' */
  real_T IntegratorLimited2_CSTATE;    /* '<S431>/Integrator Limited2' */
  real_T IntegratorLimited1_CSTATE;    /* '<S431>/Integrator Limited1' */
  real_T IntegratorLimited_CSTATE;     /* '<S431>/Integrator Limited' */
  real_T Integrator6_CSTATE;           /* '<S432>/Integrator6' */
  real_T Integrator8_CSTATE;           /* '<S432>/Integrator8' */
  real_T Integrator10_CSTATE;          /* '<S432>/Integrator10' */
  real_T Integrator6_CSTATE_h;         /* '<S431>/Integrator6' */
  real_T Integrator8_CSTATE_g;         /* '<S431>/Integrator8' */
  real_T Integrator10_CSTATE_g;        /* '<S431>/Integrator10' */
  real_T Integrator_CSTATE_b[3];       /* '<S29>/Integrator' */
  real_T Integrator_CSTATE_ak[3];      /* '<S40>/Integrator' */
  real_T Integrator_CSTATE_ar[3];      /* '<S51>/Integrator' */
  real_T TransferFcn_CSTATE[13];       /* '<S229>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_f[13];     /* '<S230>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_a[13];     /* '<S231>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_i[13];     /* '<S232>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_n[13];     /* '<S233>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_iw[13];    /* '<S234>/Transfer Fcn' */
  real_T Filter_CSTATE;                /* '<S198>/Filter' */
  real_T Filter_CSTATE_f;              /* '<S146>/Filter' */
  real_T Filter_CSTATE_a;              /* '<S94>/Filter' */
  real_T TransferFcn_CSTATE_c[13];     /* '<S424>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_ab[13];    /* '<S425>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_h[13];     /* '<S426>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_cq[13];    /* '<S427>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_f5[13];    /* '<S428>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_e[13];     /* '<S429>/Transfer Fcn' */
  real_T Filter_CSTATE_p;              /* '<S276>/Filter' */
  real_T Filter_CSTATE_k;              /* '<S328>/Filter' */
  real_T Filter_CSTATE_i;              /* '<S380>/Filter' */
  real_T Integrator_CSTATE_gq;         /* '<S99>/Integrator' */
  real_T Integrator_CSTATE_bb;         /* '<S151>/Integrator' */
  real_T Integrator_CSTATE_p;          /* '<S203>/Integrator' */
  real_T Integrator_CSTATE_l;          /* '<S281>/Integrator' */
  real_T Integrator_CSTATE_f;          /* '<S333>/Integrator' */
  real_T Integrator_CSTATE_e;          /* '<S385>/Integrator' */
} X_Bench49_T;

/* State derivatives (default storage) */
typedef struct {
  real_T Integrator_CSTATE[4];         /* '<S411>/Integrator' */
  real_T Integrator_CSTATE_g[4];       /* '<S414>/Integrator' */
  real_T Integrator_CSTATE_m[4];       /* '<S417>/Integrator' */
  real_T TransferFcn1_CSTATE;          /* '<S428>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_f;        /* '<S424>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_f5;       /* '<S426>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_p;        /* '<S429>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_m;        /* '<S425>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_l;        /* '<S427>/Transfer Fcn1' */
  real_T Integrator7_CSTATE;           /* '<S432>/Integrator7' */
  real_T Integrator9_CSTATE;           /* '<S432>/Integrator9' */
  real_T Integrator11_CSTATE;          /* '<S432>/Integrator11' */
  real_T StateSpace_CSTATE[4];         /* '<S237>/State-Space' */
  real_T StateSpace_CSTATE_m[4];       /* '<S235>/State-Space' */
  real_T StateSpace_CSTATE_n[4];       /* '<S236>/State-Space' */
  real_T TransferFcn1_CSTATE_k;        /* '<S233>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_pg;       /* '<S231>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_kg;       /* '<S229>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_d;        /* '<S234>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_ft;       /* '<S232>/Transfer Fcn1' */
  real_T TransferFcn1_CSTATE_ks;       /* '<S230>/Transfer Fcn1' */
  real_T Integrator_CSTATE_n[3];       /* '<S18>/Integrator' */
  real_T Integrator_CSTATE_a[3];       /* '<S16>/Integrator' */
  real_T IntegratorLimited2_CSTATE;    /* '<S431>/Integrator Limited2' */
  real_T IntegratorLimited1_CSTATE;    /* '<S431>/Integrator Limited1' */
  real_T IntegratorLimited_CSTATE;     /* '<S431>/Integrator Limited' */
  real_T Integrator6_CSTATE;           /* '<S432>/Integrator6' */
  real_T Integrator8_CSTATE;           /* '<S432>/Integrator8' */
  real_T Integrator10_CSTATE;          /* '<S432>/Integrator10' */
  real_T Integrator6_CSTATE_h;         /* '<S431>/Integrator6' */
  real_T Integrator8_CSTATE_g;         /* '<S431>/Integrator8' */
  real_T Integrator10_CSTATE_g;        /* '<S431>/Integrator10' */
  real_T Integrator_CSTATE_b[3];       /* '<S29>/Integrator' */
  real_T Integrator_CSTATE_ak[3];      /* '<S40>/Integrator' */
  real_T Integrator_CSTATE_ar[3];      /* '<S51>/Integrator' */
  real_T TransferFcn_CSTATE[13];       /* '<S229>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_f[13];     /* '<S230>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_a[13];     /* '<S231>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_i[13];     /* '<S232>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_n[13];     /* '<S233>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_iw[13];    /* '<S234>/Transfer Fcn' */
  real_T Filter_CSTATE;                /* '<S198>/Filter' */
  real_T Filter_CSTATE_f;              /* '<S146>/Filter' */
  real_T Filter_CSTATE_a;              /* '<S94>/Filter' */
  real_T TransferFcn_CSTATE_c[13];     /* '<S424>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_ab[13];    /* '<S425>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_h[13];     /* '<S426>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_cq[13];    /* '<S427>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_f5[13];    /* '<S428>/Transfer Fcn' */
  real_T TransferFcn_CSTATE_e[13];     /* '<S429>/Transfer Fcn' */
  real_T Filter_CSTATE_p;              /* '<S276>/Filter' */
  real_T Filter_CSTATE_k;              /* '<S328>/Filter' */
  real_T Filter_CSTATE_i;              /* '<S380>/Filter' */
  real_T Integrator_CSTATE_gq;         /* '<S99>/Integrator' */
  real_T Integrator_CSTATE_bb;         /* '<S151>/Integrator' */
  real_T Integrator_CSTATE_p;          /* '<S203>/Integrator' */
  real_T Integrator_CSTATE_l;          /* '<S281>/Integrator' */
  real_T Integrator_CSTATE_f;          /* '<S333>/Integrator' */
  real_T Integrator_CSTATE_e;          /* '<S385>/Integrator' */
} XDot_Bench49_T;

/* State disabled  */
typedef struct {
  boolean_T Integrator_CSTATE[4];      /* '<S411>/Integrator' */
  boolean_T Integrator_CSTATE_g[4];    /* '<S414>/Integrator' */
  boolean_T Integrator_CSTATE_m[4];    /* '<S417>/Integrator' */
  boolean_T TransferFcn1_CSTATE;       /* '<S428>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_f;     /* '<S424>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_f5;    /* '<S426>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_p;     /* '<S429>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_m;     /* '<S425>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_l;     /* '<S427>/Transfer Fcn1' */
  boolean_T Integrator7_CSTATE;        /* '<S432>/Integrator7' */
  boolean_T Integrator9_CSTATE;        /* '<S432>/Integrator9' */
  boolean_T Integrator11_CSTATE;       /* '<S432>/Integrator11' */
  boolean_T StateSpace_CSTATE[4];      /* '<S237>/State-Space' */
  boolean_T StateSpace_CSTATE_m[4];    /* '<S235>/State-Space' */
  boolean_T StateSpace_CSTATE_n[4];    /* '<S236>/State-Space' */
  boolean_T TransferFcn1_CSTATE_k;     /* '<S233>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_pg;    /* '<S231>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_kg;    /* '<S229>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_d;     /* '<S234>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_ft;    /* '<S232>/Transfer Fcn1' */
  boolean_T TransferFcn1_CSTATE_ks;    /* '<S230>/Transfer Fcn1' */
  boolean_T Integrator_CSTATE_n[3];    /* '<S18>/Integrator' */
  boolean_T Integrator_CSTATE_a[3];    /* '<S16>/Integrator' */
  boolean_T IntegratorLimited2_CSTATE; /* '<S431>/Integrator Limited2' */
  boolean_T IntegratorLimited1_CSTATE; /* '<S431>/Integrator Limited1' */
  boolean_T IntegratorLimited_CSTATE;  /* '<S431>/Integrator Limited' */
  boolean_T Integrator6_CSTATE;        /* '<S432>/Integrator6' */
  boolean_T Integrator8_CSTATE;        /* '<S432>/Integrator8' */
  boolean_T Integrator10_CSTATE;       /* '<S432>/Integrator10' */
  boolean_T Integrator6_CSTATE_h;      /* '<S431>/Integrator6' */
  boolean_T Integrator8_CSTATE_g;      /* '<S431>/Integrator8' */
  boolean_T Integrator10_CSTATE_g;     /* '<S431>/Integrator10' */
  boolean_T Integrator_CSTATE_b[3];    /* '<S29>/Integrator' */
  boolean_T Integrator_CSTATE_ak[3];   /* '<S40>/Integrator' */
  boolean_T Integrator_CSTATE_ar[3];   /* '<S51>/Integrator' */
  boolean_T TransferFcn_CSTATE[13];    /* '<S229>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_f[13];  /* '<S230>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_a[13];  /* '<S231>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_i[13];  /* '<S232>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_n[13];  /* '<S233>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_iw[13]; /* '<S234>/Transfer Fcn' */
  boolean_T Filter_CSTATE;             /* '<S198>/Filter' */
  boolean_T Filter_CSTATE_f;           /* '<S146>/Filter' */
  boolean_T Filter_CSTATE_a;           /* '<S94>/Filter' */
  boolean_T TransferFcn_CSTATE_c[13];  /* '<S424>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_ab[13]; /* '<S425>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_h[13];  /* '<S426>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_cq[13]; /* '<S427>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_f5[13]; /* '<S428>/Transfer Fcn' */
  boolean_T TransferFcn_CSTATE_e[13];  /* '<S429>/Transfer Fcn' */
  boolean_T Filter_CSTATE_p;           /* '<S276>/Filter' */
  boolean_T Filter_CSTATE_k;           /* '<S328>/Filter' */
  boolean_T Filter_CSTATE_i;           /* '<S380>/Filter' */
  boolean_T Integrator_CSTATE_gq;      /* '<S99>/Integrator' */
  boolean_T Integrator_CSTATE_bb;      /* '<S151>/Integrator' */
  boolean_T Integrator_CSTATE_p;       /* '<S203>/Integrator' */
  boolean_T Integrator_CSTATE_l;       /* '<S281>/Integrator' */
  boolean_T Integrator_CSTATE_f;       /* '<S333>/Integrator' */
  boolean_T Integrator_CSTATE_e;       /* '<S385>/Integrator' */
} XDis_Bench49_T;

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
  real_T pooled20[5];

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
  real_T pooled25[13];

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S229>/Transfer Fcn'
   *   '<S231>/Transfer Fcn'
   *   '<S233>/Transfer Fcn'
   *   '<S424>/Transfer Fcn'
   *   '<S426>/Transfer Fcn'
   *   '<S428>/Transfer Fcn'
   */
  real_T pooled26[13];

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

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S230>/Transfer Fcn'
   *   '<S232>/Transfer Fcn'
   *   '<S234>/Transfer Fcn'
   *   '<S425>/Transfer Fcn'
   *   '<S427>/Transfer Fcn'
   *   '<S429>/Transfer Fcn'
   */
  real_T pooled29[13];

  /* Pooled Parameter (Mixed Expressions)
   * Referenced by:
   *   '<S235>/State-Space'
   *   '<S236>/State-Space'
   *   '<S237>/State-Space'
   */
  uint32_T pooled37[5];
} ConstP_Bench49_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T LogOmega[3];                  /* '<Root>/LogOmega' */
  real_T LogTheta[3];                  /* '<Root>/LogTheta' */
  real_T LogU[4];                      /* '<Root>/LogU' */
} ExtY_Bench49_T;

/* Real-time Model Data Structure */
struct tag_RTM_Bench49_T {
  const char_T *errorStatus;
  RTWSolverInfo solverInfo;
  X_Bench49_T *contStates;
  int_T *periodicContStateIndices;
  real_T *periodicContStateRanges;
  real_T *derivs;
  XDis_Bench49_T *contStateDisabled;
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
extern B_Bench49_T Bench49_B;

/* Continuous states (default storage) */
extern X_Bench49_T Bench49_X;

/* Disabled states (default storage) */
extern XDis_Bench49_T Bench49_XDis;

/* Block states (default storage) */
extern DW_Bench49_T Bench49_DW;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_Bench49_T Bench49_Y;

/* Constant parameters (default storage) */
extern const ConstP_Bench49_T Bench49_ConstP;

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern real_T dist49;                  /* Variable: dist49
                                        * Referenced by: '<Root>/dist49_scale'
                                        */
extern real_T noise49;                 /* Variable: noise49
                                        * Referenced by: '<Root>/noise49_scale'
                                        */
extern real_T plantScale44;            /* Variable: plantScale44
                                        * Referenced by: '<S5>/Constant'
                                        */
extern real_T power_mu;                /* Variable: power_mu
                                        * Referenced by:
                                        *   '<S16>/Constant6'
                                        *   '<S18>/Constant6'
                                        */

/* Model entry point functions */
extern void Bench49_initialize(void);
extern void Bench49_step(void);
extern void Bench49_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Bench49_T *const Bench49_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<Root>/To Workspace1' : Unused code path elimination
 * Block '<Root>/To Workspace2' : Unused code path elimination
 * Block '<Root>/To Workspace3' : Unused code path elimination
 * Block '<S4>/Scope' : Unused code path elimination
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
 * '<Root>' : 'Bench49'
 * '<S1>'   : 'Bench49/Band-Limited White Noise'
 * '<S2>'   : 'Bench49/Subsystem2'
 * '<S3>'   : 'Bench49/InspectionPath'
 * '<S4>'   : 'Bench49/Proposed'
 * '<S5>'   : 'Bench49/Plant'
 * '<S6>'   : 'Bench49/Subsystem2/MATLAB Function'
 * '<S7>'   : 'Bench49/InspectionPath/Circle'
 * '<S8>'   : 'Bench49/Proposed/Subsystem'
 * '<S9>'   : 'Bench49/Proposed/Subsystem1'
 * '<S10>'  : 'Bench49/Proposed/Subsystem2'
 * '<S11>'  : 'Bench49/Proposed/InnerLoop'
 * '<S12>'  : 'Bench49/Proposed/OuterLoop'
 * '<S13>'  : 'Bench49/Proposed/Subsystem/Subsystem'
 * '<S14>'  : 'Bench49/Proposed/Subsystem/Subsystem/Subsystem2'
 * '<S15>'  : 'Bench49/Proposed/Subsystem/Subsystem/Subsystem3'
 * '<S16>'  : 'Bench49/Proposed/Subsystem/Subsystem/Subsystem2/Subsystem1'
 * '<S17>'  : 'Bench49/Proposed/Subsystem/Subsystem/Subsystem2/Subsystem1/MATLAB Function'
 * '<S18>'  : 'Bench49/Proposed/Subsystem/Subsystem/Subsystem3/Subsystem1'
 * '<S19>'  : 'Bench49/Proposed/Subsystem/Subsystem/Subsystem3/Subsystem1/MATLAB Function'
 * '<S20>'  : 'Bench49/Proposed/Subsystem1/Subsystem'
 * '<S21>'  : 'Bench49/Proposed/Subsystem2/ControlEffectiveness'
 * '<S22>'  : 'Bench49/Proposed/Subsystem2/RotorAllocation'
 * '<S23>'  : 'Bench49/Proposed/InnerLoop/ADRC'
 * '<S24>'  : 'Bench49/Proposed/InnerLoop/PID'
 * '<S25>'  : 'Bench49/Proposed/InnerLoop/Subsystem1'
 * '<S26>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller'
 * '<S27>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller1'
 * '<S28>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller2'
 * '<S29>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller/Linear extended state observer'
 * '<S30>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller/Observer output'
 * '<S31>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller/State feedback robust controller'
 * '<S32>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller/Linear extended state observer/Linear extended state observer'
 * '<S33>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller/Observer output/Only estimated total disturbance'
 * '<S34>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller/Observer output/Only estimated total disturbance/Last element of estimated extended state'
 * '<S35>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller/State feedback robust controller/Dead time'
 * '<S36>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller/State feedback robust controller/Extended state feedback robust controller'
 * '<S37>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller/State feedback robust controller/Saturation'
 * '<S38>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller/State feedback robust controller/Dead time/Dead time off'
 * '<S39>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller/State feedback robust controller/Saturation/Saturation off'
 * '<S40>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller1/Linear extended state observer'
 * '<S41>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller1/Observer output'
 * '<S42>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller1/State feedback robust controller'
 * '<S43>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller1/Linear extended state observer/Linear extended state observer'
 * '<S44>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller1/Observer output/Only estimated total disturbance'
 * '<S45>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller1/Observer output/Only estimated total disturbance/Last element of estimated extended state'
 * '<S46>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller1/State feedback robust controller/Dead time'
 * '<S47>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller1/State feedback robust controller/Extended state feedback robust controller'
 * '<S48>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller1/State feedback robust controller/Saturation'
 * '<S49>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller1/State feedback robust controller/Dead time/Dead time off'
 * '<S50>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller1/State feedback robust controller/Saturation/Saturation off'
 * '<S51>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller2/Linear extended state observer'
 * '<S52>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller2/Observer output'
 * '<S53>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller2/State feedback robust controller'
 * '<S54>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller2/Linear extended state observer/Linear extended state observer'
 * '<S55>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller2/Observer output/Only estimated total disturbance'
 * '<S56>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller2/Observer output/Only estimated total disturbance/Last element of estimated extended state'
 * '<S57>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller2/State feedback robust controller/Dead time'
 * '<S58>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller2/State feedback robust controller/Extended state feedback robust controller'
 * '<S59>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller2/State feedback robust controller/Saturation'
 * '<S60>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller2/State feedback robust controller/Dead time/Dead time off'
 * '<S61>'  : 'Bench49/Proposed/InnerLoop/ADRC/ADRC controller2/State feedback robust controller/Saturation/Saturation off'
 * '<S62>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller'
 * '<S63>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller1'
 * '<S64>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller2'
 * '<S65>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Anti-windup'
 * '<S66>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/D Gain'
 * '<S67>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/External Derivative'
 * '<S68>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Filter'
 * '<S69>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Filter ICs'
 * '<S70>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/I Gain'
 * '<S71>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Ideal P Gain'
 * '<S72>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Ideal P Gain Fdbk'
 * '<S73>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Integrator'
 * '<S74>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Integrator ICs'
 * '<S75>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/N Copy'
 * '<S76>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/N Gain'
 * '<S77>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/P Copy'
 * '<S78>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Parallel P Gain'
 * '<S79>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Reset Signal'
 * '<S80>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Saturation'
 * '<S81>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Saturation Fdbk'
 * '<S82>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Sum'
 * '<S83>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Sum Fdbk'
 * '<S84>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Tracking Mode'
 * '<S85>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Tracking Mode Sum'
 * '<S86>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Tsamp - Integral'
 * '<S87>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Tsamp - Ngain'
 * '<S88>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/postSat Signal'
 * '<S89>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/preInt Signal'
 * '<S90>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/preSat Signal'
 * '<S91>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Anti-windup/Passthrough'
 * '<S92>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/D Gain/Internal Parameters'
 * '<S93>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/External Derivative/Error'
 * '<S94>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Filter/Cont. Filter'
 * '<S95>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Filter ICs/Internal IC - Filter'
 * '<S96>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/I Gain/Internal Parameters'
 * '<S97>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Ideal P Gain/Passthrough'
 * '<S98>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Ideal P Gain Fdbk/Disabled'
 * '<S99>'  : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Integrator/Continuous'
 * '<S100>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Integrator ICs/Internal IC'
 * '<S101>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/N Copy/Disabled'
 * '<S102>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/N Gain/Internal Parameters'
 * '<S103>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/P Copy/Disabled'
 * '<S104>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Parallel P Gain/Internal Parameters'
 * '<S105>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Reset Signal/Disabled'
 * '<S106>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Saturation/Passthrough'
 * '<S107>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Saturation Fdbk/Disabled'
 * '<S108>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Sum/Sum_PID'
 * '<S109>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Sum Fdbk/Disabled'
 * '<S110>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Tracking Mode/Disabled'
 * '<S111>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Tracking Mode Sum/Passthrough'
 * '<S112>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Tsamp - Integral/TsSignalSpecification'
 * '<S113>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/Tsamp - Ngain/Passthrough'
 * '<S114>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/postSat Signal/Forward_Path'
 * '<S115>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/preInt Signal/Internal PreInt'
 * '<S116>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller/preSat Signal/Forward_Path'
 * '<S117>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Anti-windup'
 * '<S118>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/D Gain'
 * '<S119>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/External Derivative'
 * '<S120>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Filter'
 * '<S121>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Filter ICs'
 * '<S122>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/I Gain'
 * '<S123>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Ideal P Gain'
 * '<S124>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Ideal P Gain Fdbk'
 * '<S125>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Integrator'
 * '<S126>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Integrator ICs'
 * '<S127>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/N Copy'
 * '<S128>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/N Gain'
 * '<S129>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/P Copy'
 * '<S130>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Parallel P Gain'
 * '<S131>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Reset Signal'
 * '<S132>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Saturation'
 * '<S133>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Saturation Fdbk'
 * '<S134>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Sum'
 * '<S135>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Sum Fdbk'
 * '<S136>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Tracking Mode'
 * '<S137>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Tracking Mode Sum'
 * '<S138>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Tsamp - Integral'
 * '<S139>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Tsamp - Ngain'
 * '<S140>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/postSat Signal'
 * '<S141>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/preInt Signal'
 * '<S142>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/preSat Signal'
 * '<S143>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Anti-windup/Passthrough'
 * '<S144>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/D Gain/Internal Parameters'
 * '<S145>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/External Derivative/Error'
 * '<S146>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Filter/Cont. Filter'
 * '<S147>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Filter ICs/Internal IC - Filter'
 * '<S148>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/I Gain/Internal Parameters'
 * '<S149>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Ideal P Gain/Passthrough'
 * '<S150>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Ideal P Gain Fdbk/Disabled'
 * '<S151>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Integrator/Continuous'
 * '<S152>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Integrator ICs/Internal IC'
 * '<S153>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/N Copy/Disabled'
 * '<S154>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/N Gain/Internal Parameters'
 * '<S155>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/P Copy/Disabled'
 * '<S156>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Parallel P Gain/Internal Parameters'
 * '<S157>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Reset Signal/Disabled'
 * '<S158>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Saturation/Passthrough'
 * '<S159>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Saturation Fdbk/Disabled'
 * '<S160>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Sum/Sum_PID'
 * '<S161>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Sum Fdbk/Disabled'
 * '<S162>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Tracking Mode/Disabled'
 * '<S163>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Tracking Mode Sum/Passthrough'
 * '<S164>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Tsamp - Integral/TsSignalSpecification'
 * '<S165>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/Tsamp - Ngain/Passthrough'
 * '<S166>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/postSat Signal/Forward_Path'
 * '<S167>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/preInt Signal/Internal PreInt'
 * '<S168>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller1/preSat Signal/Forward_Path'
 * '<S169>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Anti-windup'
 * '<S170>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/D Gain'
 * '<S171>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/External Derivative'
 * '<S172>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Filter'
 * '<S173>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Filter ICs'
 * '<S174>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/I Gain'
 * '<S175>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Ideal P Gain'
 * '<S176>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Ideal P Gain Fdbk'
 * '<S177>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Integrator'
 * '<S178>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Integrator ICs'
 * '<S179>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/N Copy'
 * '<S180>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/N Gain'
 * '<S181>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/P Copy'
 * '<S182>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Parallel P Gain'
 * '<S183>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Reset Signal'
 * '<S184>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Saturation'
 * '<S185>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Saturation Fdbk'
 * '<S186>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Sum'
 * '<S187>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Sum Fdbk'
 * '<S188>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Tracking Mode'
 * '<S189>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Tracking Mode Sum'
 * '<S190>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Tsamp - Integral'
 * '<S191>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Tsamp - Ngain'
 * '<S192>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/postSat Signal'
 * '<S193>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/preInt Signal'
 * '<S194>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/preSat Signal'
 * '<S195>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Anti-windup/Passthrough'
 * '<S196>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/D Gain/Internal Parameters'
 * '<S197>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/External Derivative/Error'
 * '<S198>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Filter/Cont. Filter'
 * '<S199>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Filter ICs/Internal IC - Filter'
 * '<S200>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/I Gain/Internal Parameters'
 * '<S201>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Ideal P Gain/Passthrough'
 * '<S202>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Ideal P Gain Fdbk/Disabled'
 * '<S203>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Integrator/Continuous'
 * '<S204>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Integrator ICs/Internal IC'
 * '<S205>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/N Copy/Disabled'
 * '<S206>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/N Gain/Internal Parameters'
 * '<S207>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/P Copy/Disabled'
 * '<S208>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Parallel P Gain/Internal Parameters'
 * '<S209>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Reset Signal/Disabled'
 * '<S210>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Saturation/Passthrough'
 * '<S211>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Saturation Fdbk/Disabled'
 * '<S212>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Sum/Sum_PID'
 * '<S213>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Sum Fdbk/Disabled'
 * '<S214>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Tracking Mode/Disabled'
 * '<S215>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Tracking Mode Sum/Passthrough'
 * '<S216>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Tsamp - Integral/TsSignalSpecification'
 * '<S217>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/Tsamp - Ngain/Passthrough'
 * '<S218>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/postSat Signal/Forward_Path'
 * '<S219>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/preInt Signal/Internal PreInt'
 * '<S220>' : 'Bench49/Proposed/InnerLoop/PID/PID Controller2/preSat Signal/Forward_Path'
 * '<S221>' : 'Bench49/Proposed/InnerLoop/Subsystem1/MATLAB Function3'
 * '<S222>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem1'
 * '<S223>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem2'
 * '<S224>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem1/MATLAB Function'
 * '<S225>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem'
 * '<S226>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem1'
 * '<S227>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem2'
 * '<S228>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem4'
 * '<S229>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem1/Fractional operator'
 * '<S230>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem1/Fractional operator1'
 * '<S231>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem2/Fractional operator'
 * '<S232>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem2/Fractional operator1'
 * '<S233>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem4/Fractional operator'
 * '<S234>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem1/Subsystem/Subsystem4/Fractional operator1'
 * '<S235>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem2/Subsystem1'
 * '<S236>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem2/Subsystem2'
 * '<S237>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem2/Subsystem3'
 * '<S238>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem2/Subsystem1/MATLAB Function2'
 * '<S239>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem2/Subsystem2/MATLAB Function2'
 * '<S240>' : 'Bench49/Proposed/InnerLoop/Subsystem1/Subsystem2/Subsystem3/MATLAB Function2'
 * '<S241>' : 'Bench49/Proposed/OuterLoop/MATLAB Function1'
 * '<S242>' : 'Bench49/Proposed/OuterLoop/PID'
 * '<S243>' : 'Bench49/Proposed/OuterLoop/ProposedController1'
 * '<S244>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller'
 * '<S245>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1'
 * '<S246>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2'
 * '<S247>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Anti-windup'
 * '<S248>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/D Gain'
 * '<S249>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/External Derivative'
 * '<S250>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Filter'
 * '<S251>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Filter ICs'
 * '<S252>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/I Gain'
 * '<S253>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Ideal P Gain'
 * '<S254>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Ideal P Gain Fdbk'
 * '<S255>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Integrator'
 * '<S256>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Integrator ICs'
 * '<S257>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/N Copy'
 * '<S258>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/N Gain'
 * '<S259>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/P Copy'
 * '<S260>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Parallel P Gain'
 * '<S261>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Reset Signal'
 * '<S262>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Saturation'
 * '<S263>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Saturation Fdbk'
 * '<S264>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Sum'
 * '<S265>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Sum Fdbk'
 * '<S266>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Tracking Mode'
 * '<S267>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Tracking Mode Sum'
 * '<S268>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Tsamp - Integral'
 * '<S269>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Tsamp - Ngain'
 * '<S270>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/postSat Signal'
 * '<S271>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/preInt Signal'
 * '<S272>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/preSat Signal'
 * '<S273>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Anti-windup/Passthrough'
 * '<S274>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/D Gain/Internal Parameters'
 * '<S275>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/External Derivative/Error'
 * '<S276>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Filter/Cont. Filter'
 * '<S277>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Filter ICs/Internal IC - Filter'
 * '<S278>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/I Gain/Internal Parameters'
 * '<S279>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Ideal P Gain/Passthrough'
 * '<S280>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Ideal P Gain Fdbk/Disabled'
 * '<S281>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Integrator/Continuous'
 * '<S282>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Integrator ICs/Internal IC'
 * '<S283>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/N Copy/Disabled'
 * '<S284>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/N Gain/Internal Parameters'
 * '<S285>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/P Copy/Disabled'
 * '<S286>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Parallel P Gain/Internal Parameters'
 * '<S287>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Reset Signal/Disabled'
 * '<S288>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Saturation/Passthrough'
 * '<S289>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Saturation Fdbk/Disabled'
 * '<S290>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Sum/Sum_PID'
 * '<S291>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Sum Fdbk/Disabled'
 * '<S292>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Tracking Mode/Disabled'
 * '<S293>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Tracking Mode Sum/Passthrough'
 * '<S294>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Tsamp - Integral/TsSignalSpecification'
 * '<S295>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/Tsamp - Ngain/Passthrough'
 * '<S296>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/postSat Signal/Forward_Path'
 * '<S297>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/preInt Signal/Internal PreInt'
 * '<S298>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller/preSat Signal/Forward_Path'
 * '<S299>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Anti-windup'
 * '<S300>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/D Gain'
 * '<S301>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/External Derivative'
 * '<S302>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Filter'
 * '<S303>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Filter ICs'
 * '<S304>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/I Gain'
 * '<S305>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Ideal P Gain'
 * '<S306>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Ideal P Gain Fdbk'
 * '<S307>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Integrator'
 * '<S308>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Integrator ICs'
 * '<S309>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/N Copy'
 * '<S310>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/N Gain'
 * '<S311>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/P Copy'
 * '<S312>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Parallel P Gain'
 * '<S313>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Reset Signal'
 * '<S314>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Saturation'
 * '<S315>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Saturation Fdbk'
 * '<S316>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Sum'
 * '<S317>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Sum Fdbk'
 * '<S318>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Tracking Mode'
 * '<S319>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Tracking Mode Sum'
 * '<S320>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Tsamp - Integral'
 * '<S321>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Tsamp - Ngain'
 * '<S322>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/postSat Signal'
 * '<S323>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/preInt Signal'
 * '<S324>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/preSat Signal'
 * '<S325>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Anti-windup/Passthrough'
 * '<S326>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/D Gain/Internal Parameters'
 * '<S327>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/External Derivative/Error'
 * '<S328>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Filter/Cont. Filter'
 * '<S329>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Filter ICs/Internal IC - Filter'
 * '<S330>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/I Gain/Internal Parameters'
 * '<S331>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Ideal P Gain/Passthrough'
 * '<S332>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Ideal P Gain Fdbk/Disabled'
 * '<S333>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Integrator/Continuous'
 * '<S334>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Integrator ICs/Internal IC'
 * '<S335>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/N Copy/Disabled'
 * '<S336>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/N Gain/Internal Parameters'
 * '<S337>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/P Copy/Disabled'
 * '<S338>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Parallel P Gain/Internal Parameters'
 * '<S339>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Reset Signal/Disabled'
 * '<S340>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Saturation/Passthrough'
 * '<S341>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Saturation Fdbk/Disabled'
 * '<S342>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Sum/Sum_PID'
 * '<S343>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Sum Fdbk/Disabled'
 * '<S344>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Tracking Mode/Disabled'
 * '<S345>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Tracking Mode Sum/Passthrough'
 * '<S346>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Tsamp - Integral/TsSignalSpecification'
 * '<S347>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/Tsamp - Ngain/Passthrough'
 * '<S348>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/postSat Signal/Forward_Path'
 * '<S349>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/preInt Signal/Internal PreInt'
 * '<S350>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller1/preSat Signal/Forward_Path'
 * '<S351>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Anti-windup'
 * '<S352>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/D Gain'
 * '<S353>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/External Derivative'
 * '<S354>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Filter'
 * '<S355>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Filter ICs'
 * '<S356>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/I Gain'
 * '<S357>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Ideal P Gain'
 * '<S358>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Ideal P Gain Fdbk'
 * '<S359>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Integrator'
 * '<S360>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Integrator ICs'
 * '<S361>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/N Copy'
 * '<S362>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/N Gain'
 * '<S363>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/P Copy'
 * '<S364>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Parallel P Gain'
 * '<S365>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Reset Signal'
 * '<S366>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Saturation'
 * '<S367>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Saturation Fdbk'
 * '<S368>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Sum'
 * '<S369>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Sum Fdbk'
 * '<S370>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Tracking Mode'
 * '<S371>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Tracking Mode Sum'
 * '<S372>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Tsamp - Integral'
 * '<S373>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Tsamp - Ngain'
 * '<S374>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/postSat Signal'
 * '<S375>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/preInt Signal'
 * '<S376>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/preSat Signal'
 * '<S377>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Anti-windup/Passthrough'
 * '<S378>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/D Gain/Internal Parameters'
 * '<S379>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/External Derivative/Error'
 * '<S380>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Filter/Cont. Filter'
 * '<S381>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Filter ICs/Internal IC - Filter'
 * '<S382>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/I Gain/Internal Parameters'
 * '<S383>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Ideal P Gain/Passthrough'
 * '<S384>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Ideal P Gain Fdbk/Disabled'
 * '<S385>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Integrator/Continuous'
 * '<S386>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Integrator ICs/Internal IC'
 * '<S387>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/N Copy/Disabled'
 * '<S388>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/N Gain/Internal Parameters'
 * '<S389>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/P Copy/Disabled'
 * '<S390>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Parallel P Gain/Internal Parameters'
 * '<S391>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Reset Signal/Disabled'
 * '<S392>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Saturation/Passthrough'
 * '<S393>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Saturation Fdbk/Disabled'
 * '<S394>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Sum/Sum_PID'
 * '<S395>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Sum Fdbk/Disabled'
 * '<S396>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Tracking Mode/Disabled'
 * '<S397>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Tracking Mode Sum/Passthrough'
 * '<S398>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Tsamp - Integral/TsSignalSpecification'
 * '<S399>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/Tsamp - Ngain/Passthrough'
 * '<S400>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/postSat Signal/Forward_Path'
 * '<S401>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/preInt Signal/Internal PreInt'
 * '<S402>' : 'Bench49/Proposed/OuterLoop/PID/PID Controller2/preSat Signal/Forward_Path'
 * '<S403>' : 'Bench49/Proposed/OuterLoop/ProposedController1/LESO'
 * '<S404>' : 'Bench49/Proposed/OuterLoop/ProposedController1/MATLAB Function2'
 * '<S405>' : 'Bench49/Proposed/OuterLoop/ProposedController1/Subsystem3'
 * '<S406>' : 'Bench49/Proposed/OuterLoop/ProposedController1/OuterLoop'
 * '<S407>' : 'Bench49/Proposed/OuterLoop/ProposedController1/LESO/Subsystem3'
 * '<S408>' : 'Bench49/Proposed/OuterLoop/ProposedController1/LESO/Subsystem4'
 * '<S409>' : 'Bench49/Proposed/OuterLoop/ProposedController1/LESO/Subsystem5'
 * '<S410>' : 'Bench49/Proposed/OuterLoop/ProposedController1/LESO/Subsystem3/MATLAB Function2'
 * '<S411>' : 'Bench49/Proposed/OuterLoop/ProposedController1/LESO/Subsystem3/Subsystem'
 * '<S412>' : 'Bench49/Proposed/OuterLoop/ProposedController1/LESO/Subsystem3/Subsystem/MATLAB Function'
 * '<S413>' : 'Bench49/Proposed/OuterLoop/ProposedController1/LESO/Subsystem4/MATLAB Function2'
 * '<S414>' : 'Bench49/Proposed/OuterLoop/ProposedController1/LESO/Subsystem4/Subsystem'
 * '<S415>' : 'Bench49/Proposed/OuterLoop/ProposedController1/LESO/Subsystem4/Subsystem/MATLAB Function'
 * '<S416>' : 'Bench49/Proposed/OuterLoop/ProposedController1/LESO/Subsystem5/MATLAB Function2'
 * '<S417>' : 'Bench49/Proposed/OuterLoop/ProposedController1/LESO/Subsystem5/Subsystem'
 * '<S418>' : 'Bench49/Proposed/OuterLoop/ProposedController1/LESO/Subsystem5/Subsystem/MATLAB Function'
 * '<S419>' : 'Bench49/Proposed/OuterLoop/ProposedController1/Subsystem3/MATLAB Function'
 * '<S420>' : 'Bench49/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem'
 * '<S421>' : 'Bench49/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem1'
 * '<S422>' : 'Bench49/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem2'
 * '<S423>' : 'Bench49/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem4'
 * '<S424>' : 'Bench49/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem1/Fractional operator'
 * '<S425>' : 'Bench49/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem1/Fractional operator1'
 * '<S426>' : 'Bench49/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem2/Fractional operator'
 * '<S427>' : 'Bench49/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem2/Fractional operator1'
 * '<S428>' : 'Bench49/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem4/Fractional operator'
 * '<S429>' : 'Bench49/Proposed/OuterLoop/ProposedController1/Subsystem3/Subsystem/Subsystem4/Fractional operator1'
 * '<S430>' : 'Bench49/Plant/MATLAB Function'
 * '<S431>' : 'Bench49/Plant/Subsystem'
 * '<S432>' : 'Bench49/Plant/Subsystem1'
 */
#endif                                 /* Bench49_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
