/*
 * File: Bench49.c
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

#include "../engine.h"
#include "Bench49.h"
#include "rtwtypes.h"
#include "Bench49_private.h"
#include <math.h>
#include "rt_nonfinite.h"
#include <string.h>
#include "rt_defines.h"

/* Exported block parameters */
real_T dist49 = 1.0;                   /* Variable: dist49
                                        * Referenced by: '<Root>/dist49_scale'
                                        */
real_T noise49 = 1.0;                  /* Variable: noise49
                                        * Referenced by: '<Root>/noise49_scale'
                                        */
real_T plantScale44 = 1.0;             /* Variable: plantScale44
                                        * Referenced by: '<S5>/Constant'
                                        */
real_T power_mu = 5.0;                 /* Variable: power_mu
                                        * Referenced by:
                                        *   '<S16>/Constant6'
                                        *   '<S18>/Constant6'
                                        */

/* Block signals (default storage) */
B_Bench49_T Bench49_B;

/* Continuous states */
X_Bench49_T Bench49_X;

/* Disabled State Vector */
XDis_Bench49_T Bench49_XDis;

/* Block states (default storage) */
DW_Bench49_T Bench49_DW;

/* External outputs (root outports fed by signals with default storage) */
ExtY_Bench49_T Bench49_Y;

/* Real-time model */
static RT_MODEL_Bench49_T Bench49_M_;
RT_MODEL_Bench49_T *const Bench49_M = &Bench49_M_;
static void rate_scheduler(void);

/*
 *         This function updates active task flag for each subrate.
 *         The function is called at model base rate, hence the
 *         generated code self-manages all its subrates.
 */
static void rate_scheduler(void)
{
  /* Compute which subrates run during the next base time step.  Subrates
   * are an integer multiple of the base rate counter.  Therefore, the subtask
   * counter is reset when it reaches its limit (zero means run).
   */
  (Bench49_M->Timing.TaskCounters.TID[2])++;
  if ((Bench49_M->Timing.TaskCounters.TID[2]) > 49) {/* Sample time: [0.005s, 0.0s] */
    Bench49_M->Timing.TaskCounters.TID[2] = 0;
  }

  (Bench49_M->Timing.TaskCounters.TID[3])++;
  if ((Bench49_M->Timing.TaskCounters.TID[3]) > 9999) {/* Sample time: [1.0s, 0.0s] */
    Bench49_M->Timing.TaskCounters.TID[3] = 0;
  }
}

/*
 * This function updates continuous states using the ODE4 fixed-step
 * solver algorithm
 */
static void rt_ertODEUpdateContinuousStates(RTWSolverInfo *si )
{
  time_T t = rtsiGetT(si);
  time_T tnew = rtsiGetSolverStopTime(si);
  time_T h = rtsiGetStepSize(si);
  real_T *x = rtsiGetContStates(si);
  ODE4_IntgData *id = (ODE4_IntgData *)rtsiGetSolverData(si);
  real_T *y = id->y;
  real_T *f0 = id->f[0];
  real_T *f1 = id->f[1];
  real_T *f2 = id->f[2];
  real_T *f3 = id->f[3];
  real_T temp;
  int_T i;
  int_T nXc = 231;
  rtsiSetSimTimeStep(si,MINOR_TIME_STEP);

  /* Save the state values at time t in y, we'll use x as ynew. */
  (void) memcpy(y, x,
                (uint_T)nXc*sizeof(real_T));

  /* Assumes that rtsiSetT and ModelOutputs are up-to-date */
  /* f0 = f(t,y) */
  rtsiSetdX(si, f0);
  Bench49_derivatives();

  /* f1 = f(t + (h/2), y + (h/2)*f0) */
  temp = 0.5 * h;
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (temp*f0[i]);
  }

  rtsiSetT(si, t + temp);
  rtsiSetdX(si, f1);
  Bench49_step();
  Bench49_derivatives();

  /* f2 = f(t + (h/2), y + (h/2)*f1) */
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (temp*f1[i]);
  }

  rtsiSetdX(si, f2);
  Bench49_step();
  Bench49_derivatives();

  /* f3 = f(t + h, y + h*f2) */
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (h*f2[i]);
  }

  rtsiSetT(si, tnew);
  rtsiSetdX(si, f3);
  Bench49_step();
  Bench49_derivatives();

  /* tnew = t + h
     ynew = y + (h/6)*(f0 + 2*f1 + 2*f2 + 2*f3) */
  temp = h / 6.0;
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + temp*(f0[i] + 2.0*f1[i] + 2.0*f2[i] + f3[i]);
  }


  /* Weighted velocities for the external position integrator. */
  const size_t axes[3] = {
      offsetof(X_Bench49_T,Integrator7_CSTATE)/sizeof(real_T),
      offsetof(X_Bench49_T,Integrator9_CSTATE)/sizeof(real_T),
      offsetof(X_Bench49_T,Integrator11_CSTATE)/sizeof(real_T)};
  for (int axis=0;axis<3;axis++){
      size_t idx=axes[axis];
      velocity49[axis]+=(f0[idx]+2*f1[idx]+2*f2[idx]+f3[idx])/6.0;
  }
  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);
}

real_T rt_powd_snf(real_T u0, real_T u1)
{
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else {
    real_T tmp;
    real_T tmp_0;
    tmp = fabs(u0);
    tmp_0 = fabs(u1);
    if (rtIsInf(u1)) {
      if (tmp == 1.0) {
        y = 1.0;
      } else if (tmp > 1.0) {
        if (u1 > 0.0) {
          y = (rtInf);
        } else {
          y = 0.0;
        }
      } else if (u1 > 0.0) {
        y = 0.0;
      } else {
        y = (rtInf);
      }
    } else if (tmp_0 == 0.0) {
      y = 1.0;
    } else if (tmp_0 == 1.0) {
      if (u1 > 0.0) {
        y = u0;
      } else {
        y = 1.0 / u0;
      }
    } else if (u1 == 2.0) {
      y = u0 * u0;
    } else if ((u1 == 0.5) && (u0 >= 0.0)) {
      y = sqrt(u0);
    } else if ((u0 < 0.0) && (u1 > floor(u1))) {
      y = (rtNaN);
    } else {
      y = pow(u0, u1);
    }
  }

  return y;
}

/*
 * Output and update for atomic system:
 *    '<S16>/MATLAB Function'
 *    '<S18>/MATLAB Function'
 */
void Bench49_MATLABFunction(real_T rtu_a1, real_T rtu_a2, real_T rtu_a3, real_T
  rtu_b1, real_T rtu_b2, real_T rtu_b3, real_T rtu_mu, real_T rtu_k1, real_T
  rtu_k2, real_T rtu_k3, const real_T rtu_x[3], real_T rtu_f, real_T rty_dx[3])
{
  real_T s;
  real_T tmp;
  s = rtu_x[0] - rtu_f;
  tmp = fabs(s);
  if (rtIsNaN(s)) {
    s = (rtNaN);
  } else if (s < 0.0) {
    s = -1.0;
  } else {
    s = (s > 0.0);
  }

  rty_dx[0] = rtu_x[1] - (rtu_mu * rt_powd_snf(tmp, rtu_b1) * s + rt_powd_snf
    (tmp, rtu_a1) * s) * rtu_k1;
  rty_dx[1] = rtu_x[2] - (rtu_mu * rt_powd_snf(tmp, rtu_b2) * s + rt_powd_snf
    (tmp, rtu_a2) * s) * rtu_k2;
  rty_dx[2] = (rtu_mu * rt_powd_snf(tmp, rtu_b3) * s + rt_powd_snf(tmp, rtu_a3) *
               s) * -rtu_k3;
}

/*
 * Output and update for atomic system:
 *    '<S29>/Linear extended state observer'
 *    '<S40>/Linear extended state observer'
 *    '<S51>/Linear extended state observer'
 */
void Ben_Linearextendedstateobserver(const real_T
  rtu_previousEstimatedExtendedSt[3], real_T rtu_controlError, real_T
  rtu_controlSignal, real_T rtu_externalInputGainParameter, real_T
  rtu_externalObserverBandwidth, real_T rty_estimatedExtendedStateDeriv[3],
  real_T rtp_inputGainParameter, real_T rtp_observerBandwidth)
{
  real_T c[4];
  real_T a;
  real_T a_0;
  real_T a_1;
  real_T b;
  real_T b_observerBandwidth;
  real_T tmp;
  int32_T j;
  int32_T k;
  static const int8_T a_2[9] = { 0, 0, 0, 1, 0, 0, 0, 1, 0 };

  if (rtu_externalObserverBandwidth == 0.0) {
    b_observerBandwidth = rtp_observerBandwidth;
  } else {
    b_observerBandwidth = rtu_externalObserverBandwidth;
  }

  c[0] = 1.0;
  b = rtu_controlError - rtu_previousEstimatedExtendedSt[0];
  a = 0.0;
  a_0 = 0.0;
  a_1 = 0.0;
  for (j = 0; j < 3; j++) {
    c[j + 1] = b_observerBandwidth * c[j];
    for (k = j + 1; k >= 2; k--) {
      c[k - 1] -= c[k - 2] * -b_observerBandwidth;
    }

    tmp = rtu_previousEstimatedExtendedSt[j];
    a += (real_T)a_2[3 * j] * tmp;
    a_0 += (real_T)a_2[3 * j + 1] * tmp;
    a_1 += (real_T)a_2[3 * j + 2] * tmp;
  }

  tmp = 0.0 * rtu_controlSignal;
  rty_estimatedExtendedStateDeriv[0] = (tmp + a) + c[1] * b;
  if (rtu_externalInputGainParameter == 0.0) {
    b_observerBandwidth = rtp_inputGainParameter;
  } else {
    b_observerBandwidth = rtu_externalInputGainParameter;
  }

  rty_estimatedExtendedStateDeriv[1] = (-b_observerBandwidth * rtu_controlSignal
    + a_0) + c[2] * b;
  rty_estimatedExtendedStateDeriv[2] = (tmp + a_1) + c[3] * b;
}

/*
 * Output and update for atomic system:
 *    '<S33>/Last element of estimated extended state'
 *    '<S44>/Last element of estimated extended state'
 *    '<S55>/Last element of estimated extended state'
 */
void Lastelementofestimatedextendeds(const real_T rtu_u[3], real_T *rty_y)
{
  *rty_y = rtu_u[2];
}

/*
 * Output and update for atomic system:
 *    '<S31>/Extended state feedback robust controller'
 *    '<S42>/Extended state feedback robust controller'
 *    '<S53>/Extended state feedback robust controller'
 */
void Extendedstatefeedbackrobustcont(real_T rtu_externalInputGainParameter,
  const real_T rtu_estimatedExtendedState[3], real_T
  rtu_externalControllerBandwidth, real_T *rty_controlSignal, real_T
  rtp_controllerBandwidth, real_T rtp_inputGainParameter)
{
  real_T extendedControllerGain[3];
  real_T b_controllerBandwidth;
  int32_T j;
  int32_T k;
  if (rtu_externalControllerBandwidth == 0.0) {
    b_controllerBandwidth = rtp_controllerBandwidth;
  } else {
    b_controllerBandwidth = rtu_externalControllerBandwidth;
  }

  extendedControllerGain[0] = 1.0;
  for (j = 0; j < 2; j++) {
    extendedControllerGain[j + 1] = b_controllerBandwidth *
      extendedControllerGain[j];
    for (k = j + 1; k >= 2; k--) {
      extendedControllerGain[1] -= -b_controllerBandwidth;
    }
  }

  if (rtu_externalInputGainParameter == 0.0) {
    b_controllerBandwidth = rtp_inputGainParameter;
  } else {
    b_controllerBandwidth = rtu_externalInputGainParameter;
  }

  *rty_controlSignal = ((rtu_estimatedExtendedState[0] * extendedControllerGain
    [2] + extendedControllerGain[1] * rtu_estimatedExtendedState[1]) +
                        rtu_estimatedExtendedState[2]) * (1.0 /
    b_controllerBandwidth);
}

/*
 * Output and update for atomic system:
 *    '<S235>/MATLAB Function2'
 *    '<S236>/MATLAB Function2'
 *    '<S237>/MATLAB Function2'
 */
void Bench49_MATLABFunction2(const real_T rtu_u[4], real_T rtu_theta, real_T
  *rty_e)
{
  *rty_e = rtu_theta - rtu_u[0];
}

/*
 * Output and update for atomic system:
 *    '<S411>/MATLAB Function'
 *    '<S414>/MATLAB Function'
 *    '<S417>/MATLAB Function'
 */
void Bench49_MATLABFunction_j(real_T rtu_w_W_o, const real_T rtu_x_hat[4],
  real_T rtu_u, real_T rtu_u_f, real_T rtu_b, real_T rty_dx_hat[4])
{
  real_T tmp[8];
  real_T rtu_u_0[2];
  real_T a_idx_0;
  real_T a_idx_1;
  real_T a_idx_2;
  real_T a_idx_3;
  real_T tmp_0;
  real_T tmp_1;
  real_T tmp_2;
  real_T tmp_3;
  real_T tmp_4;
  int32_T a_idx_0_tmp;
  int32_T i;
  static const int8_T a[16] = { 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0 };

  tmp[0] = 0.0;
  tmp[4] = 4.0 * rtu_w_W_o;
  tmp[1] = rtu_b;
  tmp[5] = rtu_w_W_o * rtu_w_W_o * 6.0;
  tmp[2] = 0.0;
  tmp[6] = 4.0 * rt_powd_snf(rtu_w_W_o, 3.0);
  tmp[3] = 0.0;
  tmp[7] = rt_powd_snf(rtu_w_W_o, 4.0);

  /* SignalConversion generated from: '<S412>/ SFunction ' */
  rtu_u_0[0] = rtu_u;
  rtu_u_0[1] = rtu_u_f;
  a_idx_0 = 0.0;
  a_idx_1 = 0.0;
  a_idx_2 = 0.0;
  a_idx_3 = 0.0;
  for (i = 0; i < 4; i++) {
    tmp_0 = rtu_x_hat[i];
    a_idx_0_tmp = i << 2;
    a_idx_0 += (real_T)a[a_idx_0_tmp] * tmp_0;
    a_idx_1 += (real_T)a[a_idx_0_tmp + 1] * tmp_0;
    a_idx_2 += (real_T)a[a_idx_0_tmp + 2] * tmp_0;
    a_idx_3 += (real_T)a[a_idx_0_tmp + 3] * tmp_0;
  }

  tmp_0 = 0.0;
  tmp_2 = 0.0;
  tmp_3 = 0.0;
  tmp_4 = 0.0;
  for (i = 0; i < 2; i++) {
    tmp_1 = rtu_u_0[i];
    a_idx_0_tmp = i << 2;
    tmp_0 += tmp[a_idx_0_tmp] * tmp_1;
    tmp_2 += tmp[a_idx_0_tmp + 1] * tmp_1;
    tmp_3 += tmp[a_idx_0_tmp + 2] * tmp_1;
    tmp_4 += tmp[a_idx_0_tmp + 3] * tmp_1;
  }

  rty_dx_hat[0] = a_idx_0 + tmp_0;
  rty_dx_hat[1] = a_idx_1 + tmp_2;
  rty_dx_hat[2] = a_idx_2 + tmp_3;
  rty_dx_hat[3] = a_idx_3 + tmp_4;
}

