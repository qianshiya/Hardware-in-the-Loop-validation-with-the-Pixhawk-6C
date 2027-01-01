extern void paper47_capture(const double *u);
/*
 * File: cpp_code.c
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

#include "cpp_code.h"
#include "rtwtypes.h"
#include "cpp_code_private.h"
#include <math.h>
#include "rt_nonfinite.h"
#include <string.h>
#include "rt_defines.h"

/* Block signals (default storage) */
B_cpp_code_T cpp_code_B;

/* Continuous states */
X_cpp_code_T cpp_code_X;

/* Disabled State Vector */
XDis_cpp_code_T cpp_code_XDis;

/* Real-time model */
static RT_MODEL_cpp_code_T cpp_code_M_;
RT_MODEL_cpp_code_T *const cpp_code_M = &cpp_code_M_;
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
  (cpp_code_M->Timing.TaskCounters.TID[2])++;
  if ((cpp_code_M->Timing.TaskCounters.TID[2]) > 49) {/* Sample time: [0.005s, 0.0s] */
    cpp_code_M->Timing.TaskCounters.TID[2] = 0;
  }

  (cpp_code_M->Timing.TaskCounters.TID[3])++;
  if ((cpp_code_M->Timing.TaskCounters.TID[3]) > 9999) {/* Sample time: [1.0s, 0.0s] */
    cpp_code_M->Timing.TaskCounters.TID[3] = 0;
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
  cpp_code_derivatives();

  /* f1 = f(t + (h/2), y + (h/2)*f0) */
  temp = 0.5 * h;
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (temp*f0[i]);
  }

  rtsiSetT(si, t + temp);
  rtsiSetdX(si, f1);
  cpp_code_step();
  cpp_code_derivatives();

  /* f2 = f(t + (h/2), y + (h/2)*f1) */
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (temp*f1[i]);
  }

  rtsiSetdX(si, f2);
  cpp_code_step();
  cpp_code_derivatives();

  /* f3 = f(t + h, y + h*f2) */
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (h*f2[i]);
  }

  rtsiSetT(si, tnew);
  rtsiSetdX(si, f3);
  cpp_code_step();
  cpp_code_derivatives();

  /* tnew = t + h
     ynew = y + (h/6)*(f0 + 2*f1 + 2*f2 + 2*f3) */
  temp = h / 6.0;
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + temp*(f0[i] + 2.0*f1[i] + 2.0*f2[i] + f3[i]);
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
void cpp_code_MATLABFunction(real_T rtu_a1, real_T rtu_a2, real_T rtu_a3, real_T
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
void cpp_Linearextendedstateobserver(const real_T
  rtu_previousEstimatedExtendedSt[3], real_T rtu_controlError, real_T
  rtu_controlSignal, real_T rtu_externalInputGainParameter, real_T
  rtu_externalObserverBandwidth, real_T rty_estimatedExtendedStateDeriv[3],
  real_T rtp_inputGainParameter, real_T rtp_observerBandwidth)
{
  real_T c[4];
  real_T a[3];
  real_T b;
  real_T b_observerBandwidth;
  int32_T j;
  int32_T k;
  static const int8_T a_0[9] = { 0, 0, 0, 1, 0, 0, 0, 1, 0 };

  if (rtu_externalObserverBandwidth == 0.0) {
    b_observerBandwidth = rtp_observerBandwidth;
  } else {
    b_observerBandwidth = rtu_externalObserverBandwidth;
  }

  c[0] = 1.0;
  b = rtu_controlError - rtu_previousEstimatedExtendedSt[0];
  for (j = 0; j < 3; j++) {
    c[j + 1] = b_observerBandwidth * c[j];
    for (k = j + 1; k >= 2; k--) {
      c[k - 1] -= c[k - 2] * -b_observerBandwidth;
    }

    a[j] = ((real_T)a_0[j + 3] * rtu_previousEstimatedExtendedSt[1] + 0.0 *
            rtu_previousEstimatedExtendedSt[0]) + (real_T)a_0[j + 6] *
      rtu_previousEstimatedExtendedSt[2];
  }

  rty_estimatedExtendedStateDeriv[0] = (0.0 * rtu_controlSignal + a[0]) + c[1] *
    b;
  if (rtu_externalInputGainParameter == 0.0) {
    b_observerBandwidth = rtp_inputGainParameter;
  } else {
    b_observerBandwidth = rtu_externalInputGainParameter;
  }

  rty_estimatedExtendedStateDeriv[1] = (-b_observerBandwidth * rtu_controlSignal
    + a[1]) + c[2] * b;
  rty_estimatedExtendedStateDeriv[2] = (0.0 * rtu_controlSignal + a[2]) + c[3] *
    b;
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
void cpp_code_MATLABFunction2(const real_T rtu_u[4], real_T rtu_theta, real_T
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
void cpp_code_MATLABFunction_n(real_T rtu_w_W_o, const real_T rtu_x_hat[4],
  real_T rtu_u, real_T rtu_u_j, real_T rtu_b, real_T rty_dx_hat[4])
{
  real_T tmp[8];
  real_T rtu_x_hat_0;
  real_T rtu_x_hat_1;
  real_T rtu_x_hat_2;
  real_T rtu_x_hat_3;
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
  rtu_x_hat_0 = rtu_x_hat[1];
  rtu_x_hat_1 = rtu_x_hat[0];
  rtu_x_hat_2 = rtu_x_hat[2];
  rtu_x_hat_3 = rtu_x_hat[3];
  for (i = 0; i < 4; i++) {
    /* SignalConversion generated from: '<S412>/ SFunction ' */
    rty_dx_hat[i] = ((((real_T)a[i + 4] * rtu_x_hat_0 + (real_T)a[i] *
                       rtu_x_hat_1) + (real_T)a[i + 8] * rtu_x_hat_2) + (real_T)
                     a[i + 12] * rtu_x_hat_3) + (tmp[i + 4] * rtu_u_j + tmp[i] *
      rtu_u);
  }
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

/* Model step function */
void cpp_code_step(void)
{
  real_T ddW_tmp[9];
  real_T rtb_StateSpace[4];
  real_T rtb_StateSpace_c[4];
  real_T rtb_StateSpace_o[4];
  real_T rtb_dx_hope[4];
  real_T d_a[3];
  real_T ds[3];
  real_T rtb_s[3];
  real_T rtb_tau[3];
  real_T tmp[3];
  real_T Constant4_Value;
  real_T Constant4_Value_0;
  real_T Constant4_Value_1;
  real_T Constant5_Value;
  real_T Constant5_Value_0;
  real_T Constant5_Value_1;
  real_T a_des_2;
  real_T a_tmp;
  real_T e_m;
  real_T e_m_0;
  real_T e_m_1;
  real_T rtb_Clock;
  real_T rtb_Sum2_e;
  real_T rtb_TmpSignalConversionAtSFun_0;
  real_T rtb_TmpSignalConversionAtSFun_1;
  real_T rtb_TmpSignalConversionAtSFun_2;
  real_T rtb_TransferFcn1_a;
  real_T rtb_TransferFcn1_e;
  real_T rtb_TransferFcn1_g2;
  real_T rtb_TransferFcn1_i;
  real_T rtb_TransferFcn1_j;
  real_T rtb_TransferFcn1_o;
  real_T rtb_s_0;
  real_T rtb_tau_1;
  real_T rtb_x_hope_tmp;
  real_T rtb_x_hope_tmp_0;
  real_T tmp_0;
  real_T u_tmp;
  int32_T i;
  static const real_T b_a[9] = { -0.005445, 0.0, -0.0, 0.0, -0.005445, 0.0, 0.0,
    0.0, -0.01089 };

  static const real_T c_a[9] = { 0.005445, -0.0, 0.0, -0.0, 0.005445, -0.0, -0.0,
    -0.0, 0.01089 };

  static const real_T d_a_0[9] = { 16.528925619834709, 0.0, 0.0, 0.0,
    16.528925619834709, 0.0, 0.0, 0.0, 8.2644628099173545 };

  static const real_T b[9] = { -16.528925619834709, -0.0, -0.0, -0.0,
    -16.528925619834709, -0.0, -0.0, -0.0, -8.2644628099173545 };

  static const real_T a[9] = { 183.65472910927457, 0.0, 0.0, 0.0,
    183.65472910927457, 0.0, 0.0, 0.0, 91.827364554637285 };

  if (rtmIsMajorTimeStep(cpp_code_M)) {
    /* set solver stop time */
    rtsiSetSolverStopTime(&cpp_code_M->solverInfo,
                          ((cpp_code_M->Timing.clockTick0+1)*
      cpp_code_M->Timing.stepSize0));
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(cpp_code_M)) {
    cpp_code_M->Timing.t[0] = rtsiGetT(&cpp_code_M->solverInfo);
  }

  /* Clock: '<S4>/Clock' */
  rtb_Clock = cpp_code_M->Timing.t[0];

  /* MATLAB Function: '<S4>/Circle' */
  rtb_x_hope_tmp = cos(0.4 * rtb_Clock);
  rtb_x_hope_tmp_0 = sin(0.4 * rtb_Clock);
  rtb_Clock *= 0.1;

  /* MATLAB Function: '<S405>/MATLAB Function' incorporates:
   *  Integrator: '<S432>/Integrator7'
   *  MATLAB Function: '<S4>/Circle'
   */
  rtb_Sum2_e = cpp_code_X.Integrator7_CSTATE - rtb_x_hope_tmp_0;
  cpp_code_B.e[0] = rtb_Sum2_e;

  /* MATLAB Function: '<S243>/OuterLoop' incorporates:
   *  Constant: '<S243>/Constant'
   *  Constant: '<S243>/Constant1'
   *  Constant: '<S243>/Constant2'
   *  Constant: '<S243>/Constant3'
   *  Integrator: '<S411>/Integrator'
   *  MATLAB Function: '<S4>/Circle'
   *  SignalConversion generated from: '<S406>/ SFunction '
   *  TransferFcn: '<S428>/Transfer Fcn1'
   *  TransferFcn: '<S429>/Transfer Fcn1'
   */
  a_des_2 = cpp_code_X.Integrator_CSTATE[1] - 0.4 * rtb_x_hope_tmp;
  rtb_s_0 = (0.01 * rtb_Sum2_e + a_des_2) + 1000.0 *
    cpp_code_X.TransferFcn1_CSTATE * 3.0;
  if (fabs(rtb_s_0) < 0.01) {
    rtb_s_0 = 0.0;
  } else {
    a_tmp = tanh(rtb_s_0);
    u_tmp = atan(rtb_s_0) - a_tmp;
    if (rtIsNaN(u_tmp)) {
      rtb_Sum2_e = (rtNaN);
    } else if (u_tmp < 0.0) {
      rtb_Sum2_e = -1.0;
    } else {
      rtb_Sum2_e = (u_tmp > 0.0);
    }

    rtb_s_0 = rt_powd_snf(fabs(u_tmp), 0.99) * -300.0 * rtb_Sum2_e / (1.0 /
      (rtb_s_0 * rtb_s_0 + 1.0) - (1.0 - a_tmp * a_tmp));
  }

  rtb_tau_1 = ((((-0.16000000000000003 * rtb_x_hope_tmp_0 + 0.09 *
                  cpp_code_X.Integrator_CSTATE[1]) - 0.01 * a_des_2) - 1000.0 *
                cpp_code_X.TransferFcn1_CSTATE_c * 3.0) +
               cpp_code_X.Integrator_CSTATE[2]) + rtb_s_0;

  /* MATLAB Function: '<S405>/MATLAB Function' incorporates:
   *  Integrator: '<S432>/Integrator9'
   *  MATLAB Function: '<S4>/Circle'
   */
  rtb_Sum2_e = cpp_code_X.Integrator9_CSTATE - rtb_x_hope_tmp;
  cpp_code_B.e[1] = rtb_Sum2_e;

  /* MATLAB Function: '<S243>/OuterLoop' incorporates:
   *  Constant: '<S243>/Constant'
   *  Constant: '<S243>/Constant1'
   *  Constant: '<S243>/Constant2'
   *  Constant: '<S243>/Constant3'
   *  Integrator: '<S414>/Integrator'
   *  MATLAB Function: '<S4>/Circle'
   *  SignalConversion generated from: '<S406>/ SFunction '
   *  TransferFcn: '<S424>/Transfer Fcn1'
   *  TransferFcn: '<S425>/Transfer Fcn1'
   */
  a_des_2 = cpp_code_X.Integrator_CSTATE_j[1] - -0.4 * rtb_x_hope_tmp_0;
  rtb_s_0 = (0.01 * rtb_Sum2_e + a_des_2) + 1000.0 *
    cpp_code_X.TransferFcn1_CSTATE_j * 3.0;
  if (fabs(rtb_s_0) < 0.01) {
    rtb_s_0 = 0.0;
  } else {
    a_tmp = tanh(rtb_s_0);
    u_tmp = atan(rtb_s_0) - a_tmp;
    if (rtIsNaN(u_tmp)) {
      rtb_Sum2_e = (rtNaN);
    } else if (u_tmp < 0.0) {
      rtb_Sum2_e = -1.0;
    } else {
      rtb_Sum2_e = (u_tmp > 0.0);
    }

    rtb_s_0 = rt_powd_snf(fabs(u_tmp), 0.99) * -300.0 * rtb_Sum2_e / (1.0 /
      (rtb_s_0 * rtb_s_0 + 1.0) - (1.0 - a_tmp * a_tmp));
  }

  a_des_2 = ((((-0.16000000000000003 * rtb_x_hope_tmp + 0.09 *
                cpp_code_X.Integrator_CSTATE_j[1]) - 0.01 * a_des_2) - 1000.0 *
              cpp_code_X.TransferFcn1_CSTATE_l * 3.0) +
             cpp_code_X.Integrator_CSTATE_j[2]) + rtb_s_0;

  /* MATLAB Function: '<S405>/MATLAB Function' incorporates:
   *  Integrator: '<S432>/Integrator11'
   */
  rtb_Sum2_e = cpp_code_X.Integrator11_CSTATE - rtb_Clock;
  cpp_code_B.e[2] = rtb_Sum2_e;

  /* MATLAB Function: '<S243>/OuterLoop' incorporates:
   *  Constant: '<S243>/Constant'
   *  Constant: '<S243>/Constant1'
   *  Constant: '<S243>/Constant2'
   *  Constant: '<S243>/Constant3'
   *  Integrator: '<S417>/Integrator'
   *  SignalConversion generated from: '<S406>/ SFunction '
   *  TransferFcn: '<S426>/Transfer Fcn1'
   */
  rtb_s_0 = ((cpp_code_X.Integrator_CSTATE_k[1] - 0.1) + 0.01 * rtb_Sum2_e) +
    1000.0 * cpp_code_X.TransferFcn1_CSTATE_a * 3.0;
  if (fabs(rtb_s_0) < 0.01) {
    rtb_s_0 = 0.0;
  } else {
    a_tmp = tanh(rtb_s_0);
    u_tmp = atan(rtb_s_0) - a_tmp;
    if (rtIsNaN(u_tmp)) {
      rtb_Sum2_e = (rtNaN);
    } else if (u_tmp < 0.0) {
      rtb_Sum2_e = -1.0;
    } else {
      rtb_Sum2_e = (u_tmp > 0.0);
    }

    rtb_s_0 = rt_powd_snf(fabs(u_tmp), 0.99) * -300.0 * rtb_Sum2_e / (1.0 /
      (rtb_s_0 * rtb_s_0 + 1.0) - (1.0 - a_tmp * a_tmp));
  }

  /* MATLAB Function: '<S243>/MATLAB Function2' incorporates:
   *  Constant: '<S243>/Constant'
   *  Constant: '<S243>/Constant1'
   *  Integrator: '<S417>/Integrator'
   *  MATLAB Function: '<S243>/OuterLoop'
   *  SignalConversion generated from: '<S406>/ SFunction '
   *  TransferFcn: '<S427>/Transfer Fcn1'
   */
  rtb_TmpSignalConversionAtSFun_0 = rtb_tau_1 * 0.1;
  rtb_TmpSignalConversionAtSFun_1 = a_des_2 * 0.1;
  rtb_TmpSignalConversionAtSFun_2 = ((((0.09 * cpp_code_X.Integrator_CSTATE_k[1]
    - (cpp_code_X.Integrator_CSTATE_k[1] - 0.1) * 0.01) - 1000.0 *
    cpp_code_X.TransferFcn1_CSTATE_n * 3.0) + cpp_code_X.Integrator_CSTATE_k[2])
    + rtb_s_0) * 0.1;

  /* MATLAB Function: '<S407>/MATLAB Function2' incorporates:
   *  Integrator: '<S411>/Integrator'
   *  Integrator: '<S432>/Integrator7'
   */
  cpp_code_MATLABFunction2(cpp_code_X.Integrator_CSTATE,
    cpp_code_X.Integrator7_CSTATE, &rtb_Sum2_e);

  /* MATLAB Function: '<S411>/MATLAB Function' incorporates:
   *  Constant: '<S403>/Constant'
   *  Constant: '<S411>/Constant'
   *  Integrator: '<S411>/Integrator'
   */
  cpp_code_MATLABFunction_n(5.0, cpp_code_X.Integrator_CSTATE,
    rtb_TmpSignalConversionAtSFun_0, rtb_Sum2_e, 1.0, cpp_code_B.dx_hat_j);

  /* MATLAB Function: '<S408>/MATLAB Function2' incorporates:
   *  Integrator: '<S414>/Integrator'
   *  Integrator: '<S432>/Integrator9'
   */
  cpp_code_MATLABFunction2(cpp_code_X.Integrator_CSTATE_j,
    cpp_code_X.Integrator9_CSTATE, &rtb_Sum2_e);

  /* MATLAB Function: '<S414>/MATLAB Function' incorporates:
   *  Constant: '<S403>/Constant'
   *  Constant: '<S414>/Constant'
   *  Integrator: '<S414>/Integrator'
   */
  cpp_code_MATLABFunction_n(5.0, cpp_code_X.Integrator_CSTATE_j,
    rtb_TmpSignalConversionAtSFun_1, rtb_Sum2_e, 1.0, cpp_code_B.dx_hat_p);

  /* MATLAB Function: '<S409>/MATLAB Function2' incorporates:
   *  Integrator: '<S417>/Integrator'
   *  Integrator: '<S432>/Integrator11'
   */
  cpp_code_MATLABFunction2(cpp_code_X.Integrator_CSTATE_k,
    cpp_code_X.Integrator11_CSTATE, &rtb_Sum2_e);

  /* MATLAB Function: '<S417>/MATLAB Function' incorporates:
   *  Constant: '<S403>/Constant'
   *  Constant: '<S417>/Constant'
   *  Integrator: '<S417>/Integrator'
   */
  cpp_code_MATLABFunction_n(5.0, cpp_code_X.Integrator_CSTATE_k,
    rtb_TmpSignalConversionAtSFun_2, rtb_Sum2_e, 1.0, cpp_code_B.dx_hat);

  /* StateSpace: '<S237>/State-Space' */
  rtb_StateSpace[0U] = cpp_code_X.StateSpace_CSTATE[0U];
  rtb_StateSpace[1U] = cpp_code_X.StateSpace_CSTATE[1U];
  rtb_StateSpace[2U] = cpp_code_X.StateSpace_CSTATE[2U];
  rtb_StateSpace[3U] = cpp_code_X.StateSpace_CSTATE[3U];

  /* StateSpace: '<S235>/State-Space' */
  rtb_StateSpace_c[0U] = cpp_code_X.StateSpace_CSTATE_a[0U];
  rtb_StateSpace_c[1U] = cpp_code_X.StateSpace_CSTATE_a[1U];
  rtb_StateSpace_c[2U] = cpp_code_X.StateSpace_CSTATE_a[2U];
  rtb_StateSpace_c[3U] = cpp_code_X.StateSpace_CSTATE_a[3U];

  /* StateSpace: '<S236>/State-Space' */
  rtb_StateSpace_o[0U] = cpp_code_X.StateSpace_CSTATE_a3[0U];
  rtb_StateSpace_o[1U] = cpp_code_X.StateSpace_CSTATE_a3[1U];
  rtb_StateSpace_o[2U] = cpp_code_X.StateSpace_CSTATE_a3[2U];
  rtb_StateSpace_o[3U] = cpp_code_X.StateSpace_CSTATE_a3[3U];

  /* TransferFcn: '<S233>/Transfer Fcn1' */
  rtb_TransferFcn1_i = 1000.0 * cpp_code_X.TransferFcn1_CSTATE_n0;

  /* TransferFcn: '<S231>/Transfer Fcn1' */
  rtb_TransferFcn1_g2 = 1000.0 * cpp_code_X.TransferFcn1_CSTATE_m;

  /* TransferFcn: '<S229>/Transfer Fcn1' */
  rtb_TransferFcn1_o = 1000.0 * cpp_code_X.TransferFcn1_CSTATE_i;

  /* TransferFcn: '<S234>/Transfer Fcn1' */
  rtb_TransferFcn1_a = 1000.0 * cpp_code_X.TransferFcn1_CSTATE_az;

  /* TransferFcn: '<S232>/Transfer Fcn1' */
  rtb_TransferFcn1_j = 1000.0 * cpp_code_X.TransferFcn1_CSTATE_b;

  /* TransferFcn: '<S230>/Transfer Fcn1' */
  rtb_TransferFcn1_e = 1000.0 * cpp_code_X.TransferFcn1_CSTATE_b5;

  /* Integrator: '<S431>/Integrator Limited' */
  /* Limited  Integrator  */
  if (cpp_code_X.IntegratorLimited_CSTATE >= 1.5607963267948965) {
    cpp_code_X.IntegratorLimited_CSTATE = 1.5607963267948965;
  } else if (cpp_code_X.IntegratorLimited_CSTATE <= -1.5607963267948965) {
    cpp_code_X.IntegratorLimited_CSTATE = -1.5607963267948965;
  }

  /* Integrator: '<S431>/Integrator Limited2' */
  /* Limited  Integrator  */
  if (cpp_code_X.IntegratorLimited2_CSTATE >= 1.5607963267948965) {
    cpp_code_X.IntegratorLimited2_CSTATE = 1.5607963267948965;
  } else if (cpp_code_X.IntegratorLimited2_CSTATE <= -1.5607963267948965) {
    cpp_code_X.IntegratorLimited2_CSTATE = -1.5607963267948965;
  }

  /* Integrator: '<S431>/Integrator Limited1' */
  /* Limited  Integrator  */
  if (cpp_code_X.IntegratorLimited1_CSTATE >= 1.5607963267948965) {
    cpp_code_X.IntegratorLimited1_CSTATE = 1.5607963267948965;
  } else if (cpp_code_X.IntegratorLimited1_CSTATE <= -1.5607963267948965) {
    cpp_code_X.IntegratorLimited1_CSTATE = -1.5607963267948965;
  }

  /* MATLAB Function: '<S222>/MATLAB Function' incorporates:
   *  Integrator: '<S16>/Integrator'
   *  Integrator: '<S18>/Integrator'
   *  Integrator: '<S431>/Integrator Limited'
   *  Integrator: '<S431>/Integrator Limited1'
   *  Integrator: '<S431>/Integrator Limited2'
   *  SignalConversion generated from: '<S224>/ SFunction '
   *  Sum: '<S24>/Sum'
   *  Sum: '<S24>/Sum1'
   */
  cpp_code_B.Sum = cpp_code_X.Integrator_CSTATE_f[0] -
    cpp_code_X.IntegratorLimited2_CSTATE;
  cpp_code_B.e_m[0] = cpp_code_B.Sum;
  cpp_code_B.Sum1 = cpp_code_X.Integrator_CSTATE_g[0] -
    cpp_code_X.IntegratorLimited1_CSTATE;
  cpp_code_B.e_m[1] = cpp_code_B.Sum1;
  cpp_code_B.e_m[2] = 0.0 - cpp_code_X.IntegratorLimited_CSTATE;

  /* MATLAB Function: '<S25>/MATLAB Function3' incorporates:
   *  Integrator: '<S16>/Integrator'
   *  Integrator: '<S18>/Integrator'
   *  SignalConversion generated from: '<S221>/ SFunction '
   *  StateSpace: '<S235>/State-Space'
   *  StateSpace: '<S236>/State-Space'
   *  StateSpace: '<S237>/State-Space'
   */
  rtb_s[0] = cpp_code_X.Integrator_CSTATE_f[1] - cpp_code_X.StateSpace_CSTATE[1U];
  rtb_s[1] = cpp_code_X.Integrator_CSTATE_g[1] - cpp_code_X.StateSpace_CSTATE_a
    [1U];
  rtb_s[2] = 0.0 - cpp_code_X.StateSpace_CSTATE_a3[1U];

  /* SignalConversion generated from: '<S221>/ SFunction ' incorporates:
   *  MATLAB Function: '<S25>/MATLAB Function3'
   *  StateSpace: '<S235>/State-Space'
   *  StateSpace: '<S236>/State-Space'
   *  StateSpace: '<S237>/State-Space'
   */
  rtb_s_0 = cpp_code_X.StateSpace_CSTATE[2U];
  rtb_tau_1 = cpp_code_X.StateSpace_CSTATE_a[2U];
  tmp_0 = cpp_code_X.StateSpace_CSTATE_a3[2U];

  /* SignalConversion generated from: '<S221>/ SFunction ' incorporates:
   *  Integrator: '<S16>/Integrator'
   *  Integrator: '<S18>/Integrator'
   *  MATLAB Function: '<S25>/MATLAB Function3'
   */
  tmp[0] = cpp_code_X.Integrator_CSTATE_f[2];
  tmp[1] = cpp_code_X.Integrator_CSTATE_g[2];
  tmp[2] = 0.0;

  /* MATLAB Function: '<S25>/MATLAB Function3' incorporates:
   *  Constant: '<S25>/Constant1'
   *  Constant: '<S25>/Constant4'
   *  Constant: '<S25>/Constant5'
   *  Constant: '<S25>/Constant6'
   *  SignalConversion generated from: '<S221>/ SFunction '
   */
  e_m = cpp_code_B.e_m[1];
  e_m_0 = cpp_code_B.e_m[0];
  e_m_1 = cpp_code_B.e_m[2];
  for (i = 0; i < 3; i++) {
    Constant4_Value = cpp_code_ConstP.Constant4_Value[i + 3];
    Constant4_Value_0 = cpp_code_ConstP.Constant4_Value[i];
    Constant4_Value_1 = cpp_code_ConstP.Constant4_Value[i + 6];
    Constant5_Value = cpp_code_ConstP.Constant5_Value[i + 3];
    Constant5_Value_0 = cpp_code_ConstP.Constant5_Value[i];
    Constant5_Value_1 = cpp_code_ConstP.Constant5_Value[i + 6];
    a_des_2 = (((Constant4_Value * e_m + Constant4_Value_0 * e_m_0) +
                Constant4_Value_1 * e_m_1) + rtb_s[i]) + ((Constant5_Value *
      rtb_TransferFcn1_g2 + Constant5_Value_0 * rtb_TransferFcn1_i) +
      Constant5_Value_1 * rtb_TransferFcn1_o);
    if (fabs(a_des_2) < 0.01) {
      if (rtIsNaN(a_des_2)) {
        rtb_Sum2_e = (rtNaN);
      } else if (a_des_2 < 0.0) {
        rtb_Sum2_e = -1.0;
      } else {
        rtb_Sum2_e = (a_des_2 > 0.0);
      }

      rtb_Sum2_e *= 0.01;
    } else {
      a_tmp = tanh(a_des_2);
      u_tmp = atan(a_des_2) - a_tmp;
      if (rtIsNaN(u_tmp)) {
        rtb_Sum2_e = (rtNaN);
      } else if (u_tmp < 0.0) {
        rtb_Sum2_e = -1.0;
      } else {
        rtb_Sum2_e = (u_tmp > 0.0);
      }

      rtb_Sum2_e = rt_powd_snf(fabs(u_tmp), 0.99) * -9.0 * rtb_Sum2_e / (1.0 /
        (a_des_2 * a_des_2 + 1.0) - (1.0 - a_tmp * a_tmp));
    }

    rtb_tau[i] = ((((Constant5_Value * rtb_TransferFcn1_j + Constant5_Value_0 *
                     rtb_TransferFcn1_a) + Constant5_Value_1 *
                    rtb_TransferFcn1_e) + ((Constant4_Value * rtb_s[1] +
      Constant4_Value_0 * rtb_s[0]) + Constant4_Value_1 * rtb_s[2])) + tmp[i]) -
      rtb_Sum2_e;
  }

  /* MATLAB Function: '<S12>/MATLAB Function1' */
  rtb_s[0] = rtb_TmpSignalConversionAtSFun_0;
  rtb_s[1] = rtb_TmpSignalConversionAtSFun_1;
  rtb_s[2] = rtb_TmpSignalConversionAtSFun_2 + 9.8;
  a_des_2 = sqrt((rtb_TmpSignalConversionAtSFun_0 *
                  rtb_TmpSignalConversionAtSFun_0 +
                  rtb_TmpSignalConversionAtSFun_1 *
                  rtb_TmpSignalConversionAtSFun_1) +
                 (rtb_TmpSignalConversionAtSFun_2 + 9.8) *
                 (rtb_TmpSignalConversionAtSFun_2 + 9.8));

  /* MATLAB Function: '<S25>/MATLAB Function3' */
  rtb_Sum2_e = rtb_tau[1];
  rtb_TmpSignalConversionAtSFun_0 = rtb_tau[0];
  rtb_TmpSignalConversionAtSFun_1 = rtb_tau[2];
  for (i = 0; i < 3; i++) {
    rtb_tau[i] = ((b_a[i + 3] * rtb_tau_1 + b_a[i] * rtb_s_0) + b_a[i + 6] *
                  tmp_0) + ((c_a[i + 3] * rtb_Sum2_e + c_a[i] *
      rtb_TmpSignalConversionAtSFun_0) + c_a[i + 6] *
      rtb_TmpSignalConversionAtSFun_1);

    /* MATLAB Function: '<S12>/MATLAB Function1' */
    rtb_s[i] /= a_des_2;
  }

  /* MATLAB Function: '<S12>/MATLAB Function1' incorporates:
   *  Integrator: '<S431>/Integrator Limited'
   *  MATLAB Function: '<S6>/MATLAB Function'
   */
  rtb_TmpSignalConversionAtSFun_0 = sin(cpp_code_X.IntegratorLimited_CSTATE);
  a_tmp = cos(cpp_code_X.IntegratorLimited_CSTATE);
  rtb_Sum2_e = asin(fmin(fmax(rtb_TmpSignalConversionAtSFun_0 * rtb_s[0] - a_tmp
    * rtb_s[1], -1.0), 1.0));

  /* Integrator: '<S432>/Integrator6' */
  cpp_code_B.Integrator6 = cpp_code_X.Integrator6_CSTATE;

  /* Integrator: '<S432>/Integrator8' */
  cpp_code_B.Integrator8 = cpp_code_X.Integrator8_CSTATE;

  /* Integrator: '<S432>/Integrator10' */
  cpp_code_B.Integrator10 = cpp_code_X.Integrator10_CSTATE;

  /* Integrator: '<S431>/Integrator6' */
  cpp_code_B.Integrator6_p = cpp_code_X.Integrator6_CSTATE_p;

  /* Integrator: '<S431>/Integrator8' */
  cpp_code_B.Integrator8_c = cpp_code_X.Integrator8_CSTATE_e;

  /* Integrator: '<S431>/Integrator10' */
  cpp_code_B.Integrator10_g = cpp_code_X.Integrator10_CSTATE_e;

  /* MATLAB Function: '<S25>/MATLAB Function3' incorporates:
   *  StateSpace: '<S235>/State-Space'
   *  StateSpace: '<S236>/State-Space'
   *  StateSpace: '<S237>/State-Space'
   */
  tmp[0] = -(-0.005445 * cpp_code_X.StateSpace_CSTATE_a[1U] *
             cpp_code_X.StateSpace_CSTATE_a3[1U] / 0.005445);
  tmp[1] = -(0.005445 * cpp_code_X.StateSpace_CSTATE[1U] *
             cpp_code_X.StateSpace_CSTATE_a3[1U] / 0.005445);
  tmp[2] = -(0.0 * cpp_code_X.StateSpace_CSTATE[1U] *
             cpp_code_X.StateSpace_CSTATE_a[1U] / 0.01089);
  rtb_s_0 = cpp_code_X.StateSpace_CSTATE_a[1U];
  rtb_tau_1 = cpp_code_X.StateSpace_CSTATE[1U];
  tmp_0 = cpp_code_X.StateSpace_CSTATE_a3[1U];
  for (i = 0; i < 3; i++) {
    d_a[i] = ((d_a_0[i + 3] * rtb_s_0 + d_a_0[i] * rtb_tau_1) + d_a_0[i + 6] *
              tmp_0) + tmp[i];
  }

  /* SignalConversion generated from: '<S430>/ SFunction ' incorporates:
   *  MATLAB Function: '<S12>/MATLAB Function1'
   *  MATLAB Function: '<S6>/MATLAB Function'
   */
  rtb_dx_hope[0] = a_des_2;

  /* MATLAB Function: '<S25>/MATLAB Function3' */
  a_des_2 = d_a[1];
  rtb_s_0 = d_a[0];
  rtb_tau_1 = d_a[2];

  /* MATLAB Function: '<S6>/MATLAB Function' incorporates:
   *  Integrator: '<S431>/Integrator Limited1'
   *  Integrator: '<S431>/Integrator Limited2'
   *  SignalConversion generated from: '<S430>/ SFunction '
   */
  ds[0] = -0.005445 * cpp_code_B.Integrator8_c * cpp_code_B.Integrator10_g /
    0.005445;
  ds[1] = 0.005445 * cpp_code_B.Integrator6_p * cpp_code_B.Integrator10_g /
    0.005445;
  ds[2] = 0.0 * cpp_code_B.Integrator6_p * cpp_code_B.Integrator8_c / 0.01089;
  tmp_0 = cos(cpp_code_X.IntegratorLimited2_CSTATE);
  rtb_TmpSignalConversionAtSFun_1 = sin(cpp_code_X.IntegratorLimited2_CSTATE);
  u_tmp = sin(cpp_code_X.IntegratorLimited1_CSTATE) * tmp_0;
  ddW_tmp[0] = u_tmp * a_tmp + rtb_TmpSignalConversionAtSFun_1 *
    rtb_TmpSignalConversionAtSFun_0;
  ddW_tmp[3] = 0.0;
  ddW_tmp[6] = 0.0;
  ddW_tmp[1] = 0.0;
  ddW_tmp[4] = u_tmp * rtb_TmpSignalConversionAtSFun_0 -
    rtb_TmpSignalConversionAtSFun_1 * a_tmp;
  ddW_tmp[7] = 0.0;
  ddW_tmp[2] = 0.0;
  ddW_tmp[5] = 0.0;
  ddW_tmp[8] = cos(cpp_code_X.IntegratorLimited1_CSTATE) * tmp_0;
  tmp_0 = rtb_dx_hope[0];
  rtb_TmpSignalConversionAtSFun_0 = rtb_dx_hope[0];
  rtb_TmpSignalConversionAtSFun_1 = rtb_dx_hope[0];

  /* SignalConversion generated from: '<S430>/ SFunction ' incorporates:
   *  MATLAB Function: '<S6>/MATLAB Function'
   */
  tmp[0] = 0.09 * cpp_code_B.Integrator6;
  tmp[1] = 0.09 * cpp_code_B.Integrator8;
  tmp[2] = 0.09 * cpp_code_B.Integrator10;

  /* MATLAB Function: '<S6>/MATLAB Function' */
  d_a[0] = 0.0;
  d_a[1] = 0.0;
  d_a[2] = -9.8;
  for (i = 0; i < 3; i++) {
    /* SignalConversion generated from: '<S430>/ SFunction ' incorporates:
     *  MATLAB Function: '<S25>/MATLAB Function3'
     *  MATLAB Function: '<S6>/MATLAB Function'
     */
    rtb_dx_hope[i + 1] = ((c_a[i + 3] * a_des_2 + c_a[i] * rtb_s_0) + c_a[i + 6]
                          * rtb_tau_1) + rtb_tau[i];

    /* MATLAB Function: '<S6>/MATLAB Function' */
    cpp_code_B.ddW[i] = (((ddW_tmp[i + 3] * rtb_TmpSignalConversionAtSFun_0 +
      ddW_tmp[i] * tmp_0) + ddW_tmp[i + 6] * rtb_TmpSignalConversionAtSFun_1) -
                         tmp[i]) + d_a[i];
  }

  /* MATLAB Function: '<S6>/MATLAB Function' incorporates:
   *  Constant: '<S6>/Constant'
   *  SignalConversion generated from: '<S430>/ SFunction '
   */
  if (rtmIsMajorTimeStep(cpp_code_M)) paper47_capture(rtb_dx_hope);
  tmp_0 = rtb_dx_hope[1];
  rtb_TmpSignalConversionAtSFun_0 = rtb_dx_hope[2];
  rtb_TmpSignalConversionAtSFun_1 = rtb_dx_hope[3];
  memcpy(&ddW_tmp[0], &b[0], 9U * sizeof(real_T));
  for (i = 0; i < 3; i++) {
    rtb_s_0 = ds[i];
    cpp_code_B.ddTheta[i] = (((a[i + 3] * rtb_TmpSignalConversionAtSFun_0 + a[i]
      * tmp_0) + a[i + 6] * rtb_TmpSignalConversionAtSFun_1) + (0.0 * rtb_s_0 +
      rtb_s_0)) + ((ddW_tmp[i + 3] * cpp_code_B.Integrator8_c + ddW_tmp[i] *
                    cpp_code_B.Integrator6_p) + ddW_tmp[i + 6] *
                   cpp_code_B.Integrator10_g);
  }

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
  cpp_code_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0, 100.0,
    cpp_code_X.Integrator_CSTATE_g, rt_atan2d_snf(cos
    (cpp_code_X.IntegratorLimited_CSTATE) * rtb_s[0] + sin
    (cpp_code_X.IntegratorLimited_CSTATE) * rtb_s[1], cos(rtb_Sum2_e)),
    cpp_code_B.dx_a);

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
  cpp_code_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0, 100.0,
    cpp_code_X.Integrator_CSTATE_f, rtb_Sum2_e, cpp_code_B.dx);

  /* MATLAB Function: '<S31>/Extended state feedback robust controller' incorporates:
   *  Integrator: '<S29>/Integrator'
   */
  Extendedstatefeedbackrobustcont(0.0, cpp_code_X.Integrator_CSTATE_o, 0.0,
    &rtb_Sum2_e, 2.0, 1.0);

  /* MATLAB Function: '<S29>/Linear extended state observer' incorporates:
   *  Integrator: '<S18>/Integrator'
   *  Integrator: '<S29>/Integrator'
   *  Integrator: '<S431>/Integrator Limited2'
   *  Sum: '<S23>/Sum'
   */
  cpp_Linearextendedstateobserver(cpp_code_X.Integrator_CSTATE_o,
    cpp_code_X.Integrator_CSTATE_f[0] - cpp_code_X.IntegratorLimited2_CSTATE,
    rtb_Sum2_e, 0.0, 0.0, cpp_code_B.estimatedExtendedStateDerivat_o, 1.0, 10.0);

  /* MATLAB Function: '<S42>/Extended state feedback robust controller' incorporates:
   *  Integrator: '<S40>/Integrator'
   */
  Extendedstatefeedbackrobustcont(0.0, cpp_code_X.Integrator_CSTATE_jt, 0.0,
    &rtb_Sum2_e, 2.0, 1.0);

  /* MATLAB Function: '<S40>/Linear extended state observer' incorporates:
   *  Integrator: '<S16>/Integrator'
   *  Integrator: '<S40>/Integrator'
   *  Integrator: '<S431>/Integrator Limited1'
   *  Sum: '<S23>/Sum1'
   */
  cpp_Linearextendedstateobserver(cpp_code_X.Integrator_CSTATE_jt,
    cpp_code_X.Integrator_CSTATE_g[0] - cpp_code_X.IntegratorLimited1_CSTATE,
    rtb_Sum2_e, 0.0, 0.0, cpp_code_B.estimatedExtendedStateDerivat_e, 1.0, 10.0);

  /* MATLAB Function: '<S53>/Extended state feedback robust controller' incorporates:
   *  Integrator: '<S51>/Integrator'
   */
  Extendedstatefeedbackrobustcont(0.0, cpp_code_X.Integrator_CSTATE_d, 0.0,
    &rtb_Sum2_e, 2.0, 1.0);

  /* MATLAB Function: '<S51>/Linear extended state observer' incorporates:
   *  Integrator: '<S431>/Integrator Limited'
   *  Integrator: '<S51>/Integrator'
   *  Sum: '<S23>/Sum2'
   */
  cpp_Linearextendedstateobserver(cpp_code_X.Integrator_CSTATE_d, 0.0 -
    cpp_code_X.IntegratorLimited_CSTATE, rtb_Sum2_e, 0.0, 0.0,
    cpp_code_B.estimatedExtendedStateDerivativ, 1.0, 10.0);

  /* MATLAB Function: '<S235>/MATLAB Function2' incorporates:
   *  Integrator: '<S431>/Integrator Limited1'
   */
  cpp_code_MATLABFunction2(rtb_StateSpace_c,
    cpp_code_X.IntegratorLimited1_CSTATE, &rtb_Sum2_e);

  /* SignalConversion generated from: '<S235>/State-Space' */
  cpp_code_B.TmpSignalConversionAtStateSpace[0] = rtb_tau[1];
  cpp_code_B.TmpSignalConversionAtStateSpace[1] = rtb_Sum2_e;

  /* MATLAB Function: '<S236>/MATLAB Function2' incorporates:
   *  Integrator: '<S431>/Integrator Limited'
   */
  cpp_code_MATLABFunction2(rtb_StateSpace_o, cpp_code_X.IntegratorLimited_CSTATE,
    &rtb_Sum2_e);

  /* SignalConversion generated from: '<S236>/State-Space' */
  cpp_code_B.TmpSignalConversionAtStateSpa_h[0] = rtb_tau[2];
  cpp_code_B.TmpSignalConversionAtStateSpa_h[1] = rtb_Sum2_e;

  /* MATLAB Function: '<S237>/MATLAB Function2' incorporates:
   *  Integrator: '<S431>/Integrator Limited2'
   */
  cpp_code_MATLABFunction2(rtb_StateSpace, cpp_code_X.IntegratorLimited2_CSTATE,
    &rtb_Sum2_e);

  /* SignalConversion generated from: '<S237>/State-Space' */
  cpp_code_B.TmpSignalConversionAtStateSp_hl[0] = rtb_tau[0];
  cpp_code_B.TmpSignalConversionAtStateSp_hl[1] = rtb_Sum2_e;

  /* MATLAB Function: '<S55>/Last element of estimated extended state' incorporates:
   *  Integrator: '<S51>/Integrator'
   */
  Lastelementofestimatedextendeds(cpp_code_X.Integrator_CSTATE_d, &rtb_Sum2_e);

  /* MATLAB Function: '<S44>/Last element of estimated extended state' incorporates:
   *  Integrator: '<S40>/Integrator'
   */
  Lastelementofestimatedextendeds(cpp_code_X.Integrator_CSTATE_jt, &rtb_Sum2_e);

  /* MATLAB Function: '<S33>/Last element of estimated extended state' incorporates:
   *  Integrator: '<S29>/Integrator'
   */
  Lastelementofestimatedextendeds(cpp_code_X.Integrator_CSTATE_o, &rtb_Sum2_e);

  /* TransferFcn: '<S229>/Transfer Fcn' */
  cpp_code_B.TransferFcn = 0.0;

  /* TransferFcn: '<S230>/Transfer Fcn' */
  cpp_code_B.TransferFcn_l = 0.0;

  /* TransferFcn: '<S231>/Transfer Fcn' */
  cpp_code_B.TransferFcn_a = 0.0;

  /* TransferFcn: '<S232>/Transfer Fcn' */
  cpp_code_B.TransferFcn_b = 0.0;

  /* TransferFcn: '<S233>/Transfer Fcn' */
  cpp_code_B.TransferFcn_d = 0.0;

  /* TransferFcn: '<S234>/Transfer Fcn' */
  cpp_code_B.TransferFcn_g = 0.0;

  /* Gain: '<S154>/Filter Coefficient' incorporates:
   *  Gain: '<S144>/Derivative Gain'
   *  Integrator: '<S146>/Filter'
   *  Sum: '<S146>/SumD'
   */
  cpp_code_B.FilterCoefficient = (0.6 * cpp_code_B.Sum1 -
    cpp_code_X.Filter_CSTATE) * 100.0;

  /* Gain: '<S102>/Filter Coefficient' incorporates:
   *  Gain: '<S92>/Derivative Gain'
   *  Integrator: '<S94>/Filter'
   *  Sum: '<S94>/SumD'
   */
  cpp_code_B.FilterCoefficient_o = (0.6 * cpp_code_B.Sum -
    cpp_code_X.Filter_CSTATE_k) * 100.0;

  /* Sum: '<S24>/Sum2' incorporates:
   *  Integrator: '<S431>/Integrator Limited'
   */
  cpp_code_B.Sum2 = 0.0 - cpp_code_X.IntegratorLimited_CSTATE;

  /* Gain: '<S206>/Filter Coefficient' incorporates:
   *  Gain: '<S196>/Derivative Gain'
   *  Integrator: '<S198>/Filter'
   *  Sum: '<S198>/SumD'
   */
  cpp_code_B.FilterCoefficient_k = (0.6 * cpp_code_B.Sum2 -
    cpp_code_X.Filter_CSTATE_a) * 100.0;

  /* TransferFcn: '<S424>/Transfer Fcn' */
  cpp_code_B.TransferFcn_m = 0.0;

  /* TransferFcn: '<S425>/Transfer Fcn' */
  cpp_code_B.TransferFcn_j = 0.0;

  /* TransferFcn: '<S426>/Transfer Fcn' */
  cpp_code_B.TransferFcn_bx = 0.0;

  /* TransferFcn: '<S427>/Transfer Fcn' */
  cpp_code_B.TransferFcn_k = 0.0;

  /* TransferFcn: '<S428>/Transfer Fcn' */
  cpp_code_B.TransferFcn_e = 0.0;

  /* TransferFcn: '<S429>/Transfer Fcn' */
  cpp_code_B.TransferFcn_h = 0.0;
  for (i = 0; i < 13; i++) {
    /* TransferFcn: '<S229>/Transfer Fcn' */
    rtb_Sum2_e = cpp_code_ConstP.pooled25[i];

    /* TransferFcn: '<S229>/Transfer Fcn' */
    cpp_code_B.TransferFcn += rtb_Sum2_e * cpp_code_X.TransferFcn_CSTATE[i];

    /* TransferFcn: '<S230>/Transfer Fcn' */
    a_des_2 = cpp_code_ConstP.pooled28[i];

    /* TransferFcn: '<S230>/Transfer Fcn' */
    cpp_code_B.TransferFcn_l += a_des_2 * cpp_code_X.TransferFcn_CSTATE_p[i];

    /* TransferFcn: '<S231>/Transfer Fcn' */
    cpp_code_B.TransferFcn_a += rtb_Sum2_e * cpp_code_X.TransferFcn_CSTATE_e[i];

    /* TransferFcn: '<S232>/Transfer Fcn' */
    cpp_code_B.TransferFcn_b += a_des_2 * cpp_code_X.TransferFcn_CSTATE_l[i];

    /* TransferFcn: '<S233>/Transfer Fcn' */
    cpp_code_B.TransferFcn_d += rtb_Sum2_e * cpp_code_X.TransferFcn_CSTATE_py[i];

    /* TransferFcn: '<S234>/Transfer Fcn' */
    cpp_code_B.TransferFcn_g += a_des_2 * cpp_code_X.TransferFcn_CSTATE_a[i];

    /* TransferFcn: '<S424>/Transfer Fcn' */
    cpp_code_B.TransferFcn_m += rtb_Sum2_e * cpp_code_X.TransferFcn_CSTATE_k[i];

    /* TransferFcn: '<S425>/Transfer Fcn' */
    cpp_code_B.TransferFcn_j += a_des_2 * cpp_code_X.TransferFcn_CSTATE_f[i];

    /* TransferFcn: '<S426>/Transfer Fcn' */
    cpp_code_B.TransferFcn_bx += rtb_Sum2_e * cpp_code_X.TransferFcn_CSTATE_k5[i];

    /* TransferFcn: '<S427>/Transfer Fcn' */
    cpp_code_B.TransferFcn_k += a_des_2 * cpp_code_X.TransferFcn_CSTATE_kc[i];

    /* TransferFcn: '<S428>/Transfer Fcn' */
    cpp_code_B.TransferFcn_e += rtb_Sum2_e * cpp_code_X.TransferFcn_CSTATE_o[i];

    /* TransferFcn: '<S429>/Transfer Fcn' */
    cpp_code_B.TransferFcn_h += a_des_2 * cpp_code_X.TransferFcn_CSTATE_c[i];
  }

  /* TransferFcn: '<S229>/Transfer Fcn' */
  cpp_code_B.TransferFcn += 0.21378156502016893 * cpp_code_B.e_m[2];

  /* TransferFcn: '<S230>/Transfer Fcn' */
  cpp_code_B.TransferFcn_l += 1154.4204511089124 * cpp_code_B.e_m[2];

  /* TransferFcn: '<S231>/Transfer Fcn' */
  cpp_code_B.TransferFcn_a += 0.21378156502016893 * cpp_code_B.e_m[1];

  /* TransferFcn: '<S232>/Transfer Fcn' */
  cpp_code_B.TransferFcn_b += 1154.4204511089124 * cpp_code_B.e_m[1];

  /* TransferFcn: '<S233>/Transfer Fcn' */
  cpp_code_B.TransferFcn_d += 0.21378156502016893 * cpp_code_B.e_m[0];

  /* TransferFcn: '<S234>/Transfer Fcn' */
  cpp_code_B.TransferFcn_g += 1154.4204511089124 * cpp_code_B.e_m[0];

  /* TransferFcn: '<S424>/Transfer Fcn' */
  cpp_code_B.TransferFcn_m += 0.21378156502016893 * cpp_code_B.e[1];

  /* TransferFcn: '<S425>/Transfer Fcn' */
  cpp_code_B.TransferFcn_j += 1154.4204511089124 * cpp_code_B.e[1];

  /* TransferFcn: '<S426>/Transfer Fcn' */
  cpp_code_B.TransferFcn_bx += 0.21378156502016893 * cpp_code_B.e[2];

  /* TransferFcn: '<S427>/Transfer Fcn' */
  cpp_code_B.TransferFcn_k += 1154.4204511089124 * cpp_code_B.e[2];

  /* TransferFcn: '<S428>/Transfer Fcn' */
  cpp_code_B.TransferFcn_e += 0.21378156502016893 * cpp_code_B.e[0];

  /* TransferFcn: '<S429>/Transfer Fcn' */
  cpp_code_B.TransferFcn_h += 1154.4204511089124 * cpp_code_B.e[0];

  /* Sum: '<S242>/Sum2' incorporates:
   *  Integrator: '<S432>/Integrator7'
   *  MATLAB Function: '<S4>/Circle'
   *  Sum: '<S242>/Sum'
   */
  rtb_Sum2_e = rtb_x_hope_tmp_0 - cpp_code_X.Integrator7_CSTATE;

  /* Gain: '<S284>/Filter Coefficient' incorporates:
   *  Gain: '<S274>/Derivative Gain'
   *  Integrator: '<S276>/Filter'
   *  Sum: '<S276>/SumD'
   */
  cpp_code_B.FilterCoefficient_l = (0.3 * rtb_Sum2_e -
    cpp_code_X.Filter_CSTATE_f) * 100.0;

  /* Gain: '<S278>/Integral Gain' */
  cpp_code_B.IntegralGain = 0.5 * rtb_Sum2_e;

  /* Sum: '<S242>/Sum2' incorporates:
   *  Integrator: '<S432>/Integrator9'
   *  MATLAB Function: '<S4>/Circle'
   *  Sum: '<S242>/Sum1'
   */
  rtb_Sum2_e = rtb_x_hope_tmp - cpp_code_X.Integrator9_CSTATE;

  /* Gain: '<S336>/Filter Coefficient' incorporates:
   *  Gain: '<S326>/Derivative Gain'
   *  Integrator: '<S328>/Filter'
   *  Sum: '<S328>/SumD'
   */
  cpp_code_B.FilterCoefficient_f = (0.3 * rtb_Sum2_e -
    cpp_code_X.Filter_CSTATE_c) * 100.0;

  /* Gain: '<S330>/Integral Gain' */
  cpp_code_B.IntegralGain_k = 0.5 * rtb_Sum2_e;

  /* Sum: '<S242>/Sum2' incorporates:
   *  Integrator: '<S432>/Integrator11'
   */
  rtb_Sum2_e = rtb_Clock - cpp_code_X.Integrator11_CSTATE;

  /* Gain: '<S388>/Filter Coefficient' incorporates:
   *  Gain: '<S378>/Derivative Gain'
   *  Integrator: '<S380>/Filter'
   *  Sum: '<S380>/SumD'
   */
  cpp_code_B.FilterCoefficient_h = (0.3 * rtb_Sum2_e -
    cpp_code_X.Filter_CSTATE_m) * 100.0;

  /* Gain: '<S382>/Integral Gain' */
  cpp_code_B.IntegralGain_c = 0.5 * rtb_Sum2_e;
  if (rtmIsMajorTimeStep(cpp_code_M)) {
    rt_ertODEUpdateContinuousStates(&cpp_code_M->solverInfo);

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     */
    ++cpp_code_M->Timing.clockTick0;
    cpp_code_M->Timing.t[0] = rtsiGetSolverStopTime(&cpp_code_M->solverInfo);

    {
      /* Update absolute timer for sample time: [0.0001s, 0.0s] */
      /* The "clockTick1" counts the number of times the code of this task has
       * been executed. The resolution of this integer timer is 0.0001, which is the step size
       * of the task. Size of "clockTick1" ensures timer will not overflow during the
       * application lifespan selected.
       */
      cpp_code_M->Timing.clockTick1++;
    }

    rate_scheduler();
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void cpp_code_derivatives(void)
{
  XDot_cpp_code_T *_rtXdot;
  int32_T ri;
  uint32_T StateSpace_CSTATE_a3_tmp;
  boolean_T lsat;
  boolean_T usat;
  _rtXdot = ((XDot_cpp_code_T *) cpp_code_M->derivs);

  /* Derivatives for TransferFcn: '<S428>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE = -1000.0 * cpp_code_X.TransferFcn1_CSTATE;
  _rtXdot->TransferFcn1_CSTATE += cpp_code_B.TransferFcn_e;

  /* Derivatives for TransferFcn: '<S424>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_j = -1000.0 * cpp_code_X.TransferFcn1_CSTATE_j;
  _rtXdot->TransferFcn1_CSTATE_j += cpp_code_B.TransferFcn_m;

  /* Derivatives for TransferFcn: '<S426>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_a = -1000.0 * cpp_code_X.TransferFcn1_CSTATE_a;
  _rtXdot->TransferFcn1_CSTATE_a += cpp_code_B.TransferFcn_bx;

  /* Derivatives for TransferFcn: '<S429>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_c = -1000.0 * cpp_code_X.TransferFcn1_CSTATE_c;
  _rtXdot->TransferFcn1_CSTATE_c += cpp_code_B.TransferFcn_h;

  /* Derivatives for TransferFcn: '<S425>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_l = -1000.0 * cpp_code_X.TransferFcn1_CSTATE_l;
  _rtXdot->TransferFcn1_CSTATE_l += cpp_code_B.TransferFcn_j;

  /* Derivatives for TransferFcn: '<S427>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_n = -1000.0 * cpp_code_X.TransferFcn1_CSTATE_n;
  _rtXdot->TransferFcn1_CSTATE_n += cpp_code_B.TransferFcn_k;

  /* Derivatives for Integrator: '<S432>/Integrator7' */
  _rtXdot->Integrator7_CSTATE = cpp_code_B.Integrator6;

  /* Derivatives for Integrator: '<S432>/Integrator9' */
  _rtXdot->Integrator9_CSTATE = cpp_code_B.Integrator8;

  /* Derivatives for Integrator: '<S432>/Integrator11' */
  _rtXdot->Integrator11_CSTATE = cpp_code_B.Integrator10;

  /* Derivatives for Integrator: '<S411>/Integrator' */
  _rtXdot->Integrator_CSTATE[0] = cpp_code_B.dx_hat_j[0];

  /* Derivatives for Integrator: '<S414>/Integrator' */
  _rtXdot->Integrator_CSTATE_j[0] = cpp_code_B.dx_hat_p[0];

  /* Derivatives for Integrator: '<S417>/Integrator' */
  _rtXdot->Integrator_CSTATE_k[0] = cpp_code_B.dx_hat[0];

  /* Derivatives for Integrator: '<S411>/Integrator' */
  _rtXdot->Integrator_CSTATE[1] = cpp_code_B.dx_hat_j[1];

  /* Derivatives for Integrator: '<S414>/Integrator' */
  _rtXdot->Integrator_CSTATE_j[1] = cpp_code_B.dx_hat_p[1];

  /* Derivatives for Integrator: '<S417>/Integrator' */
  _rtXdot->Integrator_CSTATE_k[1] = cpp_code_B.dx_hat[1];

  /* Derivatives for Integrator: '<S411>/Integrator' */
  _rtXdot->Integrator_CSTATE[2] = cpp_code_B.dx_hat_j[2];

  /* Derivatives for Integrator: '<S414>/Integrator' */
  _rtXdot->Integrator_CSTATE_j[2] = cpp_code_B.dx_hat_p[2];

  /* Derivatives for Integrator: '<S417>/Integrator' */
  _rtXdot->Integrator_CSTATE_k[2] = cpp_code_B.dx_hat[2];

  /* Derivatives for Integrator: '<S411>/Integrator' */
  _rtXdot->Integrator_CSTATE[3] = cpp_code_B.dx_hat_j[3];

  /* Derivatives for Integrator: '<S414>/Integrator' */
  _rtXdot->Integrator_CSTATE_j[3] = cpp_code_B.dx_hat_p[3];

  /* Derivatives for Integrator: '<S417>/Integrator' */
  _rtXdot->Integrator_CSTATE_k[3] = cpp_code_B.dx_hat[3];

  /* Derivatives for StateSpace: '<S237>/State-Space' */
  _rtXdot->StateSpace_CSTATE[3] = 0.0;
  _rtXdot->StateSpace_CSTATE[0U] = cpp_code_X.StateSpace_CSTATE[1U];
  _rtXdot->StateSpace_CSTATE[1U] = cpp_code_X.StateSpace_CSTATE[2U];
  _rtXdot->StateSpace_CSTATE[2U] = cpp_code_X.StateSpace_CSTATE[3U];
  _rtXdot->StateSpace_CSTATE[cpp_code_ConstP.pooled36[0U]] +=
    cpp_code_ConstP.pooled19[0U] * cpp_code_B.TmpSignalConversionAtStateSp_hl[0U];
  for (ri = 1; ri < 5; ri = (int32_T)((uint32_T)ri + 1U)) {
    StateSpace_CSTATE_a3_tmp = cpp_code_ConstP.pooled36[(uint32_T)ri];
    _rtXdot->StateSpace_CSTATE[StateSpace_CSTATE_a3_tmp] +=
      cpp_code_ConstP.pooled19[(uint32_T)ri] *
      cpp_code_B.TmpSignalConversionAtStateSp_hl[1U];
  }

  /* End of Derivatives for StateSpace: '<S237>/State-Space' */

  /* Derivatives for StateSpace: '<S235>/State-Space' */
  _rtXdot->StateSpace_CSTATE_a[3] = 0.0;
  _rtXdot->StateSpace_CSTATE_a[0U] = cpp_code_X.StateSpace_CSTATE_a[1U];
  _rtXdot->StateSpace_CSTATE_a[1U] = cpp_code_X.StateSpace_CSTATE_a[2U];
  _rtXdot->StateSpace_CSTATE_a[2U] = cpp_code_X.StateSpace_CSTATE_a[3U];
  _rtXdot->StateSpace_CSTATE_a[cpp_code_ConstP.pooled36[0U]] +=
    cpp_code_ConstP.pooled19[0U] * cpp_code_B.TmpSignalConversionAtStateSpace[0U];
  for (ri = 1; ri < 5; ri = (int32_T)((uint32_T)ri + 1U)) {
    StateSpace_CSTATE_a3_tmp = cpp_code_ConstP.pooled36[(uint32_T)ri];
    _rtXdot->StateSpace_CSTATE_a[StateSpace_CSTATE_a3_tmp] +=
      cpp_code_ConstP.pooled19[(uint32_T)ri] *
      cpp_code_B.TmpSignalConversionAtStateSpace[1U];
  }

  /* End of Derivatives for StateSpace: '<S235>/State-Space' */

  /* Derivatives for StateSpace: '<S236>/State-Space' */
  _rtXdot->StateSpace_CSTATE_a3[3] = 0.0;
  _rtXdot->StateSpace_CSTATE_a3[0U] = cpp_code_X.StateSpace_CSTATE_a3[1U];
  _rtXdot->StateSpace_CSTATE_a3[1U] = cpp_code_X.StateSpace_CSTATE_a3[2U];
  _rtXdot->StateSpace_CSTATE_a3[2U] = cpp_code_X.StateSpace_CSTATE_a3[3U];
  _rtXdot->StateSpace_CSTATE_a3[cpp_code_ConstP.pooled36[0U]] +=
    cpp_code_ConstP.StateSpace_B_pr[0U] *
    cpp_code_B.TmpSignalConversionAtStateSpa_h[0U];
  for (ri = 1; ri < 5; ri = (int32_T)((uint32_T)ri + 1U)) {
    StateSpace_CSTATE_a3_tmp = cpp_code_ConstP.pooled36[(uint32_T)ri];
    _rtXdot->StateSpace_CSTATE_a3[StateSpace_CSTATE_a3_tmp] +=
      cpp_code_ConstP.StateSpace_B_pr[(uint32_T)ri] *
      cpp_code_B.TmpSignalConversionAtStateSpa_h[1U];
  }

  /* End of Derivatives for StateSpace: '<S236>/State-Space' */

  /* Derivatives for TransferFcn: '<S233>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_n0 = -1000.0 * cpp_code_X.TransferFcn1_CSTATE_n0;
  _rtXdot->TransferFcn1_CSTATE_n0 += cpp_code_B.TransferFcn_d;

  /* Derivatives for TransferFcn: '<S231>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_m = -1000.0 * cpp_code_X.TransferFcn1_CSTATE_m;
  _rtXdot->TransferFcn1_CSTATE_m += cpp_code_B.TransferFcn_a;

  /* Derivatives for TransferFcn: '<S229>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_i = -1000.0 * cpp_code_X.TransferFcn1_CSTATE_i;
  _rtXdot->TransferFcn1_CSTATE_i += cpp_code_B.TransferFcn;

  /* Derivatives for TransferFcn: '<S234>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_az = -1000.0 * cpp_code_X.TransferFcn1_CSTATE_az;
  _rtXdot->TransferFcn1_CSTATE_az += cpp_code_B.TransferFcn_g;

  /* Derivatives for TransferFcn: '<S232>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_b = -1000.0 * cpp_code_X.TransferFcn1_CSTATE_b;
  _rtXdot->TransferFcn1_CSTATE_b += cpp_code_B.TransferFcn_b;

  /* Derivatives for TransferFcn: '<S230>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_b5 = -1000.0 * cpp_code_X.TransferFcn1_CSTATE_b5;
  _rtXdot->TransferFcn1_CSTATE_b5 += cpp_code_B.TransferFcn_l;

  /* Derivatives for Integrator: '<S16>/Integrator' */
  _rtXdot->Integrator_CSTATE_g[0] = cpp_code_B.dx_a[0];

  /* Derivatives for Integrator: '<S18>/Integrator' */
  _rtXdot->Integrator_CSTATE_f[0] = cpp_code_B.dx[0];

  /* Derivatives for Integrator: '<S16>/Integrator' */
  _rtXdot->Integrator_CSTATE_g[1] = cpp_code_B.dx_a[1];

  /* Derivatives for Integrator: '<S18>/Integrator' */
  _rtXdot->Integrator_CSTATE_f[1] = cpp_code_B.dx[1];

  /* Derivatives for Integrator: '<S16>/Integrator' */
  _rtXdot->Integrator_CSTATE_g[2] = cpp_code_B.dx_a[2];

  /* Derivatives for Integrator: '<S18>/Integrator' */
  _rtXdot->Integrator_CSTATE_f[2] = cpp_code_B.dx[2];

  /* Derivatives for Integrator: '<S431>/Integrator Limited' */
  lsat = (cpp_code_X.IntegratorLimited_CSTATE <= -1.5607963267948965);
  usat = (cpp_code_X.IntegratorLimited_CSTATE >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (cpp_code_B.Integrator10_g > 0.0)) ||
      (usat && (cpp_code_B.Integrator10_g < 0.0))) {
    _rtXdot->IntegratorLimited_CSTATE = cpp_code_B.Integrator10_g;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited_CSTATE = 0.0;
  }

  /* End of Derivatives for Integrator: '<S431>/Integrator Limited' */

  /* Derivatives for Integrator: '<S431>/Integrator Limited2' */
  lsat = (cpp_code_X.IntegratorLimited2_CSTATE <= -1.5607963267948965);
  usat = (cpp_code_X.IntegratorLimited2_CSTATE >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (cpp_code_B.Integrator6_p > 0.0)) ||
      (usat && (cpp_code_B.Integrator6_p < 0.0))) {
    _rtXdot->IntegratorLimited2_CSTATE = cpp_code_B.Integrator6_p;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited2_CSTATE = 0.0;
  }

  /* End of Derivatives for Integrator: '<S431>/Integrator Limited2' */

  /* Derivatives for Integrator: '<S431>/Integrator Limited1' */
  lsat = (cpp_code_X.IntegratorLimited1_CSTATE <= -1.5607963267948965);
  usat = (cpp_code_X.IntegratorLimited1_CSTATE >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (cpp_code_B.Integrator8_c > 0.0)) ||
      (usat && (cpp_code_B.Integrator8_c < 0.0))) {
    _rtXdot->IntegratorLimited1_CSTATE = cpp_code_B.Integrator8_c;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited1_CSTATE = 0.0;
  }

  /* End of Derivatives for Integrator: '<S431>/Integrator Limited1' */

  /* Derivatives for Integrator: '<S432>/Integrator6' */
  _rtXdot->Integrator6_CSTATE = cpp_code_B.ddW[0];

  /* Derivatives for Integrator: '<S432>/Integrator8' */
  _rtXdot->Integrator8_CSTATE = cpp_code_B.ddW[1];

  /* Derivatives for Integrator: '<S432>/Integrator10' */
  _rtXdot->Integrator10_CSTATE = cpp_code_B.ddW[2];

  /* Derivatives for Integrator: '<S431>/Integrator6' */
  _rtXdot->Integrator6_CSTATE_p = cpp_code_B.ddTheta[0];

  /* Derivatives for Integrator: '<S431>/Integrator8' */
  _rtXdot->Integrator8_CSTATE_e = cpp_code_B.ddTheta[1];

  /* Derivatives for Integrator: '<S431>/Integrator10' */
  _rtXdot->Integrator10_CSTATE_e = cpp_code_B.ddTheta[2];

  /* Derivatives for Integrator: '<S29>/Integrator' */
  _rtXdot->Integrator_CSTATE_o[0] = cpp_code_B.estimatedExtendedStateDerivat_o[0];

  /* Derivatives for Integrator: '<S40>/Integrator' */
  _rtXdot->Integrator_CSTATE_jt[0] = cpp_code_B.estimatedExtendedStateDerivat_e
    [0];

  /* Derivatives for Integrator: '<S51>/Integrator' */
  _rtXdot->Integrator_CSTATE_d[0] = cpp_code_B.estimatedExtendedStateDerivativ[0];

  /* Derivatives for Integrator: '<S29>/Integrator' */
  _rtXdot->Integrator_CSTATE_o[1] = cpp_code_B.estimatedExtendedStateDerivat_o[1];

  /* Derivatives for Integrator: '<S40>/Integrator' */
  _rtXdot->Integrator_CSTATE_jt[1] = cpp_code_B.estimatedExtendedStateDerivat_e
    [1];

  /* Derivatives for Integrator: '<S51>/Integrator' */
  _rtXdot->Integrator_CSTATE_d[1] = cpp_code_B.estimatedExtendedStateDerivativ[1];

  /* Derivatives for Integrator: '<S29>/Integrator' */
  _rtXdot->Integrator_CSTATE_o[2] = cpp_code_B.estimatedExtendedStateDerivat_o[2];

  /* Derivatives for Integrator: '<S40>/Integrator' */
  _rtXdot->Integrator_CSTATE_jt[2] = cpp_code_B.estimatedExtendedStateDerivat_e
    [2];

  /* Derivatives for Integrator: '<S51>/Integrator' */
  _rtXdot->Integrator_CSTATE_d[2] = cpp_code_B.estimatedExtendedStateDerivativ[2];

  /* Derivatives for TransferFcn: '<S229>/Transfer Fcn' */
  for (ri = 0; ri < 13; ri++) {
    _rtXdot->TransferFcn_CSTATE[ri] = 0.0;
    _rtXdot->TransferFcn_CSTATE[0] += cpp_code_ConstP.pooled24[ri] *
      cpp_code_X.TransferFcn_CSTATE[ri];
  }

  for (ri = 0; ri < 12; ri++) {
    _rtXdot->TransferFcn_CSTATE[ri + 1] += cpp_code_X.TransferFcn_CSTATE[ri];
  }

  _rtXdot->TransferFcn_CSTATE[0] += cpp_code_B.e_m[2];

  /* End of Derivatives for TransferFcn: '<S229>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S230>/Transfer Fcn' */
  for (ri = 0; ri < 13; ri++) {
    _rtXdot->TransferFcn_CSTATE_p[ri] = 0.0;
    _rtXdot->TransferFcn_CSTATE_p[0] += cpp_code_ConstP.pooled27[ri] *
      cpp_code_X.TransferFcn_CSTATE_p[ri];
  }

  for (ri = 0; ri < 12; ri++) {
    _rtXdot->TransferFcn_CSTATE_p[ri + 1] += cpp_code_X.TransferFcn_CSTATE_p[ri];
  }

  _rtXdot->TransferFcn_CSTATE_p[0] += cpp_code_B.e_m[2];

  /* End of Derivatives for TransferFcn: '<S230>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S231>/Transfer Fcn' */
  for (ri = 0; ri < 13; ri++) {
    _rtXdot->TransferFcn_CSTATE_e[ri] = 0.0;
    _rtXdot->TransferFcn_CSTATE_e[0] += cpp_code_ConstP.pooled24[ri] *
      cpp_code_X.TransferFcn_CSTATE_e[ri];
  }

  for (ri = 0; ri < 12; ri++) {
    _rtXdot->TransferFcn_CSTATE_e[ri + 1] += cpp_code_X.TransferFcn_CSTATE_e[ri];
  }

  _rtXdot->TransferFcn_CSTATE_e[0] += cpp_code_B.e_m[1];

  /* End of Derivatives for TransferFcn: '<S231>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S232>/Transfer Fcn' */
  for (ri = 0; ri < 13; ri++) {
    _rtXdot->TransferFcn_CSTATE_l[ri] = 0.0;
    _rtXdot->TransferFcn_CSTATE_l[0] += cpp_code_ConstP.pooled27[ri] *
      cpp_code_X.TransferFcn_CSTATE_l[ri];
  }

  for (ri = 0; ri < 12; ri++) {
    _rtXdot->TransferFcn_CSTATE_l[ri + 1] += cpp_code_X.TransferFcn_CSTATE_l[ri];
  }

  _rtXdot->TransferFcn_CSTATE_l[0] += cpp_code_B.e_m[1];

  /* End of Derivatives for TransferFcn: '<S232>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S233>/Transfer Fcn' */
  for (ri = 0; ri < 13; ri++) {
    _rtXdot->TransferFcn_CSTATE_py[ri] = 0.0;
    _rtXdot->TransferFcn_CSTATE_py[0] += cpp_code_ConstP.pooled24[ri] *
      cpp_code_X.TransferFcn_CSTATE_py[ri];
  }

  for (ri = 0; ri < 12; ri++) {
    _rtXdot->TransferFcn_CSTATE_py[ri + 1] +=
      cpp_code_X.TransferFcn_CSTATE_py[ri];
  }

  _rtXdot->TransferFcn_CSTATE_py[0] += cpp_code_B.e_m[0];

  /* End of Derivatives for TransferFcn: '<S233>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S234>/Transfer Fcn' */
  for (ri = 0; ri < 13; ri++) {
    _rtXdot->TransferFcn_CSTATE_a[ri] = 0.0;
    _rtXdot->TransferFcn_CSTATE_a[0] += cpp_code_ConstP.pooled27[ri] *
      cpp_code_X.TransferFcn_CSTATE_a[ri];
  }

  for (ri = 0; ri < 12; ri++) {
    _rtXdot->TransferFcn_CSTATE_a[ri + 1] += cpp_code_X.TransferFcn_CSTATE_a[ri];
  }

  _rtXdot->TransferFcn_CSTATE_a[0] += cpp_code_B.e_m[0];

  /* End of Derivatives for TransferFcn: '<S234>/Transfer Fcn' */

  /* Derivatives for Integrator: '<S146>/Filter' */
  _rtXdot->Filter_CSTATE = cpp_code_B.FilterCoefficient;

  /* Derivatives for Integrator: '<S94>/Filter' */
  _rtXdot->Filter_CSTATE_k = cpp_code_B.FilterCoefficient_o;

  /* Derivatives for Integrator: '<S198>/Filter' */
  _rtXdot->Filter_CSTATE_a = cpp_code_B.FilterCoefficient_k;

  /* Derivatives for TransferFcn: '<S424>/Transfer Fcn' */
  for (ri = 0; ri < 13; ri++) {
    _rtXdot->TransferFcn_CSTATE_k[ri] = 0.0;
    _rtXdot->TransferFcn_CSTATE_k[0] += cpp_code_ConstP.pooled24[ri] *
      cpp_code_X.TransferFcn_CSTATE_k[ri];
  }

  for (ri = 0; ri < 12; ri++) {
    _rtXdot->TransferFcn_CSTATE_k[ri + 1] += cpp_code_X.TransferFcn_CSTATE_k[ri];
  }

  _rtXdot->TransferFcn_CSTATE_k[0] += cpp_code_B.e[1];

  /* End of Derivatives for TransferFcn: '<S424>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S425>/Transfer Fcn' */
  for (ri = 0; ri < 13; ri++) {
    _rtXdot->TransferFcn_CSTATE_f[ri] = 0.0;
    _rtXdot->TransferFcn_CSTATE_f[0] += cpp_code_ConstP.pooled27[ri] *
      cpp_code_X.TransferFcn_CSTATE_f[ri];
  }

  for (ri = 0; ri < 12; ri++) {
    _rtXdot->TransferFcn_CSTATE_f[ri + 1] += cpp_code_X.TransferFcn_CSTATE_f[ri];
  }

  _rtXdot->TransferFcn_CSTATE_f[0] += cpp_code_B.e[1];

  /* End of Derivatives for TransferFcn: '<S425>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S426>/Transfer Fcn' */
  for (ri = 0; ri < 13; ri++) {
    _rtXdot->TransferFcn_CSTATE_k5[ri] = 0.0;
    _rtXdot->TransferFcn_CSTATE_k5[0] += cpp_code_ConstP.pooled24[ri] *
      cpp_code_X.TransferFcn_CSTATE_k5[ri];
  }

  for (ri = 0; ri < 12; ri++) {
    _rtXdot->TransferFcn_CSTATE_k5[ri + 1] +=
      cpp_code_X.TransferFcn_CSTATE_k5[ri];
  }

  _rtXdot->TransferFcn_CSTATE_k5[0] += cpp_code_B.e[2];

  /* End of Derivatives for TransferFcn: '<S426>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S427>/Transfer Fcn' */
  for (ri = 0; ri < 13; ri++) {
    _rtXdot->TransferFcn_CSTATE_kc[ri] = 0.0;
    _rtXdot->TransferFcn_CSTATE_kc[0] += cpp_code_ConstP.pooled27[ri] *
      cpp_code_X.TransferFcn_CSTATE_kc[ri];
  }

  for (ri = 0; ri < 12; ri++) {
    _rtXdot->TransferFcn_CSTATE_kc[ri + 1] +=
      cpp_code_X.TransferFcn_CSTATE_kc[ri];
  }

  _rtXdot->TransferFcn_CSTATE_kc[0] += cpp_code_B.e[2];

  /* End of Derivatives for TransferFcn: '<S427>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S428>/Transfer Fcn' */
  for (ri = 0; ri < 13; ri++) {
    _rtXdot->TransferFcn_CSTATE_o[ri] = 0.0;
    _rtXdot->TransferFcn_CSTATE_o[0] += cpp_code_ConstP.pooled24[ri] *
      cpp_code_X.TransferFcn_CSTATE_o[ri];
  }

  for (ri = 0; ri < 12; ri++) {
    _rtXdot->TransferFcn_CSTATE_o[ri + 1] += cpp_code_X.TransferFcn_CSTATE_o[ri];
  }

  _rtXdot->TransferFcn_CSTATE_o[0] += cpp_code_B.e[0];

  /* End of Derivatives for TransferFcn: '<S428>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S429>/Transfer Fcn' */
  for (ri = 0; ri < 13; ri++) {
    _rtXdot->TransferFcn_CSTATE_c[ri] = 0.0;
    _rtXdot->TransferFcn_CSTATE_c[0] += cpp_code_ConstP.pooled27[ri] *
      cpp_code_X.TransferFcn_CSTATE_c[ri];
  }

  for (ri = 0; ri < 12; ri++) {
    _rtXdot->TransferFcn_CSTATE_c[ri + 1] += cpp_code_X.TransferFcn_CSTATE_c[ri];
  }

  _rtXdot->TransferFcn_CSTATE_c[0] += cpp_code_B.e[0];

  /* End of Derivatives for TransferFcn: '<S429>/Transfer Fcn' */

  /* Derivatives for Integrator: '<S276>/Filter' */
  _rtXdot->Filter_CSTATE_f = cpp_code_B.FilterCoefficient_l;

  /* Derivatives for Integrator: '<S328>/Filter' */
  _rtXdot->Filter_CSTATE_c = cpp_code_B.FilterCoefficient_f;

  /* Derivatives for Integrator: '<S380>/Filter' */
  _rtXdot->Filter_CSTATE_m = cpp_code_B.FilterCoefficient_h;

  /* Derivatives for Integrator: '<S99>/Integrator' */
  _rtXdot->Integrator_CSTATE_a = cpp_code_B.Sum;

  /* Derivatives for Integrator: '<S151>/Integrator' */
  _rtXdot->Integrator_CSTATE_p = cpp_code_B.Sum1;

  /* Derivatives for Integrator: '<S203>/Integrator' */
  _rtXdot->Integrator_CSTATE_m = cpp_code_B.Sum2;

  /* Derivatives for Integrator: '<S281>/Integrator' */
  _rtXdot->Integrator_CSTATE_c = cpp_code_B.IntegralGain;

  /* Derivatives for Integrator: '<S333>/Integrator' */
  _rtXdot->Integrator_CSTATE_pe = cpp_code_B.IntegralGain_k;

  /* Derivatives for Integrator: '<S385>/Integrator' */
  _rtXdot->Integrator_CSTATE_h = cpp_code_B.IntegralGain_c;
}

/* Model initialize function */
void cpp_code_initialize(void)
{
  /* Registration code */
  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&cpp_code_M->solverInfo,
                          &cpp_code_M->Timing.simTimeStep);
    rtsiSetTPtr(&cpp_code_M->solverInfo, &rtmGetTPtr(cpp_code_M));
    rtsiSetStepSizePtr(&cpp_code_M->solverInfo, &cpp_code_M->Timing.stepSize0);
    rtsiSetdXPtr(&cpp_code_M->solverInfo, &cpp_code_M->derivs);
    rtsiSetContStatesPtr(&cpp_code_M->solverInfo, (real_T **)
                         &cpp_code_M->contStates);
    rtsiSetNumContStatesPtr(&cpp_code_M->solverInfo,
      &cpp_code_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&cpp_code_M->solverInfo,
      &cpp_code_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&cpp_code_M->solverInfo,
      &cpp_code_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&cpp_code_M->solverInfo,
      &cpp_code_M->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&cpp_code_M->solverInfo, (boolean_T**)
      &cpp_code_M->contStateDisabled);
    rtsiSetErrorStatusPtr(&cpp_code_M->solverInfo, (&rtmGetErrorStatus
      (cpp_code_M)));
    rtsiSetRTModelPtr(&cpp_code_M->solverInfo, cpp_code_M);
  }

  rtsiSetSimTimeStep(&cpp_code_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&cpp_code_M->solverInfo, false);
  rtsiSetIsContModeFrozen(&cpp_code_M->solverInfo, false);
  cpp_code_M->intgData.y = cpp_code_M->odeY;
  cpp_code_M->intgData.f[0] = cpp_code_M->odeF[0];
  cpp_code_M->intgData.f[1] = cpp_code_M->odeF[1];
  cpp_code_M->intgData.f[2] = cpp_code_M->odeF[2];
  cpp_code_M->intgData.f[3] = cpp_code_M->odeF[3];
  cpp_code_M->contStates = ((X_cpp_code_T *) &cpp_code_X);
  cpp_code_M->contStateDisabled = ((XDis_cpp_code_T *) &cpp_code_XDis);
  cpp_code_M->Timing.tStart = (0.0);
  rtsiSetSolverData(&cpp_code_M->solverInfo, (void *)&cpp_code_M->intgData);
  rtsiSetSolverName(&cpp_code_M->solverInfo,"ode4");
  rtmSetTPtr(cpp_code_M, &cpp_code_M->Timing.tArray[0]);
  cpp_code_M->Timing.stepSize0 = 0.0001;

  /* InitializeConditions for TransferFcn: '<S428>/Transfer Fcn1' */
  cpp_code_X.TransferFcn1_CSTATE = 0.0;

  /* InitializeConditions for TransferFcn: '<S424>/Transfer Fcn1' */
  cpp_code_X.TransferFcn1_CSTATE_j = 0.0;

  /* InitializeConditions for TransferFcn: '<S426>/Transfer Fcn1' */
  cpp_code_X.TransferFcn1_CSTATE_a = 0.0;

  /* InitializeConditions for TransferFcn: '<S429>/Transfer Fcn1' */
  cpp_code_X.TransferFcn1_CSTATE_c = 0.0;

  /* InitializeConditions for TransferFcn: '<S425>/Transfer Fcn1' */
  cpp_code_X.TransferFcn1_CSTATE_l = 0.0;

  /* InitializeConditions for TransferFcn: '<S427>/Transfer Fcn1' */
  cpp_code_X.TransferFcn1_CSTATE_n = 0.0;

  /* InitializeConditions for Integrator: '<S432>/Integrator7' */
  cpp_code_X.Integrator7_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S432>/Integrator9' */
  cpp_code_X.Integrator9_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S432>/Integrator11' */
  cpp_code_X.Integrator11_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S411>/Integrator' */
  cpp_code_X.Integrator_CSTATE[0] = 0.0;

  /* InitializeConditions for Integrator: '<S414>/Integrator' */
  cpp_code_X.Integrator_CSTATE_j[0] = 0.0;

  /* InitializeConditions for Integrator: '<S417>/Integrator' */
  cpp_code_X.Integrator_CSTATE_k[0] = 0.0;

  /* InitializeConditions for StateSpace: '<S237>/State-Space' */
  cpp_code_X.StateSpace_CSTATE[0] = 0.0;

  /* InitializeConditions for StateSpace: '<S235>/State-Space' */
  cpp_code_X.StateSpace_CSTATE_a[0] = 0.0;

  /* InitializeConditions for StateSpace: '<S236>/State-Space' */
  cpp_code_X.StateSpace_CSTATE_a3[0] = 0.0;

  /* InitializeConditions for Integrator: '<S411>/Integrator' */
  cpp_code_X.Integrator_CSTATE[1] = 0.0;

  /* InitializeConditions for Integrator: '<S414>/Integrator' */
  cpp_code_X.Integrator_CSTATE_j[1] = 0.0;

  /* InitializeConditions for Integrator: '<S417>/Integrator' */
  cpp_code_X.Integrator_CSTATE_k[1] = 0.0;

  /* InitializeConditions for StateSpace: '<S237>/State-Space' */
  cpp_code_X.StateSpace_CSTATE[1] = 0.0;

  /* InitializeConditions for StateSpace: '<S235>/State-Space' */
  cpp_code_X.StateSpace_CSTATE_a[1] = 0.0;

  /* InitializeConditions for StateSpace: '<S236>/State-Space' */
  cpp_code_X.StateSpace_CSTATE_a3[1] = 0.0;

  /* InitializeConditions for Integrator: '<S411>/Integrator' */
  cpp_code_X.Integrator_CSTATE[2] = 0.0;

  /* InitializeConditions for Integrator: '<S414>/Integrator' */
  cpp_code_X.Integrator_CSTATE_j[2] = 0.0;

  /* InitializeConditions for Integrator: '<S417>/Integrator' */
  cpp_code_X.Integrator_CSTATE_k[2] = 0.0;

  /* InitializeConditions for StateSpace: '<S237>/State-Space' */
  cpp_code_X.StateSpace_CSTATE[2] = 0.0;

  /* InitializeConditions for StateSpace: '<S235>/State-Space' */
  cpp_code_X.StateSpace_CSTATE_a[2] = 0.0;

  /* InitializeConditions for StateSpace: '<S236>/State-Space' */
  cpp_code_X.StateSpace_CSTATE_a3[2] = 0.0;

  /* InitializeConditions for Integrator: '<S411>/Integrator' */
  cpp_code_X.Integrator_CSTATE[3] = 0.0;

  /* InitializeConditions for Integrator: '<S414>/Integrator' */
  cpp_code_X.Integrator_CSTATE_j[3] = 0.0;

  /* InitializeConditions for Integrator: '<S417>/Integrator' */
  cpp_code_X.Integrator_CSTATE_k[3] = 0.0;

  /* InitializeConditions for StateSpace: '<S237>/State-Space' */
  cpp_code_X.StateSpace_CSTATE[3] = 0.0;

  /* InitializeConditions for StateSpace: '<S235>/State-Space' */
  cpp_code_X.StateSpace_CSTATE_a[3] = 0.0;

  /* InitializeConditions for StateSpace: '<S236>/State-Space' */
  cpp_code_X.StateSpace_CSTATE_a3[3] = 0.0;

  /* InitializeConditions for TransferFcn: '<S233>/Transfer Fcn1' */
  cpp_code_X.TransferFcn1_CSTATE_n0 = 0.0;

  /* InitializeConditions for TransferFcn: '<S231>/Transfer Fcn1' */
  cpp_code_X.TransferFcn1_CSTATE_m = 0.0;

  /* InitializeConditions for TransferFcn: '<S229>/Transfer Fcn1' */
  cpp_code_X.TransferFcn1_CSTATE_i = 0.0;

  /* InitializeConditions for TransferFcn: '<S234>/Transfer Fcn1' */
  cpp_code_X.TransferFcn1_CSTATE_az = 0.0;

  /* InitializeConditions for TransferFcn: '<S232>/Transfer Fcn1' */
  cpp_code_X.TransferFcn1_CSTATE_b = 0.0;

  /* InitializeConditions for TransferFcn: '<S230>/Transfer Fcn1' */
  cpp_code_X.TransferFcn1_CSTATE_b5 = 0.0;

  /* InitializeConditions for Integrator: '<S431>/Integrator Limited' */
  cpp_code_X.IntegratorLimited_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S431>/Integrator Limited2' */
  cpp_code_X.IntegratorLimited2_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S431>/Integrator Limited1' */
  cpp_code_X.IntegratorLimited1_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S432>/Integrator6' */
  cpp_code_X.Integrator6_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S432>/Integrator8' */
  cpp_code_X.Integrator8_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S432>/Integrator10' */
  cpp_code_X.Integrator10_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S431>/Integrator6' */
  cpp_code_X.Integrator6_CSTATE_p = 0.0;

  /* InitializeConditions for Integrator: '<S431>/Integrator8' */
  cpp_code_X.Integrator8_CSTATE_e = 0.0;

  /* InitializeConditions for Integrator: '<S431>/Integrator10' */
  cpp_code_X.Integrator10_CSTATE_e = 0.0;

  /* InitializeConditions for Integrator: '<S16>/Integrator' */
  cpp_code_X.Integrator_CSTATE_g[0] = 0.0;

  /* InitializeConditions for Integrator: '<S18>/Integrator' */
  cpp_code_X.Integrator_CSTATE_f[0] = 0.0;

  /* InitializeConditions for Integrator: '<S29>/Integrator' */
  cpp_code_X.Integrator_CSTATE_o[0] = 0.0;

  /* InitializeConditions for Integrator: '<S40>/Integrator' */
  cpp_code_X.Integrator_CSTATE_jt[0] = 0.0;

  /* InitializeConditions for Integrator: '<S51>/Integrator' */
  cpp_code_X.Integrator_CSTATE_d[0] = 0.0;

  /* InitializeConditions for Integrator: '<S16>/Integrator' */
  cpp_code_X.Integrator_CSTATE_g[1] = 0.0;

  /* InitializeConditions for Integrator: '<S18>/Integrator' */
  cpp_code_X.Integrator_CSTATE_f[1] = 0.0;

  /* InitializeConditions for Integrator: '<S29>/Integrator' */
  cpp_code_X.Integrator_CSTATE_o[1] = 0.0;

  /* InitializeConditions for Integrator: '<S40>/Integrator' */
  cpp_code_X.Integrator_CSTATE_jt[1] = 0.0;

  /* InitializeConditions for Integrator: '<S51>/Integrator' */
  cpp_code_X.Integrator_CSTATE_d[1] = 0.0;

  /* InitializeConditions for Integrator: '<S16>/Integrator' */
  cpp_code_X.Integrator_CSTATE_g[2] = 0.0;

  /* InitializeConditions for Integrator: '<S18>/Integrator' */
  cpp_code_X.Integrator_CSTATE_f[2] = 0.0;

  /* InitializeConditions for Integrator: '<S29>/Integrator' */
  cpp_code_X.Integrator_CSTATE_o[2] = 0.0;

  /* InitializeConditions for Integrator: '<S40>/Integrator' */
  cpp_code_X.Integrator_CSTATE_jt[2] = 0.0;

  /* InitializeConditions for Integrator: '<S51>/Integrator' */
  cpp_code_X.Integrator_CSTATE_d[2] = 0.0;

  /* InitializeConditions for Integrator: '<S146>/Filter' */
  cpp_code_X.Filter_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S94>/Filter' */
  cpp_code_X.Filter_CSTATE_k = 0.0;

  /* InitializeConditions for Integrator: '<S198>/Filter' */
  cpp_code_X.Filter_CSTATE_a = 0.0;

  /* InitializeConditions for TransferFcn: '<S229>/Transfer Fcn' */
  memset(&cpp_code_X.TransferFcn_CSTATE[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S230>/Transfer Fcn' */
  memset(&cpp_code_X.TransferFcn_CSTATE_p[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S231>/Transfer Fcn' */
  memset(&cpp_code_X.TransferFcn_CSTATE_e[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S232>/Transfer Fcn' */
  memset(&cpp_code_X.TransferFcn_CSTATE_l[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S233>/Transfer Fcn' */
  memset(&cpp_code_X.TransferFcn_CSTATE_py[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S234>/Transfer Fcn' */
  memset(&cpp_code_X.TransferFcn_CSTATE_a[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S424>/Transfer Fcn' */
  memset(&cpp_code_X.TransferFcn_CSTATE_k[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S425>/Transfer Fcn' */
  memset(&cpp_code_X.TransferFcn_CSTATE_f[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S426>/Transfer Fcn' */
  memset(&cpp_code_X.TransferFcn_CSTATE_k5[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S427>/Transfer Fcn' */
  memset(&cpp_code_X.TransferFcn_CSTATE_kc[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S428>/Transfer Fcn' */
  memset(&cpp_code_X.TransferFcn_CSTATE_o[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S429>/Transfer Fcn' */
  memset(&cpp_code_X.TransferFcn_CSTATE_c[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for Integrator: '<S276>/Filter' */
  cpp_code_X.Filter_CSTATE_f = 0.0;

  /* InitializeConditions for Integrator: '<S328>/Filter' */
  cpp_code_X.Filter_CSTATE_c = 0.0;

  /* InitializeConditions for Integrator: '<S380>/Filter' */
  cpp_code_X.Filter_CSTATE_m = 0.0;

  /* InitializeConditions for Integrator: '<S99>/Integrator' */
  cpp_code_X.Integrator_CSTATE_a = 0.0;

  /* InitializeConditions for Integrator: '<S151>/Integrator' */
  cpp_code_X.Integrator_CSTATE_p = 0.0;

  /* InitializeConditions for Integrator: '<S203>/Integrator' */
  cpp_code_X.Integrator_CSTATE_m = 0.0;

  /* InitializeConditions for Integrator: '<S281>/Integrator' */
  cpp_code_X.Integrator_CSTATE_c = 0.0;

  /* InitializeConditions for Integrator: '<S333>/Integrator' */
  cpp_code_X.Integrator_CSTATE_pe = 0.0;

  /* InitializeConditions for Integrator: '<S385>/Integrator' */
  cpp_code_X.Integrator_CSTATE_h = 0.0;
}

/* Model terminate function */
void cpp_code_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
