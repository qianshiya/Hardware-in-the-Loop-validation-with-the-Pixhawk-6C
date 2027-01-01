/*
 * File: R44circlenoise_private.h
 *
 * Code generated for Simulink model 'R44circlenoise'.
 *
 * Model version                  : 1.428
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Thu Dec 10 10:16:12 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef R44circlenoise_private_h_
#define R44circlenoise_private_h_
#include "rtwtypes.h"
#include "R44circlenoise_types.h"
#include "R44circlenoise.h"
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
extern void R44circlenoise_MATLABFunction(real_T rtu_a1, real_T rtu_a2, real_T
  rtu_a3, real_T rtu_b1, real_T rtu_b2, real_T rtu_b3, real_T rtu_mu, real_T
  rtu_k1, real_T rtu_k2, real_T rtu_k3, const real_T rtu_x[3], real_T rtu_f,
  real_T rty_dx[3]);
extern void R44circlenoise_u(real_T rtu_w1, real_T rtu_w2, real_T rtu_w3, real_T
  rtu_w4, real_T *rty_w1_, real_T *rty_w2_, real_T *rty_w3_, real_T *rty_w4_);
extern void R44circlenoise_u_b(real_T rtu_u, real_T rtu_u_i, real_T rtu_u_b,
  real_T rtu_u_o, real_T *rty_w1, real_T *rty_w2, real_T *rty_w3, real_T *rty_w4);
extern void R44_Linearextendedstateobserver(const real_T
  rtu_previousEstimatedExtendedSt[3], real_T rtu_controlError, real_T
  rtu_controlSignal, real_T rtu_externalInputGainParameter, real_T
  rtu_externalObserverBandwidth, real_T rty_estimatedExtendedStateDeriv[3],
  real_T rtp_inputGainParameter, real_T rtp_observerBandwidth);
extern void Lastelementofestimatedextendeds(const real_T rtu_u[3], real_T *rty_y);
extern void Extendedstatefeedbackrobustcont(real_T
  rtu_externalInputGainParameter, const real_T rtu_estimatedExtendedState[3],
  real_T rtu_externalControllerBandwidth, real_T *rty_controlSignal, real_T
  rtp_controllerBandwidth, real_T rtp_inputGainParameter);
extern void R44circlenoise_MATLABFunction1(real_T rtu_U_W, real_T rtu_U_W_i,
  real_T rtu_U_W_ig, real_T rtu_psi, real_T *rty_Td, real_T *rty_phi_d, real_T
  *rty_theta_d);
extern void R44circlenoise_MATLABFunction_i(real_T rtu_t, real_T *rty_y);
extern void R44circlenoise_u_a(real_T rtu_u, const real_T rtu_u_h[3], real_T
  *rty_w1, real_T *rty_w2, real_T *rty_w3, real_T *rty_w4);
extern void R44circlenoise_MATLABFunction2(const real_T rtu_u[4], real_T
  rtu_theta, real_T *rty_e);
extern void R44circlenois_MATLABFunction1_h(const real_T rtu_U_W[3], real_T
  rtu_psi, real_T *rty_Td, real_T *rty_phi_d, real_T *rty_theta_d);
extern void R44circlenoise_MATLABFunction_j(real_T rtu_w_W_o, const real_T
  rtu_x_hat[4], real_T rtu_u, real_T rtu_u_f, real_T rtu_b, real_T rty_dx_hat[4]);
extern void R44circlenoise_MATLABFunction_p(real_T rtu_U, const real_T rtu_U_h[3],
  real_T rtu_dW, real_T rtu_dW_a, real_T rtu_dW_g, real_T rtu_Theta, real_T
  rtu_Theta_f, real_T rtu_Theta_a, real_T rtu_dTheta, real_T rtu_dTheta_b,
  real_T rtu_dTheta_bg, real_T rtu_d, real_T rtu_error, real_T rty_ddW[3],
  real_T rty_ddTheta[3]);
extern void R44circlenois_MATLABFunction_in(real_T rtu_U, real_T rtu_U_o, real_T
  rtu_U_d, real_T rtu_U_h, real_T rtu_dW, real_T rtu_dW_m, real_T rtu_dW_l,
  real_T rtu_Theta, real_T rtu_Theta_o, real_T rtu_Theta_a, real_T rtu_dTheta,
  real_T rtu_dTheta_o, real_T rtu_dTheta_l, real_T rtu_d, real_T rtu_error,
  real_T rty_ddW[3], real_T rty_ddTheta[3]);

/* private model entry point functions */
extern void R44circlenoise_derivatives(void);

#endif                                 /* R44circlenoise_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
