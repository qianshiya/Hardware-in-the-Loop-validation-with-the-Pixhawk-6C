/*
 * File: Bench49_private.h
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

#ifndef Bench49_private_h_
#define Bench49_private_h_
#include "rtwtypes.h"
#include "Bench49_types.h"
#include "Bench49.h"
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
extern real_T rt_urand_Upu32_Yd_f_pw_snf(uint32_T *u);
extern real_T rt_nrand_Upu32_Yd_f_pw_snf(uint32_T *u);
extern void Bench49_MATLABFunction(real_T rtu_a1, real_T rtu_a2, real_T rtu_a3,
  real_T rtu_b1, real_T rtu_b2, real_T rtu_b3, real_T rtu_mu, real_T rtu_k1,
  real_T rtu_k2, real_T rtu_k3, const real_T rtu_x[3], real_T rtu_f, real_T
  rty_dx[3]);
extern void Ben_Linearextendedstateobserver(const real_T
  rtu_previousEstimatedExtendedSt[3], real_T rtu_controlError, real_T
  rtu_controlSignal, real_T rtu_externalInputGainParameter, real_T
  rtu_externalObserverBandwidth, real_T rty_estimatedExtendedStateDeriv[3],
  real_T rtp_inputGainParameter, real_T rtp_observerBandwidth);
extern void Lastelementofestimatedextendeds(const real_T rtu_u[3], real_T *rty_y);
extern void Extendedstatefeedbackrobustcont(real_T
  rtu_externalInputGainParameter, const real_T rtu_estimatedExtendedState[3],
  real_T rtu_externalControllerBandwidth, real_T *rty_controlSignal, real_T
  rtp_controllerBandwidth, real_T rtp_inputGainParameter);
extern void Bench49_MATLABFunction2(const real_T rtu_u[4], real_T rtu_theta,
  real_T *rty_e);
extern void Bench49_MATLABFunction_j(real_T rtu_w_W_o, const real_T rtu_x_hat[4],
  real_T rtu_u, real_T rtu_u_f, real_T rtu_b, real_T rty_dx_hat[4]);

/* private model entry point functions */
extern void Bench49_derivatives(void);

#endif                                 /* Bench49_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