real_T rt_atan2d_snf(real_T u0, real_T u1)
{
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else if (rtIsInf(u0) && rtIsInf(u1)) {
    int32_T tmp;
    int32_T tmp_0;
    if (u0 > 0.0) {
      tmp = 1;
    } else {
      tmp = -1;
    }

    if (u1 > 0.0) {
      tmp_0 = 1;
    } else {
      tmp_0 = -1;
    }

    y = atan2(tmp, tmp_0);
  } else if (u1 == 0.0) {
    if (u0 > 0.0) {
      y = RT_PI / 2.0;
    } else if (u0 < 0.0) {
      y = -(RT_PI / 2.0);
    } else {
      y = 0.0;
    }
  } else {
    y = atan2(u0, u1);
  }

  return y;
}

real_T rt_urand_Upu32_Yd_f_pw_snf(uint32_T *u)
{
  uint32_T hi;
  uint32_T lo;

  /* Uniform random number generator (random number between 0 and 1)

     #define IA      16807                      magic multiplier = 7^5
     #define IM      2147483647                 modulus = 2^31-1
     #define IQ      127773                     IM div IA
     #define IR      2836                       IM modulo IA
     #define S       4.656612875245797e-10      reciprocal of 2^31-1
     test = IA * (seed % IQ) - IR * (seed/IQ)
     seed = test < 0 ? (test + IM) : test
     return (seed*S)
   */
  lo = *u % 127773U * 16807U;
  hi = *u / 127773U * 2836U;
  if (lo < hi) {
    *u = 2147483647U - (hi - lo);
  } else {
    *u = lo - hi;
  }

  return (real_T)*u * 4.6566128752457969E-10;
}

real_T rt_nrand_Upu32_Yd_f_pw_snf(uint32_T *u)
{
  real_T si;
  real_T sr;
  real_T y;

  /* Normal (Gaussian) random number generator */
  do {
    sr = 2.0 * rt_urand_Upu32_Yd_f_pw_snf(u) - 1.0;
    si = 2.0 * rt_urand_Upu32_Yd_f_pw_snf(u) - 1.0;
    si = sr * sr + si * si;
  } while (si > 1.0);

  y = sqrt(-2.0 * log(si) / si) * sr;
  return y;
}

