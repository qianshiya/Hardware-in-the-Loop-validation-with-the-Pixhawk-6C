/*
 * File: cpp_code_private.h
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

#ifndef cpp_code_private_h_
#define cpp_code_private_h_
#include "rtwtypes.h"
#include "cpp_code_types.h"
#include "cpp_code.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"

/* Private macros used by the generated code to access rtModel */
#ifndef rtmIsMajorTimeStep
#define rtmIsMajorTimeStep(rtm)        (((rtm)->Timing.simTimeStep) == MAJOR_TIME_STEP)
#endif

#ifndef rtmIsMinorTimeStep
#define rtmIsMinorTimeStep(rtm)        (((rtm)->Timing.simTimeStep) == MINOR_TIME_STEP)
#endif

#ifndef rtmSetTPtr
#define rtmSetTPtr(rtm, val)           ((rtm)->Timing.t = (val))
#endif

extern real_T rt_powd_snf(real_T u0, real_T u1);
extern real_T rt_atan2d_snf(real_T u0, real_T u1);
extern void cpp_code_MATLABFunction(real_T rtu_a1, real_T rtu_a2, real_T rtu_a3,
  real_T rtu_b1, real_T rtu_b2, real_T rtu_b3, real_T rtu_mu, real_T rtu_k1,
  real_T rtu_k2, real_T rtu_k3, const real_T rtu_x[3], real_T rtu_f, real_T
  rty_dx[3]);
extern void cpp_Linearextendedstateobserver(const real_T
  rtu_previousEstimatedExtendedSt[3], real_T rtu_controlError, real_T
  rtu_controlSignal, real_T rtu_externalInputGainParameter, real_T
  rtu_externalObserverBandwidth, real_T rty_estimatedExtendedStateDeriv[3],
  real_T rtp_inputGainParameter, real_T rtp_observerBandwidth);
extern void Lastelementofestimatedextendeds(const real_T rtu_u[3], real_T *rty_y);
extern void Extendedstatefeedbackrobustcont(real_T
  rtu_externalInputGainParameter, const real_T rtu_estimatedExtendedState[3],
  real_T rtu_externalControllerBandwidth, real_T *rty_controlSignal, real_T
  rtp_controllerBandwidth, real_T rtp_inputGainParameter);
extern void cpp_code_MATLABFunction2(const real_T rtu_u[4], real_T rtu_theta,
  real_T *rty_e);
extern void cpp_code_MATLABFunction_n(real_T rtu_w_W_o, const real_T rtu_x_hat[4],
  real_T rtu_u, real_T rtu_u_j, real_T rtu_b, real_T rty_dx_hat[4]);

/* private model entry point functions */
extern void cpp_code_derivatives(void);

#endif                                 /* cpp_code_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