/* Model step function */
void Bench49_step(void)
{
  real_T ddW_tmp[9];
  real_T rtb_StateSpace[4];
  real_T rtb_StateSpace_d[4];
  real_T rtb_StateSpace_hu[4];
  real_T ds[3];
  real_T ds_0[3];
  real_T rtb_TmpSignalConversionAtSFun_p[3];
  real_T rtb_s[3];
  real_T rtb_tau[3];
  real_T ct;
  real_T rtb_ddx_hope_idx_0;
  real_T rtb_ddx_hope_idx_0_tmp;
  real_T rtb_ddx_hope_idx_1;
  real_T rtb_ddx_hope_idx_2;
  real_T rtb_ds_idx_0;
  real_T rtb_ds_idx_1;
  real_T rtb_ds_idx_2;
  real_T rtb_dx_hope_idx_0;
  real_T rtb_dx_hope_idx_1;
  real_T rtb_dx_hope_idx_2;
  real_T rtb_x_hope_idx_0;
  real_T rtb_x_hope_idx_1;
  real_T rtb_x_hope_idx_2;
  real_T rtb_y_p;
  real_T tau;
  real_T tmp;
  int32_T i;
  static const real_T b_a[9] = { -0.005445, 0.0, -0.0, 0.0, -0.005445, 0.0, 0.0,
    0.0, -0.01089 };

  static const real_T c_a[9] = { 0.005445, -0.0, 0.0, -0.0, 0.005445, -0.0, -0.0,
    -0.0, 0.01089 };

  static const real_T d_a[9] = { 16.528925619834709, 0.0, 0.0, 0.0,
    16.528925619834709, 0.0, 0.0, 0.0, 8.2644628099173545 };

  static const real_T b[9] = { -16.528925619834709, -0.0, -0.0, -0.0,
    -16.528925619834709, -0.0, -0.0, -0.0, -8.2644628099173545 };

  static const real_T a[9] = { 183.65472910927457, 0.0, 0.0, 0.0,
    183.65472910927457, 0.0, 0.0, 0.0, 91.827364554637285 };

  int32_T rtb_ddx_hope_idx_0_tmp_tmp;
  int32_T tmp_0;
  if (rtmIsMajorTimeStep(Bench49_M)) {
    /* set solver stop time */
    rtsiSetSolverStopTime(&Bench49_M->solverInfo,((Bench49_M->Timing.clockTick0+
      1)*Bench49_M->Timing.stepSize0));
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(Bench49_M)) {
    Bench49_M->Timing.t[0] = rtsiGetT(&Bench49_M->solverInfo);
  }

  /* Clock: '<S2>/Clock' incorporates:
   *  Clock: '<S3>/Clock'
   */
  rtb_x_hope_idx_2 = Bench49_M->Timing.t[0];

  /* MATLAB Function: '<S2>/MATLAB Function' incorporates:
   *  Clock: '<S2>/Clock'
   */
  rtb_y_p = 0.4 * sin(rtb_x_hope_idx_2);

  /* MATLAB Function: '<S3>/Circle' */
  rtb_x_hope_idx_0 = 0.0;
  rtb_dx_hope_idx_0 = 0.0;
  rtb_ddx_hope_idx_0 = 0.0;
  rtb_x_hope_idx_1 = 0.0;
  rtb_dx_hope_idx_1 = 0.0;
  rtb_ddx_hope_idx_1 = 0.0;
  rtb_dx_hope_idx_2 = 0.0;
  rtb_ddx_hope_idx_2 = 0.0;
  if (rtb_x_hope_idx_2 < 5.0) {
    tau = rtb_x_hope_idx_2 / 5.0;
    ct = rt_powd_snf(tau, 3.0);
    rtb_ddx_hope_idx_0_tmp = rt_powd_snf(tau, 4.0);
    rtb_x_hope_idx_2 = ((10.0 * ct - 15.0 * rtb_ddx_hope_idx_0_tmp) + 6.0 *
                        rt_powd_snf(tau, 5.0)) * 10.0;
    rtb_ddx_hope_idx_2 = tau * tau;
    rtb_dx_hope_idx_2 = ((rtb_ddx_hope_idx_2 * 30.0 - 60.0 * ct) + 30.0 *
                         rtb_ddx_hope_idx_0_tmp) / 5.0 * 10.0;
    rtb_ddx_hope_idx_2 = ((60.0 * tau - rtb_ddx_hope_idx_2 * 180.0) + 120.0 * ct)
      / 25.0 * 10.0;
  } else if (rtb_x_hope_idx_2 < 20.0) {
    tau = (rtb_x_hope_idx_2 - 5.0) / 15.0;
    ct = rt_powd_snf(tau, 3.0);
    rtb_ddx_hope_idx_0_tmp = rt_powd_snf(tau, 4.0);
    rtb_x_hope_idx_0 = ((10.0 * ct - 15.0 * rtb_ddx_hope_idx_0_tmp) + 6.0 *
                        rt_powd_snf(tau, 5.0)) * 45.0;
    rtb_x_hope_idx_2 = 10.0;
    rtb_ds_idx_2 = tau * tau;
    rtb_dx_hope_idx_0 = ((rtb_ds_idx_2 * 30.0 - 60.0 * ct) + 30.0 *
                         rtb_ddx_hope_idx_0_tmp) / 15.0 * 45.0;
    rtb_ddx_hope_idx_0 = ((60.0 * tau - rtb_ds_idx_2 * 180.0) + 120.0 * ct) /
      225.0 * 45.0;
  } else if (rtb_x_hope_idx_2 < 25.0) {
    tau = (rtb_x_hope_idx_2 - 20.0) / 5.0;
    rtb_x_hope_idx_2 = rt_powd_snf(tau, 3.0);
    rtb_dx_hope_idx_1 = rt_powd_snf(tau, 4.0);
    rtb_x_hope_idx_1 = (1.0 - ((10.0 * rtb_x_hope_idx_2 - 15.0 *
      rtb_dx_hope_idx_1) + 6.0 * rt_powd_snf(tau, 5.0))) * 3.1415926535897931;
    rtb_x_hope_idx_0 = tau * tau;
    rtb_ddx_hope_idx_0 = ((rtb_x_hope_idx_0 * 30.0 - 60.0 * rtb_x_hope_idx_2) +
                          30.0 * rtb_dx_hope_idx_1) / 5.0 * -3.1415926535897931;
    rtb_ddx_hope_idx_1 = ((60.0 * tau - rtb_x_hope_idx_0 * 180.0) + 120.0 *
                          rtb_x_hope_idx_2) / 25.0 * -3.1415926535897931;
    rtb_dx_hope_idx_1 = sin(rtb_x_hope_idx_1);
    ct = cos(rtb_x_hope_idx_1);
    tau = 5.0 * ct;
    rtb_x_hope_idx_0 = tau + 50.0;
    rtb_x_hope_idx_1 = 5.0 * rtb_dx_hope_idx_1;
    rtb_x_hope_idx_2 = 10.0;
    rtb_ds_idx_2 = -5.0 * rtb_dx_hope_idx_1;
    rtb_dx_hope_idx_0 = rtb_ds_idx_2 * rtb_ddx_hope_idx_0;
    rtb_dx_hope_idx_1 = tau * rtb_ddx_hope_idx_0;
    rtb_ddx_hope_idx_0_tmp = rtb_ddx_hope_idx_0 * rtb_ddx_hope_idx_0;
    rtb_ddx_hope_idx_0 = -5.0 * ct * rtb_ddx_hope_idx_0_tmp - rtb_x_hope_idx_1 *
      rtb_ddx_hope_idx_1;
    rtb_ddx_hope_idx_1 = rtb_ds_idx_2 * rtb_ddx_hope_idx_0_tmp + tau *
      rtb_ddx_hope_idx_1;
  } else if (rtb_x_hope_idx_2 < 40.0) {
    tau = (rtb_x_hope_idx_2 - 25.0) / 15.0;
    ct = rt_powd_snf(tau, 3.0);
    rtb_ddx_hope_idx_0_tmp = rt_powd_snf(tau, 4.0);
    rtb_x_hope_idx_0 = ((10.0 * ct - 15.0 * rtb_ddx_hope_idx_0_tmp) + 6.0 *
                        rt_powd_snf(tau, 5.0)) * 45.0 + 55.0;
    rtb_x_hope_idx_2 = 10.0;
    rtb_ds_idx_2 = tau * tau;
    rtb_dx_hope_idx_0 = ((rtb_ds_idx_2 * 30.0 - 60.0 * ct) + 30.0 *
                         rtb_ddx_hope_idx_0_tmp) / 15.0 * 45.0;
    rtb_ddx_hope_idx_0 = ((60.0 * tau - rtb_ds_idx_2 * 180.0) + 120.0 * ct) /
      225.0 * 45.0;
  } else if (rtb_x_hope_idx_2 < 45.0) {
    rtb_x_hope_idx_0 = 100.0;
    rtb_x_hope_idx_2 = 10.0;
  } else if (rtb_x_hope_idx_2 <= 60.0) {
    tau = (rtb_x_hope_idx_2 - 45.0) / 15.0;
    rtb_x_hope_idx_1 = rt_powd_snf(tau, 3.0);
    rtb_dx_hope_idx_2 = rt_powd_snf(tau, 4.0);
    rtb_x_hope_idx_2 = (10.0 * rtb_x_hope_idx_1 - 15.0 * rtb_dx_hope_idx_2) +
      6.0 * rt_powd_snf(tau, 5.0);
    rtb_x_hope_idx_0 = tau * tau;
    rtb_dx_hope_idx_2 = ((rtb_x_hope_idx_0 * 30.0 - 60.0 * rtb_x_hope_idx_1) +
                         30.0 * rtb_dx_hope_idx_2) / 15.0;
    rtb_ddx_hope_idx_2 = ((60.0 * tau - rtb_x_hope_idx_0 * 180.0) + 120.0 *
                          rtb_x_hope_idx_1) / 225.0;
    rtb_x_hope_idx_1 = 0.9272952180016123 * rtb_x_hope_idx_2 +
      1.1071487177940904;
    rtb_ddx_hope_idx_0 = 0.9272952180016123 * rtb_dx_hope_idx_2;
    rtb_ddx_hope_idx_1 = 0.9272952180016123 * rtb_ddx_hope_idx_2;
    rtb_dx_hope_idx_1 = sin(rtb_x_hope_idx_1);
    ct = cos(rtb_x_hope_idx_1);
    tau = 111.80339887498948 * ct;
    rtb_x_hope_idx_0 = tau + 50.0;
    rtb_ds_idx_0 = 111.80339887498948 * rtb_dx_hope_idx_1;
    rtb_x_hope_idx_1 = rtb_ds_idx_0 - 100.0;
    rtb_ds_idx_2 = -111.80339887498948 * rtb_dx_hope_idx_1;
    rtb_dx_hope_idx_0 = rtb_ds_idx_2 * rtb_ddx_hope_idx_0;
    rtb_dx_hope_idx_1 = tau * rtb_ddx_hope_idx_0;
    rtb_ddx_hope_idx_0_tmp = rtb_ddx_hope_idx_0 * rtb_ddx_hope_idx_0;
    rtb_ddx_hope_idx_0 = -111.80339887498948 * ct * rtb_ddx_hope_idx_0_tmp -
      rtb_ds_idx_0 * rtb_ddx_hope_idx_1;
    rtb_ddx_hope_idx_1 = rtb_ds_idx_2 * rtb_ddx_hope_idx_0_tmp + tau *
      rtb_ddx_hope_idx_1;
    rtb_x_hope_idx_2 = (1.0 - rtb_x_hope_idx_2) * 10.0;
    rtb_dx_hope_idx_2 *= -10.0;
    rtb_ddx_hope_idx_2 *= -10.0;
  } else {
    rtb_x_hope_idx_2 = 0.0;
  }


  if (scenario49 < 6) {
    const double time = Bench49_M->Timing.t[0];
    const double sn = sin(0.4*time), cs = cos(0.4*time);
    rtb_x_hope_idx_0 = sn;
    rtb_dx_hope_idx_0 = 0.4*cs;
    if (scenario49 < 2) {
      rtb_x_hope_idx_1 = sn;
      rtb_x_hope_idx_2 = sn;
      rtb_dx_hope_idx_1 = rtb_dx_hope_idx_0;
      rtb_dx_hope_idx_2 = rtb_dx_hope_idx_0;
      rtb_ddx_hope_idx_0 = -0.16*sin(4.0*time);
      rtb_ddx_hope_idx_1 = rtb_ddx_hope_idx_0;
      rtb_ddx_hope_idx_2 = rtb_ddx_hope_idx_0;
    } else {
      rtb_x_hope_idx_1 = cs;
      rtb_x_hope_idx_2 = 0.1*time;
      rtb_dx_hope_idx_1 = -0.4*sn;
      rtb_dx_hope_idx_2 = 0.1;
      rtb_ddx_hope_idx_0 = -0.16000000000000003*sn;
      rtb_ddx_hope_idx_1 = -0.16000000000000003*cs;
      rtb_ddx_hope_idx_2 = 0;
    }
  }
  if (rtmIsMajorTimeStep(Bench49_M) &&
      Bench49_M->Timing.TaskCounters.TID[2] == 0) {
    /* Gain: '<Root>/noise49_scale' incorporates:
     *  Gain: '<S1>/Output'
     *  RandomNumber: '<S1>/White Noise'
     */
    Bench49_B.noise49_scale = 0.1414213562373095 * Bench49_DW.NextOutput *
      noise49;
  }

  /* Sum: '<Root>/Sum1' incorporates:
   *  Integrator: '<S432>/Integrator11'
   *  Integrator: '<S432>/Integrator7'
   *  Integrator: '<S432>/Integrator9'
   */
  Bench49_Y.LogOmega[0] = Bench49_X.Integrator7_CSTATE + Bench49_B.noise49_scale;
  Bench49_Y.LogOmega[1] = Bench49_X.Integrator9_CSTATE + Bench49_B.noise49_scale;
  Bench49_Y.LogOmega[2] = Bench49_X.Integrator11_CSTATE +
    Bench49_B.noise49_scale;

  /* MATLAB Function: '<S405>/MATLAB Function' */
  tau = Bench49_Y.LogOmega[0] - rtb_x_hope_idx_0;
  Bench49_B.e[0] = tau;

  /* MATLAB Function: '<S243>/OuterLoop' incorporates:
   *  Constant: '<S243>/Constant'
   *  Constant: '<S243>/Constant1'
   *  Constant: '<S243>/Constant2'
   *  Constant: '<S243>/Constant3'
   *  Integrator: '<S411>/Integrator'
   *  SignalConversion generated from: '<S406>/ SFunction '
   *  TransferFcn: '<S428>/Transfer Fcn1'
   *  TransferFcn: '<S429>/Transfer Fcn1'
   */
  rtb_ds_idx_2 = Bench49_X.Integrator_CSTATE[1] - rtb_dx_hope_idx_0;
  tau = (0.01 * tau + rtb_ds_idx_2) + 1000.0 * Bench49_X.TransferFcn1_CSTATE *
    3.0;
  if (fabs(tau) < 0.01) {
    tau = 0.0;
  } else {
    ct = tanh(tau);
    rtb_ddx_hope_idx_0_tmp = atan(tau) - ct;
    if (rtIsNaN(rtb_ddx_hope_idx_0_tmp)) {
      rtb_dx_hope_idx_0 = (rtNaN);
    } else if (rtb_ddx_hope_idx_0_tmp < 0.0) {
      rtb_dx_hope_idx_0 = -1.0;
    } else {
      rtb_dx_hope_idx_0 = (rtb_ddx_hope_idx_0_tmp > 0.0);
    }

    tau = rt_powd_snf(fabs(rtb_ddx_hope_idx_0_tmp), 0.99) * -300.0 *
      rtb_dx_hope_idx_0 / (1.0 / (tau * tau + 1.0) - (1.0 - ct * ct));
  }

  rtb_ddx_hope_idx_0 = ((((0.09 * Bench49_X.Integrator_CSTATE[1] +
    rtb_ddx_hope_idx_0) - 0.01 * rtb_ds_idx_2) - 1000.0 *
    Bench49_X.TransferFcn1_CSTATE_p * 3.0) + Bench49_X.Integrator_CSTATE[2]) +
    tau;

  /* MATLAB Function: '<S405>/MATLAB Function' */
  tau = Bench49_Y.LogOmega[1] - rtb_x_hope_idx_1;
  Bench49_B.e[1] = tau;

  /* MATLAB Function: '<S243>/OuterLoop' incorporates:
   *  Constant: '<S243>/Constant'
   *  Constant: '<S243>/Constant1'
   *  Constant: '<S243>/Constant2'
   *  Constant: '<S243>/Constant3'
   *  Integrator: '<S414>/Integrator'
   *  SignalConversion generated from: '<S406>/ SFunction '
   *  TransferFcn: '<S424>/Transfer Fcn1'
   *  TransferFcn: '<S425>/Transfer Fcn1'
   */
  rtb_ds_idx_2 = Bench49_X.Integrator_CSTATE_g[1] - rtb_dx_hope_idx_1;
  tau = (0.01 * tau + rtb_ds_idx_2) + 1000.0 * Bench49_X.TransferFcn1_CSTATE_f *
    3.0;
  if (fabs(tau) < 0.01) {
    tau = 0.0;
  } else {
    ct = tanh(tau);
    rtb_ddx_hope_idx_0_tmp = atan(tau) - ct;
    if (rtIsNaN(rtb_ddx_hope_idx_0_tmp)) {
      rtb_dx_hope_idx_0 = (rtNaN);
    } else if (rtb_ddx_hope_idx_0_tmp < 0.0) {
      rtb_dx_hope_idx_0 = -1.0;
    } else {
      rtb_dx_hope_idx_0 = (rtb_ddx_hope_idx_0_tmp > 0.0);
    }

    tau = rt_powd_snf(fabs(rtb_ddx_hope_idx_0_tmp), 0.99) * -300.0 *
      rtb_dx_hope_idx_0 / (1.0 / (tau * tau + 1.0) - (1.0 - ct * ct));
  }

  rtb_dx_hope_idx_1 = ((((0.09 * Bench49_X.Integrator_CSTATE_g[1] +
    rtb_ddx_hope_idx_1) - 0.01 * rtb_ds_idx_2) - 1000.0 *
                        Bench49_X.TransferFcn1_CSTATE_m * 3.0) +
                       Bench49_X.Integrator_CSTATE_g[2]) + tau;

  /* MATLAB Function: '<S405>/MATLAB Function' */
  tau = Bench49_Y.LogOmega[2] - rtb_x_hope_idx_2;
  Bench49_B.e[2] = tau;

  /* MATLAB Function: '<S243>/OuterLoop' incorporates:
   *  Constant: '<S243>/Constant'
   *  Constant: '<S243>/Constant1'
   *  Constant: '<S243>/Constant2'
   *  Constant: '<S243>/Constant3'
   *  Integrator: '<S417>/Integrator'
   *  SignalConversion generated from: '<S406>/ SFunction '
   *  TransferFcn: '<S426>/Transfer Fcn1'
   */
  rtb_ds_idx_2 = Bench49_X.Integrator_CSTATE_m[1] - rtb_dx_hope_idx_2;
  tau = (0.01 * tau + rtb_ds_idx_2) + 1000.0 * Bench49_X.TransferFcn1_CSTATE_f5 *
    3.0;
  if (fabs(tau) < 0.01) {
    tau = 0.0;
  } else {
    ct = tanh(tau);
    rtb_ddx_hope_idx_0_tmp = atan(tau) - ct;
    if (rtIsNaN(rtb_ddx_hope_idx_0_tmp)) {
      rtb_dx_hope_idx_0 = (rtNaN);
    } else if (rtb_ddx_hope_idx_0_tmp < 0.0) {
      rtb_dx_hope_idx_0 = -1.0;
    } else {
      rtb_dx_hope_idx_0 = (rtb_ddx_hope_idx_0_tmp > 0.0);
    }

    tau = rt_powd_snf(fabs(rtb_ddx_hope_idx_0_tmp), 0.99) * -300.0 *
      rtb_dx_hope_idx_0 / (1.0 / (tau * tau + 1.0) - (1.0 - ct * ct));
  }

  /* MATLAB Function: '<S243>/MATLAB Function2' incorporates:
   *  Constant: '<S243>/Constant'
   *  Constant: '<S243>/Constant1'
   *  Integrator: '<S417>/Integrator'
   *  MATLAB Function: '<S243>/OuterLoop'
   *  SignalConversion generated from: '<S406>/ SFunction '
   *  TransferFcn: '<S427>/Transfer Fcn1'
   */
  rtb_TmpSignalConversionAtSFun_p[0] = rtb_ddx_hope_idx_0 * 0.1;
  rtb_TmpSignalConversionAtSFun_p[1] = rtb_dx_hope_idx_1 * 0.1;
  rtb_TmpSignalConversionAtSFun_p[2] = (((((0.09 *
    Bench49_X.Integrator_CSTATE_m[1] + rtb_ddx_hope_idx_2) - 0.01 * rtb_ds_idx_2)
    - 1000.0 * Bench49_X.TransferFcn1_CSTATE_l * 3.0) +
    Bench49_X.Integrator_CSTATE_m[2]) + tau) * 0.1;

  /* MATLAB Function: '<S407>/MATLAB Function2' incorporates:
   *  Integrator: '<S411>/Integrator'
   */
  Bench49_MATLABFunction2(Bench49_X.Integrator_CSTATE, Bench49_Y.LogOmega[0],
    &rtb_dx_hope_idx_2);

  /* MATLAB Function: '<S411>/MATLAB Function' incorporates:
   *  Constant: '<S403>/Constant'
   *  Constant: '<S411>/Constant'
   *  Integrator: '<S411>/Integrator'
   */
  Bench49_MATLABFunction_j(5.0, Bench49_X.Integrator_CSTATE,
    rtb_TmpSignalConversionAtSFun_p[0], rtb_dx_hope_idx_2, 1.0,
    Bench49_B.dx_hat_c);

  /* MATLAB Function: '<S408>/MATLAB Function2' incorporates:
   *  Integrator: '<S414>/Integrator'
   */
  Bench49_MATLABFunction2(Bench49_X.Integrator_CSTATE_g, Bench49_Y.LogOmega[1],
    &rtb_dx_hope_idx_2);

  /* MATLAB Function: '<S414>/MATLAB Function' incorporates:
   *  Constant: '<S403>/Constant'
   *  Constant: '<S414>/Constant'
   *  Integrator: '<S414>/Integrator'
   */
  Bench49_MATLABFunction_j(5.0, Bench49_X.Integrator_CSTATE_g,
    rtb_TmpSignalConversionAtSFun_p[1], rtb_dx_hope_idx_2, 1.0,
    Bench49_B.dx_hat_b);

  /* MATLAB Function: '<S409>/MATLAB Function2' incorporates:
   *  Integrator: '<S417>/Integrator'
   */
  Bench49_MATLABFunction2(Bench49_X.Integrator_CSTATE_m, Bench49_Y.LogOmega[2],
    &rtb_dx_hope_idx_2);

  /* MATLAB Function: '<S417>/MATLAB Function' incorporates:
   *  Constant: '<S403>/Constant'
   *  Constant: '<S417>/Constant'
   *  Integrator: '<S417>/Integrator'
   */
  Bench49_MATLABFunction_j(5.0, Bench49_X.Integrator_CSTATE_m,
    rtb_TmpSignalConversionAtSFun_p[2], rtb_dx_hope_idx_2, 1.0, Bench49_B.dx_hat);

  /* StateSpace: '<S237>/State-Space' */
  rtb_StateSpace[0U] = Bench49_X.StateSpace_CSTATE[0U];
  rtb_StateSpace[1U] = Bench49_X.StateSpace_CSTATE[1U];
  rtb_StateSpace[2U] = Bench49_X.StateSpace_CSTATE[2U];
  rtb_StateSpace[3U] = Bench49_X.StateSpace_CSTATE[3U];

  /* StateSpace: '<S235>/State-Space' */
  rtb_StateSpace_hu[0U] = Bench49_X.StateSpace_CSTATE_m[0U];
  rtb_StateSpace_hu[1U] = Bench49_X.StateSpace_CSTATE_m[1U];
  rtb_StateSpace_hu[2U] = Bench49_X.StateSpace_CSTATE_m[2U];
  rtb_StateSpace_hu[3U] = Bench49_X.StateSpace_CSTATE_m[3U];

  /* StateSpace: '<S236>/State-Space' */
  rtb_StateSpace_d[0U] = Bench49_X.StateSpace_CSTATE_n[0U];
  rtb_StateSpace_d[1U] = Bench49_X.StateSpace_CSTATE_n[1U];
  rtb_StateSpace_d[2U] = Bench49_X.StateSpace_CSTATE_n[2U];
  rtb_StateSpace_d[3U] = Bench49_X.StateSpace_CSTATE_n[3U];

  /* Integrator: '<S431>/Integrator Limited2' */
  /* Limited  Integrator  */
  if (Bench49_X.IntegratorLimited2_CSTATE >= 1.5607963267948965) {
    Bench49_X.IntegratorLimited2_CSTATE = 1.5607963267948965;
  } else if (Bench49_X.IntegratorLimited2_CSTATE <= -1.5607963267948965) {
    Bench49_X.IntegratorLimited2_CSTATE = -1.5607963267948965;
  }

  /* Integrator: '<S431>/Integrator Limited1' */
  /* Limited  Integrator  */
  if (Bench49_X.IntegratorLimited1_CSTATE >= 1.5607963267948965) {
    Bench49_X.IntegratorLimited1_CSTATE = 1.5607963267948965;
  } else if (Bench49_X.IntegratorLimited1_CSTATE <= -1.5607963267948965) {
    Bench49_X.IntegratorLimited1_CSTATE = -1.5607963267948965;
  }

  /* Integrator: '<S431>/Integrator Limited' */
  /* Limited  Integrator  */
  if (Bench49_X.IntegratorLimited_CSTATE >= 1.5607963267948965) {
    Bench49_X.IntegratorLimited_CSTATE = 1.5607963267948965;
  } else if (Bench49_X.IntegratorLimited_CSTATE <= -1.5607963267948965) {
    Bench49_X.IntegratorLimited_CSTATE = -1.5607963267948965;
  }

  /* MATLAB Function: '<S222>/MATLAB Function' incorporates:
   *  Integrator: '<S16>/Integrator'
   *  Integrator: '<S18>/Integrator'
   *  Integrator: '<S431>/Integrator Limited'
   *  Integrator: '<S431>/Integrator Limited1'
   *  Integrator: '<S431>/Integrator Limited2'
   *  MATLAB Function: '<S3>/Circle'
   *  SignalConversion generated from: '<S224>/ SFunction '
   */
  Bench49_B.e_j[0] = Bench49_X.Integrator_CSTATE_n[0] -
    Bench49_X.IntegratorLimited2_CSTATE;
  Bench49_B.e_j[1] = Bench49_X.Integrator_CSTATE_a[0] -
    Bench49_X.IntegratorLimited1_CSTATE;
  Bench49_B.e_j[2] = 0.0 - Bench49_X.IntegratorLimited_CSTATE;

  /* SignalConversion generated from: '<S221>/ SFunction ' incorporates:
   *  MATLAB Function: '<S25>/MATLAB Function3'
   *  StateSpace: '<S235>/State-Space'
   *  StateSpace: '<S236>/State-Space'
   *  StateSpace: '<S237>/State-Space'
   */
  rtb_s[0] = Bench49_X.StateSpace_CSTATE[1U];
  rtb_s[1] = Bench49_X.StateSpace_CSTATE_m[1U];
  rtb_s[2] = Bench49_X.StateSpace_CSTATE_n[1U];

  /* MATLAB Function: '<S25>/MATLAB Function3' incorporates:
   *  Integrator: '<S16>/Integrator'
   *  Integrator: '<S18>/Integrator'
   *  MATLAB Function: '<S3>/Circle'
   *  SignalConversion generated from: '<S221>/ SFunction '
   *  StateSpace: '<S235>/State-Space'
   *  StateSpace: '<S236>/State-Space'
   *  StateSpace: '<S237>/State-Space'
   */
  ds[0] = Bench49_X.Integrator_CSTATE_n[1] - Bench49_X.StateSpace_CSTATE[1U];
  ds[1] = Bench49_X.Integrator_CSTATE_a[1] - Bench49_X.StateSpace_CSTATE_m[1U];
  ds[2] = 0.0 - Bench49_X.StateSpace_CSTATE_n[1U];

  /* SignalConversion generated from: '<S221>/ SFunction ' incorporates:
   *  MATLAB Function: '<S25>/MATLAB Function3'
   *  TransferFcn: '<S229>/Transfer Fcn1'
   *  TransferFcn: '<S231>/Transfer Fcn1'
   *  TransferFcn: '<S233>/Transfer Fcn1'
   */
  rtb_tau[0] = 1000.0 * Bench49_X.TransferFcn1_CSTATE_k;
  rtb_tau[1] = 1000.0 * Bench49_X.TransferFcn1_CSTATE_pg;
  rtb_tau[2] = 1000.0 * Bench49_X.TransferFcn1_CSTATE_kg;

  /* MATLAB Function: '<S25>/MATLAB Function3' incorporates:
   *  Constant: '<S25>/Constant1'
   *  Constant: '<S25>/Constant4'
   *  Constant: '<S25>/Constant5'
   *  Constant: '<S25>/Constant6'
   */
  rtb_ddx_hope_idx_2 = Bench49_B.e_j[1];
  rtb_ddx_hope_idx_0 = Bench49_B.e_j[0];
  rtb_ddx_hope_idx_1 = Bench49_B.e_j[2];
  rtb_dx_hope_idx_0 = 0.0;
  rtb_dx_hope_idx_2 = 0.0;
  rtb_dx_hope_idx_1 = 0.0;
  for (i = 0; i < 3; i++) {
    ds_0[i] = ((Bench49_ConstP.Constant4_Value[i + 3] * rtb_ddx_hope_idx_2 +
                Bench49_ConstP.Constant4_Value[i] * rtb_ddx_hope_idx_0) +
               Bench49_ConstP.Constant4_Value[i + 6] * rtb_ddx_hope_idx_1) +
      ds[i];
    tau = rtb_tau[i];
    rtb_dx_hope_idx_0 += Bench49_ConstP.Constant5_Value[3 * i] * tau;
    rtb_dx_hope_idx_2 += Bench49_ConstP.Constant5_Value[3 * i + 1] * tau;
    rtb_dx_hope_idx_1 += Bench49_ConstP.Constant5_Value[3 * i + 2] * tau;
  }

  rtb_ds_idx_2 = ds_0[0] + rtb_dx_hope_idx_0;
  if (fabs(rtb_ds_idx_2) < 0.01) {
    if (rtIsNaN(rtb_ds_idx_2)) {
      rtb_dx_hope_idx_0 = (rtNaN);
    } else if (rtb_ds_idx_2 < 0.0) {
      rtb_dx_hope_idx_0 = -1.0;
    } else {
      rtb_dx_hope_idx_0 = (rtb_ds_idx_2 > 0.0);
    }

    rtb_ds_idx_0 = rtb_dx_hope_idx_0 * 0.01;
  } else {
    ct = tanh(rtb_ds_idx_2);
    rtb_ddx_hope_idx_0_tmp = atan(rtb_ds_idx_2) - ct;
    if (rtIsNaN(rtb_ddx_hope_idx_0_tmp)) {
      rtb_dx_hope_idx_0 = (rtNaN);
    } else if (rtb_ddx_hope_idx_0_tmp < 0.0) {
      rtb_dx_hope_idx_0 = -1.0;
    } else {
      rtb_dx_hope_idx_0 = (rtb_ddx_hope_idx_0_tmp > 0.0);
    }

    rtb_ds_idx_0 = rt_powd_snf(fabs(rtb_ddx_hope_idx_0_tmp), 0.99) * -9.0 *
      rtb_dx_hope_idx_0 / (1.0 / (rtb_ds_idx_2 * rtb_ds_idx_2 + 1.0) - (1.0 - ct
      * ct));
  }

  rtb_ds_idx_2 = ds_0[1] + rtb_dx_hope_idx_2;
  if (fabs(rtb_ds_idx_2) < 0.01) {
    if (rtIsNaN(rtb_ds_idx_2)) {
      rtb_dx_hope_idx_0 = (rtNaN);
    } else if (rtb_ds_idx_2 < 0.0) {
      rtb_dx_hope_idx_0 = -1.0;
    } else {
      rtb_dx_hope_idx_0 = (rtb_ds_idx_2 > 0.0);
    }

    rtb_ds_idx_1 = rtb_dx_hope_idx_0 * 0.01;
  } else {
    ct = tanh(rtb_ds_idx_2);
    rtb_ddx_hope_idx_0_tmp = atan(rtb_ds_idx_2) - ct;
    if (rtIsNaN(rtb_ddx_hope_idx_0_tmp)) {
      rtb_dx_hope_idx_0 = (rtNaN);
    } else if (rtb_ddx_hope_idx_0_tmp < 0.0) {
      rtb_dx_hope_idx_0 = -1.0;
    } else {
      rtb_dx_hope_idx_0 = (rtb_ddx_hope_idx_0_tmp > 0.0);
    }

    rtb_ds_idx_1 = rt_powd_snf(fabs(rtb_ddx_hope_idx_0_tmp), 0.99) * -9.0 *
      rtb_dx_hope_idx_0 / (1.0 / (rtb_ds_idx_2 * rtb_ds_idx_2 + 1.0) - (1.0 - ct
      * ct));
  }

  rtb_ds_idx_2 = ds_0[2] + rtb_dx_hope_idx_1;
  if (fabs(rtb_ds_idx_2) < 0.01) {
    if (rtIsNaN(rtb_ds_idx_2)) {
      rtb_dx_hope_idx_0 = (rtNaN);
    } else if (rtb_ds_idx_2 < 0.0) {
      rtb_dx_hope_idx_0 = -1.0;
    } else {
      rtb_dx_hope_idx_0 = (rtb_ds_idx_2 > 0.0);
    }

    rtb_ds_idx_2 = rtb_dx_hope_idx_0 * 0.01;
  } else {
    ct = tanh(rtb_ds_idx_2);
    rtb_ddx_hope_idx_0_tmp = atan(rtb_ds_idx_2) - ct;
    if (rtIsNaN(rtb_ddx_hope_idx_0_tmp)) {
      rtb_dx_hope_idx_0 = (rtNaN);
    } else if (rtb_ddx_hope_idx_0_tmp < 0.0) {
      rtb_dx_hope_idx_0 = -1.0;
    } else {
      rtb_dx_hope_idx_0 = (rtb_ddx_hope_idx_0_tmp > 0.0);
    }

    rtb_ds_idx_2 = rt_powd_snf(fabs(rtb_ddx_hope_idx_0_tmp), 0.99) * -9.0 *
      rtb_dx_hope_idx_0 / (1.0 / (rtb_ds_idx_2 * rtb_ds_idx_2 + 1.0) - (1.0 - ct
      * ct));
  }

  /* SignalConversion generated from: '<S221>/ SFunction ' incorporates:
   *  MATLAB Function: '<S25>/MATLAB Function3'
   *  StateSpace: '<S235>/State-Space'
   *  StateSpace: '<S236>/State-Space'
   *  StateSpace: '<S237>/State-Space'
   */
  rtb_tau[0] = Bench49_X.StateSpace_CSTATE[2U];
  rtb_tau[1] = Bench49_X.StateSpace_CSTATE_m[2U];
  rtb_tau[2] = Bench49_X.StateSpace_CSTATE_n[2U];

  /* SignalConversion generated from: '<S221>/ SFunction ' incorporates:
   *  MATLAB Function: '<S25>/MATLAB Function3'
   *  TransferFcn: '<S230>/Transfer Fcn1'
   *  TransferFcn: '<S232>/Transfer Fcn1'
   *  TransferFcn: '<S234>/Transfer Fcn1'
   */
  ds_0[0] = 1000.0 * Bench49_X.TransferFcn1_CSTATE_d;
  ds_0[1] = 1000.0 * Bench49_X.TransferFcn1_CSTATE_ft;
  ds_0[2] = 1000.0 * Bench49_X.TransferFcn1_CSTATE_ks;

  /* MATLAB Function: '<S25>/MATLAB Function3' incorporates:
   *  Constant: '<S25>/Constant4'
   *  Constant: '<S25>/Constant5'
   *  Integrator: '<S16>/Integrator'
   *  Integrator: '<S18>/Integrator'
   *  SignalConversion generated from: '<S221>/ SFunction '
   *  StateSpace: '<S235>/State-Space'
   *  StateSpace: '<S236>/State-Space'
   *  StateSpace: '<S237>/State-Space'
   */
  ct = 0.0;
  rtb_ddx_hope_idx_0_tmp = 0.0;
  tmp = 0.0;
  rtb_ddx_hope_idx_2 = 0.0;
  rtb_ddx_hope_idx_0 = 0.0;
  rtb_ddx_hope_idx_1 = 0.0;
  rtb_dx_hope_idx_0 = 0.0;
  rtb_dx_hope_idx_2 = 0.0;
  rtb_dx_hope_idx_1 = 0.0;
  for (i = 0; i < 3; i++) {
    tau = ds[i];
    ct += Bench49_ConstP.Constant4_Value[3 * i] * tau;
    rtb_ddx_hope_idx_0_tmp_tmp = 3 * i + 1;
    rtb_ddx_hope_idx_0_tmp +=
      Bench49_ConstP.Constant4_Value[rtb_ddx_hope_idx_0_tmp_tmp] * tau;
    tmp_0 = 3 * i + 2;
    tmp += Bench49_ConstP.Constant4_Value[tmp_0] * tau;
    tau = ds_0[i];
    rtb_dx_hope_idx_0 += Bench49_ConstP.Constant5_Value[3 * i] * tau;
    rtb_dx_hope_idx_2 +=
      Bench49_ConstP.Constant5_Value[rtb_ddx_hope_idx_0_tmp_tmp] * tau;
    rtb_dx_hope_idx_1 += Bench49_ConstP.Constant5_Value[tmp_0] * tau;
    tau = rtb_tau[i];
    rtb_ddx_hope_idx_2 += b_a[3 * i] * tau;
    rtb_ddx_hope_idx_0 += b_a[rtb_ddx_hope_idx_0_tmp_tmp] * tau;
    rtb_ddx_hope_idx_1 += b_a[tmp_0] * tau;
  }

  rtb_tau[0] = ((ct + rtb_dx_hope_idx_0) + Bench49_X.Integrator_CSTATE_n[2]) -
    rtb_ds_idx_0;
  rtb_tau[1] = ((rtb_ddx_hope_idx_0_tmp + rtb_dx_hope_idx_2) +
                Bench49_X.Integrator_CSTATE_a[2]) - rtb_ds_idx_1;
  rtb_tau[2] = (tmp + rtb_dx_hope_idx_1) - rtb_ds_idx_2;
  tau = 0.0;
  ct = 0.0;
  rtb_ddx_hope_idx_0_tmp = 0.0;
  rtb_dx_hope_idx_2 = 0.0;
  rtb_dx_hope_idx_1 = 0.0;
  rtb_ds_idx_2 = 0.0;
  for (i = 0; i < 3; i++) {
    rtb_dx_hope_idx_0 = rtb_tau[i];
    tau += c_a[3 * i] * rtb_dx_hope_idx_0;
    rtb_ddx_hope_idx_0_tmp_tmp = 3 * i + 1;
    ct += c_a[rtb_ddx_hope_idx_0_tmp_tmp] * rtb_dx_hope_idx_0;
    tmp_0 = 3 * i + 2;
    rtb_ddx_hope_idx_0_tmp += c_a[tmp_0] * rtb_dx_hope_idx_0;
    rtb_dx_hope_idx_0 = rtb_s[i];
    rtb_dx_hope_idx_2 += d_a[3 * i] * rtb_dx_hope_idx_0;
    rtb_dx_hope_idx_1 += d_a[rtb_ddx_hope_idx_0_tmp_tmp] * rtb_dx_hope_idx_0;
    rtb_ds_idx_2 += d_a[tmp_0] * rtb_dx_hope_idx_0;
  }

  rtb_tau[0] = rtb_ddx_hope_idx_2 + tau;
  rtb_tau[1] = rtb_ddx_hope_idx_0 + ct;
  rtb_tau[2] = rtb_ddx_hope_idx_1 + rtb_ddx_hope_idx_0_tmp;
  rtb_dx_hope_idx_2 += -(-0.005445 * Bench49_X.StateSpace_CSTATE_m[1U] *
    Bench49_X.StateSpace_CSTATE_n[1U] / 0.005445);
  rtb_dx_hope_idx_1 += -(0.005445 * Bench49_X.StateSpace_CSTATE[1U] *
    Bench49_X.StateSpace_CSTATE_n[1U] / 0.005445);
  rtb_ds_idx_2 += -(0.0 * Bench49_X.StateSpace_CSTATE[1U] *
                    Bench49_X.StateSpace_CSTATE_m[1U] / 0.01089);

  /* MATLAB Function: '<S12>/MATLAB Function1' */
  rtb_s[0] = rtb_TmpSignalConversionAtSFun_p[0];
  rtb_s[1] = rtb_TmpSignalConversionAtSFun_p[1];
  rtb_s[2] = rtb_TmpSignalConversionAtSFun_p[2] + 9.8;
  rtb_dx_hope_idx_0 = sqrt((rtb_TmpSignalConversionAtSFun_p[0] *
    rtb_TmpSignalConversionAtSFun_p[0] + rtb_TmpSignalConversionAtSFun_p[1] *
    rtb_TmpSignalConversionAtSFun_p[1]) + (rtb_TmpSignalConversionAtSFun_p[2] +
    9.8) * (rtb_TmpSignalConversionAtSFun_p[2] + 9.8));

  /* Outport: '<Root>/LogU' incorporates:
   *  MATLAB Function: '<S12>/MATLAB Function1'
   */
  Bench49_Y.LogU[0] = rtb_dx_hope_idx_0;
  for (i = 0; i < 3; i++) {
    /* MATLAB Function: '<S25>/MATLAB Function3' */
    tau = ((c_a[i + 3] * rtb_dx_hope_idx_1 + c_a[i] * rtb_dx_hope_idx_2) + c_a[i
           + 6] * rtb_ds_idx_2) + rtb_tau[i];
    ds[i] = tau;

    /* MATLAB Function: '<S12>/MATLAB Function1' */
    rtb_s[i] /= rtb_dx_hope_idx_0;

    /* Outport: '<Root>/LogU' */
    Bench49_Y.LogU[i + 1] = tau;
  }

  /* MATLAB Function: '<S12>/MATLAB Function1' incorporates:
   *  Integrator: '<S431>/Integrator Limited'
   */
  rtb_dx_hope_idx_2 = asin(fmin(fmax(sin(Bench49_X.IntegratorLimited_CSTATE) *
    rtb_s[0] - cos(Bench49_X.IntegratorLimited_CSTATE) * rtb_s[1], -1.0), 1.0));

  /* MATLAB Function: '<S16>/MATLAB Function' incorporates:
   *  Constant: '<S16>/Constant'
   *  Constant: '<S16>/Constant1'
   *  Constant: '<S16>/Constant2'
   *  Constant: '<S16>/Constant3'
   *  Constant: '<S16>/Constant4'
   *  Constant: '<S16>/Constant5'
   *  Constant: '<S16>/Constant6'
   *  Constant: '<S16>/Constant7'
   *  Constant: '<S16>/Constant8'
   *  Constant: '<S16>/Constant9'
   *  Integrator: '<S16>/Integrator'
   *  Integrator: '<S431>/Integrator Limited'
   *  MATLAB Function: '<S12>/MATLAB Function1'
   */
  Bench49_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, power_mu, 50.0, 80.0,
    100.0, Bench49_X.Integrator_CSTATE_a, rt_atan2d_snf(cos
    (Bench49_X.IntegratorLimited_CSTATE) * rtb_s[0] + sin
    (Bench49_X.IntegratorLimited_CSTATE) * rtb_s[1], cos(rtb_dx_hope_idx_2)),
    Bench49_B.dx_l);

  /* MATLAB Function: '<S18>/MATLAB Function' incorporates:
   *  Constant: '<S18>/Constant'
   *  Constant: '<S18>/Constant1'
   *  Constant: '<S18>/Constant2'
   *  Constant: '<S18>/Constant3'
   *  Constant: '<S18>/Constant4'
   *  Constant: '<S18>/Constant5'
   *  Constant: '<S18>/Constant6'
   *  Constant: '<S18>/Constant7'
   *  Constant: '<S18>/Constant8'
   *  Constant: '<S18>/Constant9'
   *  Integrator: '<S18>/Integrator'
   *  MATLAB Function: '<S12>/MATLAB Function1'
   */
  Bench49_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, power_mu, 50.0, 80.0,
    100.0, Bench49_X.Integrator_CSTATE_n, rtb_dx_hope_idx_2, Bench49_B.dx);

  /* Integrator: '<S432>/Integrator6' */
  Bench49_B.Integrator6 = Bench49_X.Integrator6_CSTATE;

  /* Integrator: '<S432>/Integrator8' */
  Bench49_B.Integrator8 = Bench49_X.Integrator8_CSTATE;

  /* Integrator: '<S432>/Integrator10' */
  Bench49_B.Integrator10 = Bench49_X.Integrator10_CSTATE;

  /* Integrator: '<S431>/Integrator6' */
  Bench49_B.Integrator6_m = Bench49_X.Integrator6_CSTATE_h;

  /* Integrator: '<S431>/Integrator8' */
  Bench49_B.Integrator8_m = Bench49_X.Integrator8_CSTATE_g;

  /* Integrator: '<S431>/Integrator10' */
  Bench49_B.Integrator10_i = Bench49_X.Integrator10_CSTATE_g;

  /* SignalConversion generated from: '<S430>/ SFunction ' incorporates:
   *  MATLAB Function: '<S5>/MATLAB Function'
   */
  rtb_dx_hope_idx_1 = ds[0];
  rtb_dx_hope_idx_2 = ds[1];
  rtb_ddx_hope_idx_2 = ds[2];

  /* SignalConversion generated from: '<S430>/ SFunction ' incorporates:
   *  MATLAB Function: '<S5>/MATLAB Function'
   */
  rtb_TmpSignalConversionAtSFun_p[0] = Bench49_B.Integrator6_m;
  rtb_TmpSignalConversionAtSFun_p[1] = Bench49_B.Integrator8_m;
  rtb_TmpSignalConversionAtSFun_p[2] = Bench49_B.Integrator10_i;

  /* MATLAB Function: '<S5>/MATLAB Function' incorporates:
   *  Constant: '<S2>/Constant1'
   *  Constant: '<S5>/Constant'
   *  Gain: '<Root>/dist49_scale'
   *  Integrator: '<S431>/Integrator Limited'
   *  Integrator: '<S431>/Integrator Limited1'
   *  Integrator: '<S431>/Integrator Limited2'
   *  MATLAB Function: '<S12>/MATLAB Function1'
   *  SignalConversion generated from: '<S430>/ SFunction '
   */
  rtb_s[0] = -0.005445 * Bench49_B.Integrator8_m * Bench49_B.Integrator10_i /
    0.005445;
  rtb_s[1] = 0.005445 * Bench49_B.Integrator6_m * Bench49_B.Integrator10_i /
    0.005445;
  rtb_s[2] = 0.0 * Bench49_B.Integrator6_m * Bench49_B.Integrator8_m / 0.01089;
  rtb_ddx_hope_idx_0 = cos(Bench49_X.IntegratorLimited2_CSTATE);
  rtb_ddx_hope_idx_1 = sin(Bench49_X.IntegratorLimited_CSTATE);
  tau = sin(Bench49_X.IntegratorLimited2_CSTATE);
  rtb_ds_idx_2 = cos(Bench49_X.IntegratorLimited_CSTATE);
  ct = sin(Bench49_X.IntegratorLimited1_CSTATE) * rtb_ddx_hope_idx_0;
  ddW_tmp[0] = ct * rtb_ds_idx_2 + tau * rtb_ddx_hope_idx_1;
  ddW_tmp[3] = 0.0;
  ddW_tmp[6] = 0.0;
  ddW_tmp[1] = 0.0;
  ddW_tmp[4] = ct * rtb_ddx_hope_idx_1 - tau * rtb_ds_idx_2;
  ddW_tmp[7] = 0.0;
  ddW_tmp[2] = 0.0;
  ddW_tmp[5] = 0.0;
  ddW_tmp[8] = cos(Bench49_X.IntegratorLimited1_CSTATE) * rtb_ddx_hope_idx_0;
  ds[0] = rtb_dx_hope_idx_0;
  ds[1] = rtb_dx_hope_idx_0;
  ds[2] = rtb_dx_hope_idx_0;
  rtb_ddx_hope_idx_0 = 0.0;
  rtb_ddx_hope_idx_1 = 0.0;
  tau = 0.0;
  for (i = 0; i < 3; i++) {
    rtb_dx_hope_idx_0 = ds[i];
    rtb_ddx_hope_idx_0 += ddW_tmp[3 * i] * rtb_dx_hope_idx_0;
    rtb_ddx_hope_idx_1 += ddW_tmp[3 * i + 1] * rtb_dx_hope_idx_0;
    tau += ddW_tmp[3 * i + 2] * rtb_dx_hope_idx_0;
  }

  Bench49_B.ddW[0] = (rtb_ddx_hope_idx_0 - 0.09 * Bench49_B.Integrator6) +
    dist49 * rtb_y_p;
  Bench49_B.ddW[1] = (rtb_ddx_hope_idx_1 - 0.09 * Bench49_B.Integrator8) +
    dist49 * rtb_y_p;
  Bench49_B.ddW[2] = (tau - 0.09 * Bench49_B.Integrator10) + (dist49 * rtb_y_p -
    9.8);
  for (i = 0; i < 9; i++) {
    rtb_y_p = b[i];
    ddW_tmp[i] = plantScale44 * rtb_y_p + rtb_y_p;
  }

  rtb_y_p = 0.0;
  rtb_ddx_hope_idx_0 = 0.0;
  rtb_ddx_hope_idx_1 = 0.0;
  for (i = 0; i < 3; i++) {
    tau = rtb_s[i];
    ds[i] = ((a[i + 3] * rtb_dx_hope_idx_2 + a[i] * rtb_dx_hope_idx_1) + a[i + 6]
             * rtb_ddx_hope_idx_2) + (plantScale44 * tau + tau);
    rtb_dx_hope_idx_0 = rtb_TmpSignalConversionAtSFun_p[i];
    rtb_y_p += ddW_tmp[3 * i] * rtb_dx_hope_idx_0;
    rtb_ddx_hope_idx_0 += ddW_tmp[3 * i + 1] * rtb_dx_hope_idx_0;
    rtb_ddx_hope_idx_1 += ddW_tmp[3 * i + 2] * rtb_dx_hope_idx_0;
  }

  Bench49_B.ddTheta[0] = (ds[0] + rtb_y_p) + dist49 * 0.0;
  Bench49_B.ddTheta[1] = (ds[1] + rtb_ddx_hope_idx_0) + dist49 * 0.0;
  Bench49_B.ddTheta[2] = (ds[2] + rtb_ddx_hope_idx_1) + dist49 * 0.0;

  /* MATLAB Function: '<S31>/Extended state feedback robust controller' incorporates:
   *  Integrator: '<S29>/Integrator'
   */
  Extendedstatefeedbackrobustcont(0.0, Bench49_X.Integrator_CSTATE_b, 0.0,
    &rtb_dx_hope_idx_2, 2.0, 1.0);

  /* MATLAB Function: '<S29>/Linear extended state observer' incorporates:
   *  Integrator: '<S18>/Integrator'
   *  Integrator: '<S29>/Integrator'
   *  Integrator: '<S431>/Integrator Limited2'
   *  Sum: '<S23>/Sum'
   */
  Ben_Linearextendedstateobserver(Bench49_X.Integrator_CSTATE_b,
    Bench49_X.Integrator_CSTATE_n[0] - Bench49_X.IntegratorLimited2_CSTATE,
    rtb_dx_hope_idx_2, 0.0, 0.0, Bench49_B.estimatedExtendedStateDerivat_a, 1.0,
    10.0);

  /* MATLAB Function: '<S42>/Extended state feedback robust controller' incorporates:
   *  Integrator: '<S40>/Integrator'
   */
  Extendedstatefeedbackrobustcont(0.0, Bench49_X.Integrator_CSTATE_ak, 0.0,
    &rtb_dx_hope_idx_2, 2.0, 1.0);

  /* MATLAB Function: '<S40>/Linear extended state observer' incorporates:
   *  Integrator: '<S16>/Integrator'
   *  Integrator: '<S40>/Integrator'
   *  Integrator: '<S431>/Integrator Limited1'
   *  Sum: '<S23>/Sum1'
   */
  Ben_Linearextendedstateobserver(Bench49_X.Integrator_CSTATE_ak,
    Bench49_X.Integrator_CSTATE_a[0] - Bench49_X.IntegratorLimited1_CSTATE,
    rtb_dx_hope_idx_2, 0.0, 0.0, Bench49_B.estimatedExtendedStateDerivat_n, 1.0,
    10.0);

  /* MATLAB Function: '<S53>/Extended state feedback robust controller' incorporates:
   *  Integrator: '<S51>/Integrator'
   */
  Extendedstatefeedbackrobustcont(0.0, Bench49_X.Integrator_CSTATE_ar, 0.0,
    &rtb_dx_hope_idx_2, 2.0, 1.0);

  /* MATLAB Function: '<S51>/Linear extended state observer' incorporates:
   *  Integrator: '<S431>/Integrator Limited'
   *  Integrator: '<S51>/Integrator'
   *  MATLAB Function: '<S3>/Circle'
   *  Sum: '<S23>/Sum2'
   */
  Ben_Linearextendedstateobserver(Bench49_X.Integrator_CSTATE_ar, 0.0 -
    Bench49_X.IntegratorLimited_CSTATE, rtb_dx_hope_idx_2, 0.0, 0.0,
    Bench49_B.estimatedExtendedStateDerivativ, 1.0, 10.0);

  /* MATLAB Function: '<S235>/MATLAB Function2' incorporates:
   *  Integrator: '<S431>/Integrator Limited1'
   */
  Bench49_MATLABFunction2(rtb_StateSpace_hu, Bench49_X.IntegratorLimited1_CSTATE,
    &rtb_dx_hope_idx_2);

  /* SignalConversion generated from: '<S235>/State-Space' */
  Bench49_B.TmpSignalConversionAtStateSpace[0] = rtb_tau[1];
  Bench49_B.TmpSignalConversionAtStateSpace[1] = rtb_dx_hope_idx_2;

  /* MATLAB Function: '<S236>/MATLAB Function2' incorporates:
   *  Integrator: '<S431>/Integrator Limited'
   */
  Bench49_MATLABFunction2(rtb_StateSpace_d, Bench49_X.IntegratorLimited_CSTATE,
    &rtb_dx_hope_idx_2);

  /* SignalConversion generated from: '<S236>/State-Space' */
  Bench49_B.TmpSignalConversionAtStateSpa_h[0] = rtb_tau[2];
  Bench49_B.TmpSignalConversionAtStateSpa_h[1] = rtb_dx_hope_idx_2;

  /* MATLAB Function: '<S237>/MATLAB Function2' incorporates:
   *  Integrator: '<S431>/Integrator Limited2'
   */
  Bench49_MATLABFunction2(rtb_StateSpace, Bench49_X.IntegratorLimited2_CSTATE,
    &rtb_dx_hope_idx_2);

  /* SignalConversion generated from: '<S237>/State-Space' */
  Bench49_B.TmpSignalConversionAtStateSp_hl[0] = rtb_tau[0];
  Bench49_B.TmpSignalConversionAtStateSp_hl[1] = rtb_dx_hope_idx_2;

  /* MATLAB Function: '<S55>/Last element of estimated extended state' incorporates:
   *  Integrator: '<S51>/Integrator'
   */
  Lastelementofestimatedextendeds(Bench49_X.Integrator_CSTATE_ar, &rtb_y_p);

  /* MATLAB Function: '<S44>/Last element of estimated extended state' incorporates:
   *  Integrator: '<S40>/Integrator'
   */
  Lastelementofestimatedextendeds(Bench49_X.Integrator_CSTATE_ak, &rtb_y_p);

  /* MATLAB Function: '<S33>/Last element of estimated extended state' incorporates:
   *  Integrator: '<S29>/Integrator'
   */
  Lastelementofestimatedextendeds(Bench49_X.Integrator_CSTATE_b, &rtb_y_p);

  /* TransferFcn: '<S229>/Transfer Fcn' */
  Bench49_B.TransferFcn = 0.0;

  /* TransferFcn: '<S230>/Transfer Fcn' */
  Bench49_B.TransferFcn_j = 0.0;

  /* TransferFcn: '<S231>/Transfer Fcn' */
  Bench49_B.TransferFcn_a = 0.0;

  /* TransferFcn: '<S232>/Transfer Fcn' */
  Bench49_B.TransferFcn_o = 0.0;

  /* TransferFcn: '<S233>/Transfer Fcn' */
  Bench49_B.TransferFcn_d = 0.0;

  /* TransferFcn: '<S234>/Transfer Fcn' */
  Bench49_B.TransferFcn_d1 = 0.0;

  /* Outport: '<Root>/LogTheta' incorporates:
   *  Integrator: '<S431>/Integrator Limited'
   *  Integrator: '<S431>/Integrator Limited1'
   *  Integrator: '<S431>/Integrator Limited2'
   */
  Bench49_Y.LogTheta[0] = Bench49_X.IntegratorLimited2_CSTATE;
  Bench49_Y.LogTheta[1] = Bench49_X.IntegratorLimited1_CSTATE;
  Bench49_Y.LogTheta[2] = Bench49_X.IntegratorLimited_CSTATE;

  /* Sum: '<S24>/Sum2' incorporates:
   *  Integrator: '<S431>/Integrator Limited'
   *  MATLAB Function: '<S3>/Circle'
   */
  Bench49_B.Sum2 = 0.0 - Bench49_X.IntegratorLimited_CSTATE;

  /* Gain: '<S206>/Filter Coefficient' incorporates:
   *  Gain: '<S196>/Derivative Gain'
   *  Integrator: '<S198>/Filter'
   *  Sum: '<S198>/SumD'
   */
  Bench49_B.FilterCoefficient = (0.6 * Bench49_B.Sum2 - Bench49_X.Filter_CSTATE)
    * 100.0;

  /* Sum: '<S24>/Sum1' incorporates:
   *  Integrator: '<S16>/Integrator'
   *  Integrator: '<S431>/Integrator Limited1'
   */
  Bench49_B.Sum1 = Bench49_X.Integrator_CSTATE_a[0] -
    Bench49_X.IntegratorLimited1_CSTATE;

  /* Gain: '<S154>/Filter Coefficient' incorporates:
   *  Gain: '<S144>/Derivative Gain'
   *  Integrator: '<S146>/Filter'
   *  Sum: '<S146>/SumD'
   */
  Bench49_B.FilterCoefficient_k = (0.6 * Bench49_B.Sum1 -
    Bench49_X.Filter_CSTATE_f) * 100.0;

  /* Sum: '<S24>/Sum' incorporates:
   *  Integrator: '<S18>/Integrator'
   *  Integrator: '<S431>/Integrator Limited2'
   */
  Bench49_B.Sum = Bench49_X.Integrator_CSTATE_n[0] -
    Bench49_X.IntegratorLimited2_CSTATE;

  /* Gain: '<S102>/Filter Coefficient' incorporates:
   *  Gain: '<S92>/Derivative Gain'
   *  Integrator: '<S94>/Filter'
   *  Sum: '<S94>/SumD'
   */
  Bench49_B.FilterCoefficient_c = (0.6 * Bench49_B.Sum -
    Bench49_X.Filter_CSTATE_a) * 100.0;

  /* TransferFcn: '<S424>/Transfer Fcn' */
  Bench49_B.TransferFcn_p = 0.0;

  /* TransferFcn: '<S425>/Transfer Fcn' */
  Bench49_B.TransferFcn_m = 0.0;

  /* TransferFcn: '<S426>/Transfer Fcn' */
  Bench49_B.TransferFcn_n = 0.0;

  /* TransferFcn: '<S427>/Transfer Fcn' */
  Bench49_B.TransferFcn_i = 0.0;

  /* TransferFcn: '<S428>/Transfer Fcn' */
  Bench49_B.TransferFcn_dh = 0.0;

  /* TransferFcn: '<S429>/Transfer Fcn' */
  Bench49_B.TransferFcn_ms = 0.0;
  for (i = 0; i < 13; i++) {
    /* TransferFcn: '<S229>/Transfer Fcn' */
    rtb_y_p = Bench49_ConstP.pooled26[i];

    /* TransferFcn: '<S229>/Transfer Fcn' */
    Bench49_B.TransferFcn += rtb_y_p * Bench49_X.TransferFcn_CSTATE[i];

    /* TransferFcn: '<S230>/Transfer Fcn' */
    rtb_dx_hope_idx_2 = Bench49_ConstP.pooled29[i];

    /* TransferFcn: '<S230>/Transfer Fcn' */
    Bench49_B.TransferFcn_j += rtb_dx_hope_idx_2 *
      Bench49_X.TransferFcn_CSTATE_f[i];

    /* TransferFcn: '<S231>/Transfer Fcn' */
    Bench49_B.TransferFcn_a += rtb_y_p * Bench49_X.TransferFcn_CSTATE_a[i];

    /* TransferFcn: '<S232>/Transfer Fcn' */
    Bench49_B.TransferFcn_o += rtb_dx_hope_idx_2 *
      Bench49_X.TransferFcn_CSTATE_i[i];

    /* TransferFcn: '<S233>/Transfer Fcn' */
    Bench49_B.TransferFcn_d += rtb_y_p * Bench49_X.TransferFcn_CSTATE_n[i];

    /* TransferFcn: '<S234>/Transfer Fcn' */
    Bench49_B.TransferFcn_d1 += rtb_dx_hope_idx_2 *
      Bench49_X.TransferFcn_CSTATE_iw[i];

    /* TransferFcn: '<S424>/Transfer Fcn' */
    Bench49_B.TransferFcn_p += rtb_y_p * Bench49_X.TransferFcn_CSTATE_c[i];

    /* TransferFcn: '<S425>/Transfer Fcn' */
    Bench49_B.TransferFcn_m += rtb_dx_hope_idx_2 *
      Bench49_X.TransferFcn_CSTATE_ab[i];

    /* TransferFcn: '<S426>/Transfer Fcn' */
    Bench49_B.TransferFcn_n += rtb_y_p * Bench49_X.TransferFcn_CSTATE_h[i];

    /* TransferFcn: '<S427>/Transfer Fcn' */
    Bench49_B.TransferFcn_i += rtb_dx_hope_idx_2 *
      Bench49_X.TransferFcn_CSTATE_cq[i];

    /* TransferFcn: '<S428>/Transfer Fcn' */
    Bench49_B.TransferFcn_dh += rtb_y_p * Bench49_X.TransferFcn_CSTATE_f5[i];

    /* TransferFcn: '<S429>/Transfer Fcn' */
    Bench49_B.TransferFcn_ms += rtb_dx_hope_idx_2 *
      Bench49_X.TransferFcn_CSTATE_e[i];
  }

  /* TransferFcn: '<S229>/Transfer Fcn' */
  Bench49_B.TransferFcn += 0.21378156502016893 * Bench49_B.e_j[2];

  /* TransferFcn: '<S230>/Transfer Fcn' */
  Bench49_B.TransferFcn_j += 1154.4204511089124 * Bench49_B.e_j[2];

  /* TransferFcn: '<S231>/Transfer Fcn' */
  Bench49_B.TransferFcn_a += 0.21378156502016893 * Bench49_B.e_j[1];

  /* TransferFcn: '<S232>/Transfer Fcn' */
  Bench49_B.TransferFcn_o += 1154.4204511089124 * Bench49_B.e_j[1];

  /* TransferFcn: '<S233>/Transfer Fcn' */
  Bench49_B.TransferFcn_d += 0.21378156502016893 * Bench49_B.e_j[0];

  /* TransferFcn: '<S234>/Transfer Fcn' */
  Bench49_B.TransferFcn_d1 += 1154.4204511089124 * Bench49_B.e_j[0];

  /* TransferFcn: '<S424>/Transfer Fcn' */
  Bench49_B.TransferFcn_p += 0.21378156502016893 * Bench49_B.e[1];

  /* TransferFcn: '<S425>/Transfer Fcn' */
  Bench49_B.TransferFcn_m += 1154.4204511089124 * Bench49_B.e[1];

  /* TransferFcn: '<S426>/Transfer Fcn' */
  Bench49_B.TransferFcn_n += 0.21378156502016893 * Bench49_B.e[2];

  /* TransferFcn: '<S427>/Transfer Fcn' */
  Bench49_B.TransferFcn_i += 1154.4204511089124 * Bench49_B.e[2];

  /* TransferFcn: '<S428>/Transfer Fcn' */
  Bench49_B.TransferFcn_dh += 0.21378156502016893 * Bench49_B.e[0];

  /* TransferFcn: '<S429>/Transfer Fcn' */
  Bench49_B.TransferFcn_ms += 1154.4204511089124 * Bench49_B.e[0];

  /* Sum: '<S242>/Sum2' incorporates:
   *  Sum: '<S242>/Sum'
   */
  rtb_dx_hope_idx_2 = rtb_x_hope_idx_0 - Bench49_Y.LogOmega[0];

  /* Gain: '<S284>/Filter Coefficient' incorporates:
   *  Gain: '<S274>/Derivative Gain'
   *  Integrator: '<S276>/Filter'
   *  Sum: '<S276>/SumD'
   */
  Bench49_B.FilterCoefficient_km = (0.3 * rtb_dx_hope_idx_2 -
    Bench49_X.Filter_CSTATE_p) * 100.0;

  /* Gain: '<S278>/Integral Gain' */
  Bench49_B.IntegralGain = 0.5 * rtb_dx_hope_idx_2;

  /* Sum: '<S242>/Sum2' incorporates:
   *  Sum: '<S242>/Sum1'
   */
  rtb_dx_hope_idx_2 = rtb_x_hope_idx_1 - Bench49_Y.LogOmega[1];

  /* Gain: '<S336>/Filter Coefficient' incorporates:
   *  Gain: '<S326>/Derivative Gain'
   *  Integrator: '<S328>/Filter'
   *  Sum: '<S328>/SumD'
   */
  Bench49_B.FilterCoefficient_b = (0.3 * rtb_dx_hope_idx_2 -
    Bench49_X.Filter_CSTATE_k) * 100.0;

  /* Gain: '<S330>/Integral Gain' */
  Bench49_B.IntegralGain_e = 0.5 * rtb_dx_hope_idx_2;

  /* Sum: '<S242>/Sum2' */
  rtb_dx_hope_idx_2 = rtb_x_hope_idx_2 - Bench49_Y.LogOmega[2];

  /* Gain: '<S388>/Filter Coefficient' incorporates:
   *  Gain: '<S378>/Derivative Gain'
   *  Integrator: '<S380>/Filter'
   *  Sum: '<S380>/SumD'
   */
  Bench49_B.FilterCoefficient_ka = (0.3 * rtb_dx_hope_idx_2 -
    Bench49_X.Filter_CSTATE_i) * 100.0;

  /* Gain: '<S382>/Integral Gain' */
  Bench49_B.IntegralGain_g = 0.5 * rtb_dx_hope_idx_2;
  if (rtmIsMajorTimeStep(Bench49_M)) {
    if (rtmIsMajorTimeStep(Bench49_M) &&
        Bench49_M->Timing.TaskCounters.TID[2] == 0) {
      /* Update for RandomNumber: '<S1>/White Noise' */
      Bench49_DW.NextOutput = rt_nrand_Upu32_Yd_f_pw_snf(&Bench49_DW.RandSeed);
    }
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(Bench49_M)) {
    observe49();
    rt_ertODEUpdateContinuousStates(&Bench49_M->solverInfo);

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     */
    ++Bench49_M->Timing.clockTick0;
    Bench49_M->Timing.t[0] = rtsiGetSolverStopTime(&Bench49_M->solverInfo);

    {
      /* Update absolute timer for sample time: [0.0001s, 0.0s] */
      /* The "clockTick1" counts the number of times the code of this task has
       * been executed. The resolution of this integer timer is 0.0001, which is the step size
       * of the task. Size of "clockTick1" ensures timer will not overflow during the
       * application lifespan selected.
       */
      Bench49_M->Timing.clockTick1++;
    }

    rate_scheduler();
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void Bench49_derivatives(void)
{
  XDot_Bench49_T *_rtXdot;
  int_T is;
  uint32_T ri;
  boolean_T lsat;
  boolean_T usat;
  _rtXdot = ((XDot_Bench49_T *) Bench49_M->derivs);

  /* Derivatives for TransferFcn: '<S428>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE = -1000.0 * Bench49_X.TransferFcn1_CSTATE;
  _rtXdot->TransferFcn1_CSTATE += Bench49_B.TransferFcn_dh;

  /* Derivatives for TransferFcn: '<S424>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_f = -1000.0 * Bench49_X.TransferFcn1_CSTATE_f;
  _rtXdot->TransferFcn1_CSTATE_f += Bench49_B.TransferFcn_p;

  /* Derivatives for TransferFcn: '<S426>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_f5 = -1000.0 * Bench49_X.TransferFcn1_CSTATE_f5;
  _rtXdot->TransferFcn1_CSTATE_f5 += Bench49_B.TransferFcn_n;

  /* Derivatives for TransferFcn: '<S429>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_p = -1000.0 * Bench49_X.TransferFcn1_CSTATE_p;
  _rtXdot->TransferFcn1_CSTATE_p += Bench49_B.TransferFcn_ms;

  /* Derivatives for TransferFcn: '<S425>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_m = -1000.0 * Bench49_X.TransferFcn1_CSTATE_m;
  _rtXdot->TransferFcn1_CSTATE_m += Bench49_B.TransferFcn_m;

  /* Derivatives for TransferFcn: '<S427>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_l = -1000.0 * Bench49_X.TransferFcn1_CSTATE_l;
  _rtXdot->TransferFcn1_CSTATE_l += Bench49_B.TransferFcn_i;

  /* Derivatives for Integrator: '<S432>/Integrator7' */
  _rtXdot->Integrator7_CSTATE = Bench49_B.Integrator6;

  /* Derivatives for Integrator: '<S432>/Integrator9' */
  _rtXdot->Integrator9_CSTATE = Bench49_B.Integrator8;

  /* Derivatives for Integrator: '<S432>/Integrator11' */
  _rtXdot->Integrator11_CSTATE = Bench49_B.Integrator10;

  /* Derivatives for Integrator: '<S411>/Integrator' */
  _rtXdot->Integrator_CSTATE[0] = Bench49_B.dx_hat_c[0];

  /* Derivatives for Integrator: '<S414>/Integrator' */
  _rtXdot->Integrator_CSTATE_g[0] = Bench49_B.dx_hat_b[0];

  /* Derivatives for Integrator: '<S417>/Integrator' */
  _rtXdot->Integrator_CSTATE_m[0] = Bench49_B.dx_hat[0];

  /* Derivatives for Integrator: '<S411>/Integrator' */
  _rtXdot->Integrator_CSTATE[1] = Bench49_B.dx_hat_c[1];

  /* Derivatives for Integrator: '<S414>/Integrator' */
  _rtXdot->Integrator_CSTATE_g[1] = Bench49_B.dx_hat_b[1];

  /* Derivatives for Integrator: '<S417>/Integrator' */
  _rtXdot->Integrator_CSTATE_m[1] = Bench49_B.dx_hat[1];

  /* Derivatives for Integrator: '<S411>/Integrator' */
  _rtXdot->Integrator_CSTATE[2] = Bench49_B.dx_hat_c[2];

  /* Derivatives for Integrator: '<S414>/Integrator' */
  _rtXdot->Integrator_CSTATE_g[2] = Bench49_B.dx_hat_b[2];

  /* Derivatives for Integrator: '<S417>/Integrator' */
  _rtXdot->Integrator_CSTATE_m[2] = Bench49_B.dx_hat[2];

  /* Derivatives for Integrator: '<S411>/Integrator' */
  _rtXdot->Integrator_CSTATE[3] = Bench49_B.dx_hat_c[3];

  /* Derivatives for Integrator: '<S414>/Integrator' */
  _rtXdot->Integrator_CSTATE_g[3] = Bench49_B.dx_hat_b[3];

  /* Derivatives for Integrator: '<S417>/Integrator' */
  _rtXdot->Integrator_CSTATE_m[3] = Bench49_B.dx_hat[3];

  /* Derivatives for StateSpace: '<S237>/State-Space' */
  _rtXdot->StateSpace_CSTATE[3] = 0.0;
  _rtXdot->StateSpace_CSTATE[0U] = Bench49_X.StateSpace_CSTATE[1U];
  _rtXdot->StateSpace_CSTATE[1U] = Bench49_X.StateSpace_CSTATE[2U];
  _rtXdot->StateSpace_CSTATE[2U] = Bench49_X.StateSpace_CSTATE[3U];
  _rtXdot->StateSpace_CSTATE[Bench49_ConstP.pooled37[0U]] +=
    Bench49_ConstP.pooled20[0U] * Bench49_B.TmpSignalConversionAtStateSp_hl[0U];
  for (ri = 1U; ri < 5U; ri++) {
    _rtXdot->StateSpace_CSTATE[Bench49_ConstP.pooled37[ri]] +=
      Bench49_ConstP.pooled20[ri] * Bench49_B.TmpSignalConversionAtStateSp_hl[1U];
  }

  /* End of Derivatives for StateSpace: '<S237>/State-Space' */

  /* Derivatives for StateSpace: '<S235>/State-Space' */
  _rtXdot->StateSpace_CSTATE_m[3] = 0.0;
  _rtXdot->StateSpace_CSTATE_m[0U] = Bench49_X.StateSpace_CSTATE_m[1U];
  _rtXdot->StateSpace_CSTATE_m[1U] = Bench49_X.StateSpace_CSTATE_m[2U];
  _rtXdot->StateSpace_CSTATE_m[2U] = Bench49_X.StateSpace_CSTATE_m[3U];
  _rtXdot->StateSpace_CSTATE_m[Bench49_ConstP.pooled37[0U]] +=
    Bench49_ConstP.pooled20[0U] * Bench49_B.TmpSignalConversionAtStateSpace[0U];
  for (ri = 1U; ri < 5U; ri++) {
    _rtXdot->StateSpace_CSTATE_m[Bench49_ConstP.pooled37[ri]] +=
      Bench49_ConstP.pooled20[ri] * Bench49_B.TmpSignalConversionAtStateSpace[1U];
  }

  /* End of Derivatives for StateSpace: '<S235>/State-Space' */

  /* Derivatives for StateSpace: '<S236>/State-Space' */
  _rtXdot->StateSpace_CSTATE_n[3] = 0.0;
  _rtXdot->StateSpace_CSTATE_n[0U] = Bench49_X.StateSpace_CSTATE_n[1U];
  _rtXdot->StateSpace_CSTATE_n[1U] = Bench49_X.StateSpace_CSTATE_n[2U];
  _rtXdot->StateSpace_CSTATE_n[2U] = Bench49_X.StateSpace_CSTATE_n[3U];
  _rtXdot->StateSpace_CSTATE_n[Bench49_ConstP.pooled37[0U]] +=
    Bench49_ConstP.StateSpace_B_pr[0U] *
    Bench49_B.TmpSignalConversionAtStateSpa_h[0U];
  for (ri = 1U; ri < 5U; ri++) {
    _rtXdot->StateSpace_CSTATE_n[Bench49_ConstP.pooled37[ri]] +=
      Bench49_ConstP.StateSpace_B_pr[ri] *
      Bench49_B.TmpSignalConversionAtStateSpa_h[1U];
  }

  /* End of Derivatives for StateSpace: '<S236>/State-Space' */

  /* Derivatives for TransferFcn: '<S233>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_k = -1000.0 * Bench49_X.TransferFcn1_CSTATE_k;
  _rtXdot->TransferFcn1_CSTATE_k += Bench49_B.TransferFcn_d;

  /* Derivatives for TransferFcn: '<S231>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_pg = -1000.0 * Bench49_X.TransferFcn1_CSTATE_pg;
  _rtXdot->TransferFcn1_CSTATE_pg += Bench49_B.TransferFcn_a;

  /* Derivatives for TransferFcn: '<S229>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_kg = -1000.0 * Bench49_X.TransferFcn1_CSTATE_kg;
  _rtXdot->TransferFcn1_CSTATE_kg += Bench49_B.TransferFcn;

  /* Derivatives for TransferFcn: '<S234>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_d = -1000.0 * Bench49_X.TransferFcn1_CSTATE_d;
  _rtXdot->TransferFcn1_CSTATE_d += Bench49_B.TransferFcn_d1;

  /* Derivatives for TransferFcn: '<S232>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_ft = -1000.0 * Bench49_X.TransferFcn1_CSTATE_ft;
  _rtXdot->TransferFcn1_CSTATE_ft += Bench49_B.TransferFcn_o;

  /* Derivatives for TransferFcn: '<S230>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_ks = -1000.0 * Bench49_X.TransferFcn1_CSTATE_ks;
  _rtXdot->TransferFcn1_CSTATE_ks += Bench49_B.TransferFcn_j;

  /* Derivatives for Integrator: '<S18>/Integrator' */
  _rtXdot->Integrator_CSTATE_n[0] = Bench49_B.dx[0];

  /* Derivatives for Integrator: '<S16>/Integrator' */
  _rtXdot->Integrator_CSTATE_a[0] = Bench49_B.dx_l[0];

  /* Derivatives for Integrator: '<S18>/Integrator' */
  _rtXdot->Integrator_CSTATE_n[1] = Bench49_B.dx[1];

  /* Derivatives for Integrator: '<S16>/Integrator' */
  _rtXdot->Integrator_CSTATE_a[1] = Bench49_B.dx_l[1];

  /* Derivatives for Integrator: '<S18>/Integrator' */
  _rtXdot->Integrator_CSTATE_n[2] = Bench49_B.dx[2];

  /* Derivatives for Integrator: '<S16>/Integrator' */
  _rtXdot->Integrator_CSTATE_a[2] = Bench49_B.dx_l[2];

  /* Derivatives for Integrator: '<S431>/Integrator Limited2' */
  lsat = (Bench49_X.IntegratorLimited2_CSTATE <= -1.5607963267948965);
  usat = (Bench49_X.IntegratorLimited2_CSTATE >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (Bench49_B.Integrator6_m > 0.0)) || (usat
       && (Bench49_B.Integrator6_m < 0.0))) {
    _rtXdot->IntegratorLimited2_CSTATE = Bench49_B.Integrator6_m;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited2_CSTATE = 0.0;
  }

  /* End of Derivatives for Integrator: '<S431>/Integrator Limited2' */

  /* Derivatives for Integrator: '<S431>/Integrator Limited1' */
  lsat = (Bench49_X.IntegratorLimited1_CSTATE <= -1.5607963267948965);
  usat = (Bench49_X.IntegratorLimited1_CSTATE >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (Bench49_B.Integrator8_m > 0.0)) || (usat
       && (Bench49_B.Integrator8_m < 0.0))) {
    _rtXdot->IntegratorLimited1_CSTATE = Bench49_B.Integrator8_m;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited1_CSTATE = 0.0;
  }

  /* End of Derivatives for Integrator: '<S431>/Integrator Limited1' */

  /* Derivatives for Integrator: '<S431>/Integrator Limited' */
  lsat = (Bench49_X.IntegratorLimited_CSTATE <= -1.5607963267948965);
  usat = (Bench49_X.IntegratorLimited_CSTATE >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (Bench49_B.Integrator10_i > 0.0)) ||
      (usat && (Bench49_B.Integrator10_i < 0.0))) {
    _rtXdot->IntegratorLimited_CSTATE = Bench49_B.Integrator10_i;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited_CSTATE = 0.0;
  }

  /* End of Derivatives for Integrator: '<S431>/Integrator Limited' */

  /* Derivatives for Integrator: '<S432>/Integrator6' */
  _rtXdot->Integrator6_CSTATE = Bench49_B.ddW[0];

  /* Derivatives for Integrator: '<S432>/Integrator8' */
  _rtXdot->Integrator8_CSTATE = Bench49_B.ddW[1];

  /* Derivatives for Integrator: '<S432>/Integrator10' */
  _rtXdot->Integrator10_CSTATE = Bench49_B.ddW[2];

  /* Derivatives for Integrator: '<S431>/Integrator6' */
  _rtXdot->Integrator6_CSTATE_h = Bench49_B.ddTheta[0];

  /* Derivatives for Integrator: '<S431>/Integrator8' */
  _rtXdot->Integrator8_CSTATE_g = Bench49_B.ddTheta[1];

  /* Derivatives for Integrator: '<S431>/Integrator10' */
  _rtXdot->Integrator10_CSTATE_g = Bench49_B.ddTheta[2];

  /* Derivatives for Integrator: '<S29>/Integrator' */
  _rtXdot->Integrator_CSTATE_b[0] = Bench49_B.estimatedExtendedStateDerivat_a[0];

  /* Derivatives for Integrator: '<S40>/Integrator' */
  _rtXdot->Integrator_CSTATE_ak[0] = Bench49_B.estimatedExtendedStateDerivat_n[0];

  /* Derivatives for Integrator: '<S51>/Integrator' */
  _rtXdot->Integrator_CSTATE_ar[0] = Bench49_B.estimatedExtendedStateDerivativ[0];

  /* Derivatives for Integrator: '<S29>/Integrator' */
  _rtXdot->Integrator_CSTATE_b[1] = Bench49_B.estimatedExtendedStateDerivat_a[1];

  /* Derivatives for Integrator: '<S40>/Integrator' */
  _rtXdot->Integrator_CSTATE_ak[1] = Bench49_B.estimatedExtendedStateDerivat_n[1];

  /* Derivatives for Integrator: '<S51>/Integrator' */
  _rtXdot->Integrator_CSTATE_ar[1] = Bench49_B.estimatedExtendedStateDerivativ[1];

  /* Derivatives for Integrator: '<S29>/Integrator' */
  _rtXdot->Integrator_CSTATE_b[2] = Bench49_B.estimatedExtendedStateDerivat_a[2];

  /* Derivatives for Integrator: '<S40>/Integrator' */
  _rtXdot->Integrator_CSTATE_ak[2] = Bench49_B.estimatedExtendedStateDerivat_n[2];

  /* Derivatives for Integrator: '<S51>/Integrator' */
  _rtXdot->Integrator_CSTATE_ar[2] = Bench49_B.estimatedExtendedStateDerivativ[2];

  /* Derivatives for TransferFcn: '<S229>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE[0] += Bench49_ConstP.pooled25[is] *
      Bench49_X.TransferFcn_CSTATE[is];
  }

  for (is = 0; is < 12; is++) {
    _rtXdot->TransferFcn_CSTATE[is + 1] += Bench49_X.TransferFcn_CSTATE[is];
  }

  _rtXdot->TransferFcn_CSTATE[0] += Bench49_B.e_j[2];

  /* End of Derivatives for TransferFcn: '<S229>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S230>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_f[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_f[0] += Bench49_ConstP.pooled28[is] *
      Bench49_X.TransferFcn_CSTATE_f[is];
  }

  for (is = 0; is < 12; is++) {
    _rtXdot->TransferFcn_CSTATE_f[is + 1] += Bench49_X.TransferFcn_CSTATE_f[is];
  }

  _rtXdot->TransferFcn_CSTATE_f[0] += Bench49_B.e_j[2];

  /* End of Derivatives for TransferFcn: '<S230>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S231>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_a[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_a[0] += Bench49_ConstP.pooled25[is] *
      Bench49_X.TransferFcn_CSTATE_a[is];
  }

  for (is = 0; is < 12; is++) {
    _rtXdot->TransferFcn_CSTATE_a[is + 1] += Bench49_X.TransferFcn_CSTATE_a[is];
  }

  _rtXdot->TransferFcn_CSTATE_a[0] += Bench49_B.e_j[1];

  /* End of Derivatives for TransferFcn: '<S231>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S232>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_i[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_i[0] += Bench49_ConstP.pooled28[is] *
      Bench49_X.TransferFcn_CSTATE_i[is];
  }

  for (is = 0; is < 12; is++) {
    _rtXdot->TransferFcn_CSTATE_i[is + 1] += Bench49_X.TransferFcn_CSTATE_i[is];
  }

  _rtXdot->TransferFcn_CSTATE_i[0] += Bench49_B.e_j[1];

  /* End of Derivatives for TransferFcn: '<S232>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S233>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_n[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_n[0] += Bench49_ConstP.pooled25[is] *
      Bench49_X.TransferFcn_CSTATE_n[is];
  }

  for (is = 0; is < 12; is++) {
    _rtXdot->TransferFcn_CSTATE_n[is + 1] += Bench49_X.TransferFcn_CSTATE_n[is];
  }

  _rtXdot->TransferFcn_CSTATE_n[0] += Bench49_B.e_j[0];

  /* End of Derivatives for TransferFcn: '<S233>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S234>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_iw[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_iw[0] += Bench49_ConstP.pooled28[is] *
      Bench49_X.TransferFcn_CSTATE_iw[is];
  }

  for (is = 0; is < 12; is++) {
    _rtXdot->TransferFcn_CSTATE_iw[is + 1] += Bench49_X.TransferFcn_CSTATE_iw[is];
  }

  _rtXdot->TransferFcn_CSTATE_iw[0] += Bench49_B.e_j[0];

  /* End of Derivatives for TransferFcn: '<S234>/Transfer Fcn' */

  /* Derivatives for Integrator: '<S198>/Filter' */
  _rtXdot->Filter_CSTATE = Bench49_B.FilterCoefficient;

  /* Derivatives for Integrator: '<S146>/Filter' */
  _rtXdot->Filter_CSTATE_f = Bench49_B.FilterCoefficient_k;

  /* Derivatives for Integrator: '<S94>/Filter' */
  _rtXdot->Filter_CSTATE_a = Bench49_B.FilterCoefficient_c;

  /* Derivatives for TransferFcn: '<S424>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_c[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_c[0] += Bench49_ConstP.pooled25[is] *
      Bench49_X.TransferFcn_CSTATE_c[is];
  }

  for (is = 0; is < 12; is++) {
    _rtXdot->TransferFcn_CSTATE_c[is + 1] += Bench49_X.TransferFcn_CSTATE_c[is];
  }

  _rtXdot->TransferFcn_CSTATE_c[0] += Bench49_B.e[1];

  /* End of Derivatives for TransferFcn: '<S424>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S425>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_ab[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_ab[0] += Bench49_ConstP.pooled28[is] *
      Bench49_X.TransferFcn_CSTATE_ab[is];
  }

  for (is = 0; is < 12; is++) {
    _rtXdot->TransferFcn_CSTATE_ab[is + 1] += Bench49_X.TransferFcn_CSTATE_ab[is];
  }

  _rtXdot->TransferFcn_CSTATE_ab[0] += Bench49_B.e[1];

  /* End of Derivatives for TransferFcn: '<S425>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S426>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_h[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_h[0] += Bench49_ConstP.pooled25[is] *
      Bench49_X.TransferFcn_CSTATE_h[is];
  }

  for (is = 0; is < 12; is++) {
    _rtXdot->TransferFcn_CSTATE_h[is + 1] += Bench49_X.TransferFcn_CSTATE_h[is];
  }

  _rtXdot->TransferFcn_CSTATE_h[0] += Bench49_B.e[2];

  /* End of Derivatives for TransferFcn: '<S426>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S427>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_cq[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_cq[0] += Bench49_ConstP.pooled28[is] *
      Bench49_X.TransferFcn_CSTATE_cq[is];
  }

  for (is = 0; is < 12; is++) {
    _rtXdot->TransferFcn_CSTATE_cq[is + 1] += Bench49_X.TransferFcn_CSTATE_cq[is];
  }

  _rtXdot->TransferFcn_CSTATE_cq[0] += Bench49_B.e[2];

  /* End of Derivatives for TransferFcn: '<S427>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S428>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_f5[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_f5[0] += Bench49_ConstP.pooled25[is] *
      Bench49_X.TransferFcn_CSTATE_f5[is];
  }

  for (is = 0; is < 12; is++) {
    _rtXdot->TransferFcn_CSTATE_f5[is + 1] += Bench49_X.TransferFcn_CSTATE_f5[is];
  }

  _rtXdot->TransferFcn_CSTATE_f5[0] += Bench49_B.e[0];

  /* End of Derivatives for TransferFcn: '<S428>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S429>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_e[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_e[0] += Bench49_ConstP.pooled28[is] *
      Bench49_X.TransferFcn_CSTATE_e[is];
  }

  for (is = 0; is < 12; is++) {
    _rtXdot->TransferFcn_CSTATE_e[is + 1] += Bench49_X.TransferFcn_CSTATE_e[is];
  }

  _rtXdot->TransferFcn_CSTATE_e[0] += Bench49_B.e[0];

  /* End of Derivatives for TransferFcn: '<S429>/Transfer Fcn' */

  /* Derivatives for Integrator: '<S276>/Filter' */
  _rtXdot->Filter_CSTATE_p = Bench49_B.FilterCoefficient_km;

  /* Derivatives for Integrator: '<S328>/Filter' */
  _rtXdot->Filter_CSTATE_k = Bench49_B.FilterCoefficient_b;

  /* Derivatives for Integrator: '<S380>/Filter' */
  _rtXdot->Filter_CSTATE_i = Bench49_B.FilterCoefficient_ka;

  /* Derivatives for Integrator: '<S99>/Integrator' */
  _rtXdot->Integrator_CSTATE_gq = Bench49_B.Sum;

  /* Derivatives for Integrator: '<S151>/Integrator' */
  _rtXdot->Integrator_CSTATE_bb = Bench49_B.Sum1;

  /* Derivatives for Integrator: '<S203>/Integrator' */
  _rtXdot->Integrator_CSTATE_p = Bench49_B.Sum2;

  /* Derivatives for Integrator: '<S281>/Integrator' */
  _rtXdot->Integrator_CSTATE_l = Bench49_B.IntegralGain;

  /* Derivatives for Integrator: '<S333>/Integrator' */
  _rtXdot->Integrator_CSTATE_f = Bench49_B.IntegralGain_e;

  /* Derivatives for Integrator: '<S385>/Integrator' */
  _rtXdot->Integrator_CSTATE_e = Bench49_B.IntegralGain_g;
}

/* Model initialize function */
void Bench49_initialize(void)
{
  /* Registration code */
  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&Bench49_M->solverInfo, &Bench49_M->Timing.simTimeStep);
    rtsiSetTPtr(&Bench49_M->solverInfo, &rtmGetTPtr(Bench49_M));
    rtsiSetStepSizePtr(&Bench49_M->solverInfo, &Bench49_M->Timing.stepSize0);
    rtsiSetdXPtr(&Bench49_M->solverInfo, &Bench49_M->derivs);
    rtsiSetContStatesPtr(&Bench49_M->solverInfo, (real_T **)
                         &Bench49_M->contStates);
    rtsiSetNumContStatesPtr(&Bench49_M->solverInfo,
      &Bench49_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&Bench49_M->solverInfo,
      &Bench49_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&Bench49_M->solverInfo,
      &Bench49_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&Bench49_M->solverInfo,
      &Bench49_M->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&Bench49_M->solverInfo, (boolean_T**)
      &Bench49_M->contStateDisabled);
    rtsiSetErrorStatusPtr(&Bench49_M->solverInfo, (&rtmGetErrorStatus(Bench49_M)));
    rtsiSetRTModelPtr(&Bench49_M->solverInfo, Bench49_M);
  }

  rtsiSetSimTimeStep(&Bench49_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&Bench49_M->solverInfo, false);
  rtsiSetIsContModeFrozen(&Bench49_M->solverInfo, false);
  Bench49_M->intgData.y = Bench49_M->odeY;
  Bench49_M->intgData.f[0] = Bench49_M->odeF[0];
  Bench49_M->intgData.f[1] = Bench49_M->odeF[1];
  Bench49_M->intgData.f[2] = Bench49_M->odeF[2];
  Bench49_M->intgData.f[3] = Bench49_M->odeF[3];
  Bench49_M->contStates = ((X_Bench49_T *) &Bench49_X);
  Bench49_M->contStateDisabled = ((XDis_Bench49_T *) &Bench49_XDis);
  Bench49_M->Timing.tStart = (0.0);
  rtsiSetSolverData(&Bench49_M->solverInfo, (void *)&Bench49_M->intgData);
  rtsiSetSolverName(&Bench49_M->solverInfo,"ode4");
  rtmSetTPtr(Bench49_M, &Bench49_M->Timing.tArray[0]);
  Bench49_M->Timing.stepSize0 = 0.0001;

  /* InitializeConditions for Integrator: '<S411>/Integrator' */
  Bench49_X.Integrator_CSTATE[0] = 0.0;

  /* InitializeConditions for Integrator: '<S414>/Integrator' */
  Bench49_X.Integrator_CSTATE_g[0] = 0.0;

  /* InitializeConditions for Integrator: '<S417>/Integrator' */
  Bench49_X.Integrator_CSTATE_m[0] = 0.0;

  /* InitializeConditions for Integrator: '<S411>/Integrator' */
  Bench49_X.Integrator_CSTATE[1] = 0.0;

  /* InitializeConditions for Integrator: '<S414>/Integrator' */
  Bench49_X.Integrator_CSTATE_g[1] = 0.0;

  /* InitializeConditions for Integrator: '<S417>/Integrator' */
  Bench49_X.Integrator_CSTATE_m[1] = 0.0;

  /* InitializeConditions for Integrator: '<S411>/Integrator' */
  Bench49_X.Integrator_CSTATE[2] = 0.0;

  /* InitializeConditions for Integrator: '<S414>/Integrator' */
  Bench49_X.Integrator_CSTATE_g[2] = 0.0;

  /* InitializeConditions for Integrator: '<S417>/Integrator' */
  Bench49_X.Integrator_CSTATE_m[2] = 0.0;

  /* InitializeConditions for Integrator: '<S411>/Integrator' */
  Bench49_X.Integrator_CSTATE[3] = 0.0;

  /* InitializeConditions for Integrator: '<S414>/Integrator' */
  Bench49_X.Integrator_CSTATE_g[3] = 0.0;

  /* InitializeConditions for Integrator: '<S417>/Integrator' */
  Bench49_X.Integrator_CSTATE_m[3] = 0.0;

  /* InitializeConditions for TransferFcn: '<S428>/Transfer Fcn1' */
  Bench49_X.TransferFcn1_CSTATE = 0.0;

  /* InitializeConditions for TransferFcn: '<S424>/Transfer Fcn1' */
  Bench49_X.TransferFcn1_CSTATE_f = 0.0;

  /* InitializeConditions for TransferFcn: '<S426>/Transfer Fcn1' */
  Bench49_X.TransferFcn1_CSTATE_f5 = 0.0;

  /* InitializeConditions for TransferFcn: '<S429>/Transfer Fcn1' */
  Bench49_X.TransferFcn1_CSTATE_p = 0.0;

  /* InitializeConditions for TransferFcn: '<S425>/Transfer Fcn1' */
  Bench49_X.TransferFcn1_CSTATE_m = 0.0;

  /* InitializeConditions for TransferFcn: '<S427>/Transfer Fcn1' */
  Bench49_X.TransferFcn1_CSTATE_l = 0.0;

  /* InitializeConditions for Integrator: '<S432>/Integrator7' */
  Bench49_X.Integrator7_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S432>/Integrator9' */
  Bench49_X.Integrator9_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S432>/Integrator11' */
  Bench49_X.Integrator11_CSTATE = 0.0;

  /* InitializeConditions for RandomNumber: '<S1>/White Noise' */
  Bench49_DW.RandSeed = 1529675776U;
  Bench49_DW.NextOutput = rt_nrand_Upu32_Yd_f_pw_snf(&Bench49_DW.RandSeed);

  /* InitializeConditions for StateSpace: '<S237>/State-Space' */
  Bench49_X.StateSpace_CSTATE[0] = 0.0;

  /* InitializeConditions for StateSpace: '<S235>/State-Space' */
  Bench49_X.StateSpace_CSTATE_m[0] = 0.0;

  /* InitializeConditions for StateSpace: '<S236>/State-Space' */
  Bench49_X.StateSpace_CSTATE_n[0] = 0.0;

  /* InitializeConditions for StateSpace: '<S237>/State-Space' */
  Bench49_X.StateSpace_CSTATE[1] = 0.0;

  /* InitializeConditions for StateSpace: '<S235>/State-Space' */
  Bench49_X.StateSpace_CSTATE_m[1] = 0.0;

  /* InitializeConditions for StateSpace: '<S236>/State-Space' */
  Bench49_X.StateSpace_CSTATE_n[1] = 0.0;

  /* InitializeConditions for StateSpace: '<S237>/State-Space' */
  Bench49_X.StateSpace_CSTATE[2] = 0.0;

  /* InitializeConditions for StateSpace: '<S235>/State-Space' */
  Bench49_X.StateSpace_CSTATE_m[2] = 0.0;

  /* InitializeConditions for StateSpace: '<S236>/State-Space' */
  Bench49_X.StateSpace_CSTATE_n[2] = 0.0;

  /* InitializeConditions for StateSpace: '<S237>/State-Space' */
  Bench49_X.StateSpace_CSTATE[3] = 0.0;

  /* InitializeConditions for StateSpace: '<S235>/State-Space' */
  Bench49_X.StateSpace_CSTATE_m[3] = 0.0;

  /* InitializeConditions for StateSpace: '<S236>/State-Space' */
  Bench49_X.StateSpace_CSTATE_n[3] = 0.0;

  /* InitializeConditions for TransferFcn: '<S233>/Transfer Fcn1' */
  Bench49_X.TransferFcn1_CSTATE_k = 0.0;

  /* InitializeConditions for TransferFcn: '<S231>/Transfer Fcn1' */
  Bench49_X.TransferFcn1_CSTATE_pg = 0.0;

  /* InitializeConditions for TransferFcn: '<S229>/Transfer Fcn1' */
  Bench49_X.TransferFcn1_CSTATE_kg = 0.0;

  /* InitializeConditions for TransferFcn: '<S234>/Transfer Fcn1' */
  Bench49_X.TransferFcn1_CSTATE_d = 0.0;

  /* InitializeConditions for TransferFcn: '<S232>/Transfer Fcn1' */
  Bench49_X.TransferFcn1_CSTATE_ft = 0.0;

  /* InitializeConditions for TransferFcn: '<S230>/Transfer Fcn1' */
  Bench49_X.TransferFcn1_CSTATE_ks = 0.0;

  /* InitializeConditions for Integrator: '<S431>/Integrator Limited2' */
  Bench49_X.IntegratorLimited2_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S431>/Integrator Limited1' */
  Bench49_X.IntegratorLimited1_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S431>/Integrator Limited' */
  Bench49_X.IntegratorLimited_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S432>/Integrator6' */
  Bench49_X.Integrator6_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S432>/Integrator8' */
  Bench49_X.Integrator8_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S432>/Integrator10' */
  Bench49_X.Integrator10_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S431>/Integrator6' */
  Bench49_X.Integrator6_CSTATE_h = 0.0;

  /* InitializeConditions for Integrator: '<S431>/Integrator8' */
  Bench49_X.Integrator8_CSTATE_g = 0.0;

  /* InitializeConditions for Integrator: '<S431>/Integrator10' */
  Bench49_X.Integrator10_CSTATE_g = 0.0;

  /* InitializeConditions for Integrator: '<S18>/Integrator' */
  Bench49_X.Integrator_CSTATE_n[0] = 0.0;

  /* InitializeConditions for Integrator: '<S16>/Integrator' */
  Bench49_X.Integrator_CSTATE_a[0] = 0.0;

  /* InitializeConditions for Integrator: '<S29>/Integrator' */
  Bench49_X.Integrator_CSTATE_b[0] = 0.0;

  /* InitializeConditions for Integrator: '<S40>/Integrator' */
  Bench49_X.Integrator_CSTATE_ak[0] = 0.0;

  /* InitializeConditions for Integrator: '<S51>/Integrator' */
  Bench49_X.Integrator_CSTATE_ar[0] = 0.0;

  /* InitializeConditions for Integrator: '<S18>/Integrator' */
  Bench49_X.Integrator_CSTATE_n[1] = 0.0;

  /* InitializeConditions for Integrator: '<S16>/Integrator' */
  Bench49_X.Integrator_CSTATE_a[1] = 0.0;

  /* InitializeConditions for Integrator: '<S29>/Integrator' */
  Bench49_X.Integrator_CSTATE_b[1] = 0.0;

  /* InitializeConditions for Integrator: '<S40>/Integrator' */
  Bench49_X.Integrator_CSTATE_ak[1] = 0.0;

  /* InitializeConditions for Integrator: '<S51>/Integrator' */
  Bench49_X.Integrator_CSTATE_ar[1] = 0.0;

  /* InitializeConditions for Integrator: '<S18>/Integrator' */
  Bench49_X.Integrator_CSTATE_n[2] = 0.0;

  /* InitializeConditions for Integrator: '<S16>/Integrator' */
  Bench49_X.Integrator_CSTATE_a[2] = 0.0;

  /* InitializeConditions for Integrator: '<S29>/Integrator' */
  Bench49_X.Integrator_CSTATE_b[2] = 0.0;

  /* InitializeConditions for Integrator: '<S40>/Integrator' */
  Bench49_X.Integrator_CSTATE_ak[2] = 0.0;

  /* InitializeConditions for Integrator: '<S51>/Integrator' */
  Bench49_X.Integrator_CSTATE_ar[2] = 0.0;

  /* InitializeConditions for Integrator: '<S198>/Filter' */
  Bench49_X.Filter_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S146>/Filter' */
  Bench49_X.Filter_CSTATE_f = 0.0;

  /* InitializeConditions for Integrator: '<S94>/Filter' */
  Bench49_X.Filter_CSTATE_a = 0.0;

  /* InitializeConditions for TransferFcn: '<S229>/Transfer Fcn' */
  memset(&Bench49_X.TransferFcn_CSTATE[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S230>/Transfer Fcn' */
  memset(&Bench49_X.TransferFcn_CSTATE_f[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S231>/Transfer Fcn' */
  memset(&Bench49_X.TransferFcn_CSTATE_a[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S232>/Transfer Fcn' */
  memset(&Bench49_X.TransferFcn_CSTATE_i[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S233>/Transfer Fcn' */
  memset(&Bench49_X.TransferFcn_CSTATE_n[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S234>/Transfer Fcn' */
  memset(&Bench49_X.TransferFcn_CSTATE_iw[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S424>/Transfer Fcn' */
  memset(&Bench49_X.TransferFcn_CSTATE_c[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S425>/Transfer Fcn' */
  memset(&Bench49_X.TransferFcn_CSTATE_ab[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S426>/Transfer Fcn' */
  memset(&Bench49_X.TransferFcn_CSTATE_h[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S427>/Transfer Fcn' */
  memset(&Bench49_X.TransferFcn_CSTATE_cq[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S428>/Transfer Fcn' */
  memset(&Bench49_X.TransferFcn_CSTATE_f5[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S429>/Transfer Fcn' */
  memset(&Bench49_X.TransferFcn_CSTATE_e[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for Integrator: '<S276>/Filter' */
  Bench49_X.Filter_CSTATE_p = 0.0;

  /* InitializeConditions for Integrator: '<S328>/Filter' */
  Bench49_X.Filter_CSTATE_k = 0.0;

  /* InitializeConditions for Integrator: '<S380>/Filter' */
  Bench49_X.Filter_CSTATE_i = 0.0;

  /* InitializeConditions for Integrator: '<S99>/Integrator' */
  Bench49_X.Integrator_CSTATE_gq = 0.0;

  /* InitializeConditions for Integrator: '<S151>/Integrator' */
  Bench49_X.Integrator_CSTATE_bb = 0.0;

  /* InitializeConditions for Integrator: '<S203>/Integrator' */
  Bench49_X.Integrator_CSTATE_p = 0.0;

  /* InitializeConditions for Integrator: '<S281>/Integrator' */
  Bench49_X.Integrator_CSTATE_l = 0.0;

  /* InitializeConditions for Integrator: '<S333>/Integrator' */
  Bench49_X.Integrator_CSTATE_f = 0.0;

  /* InitializeConditions for Integrator: '<S385>/Integrator' */
  Bench49_X.Integrator_CSTATE_e = 0.0;
}

/* Model terminate function */
void Bench49_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
