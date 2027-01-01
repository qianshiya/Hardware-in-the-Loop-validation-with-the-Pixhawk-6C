/*
 * File: R44circlenoise.c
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

#include "R44circlenoise.h"
#include "rtwtypes.h"
#include "R44circlenoise_private.h"
#include <math.h>
#include "rt_nonfinite.h"
#include "../engine.h"
typedef struct { double x,y; } __m128d;
static inline __m128d _mm_set1_pd(double a){return (__m128d){a,a};}
static inline __m128d _mm_set_pd(double a,double b){return (__m128d){b,a};}
static inline __m128d _mm_loadu_pd(const double *a){return (__m128d){a[0],a[1]};}
static inline void _mm_storeu_pd(double *a,__m128d b){a[0]=b.x;a[1]=b.y;}
static inline __m128d _mm_add_pd(__m128d a,__m128d b){return (__m128d){a.x+b.x,a.y+b.y};}
static inline __m128d _mm_sub_pd(__m128d a,__m128d b){return (__m128d){a.x-b.x,a.y-b.y};}
static inline __m128d _mm_mul_pd(__m128d a,__m128d b){return (__m128d){a.x*b.x,a.y*b.y};}
static inline __m128d _mm_div_pd(__m128d a,__m128d b){return (__m128d){a.x/b.x,a.y/b.y};}

#include <string.h>
#include "rt_defines.h"

/* Exported block parameters */
real_T c_Theta_2[9] = { 300.0, 0.0, 0.0, 0.0, 300.0, 0.0, 0.0, 0.0, 300.0 } ;/* Variable: c_Theta_2
                                                                      * Referenced by: '<S773>/Constant5'
                                                                      */

real_T plantScale44 = 0.0;             /* Variable: plantScale44
                                        * Referenced by:
                                        *   '<S18>/Constant'
                                        *   '<S19>/Constant'
                                        *   '<S20>/Constant'
                                        *   '<S21>/Constant'
                                        */

/* Block signals (default storage) */
B_R44circlenoise_T R44circlenoise_B;

/* Continuous states */
X_R44circlenoise_T R44circlenoise_X;

/* Disabled State Vector */
XDis_R44circlenoise_T R44circlenoise_XDis;

/* Block states (default storage) */
DW_R44circlenoise_T R44circlenoise_DW;

/* External outputs (root outports fed by signals with default storage) */
ExtY_R44circlenoise_T R44circlenoise_Y;

/* Real-time model */
static RT_MODEL_R44circlenoise_T R44circlenoise_M_;
RT_MODEL_R44circlenoise_T *const R44circlenoise_M = &R44circlenoise_M_;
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
  (R44circlenoise_M->Timing.TaskCounters.TID[2])++;
  if ((R44circlenoise_M->Timing.TaskCounters.TID[2]) > 49) {/* Sample time: [0.005s, 0.0s] */
    R44circlenoise_M->Timing.TaskCounters.TID[2] = 0;
  }

  (R44circlenoise_M->Timing.TaskCounters.TID[3])++;
  if ((R44circlenoise_M->Timing.TaskCounters.TID[3]) > 9999) {/* Sample time: [1.0s, 0.0s] */
    R44circlenoise_M->Timing.TaskCounters.TID[3] = 0;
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
  int_T nXc = 354;
  rtsiSetSimTimeStep(si,MINOR_TIME_STEP);

  /* Save the state values at time t in y, we'll use x as ynew. */
  (void) memcpy(y, x,
                (uint_T)nXc*sizeof(real_T));

  /* Assumes that rtsiSetT and ModelOutputs are up-to-date */
  /* f0 = f(t,y) */
  rtsiSetdX(si, f0);
  R44circlenoise_derivatives();

  /* f1 = f(t + (h/2), y + (h/2)*f0) */
  temp = 0.5 * h;
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (temp*f0[i]);
  }

  rtsiSetT(si, t + temp);
  rtsiSetdX(si, f1);
  R44circlenoise_step();
  R44circlenoise_derivatives();

  /* f2 = f(t + (h/2), y + (h/2)*f1) */
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (temp*f1[i]);
  }

  rtsiSetdX(si, f2);
  R44circlenoise_step();
  R44circlenoise_derivatives();

  /* f3 = f(t + h, y + h*f2) */
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (h*f2[i]);
  }

  rtsiSetT(si, tnew);
  rtsiSetdX(si, f3);
  R44circlenoise_step();
  R44circlenoise_derivatives();

  /* tnew = t + h
     ynew = y + (h/6)*(f0 + 2*f1 + 2*f2 + 2*f3) */
  temp = h / 6.0;
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + temp*(f0[i] + 2.0*f1[i] + 2.0*f2[i] + f3[i]);
  }

  for (int axis=0;axis<12;axis++){
    size_t i410=axes410[axis];
    vel410[axis]+=(f0[i410]+2*f1[i410]+2*f2[i410]+f3[i410])/6.0;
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
 *    '<S30>/MATLAB Function'
 *    '<S32>/MATLAB Function'
 *    '<S403>/MATLAB Function'
 *    '<S405>/MATLAB Function'
 *    '<S764>/MATLAB Function'
 *    '<S766>/MATLAB Function'
 *    '<S1188>/MATLAB Function'
 *    '<S1190>/MATLAB Function'
 */
void R44circlenoise_MATLABFunction(real_T rtu_a1, real_T rtu_a2, real_T rtu_a3,
  real_T rtu_b1, real_T rtu_b2, real_T rtu_b3, real_T rtu_mu, real_T rtu_k1,
  real_T rtu_k2, real_T rtu_k3, const real_T rtu_x[3], real_T rtu_f, real_T
  rty_dx[3])
{
  __m128d tmp_0;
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

  tmp_0 = _mm_set1_pd(s);
  tmp_0 = _mm_sub_pd(_mm_loadu_pd(&rtu_x[1]), _mm_mul_pd(_mm_add_pd(_mm_mul_pd
    (_mm_mul_pd(_mm_set1_pd(rtu_mu), _mm_set_pd(rt_powd_snf(tmp, rtu_b2),
    rt_powd_snf(tmp, rtu_b1))), tmp_0), _mm_mul_pd(_mm_set_pd(rt_powd_snf(tmp,
    rtu_a2), rt_powd_snf(tmp, rtu_a1)), tmp_0)), _mm_set_pd(rtu_k2, rtu_k1)));
  _mm_storeu_pd(&rty_dx[0], tmp_0);
  rty_dx[2] = (rtu_mu * rt_powd_snf(tmp, rtu_b3) * s + rt_powd_snf(tmp, rtu_a3) *
               s) * -rtu_k3;
}

/*
 * Output and update for atomic system:
 *    '<S24>/ControlEffectiveness'
 *    '<S397>/ControlEffectiveness'
 *    '<S1180>/ControlEffectiveness'
 *    '<S1181>/ControlEffectiveness'
 */
void R44circlenoise_u(real_T rtu_w1, real_T rtu_w2, real_T rtu_w3, real_T rtu_w4,
                      real_T *rty_w1_, real_T *rty_w2_, real_T *rty_w3_, real_T *
                      rty_w4_)
{
  real_T tmp;
  if (rtIsNaN(rtu_w1)) {
    tmp = (rtNaN);
  } else if (rtu_w1 < 0.0) {
    tmp = -1.0;
  } else {
    tmp = (rtu_w1 > 0.0);
  }

  *rty_w1_ = sqrt(fabs(rtu_w1)) * tmp;
  if (rtIsNaN(rtu_w2)) {
    tmp = (rtNaN);
  } else if (rtu_w2 < 0.0) {
    tmp = -1.0;
  } else {
    tmp = (rtu_w2 > 0.0);
  }

  *rty_w2_ = sqrt(fabs(rtu_w2)) * tmp;
  if (rtIsNaN(rtu_w3)) {
    tmp = (rtNaN);
  } else if (rtu_w3 < 0.0) {
    tmp = -1.0;
  } else {
    tmp = (rtu_w3 > 0.0);
  }

  *rty_w3_ = sqrt(fabs(rtu_w3)) * tmp;
  if (rtIsNaN(rtu_w4)) {
    tmp = (rtNaN);
  } else if (rtu_w4 < 0.0) {
    tmp = -1.0;
  } else {
    tmp = (rtu_w4 > 0.0);
  }

  *rty_w4_ = sqrt(fabs(rtu_w4)) * tmp;
}

/*
 * Output and update for atomic system:
 *    '<S24>/RotorAllocation'
 *    '<S397>/RotorAllocation'
 */
void R44circlenoise_u_b(real_T rtu_u, real_T rtu_u_i, real_T rtu_u_b, real_T
  rtu_u_o, real_T *rty_w1, real_T *rty_w2, real_T *rty_w3, real_T *rty_w4)
{
  real_T tmp;
  real_T tmp_0;
  real_T tmp_1;
  real_T tmp_2;

  /* SignalConversion generated from: '<S36>/ SFunction ' */
  tmp = rtu_u_o / 8.0E-6;
  tmp_0 = rtu_u / 0.0001192;
  tmp_1 = tmp_0 - tmp;

  /* SignalConversion generated from: '<S36>/ SFunction ' */
  tmp_2 = rtu_u_b / 9.8340000000000011E-6;
  *rty_w1 = tmp_1 - tmp_2;
  tmp += tmp_0;

  /* SignalConversion generated from: '<S36>/ SFunction ' */
  tmp_0 = rtu_u_i / 9.8340000000000011E-6;
  *rty_w2 = tmp + tmp_0;
  *rty_w3 = tmp_1 + tmp_2;
  *rty_w4 = tmp - tmp_0;
}

/*
 * Output and update for atomic system:
 *    '<S203>/Linear extended state observer'
 *    '<S214>/Linear extended state observer'
 *    '<S225>/Linear extended state observer'
 *    '<S777>/Linear extended state observer'
 *    '<S788>/Linear extended state observer'
 *    '<S799>/Linear extended state observer'
 */
void R44_Linearextendedstateobserver(const real_T
  rtu_previousEstimatedExtendedSt[3], real_T rtu_controlError, real_T
  rtu_controlSignal, real_T rtu_externalInputGainParameter, real_T
  rtu_externalObserverBandwidth, real_T rty_estimatedExtendedStateDeriv[3],
  real_T rtp_inputGainParameter, real_T rtp_observerBandwidth)
{
  __m128d tmp_0;
  real_T c[4];
  real_T a[3];
  real_T tmp_1[2];
  real_T a_0;
  real_T a_1;
  real_T a_2;
  real_T b;
  real_T b_observerBandwidth;
  real_T tmp;
  int32_T j;
  int32_T k;
  static const int8_T a_3[9] = { 0, 0, 0, 1, 0, 0, 0, 1, 0 };

  if (rtu_externalObserverBandwidth == 0.0) {
    b_observerBandwidth = rtp_observerBandwidth;
  } else {
    b_observerBandwidth = rtu_externalObserverBandwidth;
  }

  c[0] = 1.0;
  b = rtu_controlError - rtu_previousEstimatedExtendedSt[0];
  a_0 = 0.0;
  a_1 = 0.0;
  a_2 = 0.0;
  for (j = 0; j < 3; j++) {
    c[j + 1] = b_observerBandwidth * c[j];
    for (k = j + 1; k >= 2; k--) {
      c[k - 1] -= c[k - 2] * -b_observerBandwidth;
    }

    tmp = rtu_previousEstimatedExtendedSt[j];
    _mm_storeu_pd(&tmp_1[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd(a_3[3 * j + 1],
      a_3[3 * j]), _mm_set1_pd(tmp)), _mm_set_pd(a_1, a_0)));
    a_0 = tmp_1[0];
    a_1 = tmp_1[1];
    a_2 += (real_T)a_3[3 * j + 2] * tmp;
  }

  a[2] = a_2;
  a[1] = a_1;
  a[0] = a_0;
  rty_estimatedExtendedStateDeriv[0] = (0.0 * rtu_controlSignal + a_0) + c[1] *
    b;
  if (rtu_externalInputGainParameter == 0.0) {
    tmp = rtp_inputGainParameter;
  } else {
    tmp = rtu_externalInputGainParameter;
  }

  tmp_0 = _mm_add_pd(_mm_add_pd(_mm_mul_pd(_mm_set_pd(0.0, -tmp), _mm_set1_pd
    (rtu_controlSignal)), _mm_loadu_pd(&a[1])), _mm_mul_pd(_mm_loadu_pd(&c[2]),
    _mm_set1_pd(b)));
  _mm_storeu_pd(&rty_estimatedExtendedStateDeriv[1], tmp_0);
}

/*
 * Output and update for atomic system:
 *    '<S207>/Last element of estimated extended state'
 *    '<S218>/Last element of estimated extended state'
 *    '<S229>/Last element of estimated extended state'
 *    '<S781>/Last element of estimated extended state'
 *    '<S792>/Last element of estimated extended state'
 *    '<S803>/Last element of estimated extended state'
 */
void Lastelementofestimatedextendeds(const real_T rtu_u[3], real_T *rty_y)
{
  *rty_y = rtu_u[2];
}

/*
 * Output and update for atomic system:
 *    '<S205>/Extended state feedback robust controller'
 *    '<S216>/Extended state feedback robust controller'
 *    '<S227>/Extended state feedback robust controller'
 *    '<S779>/Extended state feedback robust controller'
 *    '<S790>/Extended state feedback robust controller'
 *    '<S801>/Extended state feedback robust controller'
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

/*
 * Output and update for atomic system:
 *    '<S26>/MATLAB Function1'
 *    '<S399>/MATLAB Function1'
 *    '<S1184>/MATLAB Function1'
 */
void R44circlenoise_MATLABFunction1(real_T rtu_U_W, real_T rtu_U_W_i, real_T
  rtu_U_W_ig, real_T rtu_psi, real_T *rty_Td, real_T *rty_phi_d, real_T
  *rty_theta_d)
{
  real_T a_des_2;
  real_T a_des_idx_0;
  real_T a_des_idx_1;
  real_T phi_d;
  real_T phi_d_tmp;

  /* SignalConversion generated from: '<S198>/ SFunction ' */
  a_des_2 = sqrt((rtu_U_W * rtu_U_W + rtu_U_W_i * rtu_U_W_i) + (rtu_U_W_ig + 9.8)
                 * (rtu_U_W_ig + 9.8));
  a_des_idx_0 = rtu_U_W / a_des_2;
  a_des_idx_1 = rtu_U_W_i / a_des_2;
  *rty_Td = a_des_2;
  a_des_2 = cos(rtu_psi);
  phi_d_tmp = sin(rtu_psi);
  phi_d = asin(fmin(fmax(phi_d_tmp * a_des_idx_0 - a_des_2 * a_des_idx_1, -1.0),
                    1.0));
  *rty_theta_d = rt_atan2d_snf(a_des_2 * a_des_idx_0 + phi_d_tmp * a_des_idx_1,
    cos(phi_d));
  *rty_phi_d = phi_d;
}

/*
 * Output and update for atomic system:
 *    '<S7>/MATLAB Function'
 *    '<S13>/MATLAB Function'
 */
void R44circlenoise_MATLABFunction_i(real_T rtu_t, real_T *rty_y)
{
  *rty_y = 0.4 * sin(rtu_t);
}

/*
 * Output and update for atomic system:
 *    '<S758>/RotorAllocation'
 *    '<S1180>/RotorAllocation'
 *    '<S1181>/RotorAllocation'
 */
void R44circlenoise_u_a(real_T rtu_u, const real_T rtu_u_h[3], real_T *rty_w1,
  real_T *rty_w2, real_T *rty_w3, real_T *rty_w4)
{
  __m128d tmp_0;
  __m128d tmp_1;
  __m128d tmp_2;
  __m128d tmp_3;
  real_T tmp[2];
  tmp_0 = _mm_set_pd(1.0, -1.0);
  tmp_1 = _mm_set_pd(8.0E-6, 0.0001192);
  tmp_2 = _mm_set_pd(0.0001192, 8.0E-6);
  tmp_3 = _mm_set1_pd(9.8340000000000011E-6);

  /* SignalConversion generated from: '<S770>/ SFunction ' */
  _mm_storeu_pd(&tmp[0], _mm_add_pd(_mm_add_pd(_mm_div_pd(_mm_set_pd(rtu_u_h[2],
    rtu_u), tmp_1), _mm_mul_pd(_mm_div_pd(_mm_set_pd(rtu_u, rtu_u_h[2]), tmp_2),
    tmp_0)), _mm_mul_pd(_mm_div_pd(_mm_set_pd(rtu_u_h[0], rtu_u_h[1]), tmp_3),
                        tmp_0)));
  *rty_w1 = tmp[0];
  *rty_w2 = tmp[1];

  /* SignalConversion generated from: '<S770>/ SFunction ' */
  _mm_storeu_pd(&tmp[0], _mm_add_pd(_mm_add_pd(_mm_div_pd(_mm_set_pd(rtu_u_h[2],
    rtu_u), tmp_1), _mm_mul_pd(_mm_div_pd(_mm_set_pd(rtu_u, rtu_u_h[2]), tmp_2),
    tmp_0)), _mm_mul_pd(_mm_div_pd(_mm_set_pd(rtu_u_h[0], rtu_u_h[1]), tmp_3),
                        _mm_set_pd(-1.0, 1.0))));
  *rty_w3 = tmp[0];
  *rty_w4 = tmp[1];
}

/*
 * Output and update for atomic system:
 *    '<S983>/MATLAB Function2'
 *    '<S984>/MATLAB Function2'
 *    '<S985>/MATLAB Function2'
 *    '<S1202>/MATLAB Function2'
 *    '<S1203>/MATLAB Function2'
 *    '<S1204>/MATLAB Function2'
 */
void R44circlenoise_MATLABFunction2(const real_T rtu_u[4], real_T rtu_theta,
  real_T *rty_e)
{
  *rty_e = rtu_theta - rtu_u[0];
}

/*
 * Output and update for atomic system:
 *    '<S760>/MATLAB Function1'
 *    '<S1183>/MATLAB Function1'
 */
void R44circlenois_MATLABFunction1_h(const real_T rtu_U_W[3], real_T rtu_psi,
  real_T *rty_Td, real_T *rty_phi_d, real_T *rty_theta_d)
{
  __m128d tmp;
  real_T tmp_0[2];
  real_T a_des_2;
  real_T phi_d_tmp;
  real_T phi_d_tmp_0;
  a_des_2 = sqrt((rtu_U_W[0] * rtu_U_W[0] + rtu_U_W[1] * rtu_U_W[1]) + (rtu_U_W
    [2] + 9.8) * (rtu_U_W[2] + 9.8));
  tmp = _mm_div_pd(_mm_loadu_pd(&rtu_U_W[0]), _mm_set1_pd(a_des_2));
  _mm_storeu_pd(&tmp_0[0], tmp);
  *rty_Td = a_des_2;
  phi_d_tmp = cos(rtu_psi);
  phi_d_tmp_0 = sin(rtu_psi);
  a_des_2 = asin(fmin(fmax(phi_d_tmp_0 * tmp_0[0] - phi_d_tmp * tmp_0[1], -1.0),
                      1.0));
  *rty_theta_d = rt_atan2d_snf(phi_d_tmp * tmp_0[0] + phi_d_tmp_0 * tmp_0[1],
    cos(a_des_2));
  *rty_phi_d = a_des_2;
}

/*
 * Output and update for atomic system:
 *    '<S1159>/MATLAB Function'
 *    '<S1162>/MATLAB Function'
 *    '<S1165>/MATLAB Function'
 */
void R44circlenoise_MATLABFunction_j(real_T rtu_w_W_o, const real_T rtu_x_hat[4],
  real_T rtu_u, real_T rtu_u_f, real_T rtu_b, real_T rty_dx_hat[4])
{
  __m128d tmp_5;
  __m128d tmp_8;
  real_T tmp[8];
  real_T tmp_0[4];
  real_T rtu_u_0[2];
  real_T tmp_6[2];
  real_T a_idx_0;
  real_T a_idx_1;
  real_T a_idx_2;
  real_T a_idx_3;
  real_T tmp_1;
  real_T tmp_2;
  real_T tmp_3;
  real_T tmp_4;
  int32_T i;
  int32_T tmp_7;
  static const int8_T a[16] = { 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0 };

  tmp[0] = 0.0;
  tmp[4] = 4.0 * rtu_w_W_o;
  tmp[1] = rtu_b;
  tmp[5] = rtu_w_W_o * rtu_w_W_o * 6.0;
  tmp[2] = 0.0;
  tmp[6] = 4.0 * rt_powd_snf(rtu_w_W_o, 3.0);
  tmp[3] = 0.0;
  tmp[7] = rt_powd_snf(rtu_w_W_o, 4.0);

  /* SignalConversion generated from: '<S1160>/ SFunction ' */
  rtu_u_0[0] = rtu_u;
  rtu_u_0[1] = rtu_u_f;
  a_idx_0 = 0.0;
  a_idx_1 = 0.0;
  a_idx_2 = 0.0;
  a_idx_3 = 0.0;
  for (i = 0; i < 4; i++) {
    tmp_7 = i << 2;
    tmp_8 = _mm_set1_pd(rtu_x_hat[i]);
    _mm_storeu_pd(&tmp_6[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd(a[tmp_7 + 1],
      a[tmp_7]), tmp_8), _mm_set_pd(a_idx_1, a_idx_0)));
    a_idx_0 = tmp_6[0];
    a_idx_1 = tmp_6[1];
    _mm_storeu_pd(&tmp_6[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd(a[tmp_7 + 3],
      a[tmp_7 + 2]), tmp_8), _mm_set_pd(a_idx_3, a_idx_2)));
    a_idx_2 = tmp_6[0];
    a_idx_3 = tmp_6[1];
  }

  tmp_1 = 0.0;
  tmp_2 = 0.0;
  tmp_3 = 0.0;
  tmp_4 = 0.0;
  for (i = 0; i < 2; i++) {
    tmp_7 = i << 2;
    tmp_8 = _mm_set1_pd(rtu_u_0[i]);
    tmp_5 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&tmp[tmp_7]), tmp_8), _mm_set_pd
                       (tmp_2, tmp_1));
    _mm_storeu_pd(&tmp_6[0], tmp_5);
    tmp_1 = tmp_6[0];
    tmp_2 = tmp_6[1];
    tmp_8 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&tmp[tmp_7 + 2]), tmp_8),
                       _mm_set_pd(tmp_4, tmp_3));
    _mm_storeu_pd(&tmp_6[0], tmp_8);
    tmp_3 = tmp_6[0];
    tmp_4 = tmp_6[1];
  }

  tmp_0[3] = tmp_4;
  tmp_0[2] = tmp_3;
  tmp_0[1] = tmp_2;
  tmp_0[0] = tmp_1;
  tmp_8 = _mm_add_pd(_mm_set_pd(a_idx_1, a_idx_0), _mm_loadu_pd(&tmp_0[0]));
  _mm_storeu_pd(&rty_dx_hat[0], tmp_8);
  tmp_8 = _mm_add_pd(_mm_set_pd(a_idx_3, a_idx_2), _mm_loadu_pd(&tmp_0[2]));
  _mm_storeu_pd(&rty_dx_hat[2], tmp_8);
}

/*
 * Output and update for atomic system:
 *    '<S18>/MATLAB Function'
 *    '<S21>/MATLAB Function'
 */
void R44circlenoise_MATLABFunction_p(real_T rtu_U, const real_T rtu_U_h[3],
  real_T rtu_dW, real_T rtu_dW_a, real_T rtu_dW_g, real_T rtu_Theta, real_T
  rtu_Theta_f, real_T rtu_Theta_a, real_T rtu_dTheta, real_T rtu_dTheta_b,
  real_T rtu_dTheta_bg, real_T rtu_d, real_T rtu_error, real_T rty_ddW[3],
  real_T rty_ddTheta[3])
{
  real_T C[3];
  static const real_T a[9] = { 183.65472910927457, 0.0, 0.0, 0.0,
    183.65472910927457, 0.0, 0.0, 0.0, 91.827364554637285 };

  static const real_T b[9] = { -16.528925619834709, -0.0, -0.0, -0.0,
    -16.528925619834709, -0.0, -0.0, -0.0, -8.2644628099173545 };

  __m128d tmp_3;
  real_T b_0[9];
  real_T b_1[3];
  real_T rtb_TmpSignalConversionAtSFu__0[3];
  real_T rtb_TmpSignalConversionAtSFu_le[3];
  real_T tmp_2[2];
  real_T rtb_TmpSignalConversionAtSFu__1;
  real_T rtb_TmpSignalConversionAtSFu__2;
  real_T rtb_TmpSignalConversionAtSFu__3;
  real_T tmp;
  real_T tmp_0;
  real_T tmp_1;
  int32_T i;
  static const real_T b_2[9] = { -16.528925619834709, -0.0, -0.0, -0.0,
    -16.528925619834709, -0.0, -0.0, -0.0, -8.2644628099173545 };

  static const real_T a_0[9] = { 183.65472910927457, 0.0, 0.0, 0.0,
    183.65472910927457, 0.0, 0.0, 0.0, 91.827364554637285 };

  /* SignalConversion generated from: '<S1375>/ SFunction ' */
  rtb_TmpSignalConversionAtSFu_le[0] = rtu_dTheta;
  rtb_TmpSignalConversionAtSFu_le[1] = rtu_dTheta_b;
  rtb_TmpSignalConversionAtSFu_le[2] = rtu_dTheta_bg;
  C[0] = -0.005445 * rtu_dTheta_b * rtu_dTheta_bg / 0.005445;
  C[1] = 0.005445 * rtu_dTheta * rtu_dTheta_bg / 0.005445;
  C[2] = 0.0 * rtu_dTheta * rtu_dTheta_b / 0.01089;

  /* SignalConversion generated from: '<S1375>/ SFunction ' */
  rtb_TmpSignalConversionAtSFu__1 = cos(rtu_Theta);
  rtb_TmpSignalConversionAtSFu__2 = sin(rtu_Theta_a);
  rtb_TmpSignalConversionAtSFu__3 = sin(rtu_Theta);
  tmp = cos(rtu_Theta_a);
  tmp_0 = sin(rtu_Theta_f) * rtb_TmpSignalConversionAtSFu__1;
  b_0[0] = tmp_0 * tmp + rtb_TmpSignalConversionAtSFu__3 *
    rtb_TmpSignalConversionAtSFu__2;
  b_0[3] = 0.0;
  b_0[6] = 0.0;
  b_0[1] = 0.0;
  b_0[4] = tmp_0 * rtb_TmpSignalConversionAtSFu__2 -
    rtb_TmpSignalConversionAtSFu__3 * tmp;
  b_0[7] = 0.0;
  b_0[2] = 0.0;
  b_0[5] = 0.0;

  /* SignalConversion generated from: '<S1375>/ SFunction ' */
  b_0[8] = cos(rtu_Theta_f) * rtb_TmpSignalConversionAtSFu__1;

  /* SignalConversion generated from: '<S1375>/ SFunction ' */
  rtb_TmpSignalConversionAtSFu__0[0] = rtu_U;
  rtb_TmpSignalConversionAtSFu__0[1] = rtu_U;
  rtb_TmpSignalConversionAtSFu__0[2] = rtu_U;
  rtb_TmpSignalConversionAtSFu__1 = rtu_U_h[0];
  tmp = 0.0;

  /* SignalConversion generated from: '<S1375>/ SFunction ' */
  rtb_TmpSignalConversionAtSFu__2 = rtu_U_h[1];
  tmp_0 = 0.0;

  /* SignalConversion generated from: '<S1375>/ SFunction ' */
  rtb_TmpSignalConversionAtSFu__3 = rtu_U_h[2];
  tmp_1 = 0.0;
  for (i = 0; i < 3; i++) {
    tmp_3 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&b_0[3 * i]), _mm_set1_pd
      (rtb_TmpSignalConversionAtSFu__0[i])), _mm_set_pd(tmp_0, tmp));
    _mm_storeu_pd(&tmp_2[0], tmp_3);
    tmp = tmp_2[0];
    tmp_0 = tmp_2[1];
    tmp_1 += b_0[3 * i + 2] * rtb_TmpSignalConversionAtSFu__0[i];
  }

  /* SignalConversion generated from: '<S1375>/ SFunction ' */
  rty_ddW[0] = (tmp - 0.09 * rtu_dW) + rtu_d;
  rty_ddW[1] = (tmp_0 - 0.09 * rtu_dW_a) + rtu_d;
  rty_ddW[2] = (tmp_1 - 0.09 * rtu_dW_g) + (rtu_d - 9.8);
  for (i = 0; i <= 6; i += 2) {
    tmp_3 = _mm_loadu_pd(&b[i]);
    _mm_storeu_pd(&b_0[i], _mm_add_pd(_mm_mul_pd(_mm_set1_pd(rtu_error), tmp_3),
      tmp_3));
  }

  for (i = 8; i < 9; i++) {
    tmp = b_2[i];
    b_0[i] = rtu_error * tmp + tmp;
  }

  for (i = 0; i <= 0; i += 2) {
    tmp_3 = _mm_loadu_pd(&C[i]);
    _mm_storeu_pd(&rtb_TmpSignalConversionAtSFu__0[i], _mm_add_pd(_mm_add_pd
      (_mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&a[i + 3]), _mm_set1_pd
      (rtb_TmpSignalConversionAtSFu__2)), _mm_mul_pd(_mm_loadu_pd(&a[i]),
      _mm_set1_pd(rtb_TmpSignalConversionAtSFu__1))), _mm_mul_pd(_mm_loadu_pd
      (&a[i + 6]), _mm_set1_pd(rtb_TmpSignalConversionAtSFu__3))), _mm_add_pd
      (_mm_mul_pd(_mm_set1_pd(rtu_error), tmp_3), tmp_3)));
    _mm_storeu_pd(&b_1[i], _mm_set1_pd(0.0));
  }

  for (i = 2; i < 3; i++) {
    tmp = C[i];
    rtb_TmpSignalConversionAtSFu__0[i] = ((a_0[i + 3] *
      rtb_TmpSignalConversionAtSFu__2 + a_0[i] * rtb_TmpSignalConversionAtSFu__1)
      + a_0[i + 6] * rtb_TmpSignalConversionAtSFu__3) + (rtu_error * tmp + tmp);
  }

  tmp = 0.0;
  rtb_TmpSignalConversionAtSFu__1 = 0.0;
  rtb_TmpSignalConversionAtSFu__2 = 0.0;
  for (i = 0; i < 3; i++) {
    tmp_3 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&b_0[3 * i]), _mm_set1_pd
      (rtb_TmpSignalConversionAtSFu_le[i])), _mm_set_pd
                       (rtb_TmpSignalConversionAtSFu__1, tmp));
    _mm_storeu_pd(&tmp_2[0], tmp_3);
    tmp = tmp_2[0];
    rtb_TmpSignalConversionAtSFu__1 = tmp_2[1];
    rtb_TmpSignalConversionAtSFu__2 += b_0[3 * i + 2] *
      rtb_TmpSignalConversionAtSFu_le[i];
  }

  b_1[2] = rtb_TmpSignalConversionAtSFu__2;
  b_1[1] = rtb_TmpSignalConversionAtSFu__1;
  b_1[0] = tmp;

  /* SignalConversion generated from: '<S1375>/ SFunction ' */
  tmp_3 = _mm_add_pd(_mm_add_pd(_mm_loadu_pd(&rtb_TmpSignalConversionAtSFu__0[0]),
    _mm_loadu_pd(&b_1[0])), _mm_set1_pd(rtu_d));
  _mm_storeu_pd(&rty_ddTheta[0], tmp_3);

  /* SignalConversion generated from: '<S1375>/ SFunction ' */
  rty_ddTheta[2] = (rtb_TmpSignalConversionAtSFu__0[2] +
                    rtb_TmpSignalConversionAtSFu__2) + rtu_d;
}

/*
 * Output and update for atomic system:
 *    '<S19>/MATLAB Function'
 *    '<S20>/MATLAB Function'
 */
void R44circlenois_MATLABFunction_in(real_T rtu_U, real_T rtu_U_o, real_T
  rtu_U_d, real_T rtu_U_h, real_T rtu_dW, real_T rtu_dW_m, real_T rtu_dW_l,
  real_T rtu_Theta, real_T rtu_Theta_o, real_T rtu_Theta_a, real_T rtu_dTheta,
  real_T rtu_dTheta_o, real_T rtu_dTheta_l, real_T rtu_d, real_T rtu_error,
  real_T rty_ddW[3], real_T rty_ddTheta[3])
{
  real_T C[3];
  static const real_T a[9] = { 183.65472910927457, 0.0, 0.0, 0.0,
    183.65472910927457, 0.0, 0.0, 0.0, 91.827364554637285 };

  static const real_T b[9] = { -16.528925619834709, -0.0, -0.0, -0.0,
    -16.528925619834709, -0.0, -0.0, -0.0, -8.2644628099173545 };

  __m128d tmp_4;
  real_T b_0[9];
  real_T b_1[3];
  real_T rtb_TmpSignalConversionAtSFu__0[3];
  real_T rtb_TmpSignalConversionAtSFu_jd[3];
  real_T tmp_3[2];
  real_T tmp;
  real_T tmp_0;
  real_T tmp_1;
  real_T tmp_2;
  real_T tmp_5;
  int32_T i;
  static const real_T b_2[9] = { -16.528925619834709, -0.0, -0.0, -0.0,
    -16.528925619834709, -0.0, -0.0, -0.0, -8.2644628099173545 };

  static const real_T a_0[9] = { 183.65472910927457, 0.0, 0.0, 0.0,
    183.65472910927457, 0.0, 0.0, 0.0, 91.827364554637285 };

  /* SignalConversion generated from: '<S1378>/ SFunction ' */
  rtb_TmpSignalConversionAtSFu_jd[0] = rtu_dTheta;
  rtb_TmpSignalConversionAtSFu_jd[1] = rtu_dTheta_o;
  rtb_TmpSignalConversionAtSFu_jd[2] = rtu_dTheta_l;
  C[0] = -0.005445 * rtu_dTheta_o * rtu_dTheta_l / 0.005445;
  C[1] = 0.005445 * rtu_dTheta * rtu_dTheta_l / 0.005445;
  C[2] = 0.0 * rtu_dTheta * rtu_dTheta_o / 0.01089;

  /* SignalConversion generated from: '<S1378>/ SFunction ' */
  tmp_0 = cos(rtu_Theta);
  tmp_1 = sin(rtu_Theta_a);
  tmp_2 = sin(rtu_Theta);
  tmp = cos(rtu_Theta_a);
  tmp_5 = sin(rtu_Theta_o) * tmp_0;
  b_0[0] = tmp_5 * tmp + tmp_2 * tmp_1;
  b_0[3] = 0.0;
  b_0[6] = 0.0;
  b_0[1] = 0.0;
  b_0[4] = tmp_5 * tmp_1 - tmp_2 * tmp;
  b_0[7] = 0.0;
  b_0[2] = 0.0;
  b_0[5] = 0.0;

  /* SignalConversion generated from: '<S1378>/ SFunction ' */
  b_0[8] = cos(rtu_Theta_o) * tmp_0;

  /* SignalConversion generated from: '<S1378>/ SFunction ' */
  rtb_TmpSignalConversionAtSFu__0[0] = rtu_U;
  rtb_TmpSignalConversionAtSFu__0[1] = rtu_U;
  rtb_TmpSignalConversionAtSFu__0[2] = rtu_U;
  tmp_0 = 0.0;
  tmp_1 = 0.0;
  tmp_2 = 0.0;
  for (i = 0; i < 3; i++) {
    tmp_4 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&b_0[3 * i]), _mm_set1_pd
      (rtb_TmpSignalConversionAtSFu__0[i])), _mm_set_pd(tmp_1, tmp_0));
    _mm_storeu_pd(&tmp_3[0], tmp_4);
    tmp_0 = tmp_3[0];
    tmp_1 = tmp_3[1];
    tmp_2 += b_0[3 * i + 2] * rtb_TmpSignalConversionAtSFu__0[i];
  }

  /* SignalConversion generated from: '<S1378>/ SFunction ' */
  rty_ddW[0] = (tmp_0 - 0.09 * rtu_dW) + rtu_d;
  rty_ddW[1] = (tmp_1 - 0.09 * rtu_dW_m) + rtu_d;
  rty_ddW[2] = (tmp_2 - 0.09 * rtu_dW_l) + (rtu_d - 9.8);
  for (i = 0; i <= 6; i += 2) {
    tmp_4 = _mm_loadu_pd(&b[i]);
    _mm_storeu_pd(&b_0[i], _mm_add_pd(_mm_mul_pd(_mm_set1_pd(rtu_error), tmp_4),
      tmp_4));
  }

  for (i = 8; i < 9; i++) {
    tmp_0 = b_2[i];
    b_0[i] = rtu_error * tmp_0 + tmp_0;
  }

  for (i = 0; i <= 0; i += 2) {
    tmp_4 = _mm_loadu_pd(&C[i]);

    /* SignalConversion generated from: '<S1378>/ SFunction ' */
    _mm_storeu_pd(&rtb_TmpSignalConversionAtSFu__0[i], _mm_add_pd(_mm_add_pd
      (_mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&a[i + 3]), _mm_set1_pd(rtu_U_d)),
                  _mm_mul_pd(_mm_loadu_pd(&a[i]), _mm_set1_pd(rtu_U_o))),
       _mm_mul_pd(_mm_loadu_pd(&a[i + 6]), _mm_set1_pd(rtu_U_h))), _mm_add_pd
      (_mm_mul_pd(_mm_set1_pd(rtu_error), tmp_4), tmp_4)));
    _mm_storeu_pd(&b_1[i], _mm_set1_pd(0.0));
  }

  for (i = 2; i < 3; i++) {
    tmp_0 = C[i];

    /* SignalConversion generated from: '<S1378>/ SFunction ' */
    rtb_TmpSignalConversionAtSFu__0[i] = ((a_0[i + 3] * rtu_U_d + a_0[i] *
      rtu_U_o) + a_0[i + 6] * rtu_U_h) + (rtu_error * tmp_0 + tmp_0);
  }

  tmp_0 = 0.0;
  tmp_1 = 0.0;
  tmp_2 = 0.0;
  for (i = 0; i < 3; i++) {
    tmp_4 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&b_0[3 * i]), _mm_set1_pd
      (rtb_TmpSignalConversionAtSFu_jd[i])), _mm_set_pd(tmp_1, tmp_0));
    _mm_storeu_pd(&tmp_3[0], tmp_4);
    tmp_0 = tmp_3[0];
    tmp_1 = tmp_3[1];
    tmp_2 += b_0[3 * i + 2] * rtb_TmpSignalConversionAtSFu_jd[i];
  }

  b_1[2] = tmp_2;
  b_1[1] = tmp_1;
  b_1[0] = tmp_0;

  /* SignalConversion generated from: '<S1378>/ SFunction ' */
  tmp_4 = _mm_add_pd(_mm_add_pd(_mm_loadu_pd(&rtb_TmpSignalConversionAtSFu__0[0]),
    _mm_loadu_pd(&b_1[0])), _mm_set1_pd(rtu_d));
  _mm_storeu_pd(&rty_ddTheta[0], tmp_4);

  /* SignalConversion generated from: '<S1378>/ SFunction ' */
  rty_ddTheta[2] = (rtb_TmpSignalConversionAtSFu__0[2] + tmp_2) + rtu_d;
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
void R44circlenoise_step(void)
{
  real_T ds[3];
  static const real_T b_a[9] = { -0.005445, 0.0, -0.0, 0.0, -0.005445, 0.0, 0.0,
    0.0, -0.01089 };

  static const real_T c_a[9] = { 0.005445, -0.0, 0.0, -0.0, 0.005445, -0.0, -0.0,
    -0.0, 0.01089 };

  static const real_T d_a[9] = { 16.528925619834709, 0.0, 0.0, 0.0,
    16.528925619834709, 0.0, 0.0, 0.0, 8.2644628099173545 };

  static const real_T b_a_0[9] = { -0.005445, 0.0, -0.0, 0.0, -0.005445, 0.0,
    0.0, 0.0, -0.01089 };

  static const real_T c_a_0[9] = { 0.005445, -0.0, 0.0, -0.0, 0.005445, -0.0,
    -0.0, -0.0, 0.01089 };

  static const real_T d_a_0[9] = { 16.528925619834709, 0.0, 0.0, 0.0,
    16.528925619834709, 0.0, 0.0, 0.0, 8.2644628099173545 };

  __m128d tmp_1;
  real_T rtb_StateSpace[4];
  real_T rtb_StateSpace_a[4];
  real_T rtb_StateSpace_d[4];
  real_T rtb_StateSpace_e[4];
  real_T rtb_StateSpace_hu[4];
  real_T rtb_StateSpace_o[4];
  real_T rtb_ddx_hope_e[4];
  real_T rtb_dx_hope_o[4];
  real_T rtb_x_hope_h[4];
  real_T ds_0[3];
  real_T rtb_TmpSignalConversionAtSFu_aj[3];
  real_T rtb_TmpSignalConversionAtSFu_jf[3];
  real_T rtb_s_d[3];
  real_T rtb_tau_m[3];
  real_T tmp[3];
  real_T tmp_0[2];
  real_T rtb_Clock_tmp;
  real_T rtb_Filter;
  real_T rtb_Filter_a;
  real_T rtb_Sum1_ig;
  real_T rtb_Sum2_c;
  real_T rtb_Sum_j;
  real_T rtb_Sum_jj;
  real_T rtb_Sum_n;
  real_T rtb_Sum_nb;
  real_T rtb_ds_d_idx_0;
  real_T rtb_ds_d_idx_1;
  real_T rtb_ds_d_idx_2;
  real_T rtb_phi_d;
  real_T rtb_phi_d_k;
  real_T rtb_theta_d;
  real_T rtb_theta_d_j;
  real_T rtb_w1;
  real_T rtb_w1_f;
  real_T rtb_w1_g;
  real_T rtb_w2_p;
  real_T rtb_w3;
  real_T rtb_w4__o;
  real_T rtb_x_hope_b_tmp_tmp;
  real_T rtb_y_p;
  int32_T i;
  int32_T rtb_s_e_tmp_idx_2_tmp;
  int8_T rtb_s_e_tmp[9];
  static const int8_T a[9] = { 20, 0, 0, 0, 20, 0, 0, 0, 20 };

  static const real_T d_a_1[9] = { 16.528925619834709, 0.0, 0.0, 0.0,
    16.528925619834709, 0.0, 0.0, 0.0, 8.2644628099173545 };

  static const real_T c_a_1[9] = { 0.005445, -0.0, 0.0, -0.0, 0.005445, -0.0,
    -0.0, -0.0, 0.01089 };

  static const real_T b_a_1[9] = { -0.005445, 0.0, -0.0, 0.0, -0.005445, 0.0,
    0.0, 0.0, -0.01089 };

  if (rtmIsMajorTimeStep(R44circlenoise_M)) {
    /* set solver stop time */
    rtsiSetSolverStopTime(&R44circlenoise_M->solverInfo,
                          ((R44circlenoise_M->Timing.clockTick0+1)*
      R44circlenoise_M->Timing.stepSize0));
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(R44circlenoise_M)) {
    R44circlenoise_M->Timing.t[0] = rtsiGetT(&R44circlenoise_M->solverInfo);
  }

  /* Clock: '<S14>/Clock' incorporates:
   *  Clock: '<S13>/Clock'
   *  Clock: '<S5>/Clock'
   *  Clock: '<S7>/Clock'
   */
  rtb_Clock_tmp = R44circlenoise_M->Timing.t[0];

  /* MATLAB Function: '<S14>/Circle' incorporates:
   *  Clock: '<S14>/Clock'
   */
  rtb_x_hope_b_tmp_tmp = 0.4 * rtb_Clock_tmp;
  rtb_y_p = cos(rtb_x_hope_b_tmp_tmp);
  rtb_x_hope_b_tmp_tmp = sin(rtb_x_hope_b_tmp_tmp);
  rtb_x_hope_h[0] = rtb_x_hope_b_tmp_tmp;
  rtb_x_hope_h[1] = rtb_y_p;
  rtb_x_hope_h[2] = 0.1 * rtb_Clock_tmp;
  rtb_x_hope_h[3] = 0.0;
  rtb_dx_hope_o[0] = 0.4 * rtb_y_p;
  rtb_dx_hope_o[1] = -0.4 * rtb_x_hope_b_tmp_tmp;
  rtb_dx_hope_o[2] = 0.1;
  rtb_dx_hope_o[3] = 0.0;
  rtb_ddx_hope_e[0] = -0.16000000000000003 * rtb_x_hope_b_tmp_tmp;
  rtb_ddx_hope_e[1] = -0.16000000000000003 * rtb_y_p;
  rtb_ddx_hope_e[2] = 0.0;
  rtb_ddx_hope_e[3] = 0.0;
  if (rtmIsMajorTimeStep(R44circlenoise_M) &&
      R44circlenoise_M->Timing.TaskCounters.TID[2] == 0) {
    /* Gain: '<S2>/Output' incorporates:
     *  RandomNumber: '<S2>/White Noise'
     */
    R44circlenoise_B.Output = (mode410&2) ? 0.1414213562373095 * R44circlenoise_DW.NextOutput : 0.0;
  }

  /* Sum: '<Root>/Sum1' incorporates:
   *  Integrator: '<S1377>/Integrator11'
   *  Integrator: '<S1377>/Integrator7'
   *  Integrator: '<S1377>/Integrator9'
   */
  R44circlenoise_Y.LogOmega[0] = R44circlenoise_X.Integrator7_CSTATE +
    R44circlenoise_B.Output;
  R44circlenoise_Y.LogOmega[1] = R44circlenoise_X.Integrator9_CSTATE +
    R44circlenoise_B.Output;
  R44circlenoise_Y.LogOmega[2] = R44circlenoise_X.Integrator11_CSTATE +
    R44circlenoise_B.Output;

  /* MATLAB Function: '<S1153>/MATLAB Function' incorporates:
   *  MATLAB Function: '<S14>/Circle'
   */
  rtb_w1_g = R44circlenoise_Y.LogOmega[0] - rtb_x_hope_b_tmp_tmp;
  R44circlenoise_B.e[0] = rtb_w1_g;

  /* MATLAB Function: '<S991>/OuterLoop' incorporates:
   *  Constant: '<S991>/Constant'
   *  Constant: '<S991>/Constant1'
   *  Constant: '<S991>/Constant2'
   *  Constant: '<S991>/Constant3'
   *  Integrator: '<S1159>/Integrator'
   *  SignalConversion generated from: '<S1154>/ SFunction '
   *  TransferFcn: '<S1176>/Transfer Fcn1'
   *  TransferFcn: '<S1177>/Transfer Fcn1'
   */
  rtb_phi_d = R44circlenoise_X.Integrator_CSTATE[1] - rtb_dx_hope_o[0];
  rtb_w1_f = (0.01 * rtb_w1_g + rtb_phi_d) + 1000.0 *
    R44circlenoise_X.TransferFcn1_CSTATE * 3.0;
  if (fabs(rtb_w1_f) < 0.01) {
    rtb_w1_g = 0.0;
  } else {
    rtb_w2_p = tanh(rtb_w1_f);
    rtb_w3 = atan(rtb_w1_f) - rtb_w2_p;
    if (rtIsNaN(rtb_w3)) {
      rtb_Filter_a = (rtNaN);
    } else if (rtb_w3 < 0.0) {
      rtb_Filter_a = -1.0;
    } else {
      rtb_Filter_a = (rtb_w3 > 0.0);
    }

    rtb_w1_g = rt_powd_snf(fabs(rtb_w3), 0.99) * -300.0 * rtb_Filter_a / (1.0 /
      (rtb_w1_f * rtb_w1_f + 1.0) - (1.0 - rtb_w2_p * rtb_w2_p));
  }

  rtb_theta_d = ((((0.09 * R44circlenoise_X.Integrator_CSTATE[1] +
                    rtb_ddx_hope_e[0]) - 0.01 * rtb_phi_d) - 1000.0 *
                  R44circlenoise_X.TransferFcn1_CSTATE_p * 3.0) +
                 R44circlenoise_X.Integrator_CSTATE[2]) + rtb_w1_g;

  /* MATLAB Function: '<S1153>/MATLAB Function' incorporates:
   *  MATLAB Function: '<S14>/Circle'
   */
  rtb_w1_g = R44circlenoise_Y.LogOmega[1] - rtb_y_p;
  R44circlenoise_B.e[1] = rtb_w1_g;

  /* MATLAB Function: '<S991>/OuterLoop' incorporates:
   *  Constant: '<S991>/Constant'
   *  Constant: '<S991>/Constant1'
   *  Constant: '<S991>/Constant2'
   *  Constant: '<S991>/Constant3'
   *  Integrator: '<S1162>/Integrator'
   *  SignalConversion generated from: '<S1154>/ SFunction '
   *  TransferFcn: '<S1172>/Transfer Fcn1'
   *  TransferFcn: '<S1173>/Transfer Fcn1'
   */
  rtb_phi_d = R44circlenoise_X.Integrator_CSTATE_g[1] - rtb_dx_hope_o[1];
  rtb_w1_f = (0.01 * rtb_w1_g + rtb_phi_d) + 1000.0 *
    R44circlenoise_X.TransferFcn1_CSTATE_f * 3.0;
  if (fabs(rtb_w1_f) < 0.01) {
    rtb_w1_g = 0.0;
  } else {
    rtb_w2_p = tanh(rtb_w1_f);
    rtb_w3 = atan(rtb_w1_f) - rtb_w2_p;
    if (rtIsNaN(rtb_w3)) {
      rtb_Filter_a = (rtNaN);
    } else if (rtb_w3 < 0.0) {
      rtb_Filter_a = -1.0;
    } else {
      rtb_Filter_a = (rtb_w3 > 0.0);
    }

    rtb_w1_g = rt_powd_snf(fabs(rtb_w3), 0.99) * -300.0 * rtb_Filter_a / (1.0 /
      (rtb_w1_f * rtb_w1_f + 1.0) - (1.0 - rtb_w2_p * rtb_w2_p));
  }

  rtb_phi_d = ((((0.09 * R44circlenoise_X.Integrator_CSTATE_g[1] +
                  rtb_ddx_hope_e[1]) - 0.01 * rtb_phi_d) - 1000.0 *
                R44circlenoise_X.TransferFcn1_CSTATE_m * 3.0) +
               R44circlenoise_X.Integrator_CSTATE_g[2]) + rtb_w1_g;

  /* MATLAB Function: '<S1153>/MATLAB Function' */
  rtb_w1_g = R44circlenoise_Y.LogOmega[2] - rtb_x_hope_h[2];
  R44circlenoise_B.e[2] = rtb_w1_g;

  /* MATLAB Function: '<S991>/OuterLoop' incorporates:
   *  Constant: '<S991>/Constant'
   *  Constant: '<S991>/Constant1'
   *  Constant: '<S991>/Constant2'
   *  Constant: '<S991>/Constant3'
   *  Integrator: '<S1165>/Integrator'
   *  SignalConversion generated from: '<S1154>/ SFunction '
   *  TransferFcn: '<S1174>/Transfer Fcn1'
   */
  rtb_w1_f = ((R44circlenoise_X.Integrator_CSTATE_m[1] - 0.1) + 0.01 * rtb_w1_g)
    + 1000.0 * R44circlenoise_X.TransferFcn1_CSTATE_f5 * 3.0;
  if (fabs(rtb_w1_f) < 0.01) {
    rtb_w1_g = 0.0;
  } else {
    rtb_w2_p = tanh(rtb_w1_f);
    rtb_w3 = atan(rtb_w1_f) - rtb_w2_p;
    if (rtIsNaN(rtb_w3)) {
      rtb_Filter_a = (rtNaN);
    } else if (rtb_w3 < 0.0) {
      rtb_Filter_a = -1.0;
    } else {
      rtb_Filter_a = (rtb_w3 > 0.0);
    }

    rtb_w1_g = rt_powd_snf(fabs(rtb_w3), 0.99) * -300.0 * rtb_Filter_a / (1.0 /
      (rtb_w1_f * rtb_w1_f + 1.0) - (1.0 - rtb_w2_p * rtb_w2_p));
  }

  /* MATLAB Function: '<S991>/MATLAB Function2' incorporates:
   *  Constant: '<S991>/Constant'
   *  Constant: '<S991>/Constant1'
   *  Integrator: '<S1165>/Integrator'
   *  MATLAB Function: '<S991>/OuterLoop'
   *  SignalConversion generated from: '<S1154>/ SFunction '
   *  TransferFcn: '<S1175>/Transfer Fcn1'
   */
  rtb_s_d[0] = rtb_theta_d * 0.1;
  rtb_s_d[1] = rtb_phi_d * 0.1;
  rtb_s_d[2] = ((((0.09 * R44circlenoise_X.Integrator_CSTATE_m[1] -
                   (R44circlenoise_X.Integrator_CSTATE_m[1] - 0.1) * 0.01) -
                  1000.0 * R44circlenoise_X.TransferFcn1_CSTATE_l * 3.0) +
                 R44circlenoise_X.Integrator_CSTATE_m[2]) + rtb_w1_g) * 0.1;

  /* MATLAB Function: '<S1155>/MATLAB Function2' incorporates:
   *  Integrator: '<S1159>/Integrator'
   */
  R44circlenoise_MATLABFunction2(R44circlenoise_X.Integrator_CSTATE,
    R44circlenoise_Y.LogOmega[0], &rtb_w1_g);

  /* MATLAB Function: '<S1159>/MATLAB Function' incorporates:
   *  Constant: '<S1151>/Constant'
   *  Constant: '<S1159>/Constant'
   *  Integrator: '<S1159>/Integrator'
   */
  R44circlenoise_MATLABFunction_j(5.0, R44circlenoise_X.Integrator_CSTATE,
    rtb_s_d[0], rtb_w1_g, 1.0, R44circlenoise_B.dx_hat_c);

  /* MATLAB Function: '<S1156>/MATLAB Function2' incorporates:
   *  Integrator: '<S1162>/Integrator'
   */
  R44circlenoise_MATLABFunction2(R44circlenoise_X.Integrator_CSTATE_g,
    R44circlenoise_Y.LogOmega[1], &rtb_w1_g);

  /* MATLAB Function: '<S1162>/MATLAB Function' incorporates:
   *  Constant: '<S1151>/Constant'
   *  Constant: '<S1162>/Constant'
   *  Integrator: '<S1162>/Integrator'
   */
  R44circlenoise_MATLABFunction_j(5.0, R44circlenoise_X.Integrator_CSTATE_g,
    rtb_s_d[1], rtb_w1_g, 1.0, R44circlenoise_B.dx_hat_b);

  /* MATLAB Function: '<S1157>/MATLAB Function2' incorporates:
   *  Integrator: '<S1165>/Integrator'
   */
  R44circlenoise_MATLABFunction2(R44circlenoise_X.Integrator_CSTATE_m,
    R44circlenoise_Y.LogOmega[2], &rtb_w1_g);

  /* MATLAB Function: '<S1165>/MATLAB Function' incorporates:
   *  Constant: '<S1151>/Constant'
   *  Constant: '<S1165>/Constant'
   *  Integrator: '<S1165>/Integrator'
   */
  R44circlenoise_MATLABFunction_j(5.0, R44circlenoise_X.Integrator_CSTATE_m,
    rtb_s_d[2], rtb_w1_g, 1.0, R44circlenoise_B.dx_hat);

  /* StateSpace: '<S985>/State-Space' */
  rtb_StateSpace[0U] = R44circlenoise_X.StateSpace_CSTATE[0U];
  rtb_StateSpace[1U] = R44circlenoise_X.StateSpace_CSTATE[1U];
  rtb_StateSpace[2U] = R44circlenoise_X.StateSpace_CSTATE[2U];
  rtb_StateSpace[3U] = R44circlenoise_X.StateSpace_CSTATE[3U];

  /* StateSpace: '<S983>/State-Space' */
  rtb_StateSpace_hu[0U] = R44circlenoise_X.StateSpace_CSTATE_m[0U];
  rtb_StateSpace_hu[1U] = R44circlenoise_X.StateSpace_CSTATE_m[1U];
  rtb_StateSpace_hu[2U] = R44circlenoise_X.StateSpace_CSTATE_m[2U];
  rtb_StateSpace_hu[3U] = R44circlenoise_X.StateSpace_CSTATE_m[3U];

  /* StateSpace: '<S984>/State-Space' */
  rtb_StateSpace_d[0U] = R44circlenoise_X.StateSpace_CSTATE_n[0U];
  rtb_StateSpace_d[1U] = R44circlenoise_X.StateSpace_CSTATE_n[1U];
  rtb_StateSpace_d[2U] = R44circlenoise_X.StateSpace_CSTATE_n[2U];
  rtb_StateSpace_d[3U] = R44circlenoise_X.StateSpace_CSTATE_n[3U];

  /* StateSpace: '<S1204>/State-Space' */
  rtb_StateSpace_o[0U] = R44circlenoise_X.StateSpace_CSTATE_mk[0U];
  rtb_StateSpace_o[1U] = R44circlenoise_X.StateSpace_CSTATE_mk[1U];
  rtb_StateSpace_o[2U] = R44circlenoise_X.StateSpace_CSTATE_mk[2U];
  rtb_StateSpace_o[3U] = R44circlenoise_X.StateSpace_CSTATE_mk[3U];

  /* StateSpace: '<S1202>/State-Space' */
  rtb_StateSpace_e[0U] = R44circlenoise_X.StateSpace_CSTATE_l[0U];
  rtb_StateSpace_e[1U] = R44circlenoise_X.StateSpace_CSTATE_l[1U];
  rtb_StateSpace_e[2U] = R44circlenoise_X.StateSpace_CSTATE_l[2U];
  rtb_StateSpace_e[3U] = R44circlenoise_X.StateSpace_CSTATE_l[3U];

  /* StateSpace: '<S1203>/State-Space' */
  rtb_StateSpace_a[0U] = R44circlenoise_X.StateSpace_CSTATE_e[0U];
  rtb_StateSpace_a[1U] = R44circlenoise_X.StateSpace_CSTATE_e[1U];
  rtb_StateSpace_a[2U] = R44circlenoise_X.StateSpace_CSTATE_e[2U];
  rtb_StateSpace_a[3U] = R44circlenoise_X.StateSpace_CSTATE_e[3U];

  /* Integrator: '<S1385>/Integrator6' */
  R44circlenoise_B.Integrator6 = R44circlenoise_X.Integrator6_CSTATE;

  /* Integrator: '<S1385>/Integrator8' */
  R44circlenoise_B.Integrator8 = R44circlenoise_X.Integrator8_CSTATE;

  /* Integrator: '<S1385>/Integrator10' */
  R44circlenoise_B.Integrator10 = R44circlenoise_X.Integrator10_CSTATE;

  /* Integrator: '<S1385>/Integrator Limited2' */
  /* Limited  Integrator  */
  if (R44circlenoise_X.IntegratorLimited2_CSTATE >= 1.5607963267948965) {
    R44circlenoise_X.IntegratorLimited2_CSTATE = 1.5607963267948965;
  } else if (R44circlenoise_X.IntegratorLimited2_CSTATE <= -1.5607963267948965)
  {
    R44circlenoise_X.IntegratorLimited2_CSTATE = -1.5607963267948965;
  }

  /* Integrator: '<S1385>/Integrator Limited1' */
  /* Limited  Integrator  */
  if (R44circlenoise_X.IntegratorLimited1_CSTATE >= 1.5607963267948965) {
    R44circlenoise_X.IntegratorLimited1_CSTATE = 1.5607963267948965;
  } else if (R44circlenoise_X.IntegratorLimited1_CSTATE <= -1.5607963267948965)
  {
    R44circlenoise_X.IntegratorLimited1_CSTATE = -1.5607963267948965;
  }

  /* Integrator: '<S1385>/Integrator Limited' */
  /* Limited  Integrator  */
  if (R44circlenoise_X.IntegratorLimited_CSTATE >= 1.5607963267948965) {
    R44circlenoise_X.IntegratorLimited_CSTATE = 1.5607963267948965;
  } else if (R44circlenoise_X.IntegratorLimited_CSTATE <= -1.5607963267948965) {
    R44circlenoise_X.IntegratorLimited_CSTATE = -1.5607963267948965;
  }

  /* SignalConversion generated from: '<S1198>/ SFunction ' incorporates:
   *  MATLAB Function: '<S1197>/MATLAB Function3'
   */
  rtb_TmpSignalConversionAtSFu_jf[0] = R44circlenoise_B.Integrator6;
  rtb_TmpSignalConversionAtSFu_jf[1] = R44circlenoise_B.Integrator8;
  rtb_TmpSignalConversionAtSFu_jf[2] = R44circlenoise_B.Integrator10;

  /* MATLAB Function: '<S1197>/MATLAB Function3' incorporates:
   *  Integrator: '<S1188>/Integrator'
   *  Integrator: '<S1190>/Integrator'
   *  SignalConversion generated from: '<S1198>/ SFunction '
   */
  _mm_storeu_pd(&ds[0], _mm_sub_pd(_mm_set_pd
    (R44circlenoise_X.Integrator_CSTATE_o[1],
     R44circlenoise_X.Integrator_CSTATE_k[1]), _mm_set_pd
    (R44circlenoise_B.Integrator8, R44circlenoise_B.Integrator6)));
  ds[2] = 0.0 - R44circlenoise_B.Integrator10;
  for (i = 0; i < 9; i++) {
    rtb_s_e_tmp[i] = a[i];
  }

  /* Integrator: '<S1188>/Integrator' incorporates:
   *  Integrator: '<S1190>/Integrator'
   *  Integrator: '<S1385>/Integrator Limited1'
   *  Integrator: '<S1385>/Integrator Limited2'
   *  MATLAB Function: '<S1199>/MATLAB Function'
   *  SignalConversion generated from: '<S1201>/ SFunction '
   */
  _mm_storeu_pd(&tmp_0[0], _mm_sub_pd(_mm_set_pd
    (R44circlenoise_X.Integrator_CSTATE_o[0],
     R44circlenoise_X.Integrator_CSTATE_k[0]), _mm_set_pd
    (R44circlenoise_X.IntegratorLimited1_CSTATE,
     R44circlenoise_X.IntegratorLimited2_CSTATE)));

  /* MATLAB Function: '<S1199>/MATLAB Function' */
  rtb_Sum_n = tmp_0[0];
  rtb_Sum_jj = tmp_0[1];

  /* SignalConversion generated from: '<S1198>/ SFunction ' incorporates:
   *  MATLAB Function: '<S1197>/MATLAB Function3'
   *  StateSpace: '<S1202>/State-Space'
   *  StateSpace: '<S1203>/State-Space'
   *  StateSpace: '<S1204>/State-Space'
   */
  tmp[0] = R44circlenoise_X.StateSpace_CSTATE_mk[2U];
  tmp[1] = R44circlenoise_X.StateSpace_CSTATE_l[2U];
  tmp[2] = R44circlenoise_X.StateSpace_CSTATE_e[2U];

  /* MATLAB Function: '<S1197>/MATLAB Function3' incorporates:
   *  Integrator: '<S1188>/Integrator'
   *  Integrator: '<S1190>/Integrator'
   *  Integrator: '<S1385>/Integrator Limited'
   *  MATLAB Function: '<S1199>/MATLAB Function'
   *  SignalConversion generated from: '<S1198>/ SFunction '
   */
  rtb_phi_d = 0.0;
  rtb_theta_d = 0.0;
  rtb_Sum1_ig = 0.0;
  rtb_w1_f = 0.0;
  rtb_w2_p = 0.0;
  rtb_w3 = 0.0;
  for (i = 0; i < 3; i++) {
    rtb_w1_g = ds[i];
    rtb_Sum2_c = (((real_T)rtb_s_e_tmp[i + 3] * rtb_Sum_jj + (real_T)
                   rtb_s_e_tmp[i] * rtb_Sum_n) + (real_T)rtb_s_e_tmp[i + 6] *
                  (0.0 - R44circlenoise_X.IntegratorLimited_CSTATE)) + rtb_w1_g;
    if (fabs(rtb_Sum2_c) < 0.01) {
      if (rtIsNaN(rtb_Sum2_c)) {
        rtb_Filter_a = (rtNaN);
      } else if (rtb_Sum2_c < 0.0) {
        rtb_Filter_a = -1.0;
      } else {
        rtb_Filter_a = (rtb_Sum2_c > 0.0);
      }

      rtb_TmpSignalConversionAtSFu_aj[i] = rtb_Filter_a * 0.01;
    } else {
      if (rtIsNaN(rtb_Sum2_c)) {
        rtb_Filter_a = (rtNaN);
      } else if (rtb_Sum2_c < 0.0) {
        rtb_Filter_a = -1.0;
      } else {
        rtb_Filter_a = (rtb_Sum2_c > 0.0);
      }

      rtb_TmpSignalConversionAtSFu_aj[i] = -1000.0 * rtb_Sum2_c - 10.0 *
        rtb_Filter_a;
    }

    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd(rtb_s_e_tmp[3 * i
      + 1], rtb_s_e_tmp[3 * i]), _mm_set1_pd(rtb_w1_g)), _mm_set_pd(rtb_theta_d,
      rtb_phi_d)));
    rtb_phi_d = tmp_0[0];
    rtb_theta_d = tmp_0[1];
    rtb_s_e_tmp_idx_2_tmp = 3 * i + 2;
    rtb_Sum1_ig += (real_T)rtb_s_e_tmp[rtb_s_e_tmp_idx_2_tmp] * rtb_w1_g;
    rtb_Filter_a = tmp[i];
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&b_a[3 * i]),
      _mm_set1_pd(rtb_Filter_a)), _mm_set_pd(rtb_w2_p, rtb_w1_f)));
    rtb_w1_f = tmp_0[0];
    rtb_w2_p = tmp_0[1];
    rtb_w3 += b_a_1[rtb_s_e_tmp_idx_2_tmp] * rtb_Filter_a;
  }

  tmp_1 = _mm_sub_pd(_mm_add_pd(_mm_set_pd(rtb_theta_d, rtb_phi_d), _mm_set_pd
    (R44circlenoise_X.Integrator_CSTATE_o[2],
     R44circlenoise_X.Integrator_CSTATE_k[2])), _mm_loadu_pd
                     (&rtb_TmpSignalConversionAtSFu_aj[0]));
  _mm_storeu_pd(&rtb_tau_m[0], tmp_1);
  rtb_tau_m[2] = rtb_Sum1_ig - rtb_TmpSignalConversionAtSFu_aj[2];
  rtb_Filter_a = 0.0;
  rtb_Sum_j = 0.0;
  rtb_ds_d_idx_0 = 0.0;
  rtb_Filter = 0.0;
  rtb_Sum_n = 0.0;
  rtb_Sum_jj = 0.0;
  for (i = 0; i < 3; i++) {
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&c_a[3 * i]),
      _mm_set1_pd(rtb_tau_m[i])), _mm_set_pd(rtb_Sum_j, rtb_Filter_a)));
    rtb_Filter_a = tmp_0[0];
    rtb_Sum_j = tmp_0[1];
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd(d_a_1[3 * i],
      c_a_1[3 * i + 2]), _mm_set_pd(rtb_TmpSignalConversionAtSFu_jf[i],
      rtb_tau_m[i])), _mm_set_pd(rtb_Filter, rtb_ds_d_idx_0)));
    rtb_ds_d_idx_0 = tmp_0[0];
    rtb_Filter = tmp_0[1];
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&d_a[3 * i + 1]),
      _mm_set1_pd(rtb_TmpSignalConversionAtSFu_jf[i])), _mm_set_pd(rtb_Sum_jj,
      rtb_Sum_n)));
    rtb_Sum_n = tmp_0[0];
    rtb_Sum_jj = tmp_0[1];
  }

  rtb_tau_m[0] = rtb_w1_f + rtb_Filter_a;
  rtb_tau_m[1] = rtb_w2_p + rtb_Sum_j;
  rtb_tau_m[2] = rtb_w3 + rtb_ds_d_idx_0;
  rtb_Filter += -(-0.005445 * R44circlenoise_B.Integrator8 *
                  R44circlenoise_B.Integrator10 / 0.005445);
  rtb_Sum_n += -(0.005445 * R44circlenoise_B.Integrator6 *
                 R44circlenoise_B.Integrator10 / 0.005445);
  rtb_Sum_jj += -(0.0 * R44circlenoise_B.Integrator6 *
                  R44circlenoise_B.Integrator8 / 0.01089);

  /* Integrator: '<S1386>/Integrator6' */
  R44circlenoise_B.Integrator6_g = R44circlenoise_X.Integrator6_CSTATE_d;

  /* Integrator: '<S1386>/Integrator8' */
  R44circlenoise_B.Integrator8_i = R44circlenoise_X.Integrator8_CSTATE_e;

  /* Integrator: '<S1386>/Integrator10' */
  R44circlenoise_B.Integrator10_b = R44circlenoise_X.Integrator10_CSTATE_j;

  /* Sum: '<Root>/Sum7' incorporates:
   *  Integrator: '<S1386>/Integrator11'
   *  Integrator: '<S1386>/Integrator7'
   *  Integrator: '<S1386>/Integrator9'
   */
  R44circlenoise_Y.LogOmega_SMC[0] = R44circlenoise_X.Integrator7_CSTATE_h +
    R44circlenoise_B.Output;
  R44circlenoise_Y.LogOmega_SMC[1] = R44circlenoise_X.Integrator9_CSTATE_a +
    R44circlenoise_B.Output;
  R44circlenoise_Y.LogOmega_SMC[2] = R44circlenoise_X.Integrator11_CSTATE_a +
    R44circlenoise_B.Output;

  /* SignalConversion generated from: '<S1212>/ SFunction ' incorporates:
   *  MATLAB Function: '<S1209>/OuterLoop'
   *  Sum: '<Root>/Sum3'
   */
  R44circlenoise_Y.LogOmega_PID[0] = R44circlenoise_B.Integrator6_g;
  R44circlenoise_Y.LogOmega_PID[1] = R44circlenoise_B.Integrator8_i;
  R44circlenoise_Y.LogOmega_PID[2] = R44circlenoise_B.Integrator10_b;
  for (i = 0; i < 3; i++) {
    /* MATLAB Function: '<S1197>/MATLAB Function3' */
    rtb_TmpSignalConversionAtSFu_aj[i] = ((c_a_1[i + 3] * rtb_Sum_n + c_a_1[i] *
      rtb_Filter) + c_a_1[i + 6] * rtb_Sum_jj) + rtb_tau_m[i];

    /* MATLAB Function: '<S1209>/OuterLoop' incorporates:
     *  Constant: '<S1209>/Constant'
     *  MATLAB Function: '<S1211>/MATLAB Function'
     */
    rtb_phi_d = R44circlenoise_Y.LogOmega_PID[i];
    rtb_w1_g = rtb_phi_d - rtb_dx_hope_o[i];
    rtb_theta_d = (R44circlenoise_Y.LogOmega_SMC[i] - rtb_x_hope_h[i]) * 0.01 +
      rtb_w1_g;
    if (rtIsNaN(rtb_theta_d)) {
      rtb_Filter_a = (rtNaN);
    } else if (rtb_theta_d < 0.0) {
      rtb_Filter_a = -1.0;
    } else {
      rtb_Filter_a = (rtb_theta_d > 0.0);
    }

    ds[i] = ((0.09 * rtb_phi_d + rtb_ddx_hope_e[i]) - 0.01 * rtb_w1_g) + (-100.0
      * rtb_theta_d - 0.1 * rtb_Filter_a);
  }

  /* MATLAB Function: '<S1209>/MATLAB Function2' */
  tmp_1 = _mm_mul_pd(_mm_loadu_pd(&ds[0]), _mm_set1_pd(0.1));
  _mm_storeu_pd(&rtb_TmpSignalConversionAtSFu_jf[0], tmp_1);

  /* MATLAB Function: '<S1209>/MATLAB Function2' */
  rtb_TmpSignalConversionAtSFu_jf[2] = ds[2] * 0.1;

  /* MATLAB Function: '<S1183>/MATLAB Function1' incorporates:
   *  Integrator: '<S1385>/Integrator Limited'
   */
  R44circlenois_MATLABFunction1_h(rtb_TmpSignalConversionAtSFu_jf,
    R44circlenoise_X.IntegratorLimited_CSTATE, &rtb_w1_g, &rtb_phi_d,
    &rtb_theta_d);

  /* Outport: '<Root>/LogU_SMC' */
  R44circlenoise_Y.LogU_SMC[0] = rtb_w1_g;
  R44circlenoise_Y.LogU_SMC[1] = rtb_TmpSignalConversionAtSFu_aj[0];
  R44circlenoise_Y.LogU_SMC[2] = rtb_TmpSignalConversionAtSFu_aj[1];
  R44circlenoise_Y.LogU_SMC[3] = rtb_TmpSignalConversionAtSFu_aj[2];

  /* Sum: '<S1215>/Sum' incorporates:
   *  MATLAB Function: '<S14>/Circle'
   */
  rtb_theta_d = rtb_x_hope_b_tmp_tmp - R44circlenoise_Y.LogOmega_SMC[0];

  /* Gain: '<S1256>/Filter Coefficient' incorporates:
   *  Gain: '<S1246>/Derivative Gain'
   *  Integrator: '<S1248>/Filter'
   *  Sum: '<S1248>/SumD'
   */
  R44circlenoise_B.FilterCoefficient = (0.3 * rtb_theta_d -
    R44circlenoise_X.Filter_CSTATE) * 100.0;

  /* Sum: '<S1215>/Sum1' incorporates:
   *  MATLAB Function: '<S14>/Circle'
   */
  rtb_Sum1_ig = rtb_y_p - R44circlenoise_Y.LogOmega_SMC[1];

  /* Gain: '<S1308>/Filter Coefficient' incorporates:
   *  Gain: '<S1298>/Derivative Gain'
   *  Integrator: '<S1300>/Filter'
   *  Sum: '<S1300>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_b = (0.3 * rtb_Sum1_ig -
    R44circlenoise_X.Filter_CSTATE_l) * 100.0;

  /* Sum: '<S1215>/Sum2' */
  rtb_Sum2_c = rtb_x_hope_h[2] - R44circlenoise_Y.LogOmega_SMC[2];

  /* Gain: '<S1360>/Filter Coefficient' incorporates:
   *  Gain: '<S1350>/Derivative Gain'
   *  Integrator: '<S1352>/Filter'
   *  Sum: '<S1352>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_j = (0.3 * rtb_Sum2_c -
    R44circlenoise_X.Filter_CSTATE_p) * 100.0;

  /* MATLAB Function: '<S1184>/MATLAB Function1' incorporates:
   *  Gain: '<S1258>/Proportional Gain'
   *  Gain: '<S1310>/Proportional Gain'
   *  Gain: '<S1362>/Proportional Gain'
   *  Integrator: '<S1253>/Integrator'
   *  Integrator: '<S1305>/Integrator'
   *  Integrator: '<S1357>/Integrator'
   *  Integrator: '<S1385>/Integrator Limited'
   *  Sum: '<S1262>/Sum'
   *  Sum: '<S1314>/Sum'
   *  Sum: '<S1366>/Sum'
   */
  R44circlenoise_MATLABFunction1((3.0 * rtb_theta_d +
    R44circlenoise_X.Integrator_CSTATE_gs) + R44circlenoise_B.FilterCoefficient,
    (3.0 * rtb_Sum1_ig + R44circlenoise_X.Integrator_CSTATE_e) +
    R44circlenoise_B.FilterCoefficient_b, (3.0 * rtb_Sum2_c +
    R44circlenoise_X.Integrator_CSTATE_f) + R44circlenoise_B.FilterCoefficient_j,
    R44circlenoise_X.IntegratorLimited_CSTATE, &rtb_phi_d, &rtb_Filter_a,
    &rtb_Filter);

  /* MATLAB Function: '<S21>/MATLAB Function' incorporates:
   *  Constant: '<S13>/Constant1'
   *  Constant: '<S21>/Constant'
   *  Integrator: '<S1385>/Integrator Limited'
   *  Integrator: '<S1385>/Integrator Limited1'
   *  Integrator: '<S1385>/Integrator Limited2'
   */
  R44circlenoise_MATLABFunction_p(rtb_phi_d, rtb_TmpSignalConversionAtSFu_aj,
    R44circlenoise_B.Integrator6_g, R44circlenoise_B.Integrator8_i,
    R44circlenoise_B.Integrator10_b, R44circlenoise_X.IntegratorLimited2_CSTATE,
    R44circlenoise_X.IntegratorLimited1_CSTATE,
    R44circlenoise_X.IntegratorLimited_CSTATE, R44circlenoise_B.Integrator6,
    R44circlenoise_B.Integrator8, R44circlenoise_B.Integrator10, 0.0,
    plantScale44, R44circlenoise_B.ddW, R44circlenoise_B.ddTheta);

  /* MATLAB Function: '<S1188>/MATLAB Function' incorporates:
   *  Constant: '<S1188>/Constant'
   *  Constant: '<S1188>/Constant1'
   *  Constant: '<S1188>/Constant2'
   *  Constant: '<S1188>/Constant3'
   *  Constant: '<S1188>/Constant4'
   *  Constant: '<S1188>/Constant5'
   *  Constant: '<S1188>/Constant6'
   *  Constant: '<S1188>/Constant7'
   *  Constant: '<S1188>/Constant8'
   *  Constant: '<S1188>/Constant9'
   *  Integrator: '<S1188>/Integrator'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_o, rtb_Filter,
    R44circlenoise_B.dx_e);

  /* MATLAB Function: '<S1190>/MATLAB Function' incorporates:
   *  Constant: '<S1190>/Constant'
   *  Constant: '<S1190>/Constant1'
   *  Constant: '<S1190>/Constant2'
   *  Constant: '<S1190>/Constant3'
   *  Constant: '<S1190>/Constant4'
   *  Constant: '<S1190>/Constant5'
   *  Constant: '<S1190>/Constant6'
   *  Constant: '<S1190>/Constant7'
   *  Constant: '<S1190>/Constant8'
   *  Constant: '<S1190>/Constant9'
   *  Integrator: '<S1190>/Integrator'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_k, rtb_Filter_a,
    R44circlenoise_B.dx);

  /* Integrator: '<S1376>/Integrator Limited2' */
  /* Limited  Integrator  */
  if (R44circlenoise_X.IntegratorLimited2_CSTATE_b >= 1.5607963267948965) {
    R44circlenoise_X.IntegratorLimited2_CSTATE_b = 1.5607963267948965;
  } else if (R44circlenoise_X.IntegratorLimited2_CSTATE_b <= -1.5607963267948965)
  {
    R44circlenoise_X.IntegratorLimited2_CSTATE_b = -1.5607963267948965;
  }

  /* Integrator: '<S1376>/Integrator Limited1' */
  /* Limited  Integrator  */
  if (R44circlenoise_X.IntegratorLimited1_CSTATE_j >= 1.5607963267948965) {
    R44circlenoise_X.IntegratorLimited1_CSTATE_j = 1.5607963267948965;
  } else if (R44circlenoise_X.IntegratorLimited1_CSTATE_j <= -1.5607963267948965)
  {
    R44circlenoise_X.IntegratorLimited1_CSTATE_j = -1.5607963267948965;
  }

  /* Integrator: '<S1376>/Integrator Limited' */
  /* Limited  Integrator  */
  if (R44circlenoise_X.IntegratorLimited_CSTATE_o >= 1.5607963267948965) {
    R44circlenoise_X.IntegratorLimited_CSTATE_o = 1.5607963267948965;
  } else if (R44circlenoise_X.IntegratorLimited_CSTATE_o <= -1.5607963267948965)
  {
    R44circlenoise_X.IntegratorLimited_CSTATE_o = -1.5607963267948965;
  }

  /* MATLAB Function: '<S760>/MATLAB Function1' incorporates:
   *  Integrator: '<S1376>/Integrator Limited'
   */
  R44circlenois_MATLABFunction1_h(rtb_s_d,
    R44circlenoise_X.IntegratorLimited_CSTATE_o, &rtb_w1, &rtb_phi_d_k,
    &rtb_theta_d_j);

  /* Integrator: '<S1377>/Integrator6' */
  R44circlenoise_B.Integrator6_n = R44circlenoise_X.Integrator6_CSTATE_h;

  /* Integrator: '<S1377>/Integrator8' */
  R44circlenoise_B.Integrator8_p = R44circlenoise_X.Integrator8_CSTATE_f;

  /* Integrator: '<S1377>/Integrator10' */
  R44circlenoise_B.Integrator10_i = R44circlenoise_X.Integrator10_CSTATE_e;

  /* Integrator: '<S1376>/Integrator6' */
  R44circlenoise_B.Integrator6_m = R44circlenoise_X.Integrator6_CSTATE_h4;

  /* Integrator: '<S1376>/Integrator8' */
  R44circlenoise_B.Integrator8_m = R44circlenoise_X.Integrator8_CSTATE_g;

  /* Integrator: '<S1376>/Integrator10' */
  R44circlenoise_B.Integrator10_ib = R44circlenoise_X.Integrator10_CSTATE_g;

  /* Integrator: '<S764>/Integrator' incorporates:
   *  Integrator: '<S1376>/Integrator Limited1'
   *  Integrator: '<S1376>/Integrator Limited2'
   *  Integrator: '<S766>/Integrator'
   *  MATLAB Function: '<S970>/MATLAB Function'
   *  SignalConversion generated from: '<S972>/ SFunction '
   */
  _mm_storeu_pd(&R44circlenoise_B.e_j[0], _mm_sub_pd(_mm_set_pd
    (R44circlenoise_X.Integrator_CSTATE_a[0],
     R44circlenoise_X.Integrator_CSTATE_n[0]), _mm_set_pd
    (R44circlenoise_X.IntegratorLimited1_CSTATE_j,
     R44circlenoise_X.IntegratorLimited2_CSTATE_b)));

  /* MATLAB Function: '<S970>/MATLAB Function' incorporates:
   *  Integrator: '<S1376>/Integrator Limited'
   *  SignalConversion generated from: '<S972>/ SFunction '
   */
  R44circlenoise_B.e_j[2] = 0.0 - R44circlenoise_X.IntegratorLimited_CSTATE_o;

  /* SignalConversion generated from: '<S969>/ SFunction ' incorporates:
   *  MATLAB Function: '<S773>/MATLAB Function3'
   *  StateSpace: '<S983>/State-Space'
   *  StateSpace: '<S984>/State-Space'
   *  StateSpace: '<S985>/State-Space'
   */
  rtb_TmpSignalConversionAtSFu_jf[0] = R44circlenoise_X.StateSpace_CSTATE[1U];
  rtb_TmpSignalConversionAtSFu_jf[1] = R44circlenoise_X.StateSpace_CSTATE_m[1U];
  rtb_TmpSignalConversionAtSFu_jf[2] = R44circlenoise_X.StateSpace_CSTATE_n[1U];

  /* MATLAB Function: '<S773>/MATLAB Function3' incorporates:
   *  Integrator: '<S764>/Integrator'
   *  Integrator: '<S766>/Integrator'
   *  SignalConversion generated from: '<S969>/ SFunction '
   *  StateSpace: '<S983>/State-Space'
   *  StateSpace: '<S984>/State-Space'
   *  StateSpace: '<S985>/State-Space'
   */
  _mm_storeu_pd(&ds[0], _mm_sub_pd(_mm_set_pd
    (R44circlenoise_X.Integrator_CSTATE_a[1],
     R44circlenoise_X.Integrator_CSTATE_n[1]), _mm_set_pd
    (R44circlenoise_X.StateSpace_CSTATE_m[1U],
     R44circlenoise_X.StateSpace_CSTATE[1U])));
  ds[2] = 0.0 - R44circlenoise_X.StateSpace_CSTATE_n[1U];

  /* SignalConversion generated from: '<S969>/ SFunction ' incorporates:
   *  MATLAB Function: '<S773>/MATLAB Function3'
   *  TransferFcn: '<S977>/Transfer Fcn1'
   *  TransferFcn: '<S979>/Transfer Fcn1'
   *  TransferFcn: '<S981>/Transfer Fcn1'
   */
  rtb_s_d[0] = 1000.0 * R44circlenoise_X.TransferFcn1_CSTATE_k;
  rtb_s_d[1] = 1000.0 * R44circlenoise_X.TransferFcn1_CSTATE_pg;
  rtb_s_d[2] = 1000.0 * R44circlenoise_X.TransferFcn1_CSTATE_kg;

  /* MATLAB Function: '<S773>/MATLAB Function3' incorporates:
   *  Constant: '<S773>/Constant1'
   *  Constant: '<S773>/Constant4'
   *  Constant: '<S773>/Constant5'
   *  Constant: '<S773>/Constant6'
   */
  rtb_Filter_a = R44circlenoise_B.e_j[1];
  rtb_Filter = R44circlenoise_B.e_j[0];
  rtb_w1_f = R44circlenoise_B.e_j[2];
  for (i = 0; i <= 0; i += 2) {
    tmp_1 = _mm_loadu_pd(&ds[i]);
    _mm_storeu_pd(&ds_0[i], _mm_add_pd(_mm_add_pd(_mm_add_pd(_mm_mul_pd
      (_mm_loadu_pd(&R44circlenoise_ConstP.pooled15[i + 3]), _mm_set1_pd
       (rtb_Filter_a)), _mm_mul_pd(_mm_loadu_pd
      (&R44circlenoise_ConstP.pooled15[i]), _mm_set1_pd(rtb_Filter))),
      _mm_mul_pd(_mm_loadu_pd(&R44circlenoise_ConstP.pooled15[i + 6]),
                 _mm_set1_pd(rtb_w1_f))), tmp_1));
    _mm_storeu_pd(&tmp[i], _mm_set1_pd(0.0));
  }

  for (i = 2; i < 3; i++) {
    ds_0[i] = ((R44circlenoise_ConstP.pooled15[i + 3] * rtb_Filter_a +
                R44circlenoise_ConstP.pooled15[i] * rtb_Filter) +
               R44circlenoise_ConstP.pooled15[i + 6] * rtb_w1_f) + ds[i];
  }

  rtb_Filter_a = 0.0;
  rtb_Filter = 0.0;
  rtb_Sum_j = 0.0;
  for (i = 0; i < 3; i++) {
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&c_Theta_2[3 * i]),
      _mm_set1_pd(rtb_s_d[i])), _mm_set_pd(rtb_Filter, rtb_Filter_a)));
    rtb_Filter_a = tmp_0[0];
    rtb_Filter = tmp_0[1];
    rtb_Sum_j += c_Theta_2[3 * i + 2] * rtb_s_d[i];
  }

  rtb_w1_f = ds_0[0] + rtb_Filter_a;
  if (fabs(rtb_w1_f) < 0.01) {
    if (rtIsNaN(rtb_w1_f)) {
      rtb_Filter_a = (rtNaN);
    } else if (rtb_w1_f < 0.0) {
      rtb_Filter_a = -1.0;
    } else {
      rtb_Filter_a = (rtb_w1_f > 0.0);
    }

    rtb_ds_d_idx_0 = rtb_Filter_a * 0.01;
  } else {
    rtb_w2_p = tanh(rtb_w1_f);
    rtb_w3 = atan(rtb_w1_f) - rtb_w2_p;
    if (rtIsNaN(rtb_w3)) {
      rtb_Filter_a = (rtNaN);
    } else if (rtb_w3 < 0.0) {
      rtb_Filter_a = -1.0;
    } else {
      rtb_Filter_a = (rtb_w3 > 0.0);
    }

    rtb_ds_d_idx_0 = rt_powd_snf(fabs(rtb_w3), 0.99) * -9.0 * rtb_Filter_a /
      (1.0 / (rtb_w1_f * rtb_w1_f + 1.0) - (1.0 - rtb_w2_p * rtb_w2_p));
  }

  rtb_w1_f = ds_0[1] + rtb_Filter;
  if (fabs(rtb_w1_f) < 0.01) {
    if (rtIsNaN(rtb_w1_f)) {
      rtb_Filter_a = (rtNaN);
    } else if (rtb_w1_f < 0.0) {
      rtb_Filter_a = -1.0;
    } else {
      rtb_Filter_a = (rtb_w1_f > 0.0);
    }

    rtb_ds_d_idx_1 = rtb_Filter_a * 0.01;
  } else {
    rtb_w2_p = tanh(rtb_w1_f);
    rtb_w3 = atan(rtb_w1_f) - rtb_w2_p;
    if (rtIsNaN(rtb_w3)) {
      rtb_Filter_a = (rtNaN);
    } else if (rtb_w3 < 0.0) {
      rtb_Filter_a = -1.0;
    } else {
      rtb_Filter_a = (rtb_w3 > 0.0);
    }

    rtb_ds_d_idx_1 = rt_powd_snf(fabs(rtb_w3), 0.99) * -9.0 * rtb_Filter_a /
      (1.0 / (rtb_w1_f * rtb_w1_f + 1.0) - (1.0 - rtb_w2_p * rtb_w2_p));
  }

  rtb_w1_f = ds_0[2] + rtb_Sum_j;
  if (fabs(rtb_w1_f) < 0.01) {
    if (rtIsNaN(rtb_w1_f)) {
      rtb_Filter_a = (rtNaN);
    } else if (rtb_w1_f < 0.0) {
      rtb_Filter_a = -1.0;
    } else {
      rtb_Filter_a = (rtb_w1_f > 0.0);
    }

    rtb_ds_d_idx_2 = rtb_Filter_a * 0.01;
  } else {
    rtb_w2_p = tanh(rtb_w1_f);
    rtb_w3 = atan(rtb_w1_f) - rtb_w2_p;
    if (rtIsNaN(rtb_w3)) {
      rtb_Filter_a = (rtNaN);
    } else if (rtb_w3 < 0.0) {
      rtb_Filter_a = -1.0;
    } else {
      rtb_Filter_a = (rtb_w3 > 0.0);
    }

    rtb_ds_d_idx_2 = rt_powd_snf(fabs(rtb_w3), 0.99) * -9.0 * rtb_Filter_a /
      (1.0 / (rtb_w1_f * rtb_w1_f + 1.0) - (1.0 - rtb_w2_p * rtb_w2_p));
  }

  /* SignalConversion generated from: '<S969>/ SFunction ' incorporates:
   *  MATLAB Function: '<S773>/MATLAB Function3'
   *  StateSpace: '<S983>/State-Space'
   *  StateSpace: '<S984>/State-Space'
   *  StateSpace: '<S985>/State-Space'
   */
  tmp[0] = R44circlenoise_X.StateSpace_CSTATE[2U];
  tmp[1] = R44circlenoise_X.StateSpace_CSTATE_m[2U];
  tmp[2] = R44circlenoise_X.StateSpace_CSTATE_n[2U];

  /* SignalConversion generated from: '<S969>/ SFunction ' incorporates:
   *  MATLAB Function: '<S773>/MATLAB Function3'
   *  TransferFcn: '<S978>/Transfer Fcn1'
   *  TransferFcn: '<S980>/Transfer Fcn1'
   *  TransferFcn: '<S982>/Transfer Fcn1'
   */
  rtb_s_d[0] = 1000.0 * R44circlenoise_X.TransferFcn1_CSTATE_d;
  rtb_s_d[1] = 1000.0 * R44circlenoise_X.TransferFcn1_CSTATE_ft;
  rtb_s_d[2] = 1000.0 * R44circlenoise_X.TransferFcn1_CSTATE_ks;

  /* MATLAB Function: '<S773>/MATLAB Function3' incorporates:
   *  Constant: '<S773>/Constant4'
   *  Constant: '<S773>/Constant5'
   *  Integrator: '<S764>/Integrator'
   *  Integrator: '<S766>/Integrator'
   *  SignalConversion generated from: '<S969>/ SFunction '
   *  StateSpace: '<S983>/State-Space'
   *  StateSpace: '<S984>/State-Space'
   *  StateSpace: '<S985>/State-Space'
   */
  rtb_Sum_n = 0.0;
  rtb_Sum_jj = 0.0;
  rtb_Sum_nb = 0.0;
  for (i = 0; i < 3; i++) {
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_loadu_pd
      (&R44circlenoise_ConstP.pooled15[3 * i]), _mm_set1_pd(ds[i])), _mm_set_pd
      (rtb_Sum_jj, rtb_Sum_n)));
    rtb_Sum_n = tmp_0[0];
    rtb_Sum_jj = tmp_0[1];
    rtb_Sum_nb += R44circlenoise_ConstP.pooled15[3 * i + 2] * ds[i];
  }

  rtb_w1_f = 0.0;
  rtb_w2_p = 0.0;
  rtb_w3 = 0.0;
  rtb_Filter_a = 0.0;
  rtb_Filter = 0.0;
  rtb_Sum_j = 0.0;
  for (i = 0; i < 3; i++) {
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&c_Theta_2[3 * i]),
      _mm_set1_pd(rtb_s_d[i])), _mm_set_pd(rtb_Filter, rtb_Filter_a)));
    rtb_Filter_a = tmp_0[0];
    rtb_Filter = tmp_0[1];
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd(b_a_1[3 * i],
      c_Theta_2[3 * i + 2]), _mm_set_pd(tmp[i], rtb_s_d[i])), _mm_set_pd
      (rtb_w1_f, rtb_Sum_j)));
    rtb_Sum_j = tmp_0[0];
    rtb_w1_f = tmp_0[1];
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&b_a_0[3 * i + 1]),
      _mm_set1_pd(tmp[i])), _mm_set_pd(rtb_w3, rtb_w2_p)));
    rtb_w2_p = tmp_0[0];
    rtb_w3 = tmp_0[1];
  }

  tmp[2] = rtb_Sum_j;
  tmp[1] = rtb_Filter;
  tmp[0] = rtb_Filter_a;
  tmp_1 = _mm_sub_pd(_mm_add_pd(_mm_add_pd(_mm_set_pd(rtb_Sum_jj, rtb_Sum_n),
    _mm_loadu_pd(&tmp[0])), _mm_set_pd(R44circlenoise_X.Integrator_CSTATE_a[2],
    R44circlenoise_X.Integrator_CSTATE_n[2])), _mm_set_pd(rtb_ds_d_idx_1,
    rtb_ds_d_idx_0));
  _mm_storeu_pd(&ds[0], tmp_1);
  ds[2] = (rtb_Sum_nb + rtb_Sum_j) - rtb_ds_d_idx_2;
  rtb_Filter_a = 0.0;
  rtb_Sum_j = 0.0;
  rtb_ds_d_idx_0 = 0.0;
  rtb_Filter = 0.0;
  rtb_Sum_n = 0.0;
  rtb_Sum_jj = 0.0;
  for (i = 0; i < 3; i++) {
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&c_a_0[3 * i]),
      _mm_set1_pd(ds[i])), _mm_set_pd(rtb_Sum_j, rtb_Filter_a)));
    rtb_Filter_a = tmp_0[0];
    rtb_Sum_j = tmp_0[1];
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd(d_a_1[3 * i],
      c_a_1[3 * i + 2]), _mm_set_pd(rtb_TmpSignalConversionAtSFu_jf[i], ds[i])),
      _mm_set_pd(rtb_Filter, rtb_ds_d_idx_0)));
    rtb_ds_d_idx_0 = tmp_0[0];
    rtb_Filter = tmp_0[1];
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&d_a_0[3 * i + 1]),
      _mm_set1_pd(rtb_TmpSignalConversionAtSFu_jf[i])), _mm_set_pd(rtb_Sum_jj,
      rtb_Sum_n)));
    rtb_Sum_n = tmp_0[0];
    rtb_Sum_jj = tmp_0[1];
  }

  rtb_s_d[0] = rtb_w1_f + rtb_Filter_a;
  rtb_s_d[1] = rtb_w2_p + rtb_Sum_j;
  rtb_s_d[2] = rtb_w3 + rtb_ds_d_idx_0;
  _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_set_pd(-(0.005445 *
    R44circlenoise_X.StateSpace_CSTATE[1U] *
    R44circlenoise_X.StateSpace_CSTATE_n[1U] / 0.005445), -(-0.005445 *
    R44circlenoise_X.StateSpace_CSTATE_m[1U] *
    R44circlenoise_X.StateSpace_CSTATE_n[1U] / 0.005445)), _mm_set_pd(rtb_Sum_n,
    rtb_Filter)));
  rtb_Filter = tmp_0[0];
  rtb_Sum_n = tmp_0[1];
  rtb_Sum_jj += -(0.0 * R44circlenoise_X.StateSpace_CSTATE[1U] *
                  R44circlenoise_X.StateSpace_CSTATE_m[1U] / 0.01089);
  for (i = 0; i <= 0; i += 2) {
    tmp_1 = _mm_loadu_pd(&rtb_s_d[i]);
    _mm_storeu_pd(&ds[i], _mm_add_pd(_mm_add_pd(_mm_add_pd(_mm_mul_pd
      (_mm_loadu_pd(&c_a_0[i + 3]), _mm_set1_pd(rtb_Sum_n)), _mm_mul_pd
      (_mm_loadu_pd(&c_a_0[i]), _mm_set1_pd(rtb_Filter))), _mm_mul_pd
      (_mm_loadu_pd(&c_a_0[i + 6]), _mm_set1_pd(rtb_Sum_jj))), tmp_1));
  }

  for (i = 2; i < 3; i++) {
    ds[i] = ((c_a_1[i + 3] * rtb_Sum_n + c_a_1[i] * rtb_Filter) + c_a_1[i + 6] *
             rtb_Sum_jj) + rtb_s_d[i];
  }

  /* MATLAB Function: '<S18>/MATLAB Function' incorporates:
   *  Constant: '<S13>/Constant1'
   *  Constant: '<S18>/Constant'
   *  Integrator: '<S1376>/Integrator Limited'
   *  Integrator: '<S1376>/Integrator Limited1'
   *  Integrator: '<S1376>/Integrator Limited2'
   */
  R44circlenoise_MATLABFunction_p(rtb_w1, ds, R44circlenoise_B.Integrator6_n,
    R44circlenoise_B.Integrator8_p, R44circlenoise_B.Integrator10_i,
    R44circlenoise_X.IntegratorLimited2_CSTATE_b,
    R44circlenoise_X.IntegratorLimited1_CSTATE_j,
    R44circlenoise_X.IntegratorLimited_CSTATE_o, R44circlenoise_B.Integrator6_m,
    R44circlenoise_B.Integrator8_m, R44circlenoise_B.Integrator10_ib, 0.0,
    plantScale44, R44circlenoise_B.ddW_f, R44circlenoise_B.ddTheta_e);

  /* Outport: '<Root>/LogU' */
  R44circlenoise_Y.LogU[0] = rtb_w1;
  R44circlenoise_Y.LogU[1] = ds[0];
  R44circlenoise_Y.LogU[2] = ds[1];
  R44circlenoise_Y.LogU[3] = ds[2];

  /* MATLAB Function: '<S764>/MATLAB Function' incorporates:
   *  Constant: '<S764>/Constant'
   *  Constant: '<S764>/Constant1'
   *  Constant: '<S764>/Constant2'
   *  Constant: '<S764>/Constant3'
   *  Constant: '<S764>/Constant4'
   *  Constant: '<S764>/Constant5'
   *  Constant: '<S764>/Constant6'
   *  Constant: '<S764>/Constant7'
   *  Constant: '<S764>/Constant8'
   *  Constant: '<S764>/Constant9'
   *  Integrator: '<S764>/Integrator'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_a, rtb_theta_d_j,
    R44circlenoise_B.dx_l);

  /* MATLAB Function: '<S766>/MATLAB Function' incorporates:
   *  Constant: '<S766>/Constant'
   *  Constant: '<S766>/Constant1'
   *  Constant: '<S766>/Constant2'
   *  Constant: '<S766>/Constant3'
   *  Constant: '<S766>/Constant4'
   *  Constant: '<S766>/Constant5'
   *  Constant: '<S766>/Constant6'
   *  Constant: '<S766>/Constant7'
   *  Constant: '<S766>/Constant8'
   *  Constant: '<S766>/Constant9'
   *  Integrator: '<S766>/Integrator'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_n, rtb_phi_d_k,
    R44circlenoise_B.dx_g);

  /* Integrator: '<S1382>/Integrator Limited' */
  /* Limited  Integrator  */
  if (R44circlenoise_X.IntegratorLimited_CSTATE_h >= 1.5607963267948965) {
    R44circlenoise_X.IntegratorLimited_CSTATE_h = 1.5607963267948965;
  } else if (R44circlenoise_X.IntegratorLimited_CSTATE_h <= -1.5607963267948965)
  {
    R44circlenoise_X.IntegratorLimited_CSTATE_h = -1.5607963267948965;
  }

  /* MATLAB Function: '<S205>/Extended state feedback robust controller' incorporates:
   *  Integrator: '<S203>/Integrator'
   */
  Extendedstatefeedbackrobustcont(0.0, R44circlenoise_X.Integrator_CSTATE_a0,
    0.0, &rtb_Filter, 1.0, 1.0);

  /* MATLAB Function: '<S216>/Extended state feedback robust controller' incorporates:
   *  Integrator: '<S214>/Integrator'
   */
  Extendedstatefeedbackrobustcont(0.0, R44circlenoise_X.Integrator_CSTATE_j, 0.0,
    &rtb_Filter_a, 1.0, 1.0);

  /* MATLAB Function: '<S227>/Extended state feedback robust controller' incorporates:
   *  Integrator: '<S225>/Integrator'
   */
  Extendedstatefeedbackrobustcont(0.0, R44circlenoise_X.Integrator_CSTATE_kd,
    0.0, &rtb_theta_d_j, 1.0, 1.0);

  /* MATLAB Function: '<S26>/MATLAB Function1' incorporates:
   *  Integrator: '<S1382>/Integrator Limited'
   */
  R44circlenoise_MATLABFunction1(rtb_Filter, rtb_Filter_a, rtb_theta_d_j,
    R44circlenoise_X.IntegratorLimited_CSTATE_h, &rtb_w1_f, &rtb_w2_p, &rtb_w3);

  /* Integrator: '<S1382>/Integrator Limited2' */
  /* Limited  Integrator  */
  if (R44circlenoise_X.IntegratorLimited2_CSTATE_m >= 1.5607963267948965) {
    R44circlenoise_X.IntegratorLimited2_CSTATE_m = 1.5607963267948965;
  } else if (R44circlenoise_X.IntegratorLimited2_CSTATE_m <= -1.5607963267948965)
  {
    R44circlenoise_X.IntegratorLimited2_CSTATE_m = -1.5607963267948965;
  }

  /* Sum: '<S37>/Sum' incorporates:
   *  Integrator: '<S1382>/Integrator Limited2'
   *  Integrator: '<S32>/Integrator'
   */
  R44circlenoise_B.Sum = R44circlenoise_X.Integrator_CSTATE_eh[0] -
    R44circlenoise_X.IntegratorLimited2_CSTATE_m;

  /* Gain: '<S78>/Filter Coefficient' incorporates:
   *  Gain: '<S68>/Derivative Gain'
   *  Integrator: '<S70>/Filter'
   *  Sum: '<S70>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_i = (0.6 * R44circlenoise_B.Sum -
    R44circlenoise_X.Filter_CSTATE_e) * 100.0;

  /* Sum: '<S84>/Sum' incorporates:
   *  Gain: '<S80>/Proportional Gain'
   *  Integrator: '<S75>/Integrator'
   */
  rtb_Sum_n = (3.0 * R44circlenoise_B.Sum + R44circlenoise_X.Integrator_CSTATE_d)
    + R44circlenoise_B.FilterCoefficient_i;

  /* Integrator: '<S1382>/Integrator Limited1' */
  /* Limited  Integrator  */
  if (R44circlenoise_X.IntegratorLimited1_CSTATE_m >= 1.5607963267948965) {
    R44circlenoise_X.IntegratorLimited1_CSTATE_m = 1.5607963267948965;
  } else if (R44circlenoise_X.IntegratorLimited1_CSTATE_m <= -1.5607963267948965)
  {
    R44circlenoise_X.IntegratorLimited1_CSTATE_m = -1.5607963267948965;
  }

  /* Sum: '<S37>/Sum1' incorporates:
   *  Integrator: '<S1382>/Integrator Limited1'
   *  Integrator: '<S30>/Integrator'
   */
  R44circlenoise_B.Sum1 = R44circlenoise_X.Integrator_CSTATE_gf[0] -
    R44circlenoise_X.IntegratorLimited1_CSTATE_m;

  /* Gain: '<S130>/Filter Coefficient' incorporates:
   *  Gain: '<S120>/Derivative Gain'
   *  Integrator: '<S122>/Filter'
   *  Sum: '<S122>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_f = (0.6 * R44circlenoise_B.Sum1 -
    R44circlenoise_X.Filter_CSTATE_g) * 100.0;

  /* Sum: '<S136>/Sum' incorporates:
   *  Gain: '<S132>/Proportional Gain'
   *  Integrator: '<S127>/Integrator'
   */
  rtb_Sum_jj = (3.0 * R44circlenoise_B.Sum1 +
                R44circlenoise_X.Integrator_CSTATE_h) +
    R44circlenoise_B.FilterCoefficient_f;

  /* Sum: '<S37>/Sum2' incorporates:
   *  Integrator: '<S1382>/Integrator Limited'
   */
  R44circlenoise_B.Sum2 = 0.0 - R44circlenoise_X.IntegratorLimited_CSTATE_h;

  /* Gain: '<S182>/Filter Coefficient' incorporates:
   *  Gain: '<S172>/Derivative Gain'
   *  Integrator: '<S174>/Filter'
   *  Sum: '<S174>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_bu = (0.6 * R44circlenoise_B.Sum2 -
    R44circlenoise_X.Filter_CSTATE_n) * 100.0;

  /* Sum: '<S188>/Sum' incorporates:
   *  Gain: '<S184>/Proportional Gain'
   *  Integrator: '<S179>/Integrator'
   */
  rtb_Sum_j = (3.0 * R44circlenoise_B.Sum2 +
               R44circlenoise_X.Integrator_CSTATE_eo) +
    R44circlenoise_B.FilterCoefficient_bu;

  /* Integrator: '<S1383>/Integrator6' */
  R44circlenoise_B.Integrator6_mb = R44circlenoise_X.Integrator6_CSTATE_p;

  /* Integrator: '<S1383>/Integrator8' */
  R44circlenoise_B.Integrator8_mt = R44circlenoise_X.Integrator8_CSTATE_c;

  /* Integrator: '<S1383>/Integrator10' */
  R44circlenoise_B.Integrator10_m = R44circlenoise_X.Integrator10_CSTATE_h;

  /* Integrator: '<S1382>/Integrator6' */
  R44circlenoise_B.Integrator6_mg = R44circlenoise_X.Integrator6_CSTATE_g;

  /* Integrator: '<S1382>/Integrator8' */
  R44circlenoise_B.Integrator8_pn = R44circlenoise_X.Integrator8_CSTATE_cb;

  /* Integrator: '<S1382>/Integrator10' */
  R44circlenoise_B.Integrator10_l = R44circlenoise_X.Integrator10_CSTATE_eg;

  /* MATLAB Function: '<S20>/MATLAB Function' incorporates:
   *  Constant: '<S13>/Constant1'
   *  Constant: '<S20>/Constant'
   *  Integrator: '<S1382>/Integrator Limited'
   *  Integrator: '<S1382>/Integrator Limited1'
   *  Integrator: '<S1382>/Integrator Limited2'
   */
  R44circlenois_MATLABFunction_in(rtb_w1_f, rtb_Sum_n, rtb_Sum_jj, rtb_Sum_j,
    R44circlenoise_B.Integrator6_mb, R44circlenoise_B.Integrator8_mt,
    R44circlenoise_B.Integrator10_m,
    R44circlenoise_X.IntegratorLimited2_CSTATE_m,
    R44circlenoise_X.IntegratorLimited1_CSTATE_m,
    R44circlenoise_X.IntegratorLimited_CSTATE_h, R44circlenoise_B.Integrator6_mg,
    R44circlenoise_B.Integrator8_pn, R44circlenoise_B.Integrator10_l, 0.0,
    plantScale44, R44circlenoise_B.ddW_o, R44circlenoise_B.ddTheta_b);

  /* MATLAB Function: '<S30>/MATLAB Function' incorporates:
   *  Constant: '<S30>/Constant'
   *  Constant: '<S30>/Constant1'
   *  Constant: '<S30>/Constant2'
   *  Constant: '<S30>/Constant3'
   *  Constant: '<S30>/Constant4'
   *  Constant: '<S30>/Constant5'
   *  Constant: '<S30>/Constant6'
   *  Constant: '<S30>/Constant7'
   *  Constant: '<S30>/Constant8'
   *  Constant: '<S30>/Constant9'
   *  Integrator: '<S30>/Integrator'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_gf, rtb_w3, R44circlenoise_B.dx_gn);

  /* MATLAB Function: '<S32>/MATLAB Function' incorporates:
   *  Constant: '<S32>/Constant'
   *  Constant: '<S32>/Constant1'
   *  Constant: '<S32>/Constant2'
   *  Constant: '<S32>/Constant3'
   *  Constant: '<S32>/Constant4'
   *  Constant: '<S32>/Constant5'
   *  Constant: '<S32>/Constant6'
   *  Constant: '<S32>/Constant7'
   *  Constant: '<S32>/Constant8'
   *  Constant: '<S32>/Constant9'
   *  Integrator: '<S32>/Integrator'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_eh, rtb_w2_p,
    R44circlenoise_B.dx_et);

  /* Sum: '<Root>/Sum5' incorporates:
   *  Integrator: '<S1383>/Integrator11'
   *  Integrator: '<S1383>/Integrator7'
   *  Integrator: '<S1383>/Integrator9'
   *  Sum: '<Root>/Sum3'
   */
  R44circlenoise_Y.LogOmega_PID[0] = R44circlenoise_X.Integrator7_CSTATE_k +
    R44circlenoise_B.Output;
  R44circlenoise_Y.LogOmega_PID[1] = R44circlenoise_X.Integrator9_CSTATE_a2 +
    R44circlenoise_B.Output;
  R44circlenoise_Y.LogOmega_PID[2] = R44circlenoise_X.Integrator11_CSTATE_e +
    R44circlenoise_B.Output;

  /* MATLAB Function: '<S225>/Linear extended state observer' incorporates:
   *  Integrator: '<S225>/Integrator'
   *  Sum: '<S197>/Sum2'
   */
  R44_Linearextendedstateobserver(R44circlenoise_X.Integrator_CSTATE_kd,
    rtb_x_hope_h[2] - R44circlenoise_Y.LogOmega_PID[2], rtb_theta_d_j, 0.0, 0.0,
    R44circlenoise_B.estimatedExtendedStateDerivat_b, 1.0, 5.0);

  /* Outport: '<Root>/LogOmega_ADRC' */
  R44circlenoise_Y.LogOmega_ADRC[0] = R44circlenoise_Y.LogOmega_PID[0];
  R44circlenoise_Y.LogOmega_ADRC[1] = R44circlenoise_Y.LogOmega_PID[1];
  R44circlenoise_Y.LogOmega_ADRC[2] = R44circlenoise_Y.LogOmega_PID[2];

  /* MATLAB Function: '<S214>/Linear extended state observer' incorporates:
   *  Integrator: '<S214>/Integrator'
   *  MATLAB Function: '<S14>/Circle'
   *  Sum: '<S197>/Sum1'
   */
  R44_Linearextendedstateobserver(R44circlenoise_X.Integrator_CSTATE_j, rtb_y_p
    - R44circlenoise_Y.LogOmega_PID[1], rtb_Filter_a, 0.0, 0.0,
    R44circlenoise_B.estimatedExtendedStateDerivat_f, 1.0, 5.0);

  /* MATLAB Function: '<S203>/Linear extended state observer' incorporates:
   *  Integrator: '<S203>/Integrator'
   *  MATLAB Function: '<S14>/Circle'
   *  Sum: '<S197>/Sum'
   */
  R44_Linearextendedstateobserver(R44circlenoise_X.Integrator_CSTATE_a0,
    rtb_x_hope_b_tmp_tmp - R44circlenoise_Y.LogOmega_PID[0], rtb_Filter, 0.0,
    0.0, R44circlenoise_B.estimatedExtendedStateDerivat_h, 1.0, 5.0);

  /* Integrator: '<S1379>/Integrator Limited' */
  /* Limited  Integrator  */
  if (R44circlenoise_X.IntegratorLimited_CSTATE_a >= 1.5607963267948965) {
    R44circlenoise_X.IntegratorLimited_CSTATE_a = 1.5607963267948965;
  } else if (R44circlenoise_X.IntegratorLimited_CSTATE_a <= -1.5607963267948965)
  {
    R44circlenoise_X.IntegratorLimited_CSTATE_a = -1.5607963267948965;
  }

  /* Sum: '<Root>/Sum3' incorporates:
   *  Integrator: '<S1380>/Integrator11'
   *  Integrator: '<S1380>/Integrator7'
   *  Integrator: '<S1380>/Integrator9'
   */
  R44circlenoise_Y.LogOmega_PID[0] = R44circlenoise_X.Integrator7_CSTATE_d +
    R44circlenoise_B.Output;
  R44circlenoise_Y.LogOmega_PID[1] = R44circlenoise_X.Integrator9_CSTATE_f +
    R44circlenoise_B.Output;
  R44circlenoise_Y.LogOmega_PID[2] = R44circlenoise_X.Integrator11_CSTATE_f +
    R44circlenoise_B.Output;

  /* Sum: '<S571>/Sum' incorporates:
   *  MATLAB Function: '<S14>/Circle'
   */
  rtb_phi_d_k = rtb_x_hope_b_tmp_tmp - R44circlenoise_Y.LogOmega_PID[0];

  /* Gain: '<S612>/Filter Coefficient' incorporates:
   *  Gain: '<S602>/Derivative Gain'
   *  Integrator: '<S604>/Filter'
   *  Sum: '<S604>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_e = (0.3 * rtb_phi_d_k -
    R44circlenoise_X.Filter_CSTATE_b) * 100.0;

  /* Sum: '<S571>/Sum1' incorporates:
   *  MATLAB Function: '<S14>/Circle'
   */
  rtb_ds_d_idx_0 = rtb_y_p - R44circlenoise_Y.LogOmega_PID[1];

  /* Gain: '<S664>/Filter Coefficient' incorporates:
   *  Gain: '<S654>/Derivative Gain'
   *  Integrator: '<S656>/Filter'
   *  Sum: '<S656>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_n = (0.3 * rtb_ds_d_idx_0 -
    R44circlenoise_X.Filter_CSTATE_i) * 100.0;

  /* Integrator: '<S1128>/Filter' incorporates:
   *  Sum: '<S571>/Sum2'
   */
  rtb_Filter = rtb_x_hope_h[2] - R44circlenoise_Y.LogOmega_PID[2];

  /* Gain: '<S716>/Filter Coefficient' incorporates:
   *  Gain: '<S706>/Derivative Gain'
   *  Integrator: '<S708>/Filter'
   *  Sum: '<S708>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_iu = (0.3 * rtb_Filter -
    R44circlenoise_X.Filter_CSTATE_pu) * 100.0;

  /* MATLAB Function: '<S399>/MATLAB Function1' incorporates:
   *  Gain: '<S614>/Proportional Gain'
   *  Gain: '<S666>/Proportional Gain'
   *  Gain: '<S718>/Proportional Gain'
   *  Integrator: '<S1379>/Integrator Limited'
   *  Integrator: '<S609>/Integrator'
   *  Integrator: '<S661>/Integrator'
   *  Integrator: '<S713>/Integrator'
   *  Sum: '<S618>/Sum'
   *  Sum: '<S670>/Sum'
   *  Sum: '<S722>/Sum'
   */
  R44circlenoise_MATLABFunction1((3.0 * rtb_phi_d_k +
    R44circlenoise_X.Integrator_CSTATE_i) + R44circlenoise_B.FilterCoefficient_e,
    (3.0 * rtb_ds_d_idx_0 + R44circlenoise_X.Integrator_CSTATE_mb) +
    R44circlenoise_B.FilterCoefficient_n, (3.0 * rtb_Filter +
    R44circlenoise_X.Integrator_CSTATE_ii) +
    R44circlenoise_B.FilterCoefficient_iu,
    R44circlenoise_X.IntegratorLimited_CSTATE_a, &rtb_theta_d_j, &rtb_w3,
    &rtb_w2_p);

  /* Integrator: '<S1379>/Integrator Limited2' */
  /* Limited  Integrator  */
  if (R44circlenoise_X.IntegratorLimited2_CSTATE_j >= 1.5607963267948965) {
    R44circlenoise_X.IntegratorLimited2_CSTATE_j = 1.5607963267948965;
  } else if (R44circlenoise_X.IntegratorLimited2_CSTATE_j <= -1.5607963267948965)
  {
    R44circlenoise_X.IntegratorLimited2_CSTATE_j = -1.5607963267948965;
  }

  /* Sum: '<S410>/Sum' incorporates:
   *  Integrator: '<S1379>/Integrator Limited2'
   *  Integrator: '<S405>/Integrator'
   */
  R44circlenoise_B.Sum_l = R44circlenoise_X.Integrator_CSTATE_kt[0] -
    R44circlenoise_X.IntegratorLimited2_CSTATE_j;

  /* Gain: '<S451>/Filter Coefficient' incorporates:
   *  Gain: '<S441>/Derivative Gain'
   *  Integrator: '<S443>/Filter'
   *  Sum: '<S443>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_im = (0.6 * R44circlenoise_B.Sum_l -
    R44circlenoise_X.Filter_CSTATE_nm) * 100.0;

  /* Sum: '<S457>/Sum' incorporates:
   *  Gain: '<S453>/Proportional Gain'
   *  Integrator: '<S448>/Integrator'
   */
  rtb_ds_d_idx_1 = (3.0 * R44circlenoise_B.Sum_l +
                    R44circlenoise_X.Integrator_CSTATE_kw) +
    R44circlenoise_B.FilterCoefficient_im;

  /* Integrator: '<S1379>/Integrator Limited1' */
  /* Limited  Integrator  */
  if (R44circlenoise_X.IntegratorLimited1_CSTATE_i >= 1.5607963267948965) {
    R44circlenoise_X.IntegratorLimited1_CSTATE_i = 1.5607963267948965;
  } else if (R44circlenoise_X.IntegratorLimited1_CSTATE_i <= -1.5607963267948965)
  {
    R44circlenoise_X.IntegratorLimited1_CSTATE_i = -1.5607963267948965;
  }

  /* Sum: '<S410>/Sum1' incorporates:
   *  Integrator: '<S1379>/Integrator Limited1'
   *  Integrator: '<S403>/Integrator'
   */
  R44circlenoise_B.Sum1_a = R44circlenoise_X.Integrator_CSTATE_gu[0] -
    R44circlenoise_X.IntegratorLimited1_CSTATE_i;

  /* Gain: '<S503>/Filter Coefficient' incorporates:
   *  Gain: '<S493>/Derivative Gain'
   *  Integrator: '<S495>/Filter'
   *  Sum: '<S495>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_jb = (0.6 * R44circlenoise_B.Sum1_a -
    R44circlenoise_X.Filter_CSTATE_f) * 100.0;

  /* Sum: '<S509>/Sum' incorporates:
   *  Gain: '<S505>/Proportional Gain'
   *  Integrator: '<S500>/Integrator'
   */
  rtb_ds_d_idx_2 = (3.0 * R44circlenoise_B.Sum1_a +
                    R44circlenoise_X.Integrator_CSTATE_e5) +
    R44circlenoise_B.FilterCoefficient_jb;

  /* Sum: '<S410>/Sum2' incorporates:
   *  Integrator: '<S1379>/Integrator Limited'
   */
  R44circlenoise_B.Sum2_k = 0.0 - R44circlenoise_X.IntegratorLimited_CSTATE_a;

  /* Gain: '<S555>/Filter Coefficient' incorporates:
   *  Gain: '<S545>/Derivative Gain'
   *  Integrator: '<S547>/Filter'
   *  Sum: '<S547>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_g = (0.6 * R44circlenoise_B.Sum2_k -
    R44circlenoise_X.Filter_CSTATE_d) * 100.0;

  /* Sum: '<S561>/Sum' incorporates:
   *  Gain: '<S557>/Proportional Gain'
   *  Integrator: '<S552>/Integrator'
   */
  rtb_Sum_nb = (3.0 * R44circlenoise_B.Sum2_k +
                R44circlenoise_X.Integrator_CSTATE_il) +
    R44circlenoise_B.FilterCoefficient_g;

  /* Integrator: '<S1380>/Integrator6' */
  R44circlenoise_B.Integrator6_e = R44circlenoise_X.Integrator6_CSTATE_o;

  /* Integrator: '<S1380>/Integrator8' */
  R44circlenoise_B.Integrator8_e = R44circlenoise_X.Integrator8_CSTATE_a;

  /* Integrator: '<S1380>/Integrator10' */
  R44circlenoise_B.Integrator10_i5 = R44circlenoise_X.Integrator10_CSTATE_b;

  /* Integrator: '<S1379>/Integrator6' */
  R44circlenoise_B.Integrator6_j = R44circlenoise_X.Integrator6_CSTATE_i;

  /* Integrator: '<S1379>/Integrator8' */
  R44circlenoise_B.Integrator8_g = R44circlenoise_X.Integrator8_CSTATE_cm;

  /* Integrator: '<S1379>/Integrator10' */
  R44circlenoise_B.Integrator10_f = R44circlenoise_X.Integrator10_CSTATE_l;

  /* MATLAB Function: '<S19>/MATLAB Function' incorporates:
   *  Constant: '<S13>/Constant1'
   *  Constant: '<S19>/Constant'
   *  Integrator: '<S1379>/Integrator Limited'
   *  Integrator: '<S1379>/Integrator Limited1'
   *  Integrator: '<S1379>/Integrator Limited2'
   */
  R44circlenois_MATLABFunction_in(rtb_theta_d_j, rtb_ds_d_idx_1, rtb_ds_d_idx_2,
    rtb_Sum_nb, R44circlenoise_B.Integrator6_e, R44circlenoise_B.Integrator8_e,
    R44circlenoise_B.Integrator10_i5,
    R44circlenoise_X.IntegratorLimited2_CSTATE_j,
    R44circlenoise_X.IntegratorLimited1_CSTATE_i,
    R44circlenoise_X.IntegratorLimited_CSTATE_a, R44circlenoise_B.Integrator6_j,
    R44circlenoise_B.Integrator8_g, R44circlenoise_B.Integrator10_f, 0.0,
    plantScale44, R44circlenoise_B.ddW_a, R44circlenoise_B.ddTheta_l);

  /* MATLAB Function: '<S403>/MATLAB Function' incorporates:
   *  Constant: '<S403>/Constant'
   *  Constant: '<S403>/Constant1'
   *  Constant: '<S403>/Constant2'
   *  Constant: '<S403>/Constant3'
   *  Constant: '<S403>/Constant4'
   *  Constant: '<S403>/Constant5'
   *  Constant: '<S403>/Constant6'
   *  Constant: '<S403>/Constant7'
   *  Constant: '<S403>/Constant8'
   *  Constant: '<S403>/Constant9'
   *  Integrator: '<S403>/Integrator'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_gu, rtb_w2_p,
    R44circlenoise_B.dx_gw);

  /* MATLAB Function: '<S405>/MATLAB Function' incorporates:
   *  Constant: '<S405>/Constant'
   *  Constant: '<S405>/Constant1'
   *  Constant: '<S405>/Constant2'
   *  Constant: '<S405>/Constant3'
   *  Constant: '<S405>/Constant4'
   *  Constant: '<S405>/Constant5'
   *  Constant: '<S405>/Constant6'
   *  Constant: '<S405>/Constant7'
   *  Constant: '<S405>/Constant8'
   *  Constant: '<S405>/Constant9'
   *  Integrator: '<S405>/Integrator'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_kt, rtb_w3, R44circlenoise_B.dx_gr);

  /* MATLAB Function: '<S779>/Extended state feedback robust controller' incorporates:
   *  Integrator: '<S777>/Integrator'
   */
  Extendedstatefeedbackrobustcont(0.0, R44circlenoise_X.Integrator_CSTATE_b, 0.0,
    &rtb_Filter_a, 2.0, 1.0);

  /* MATLAB Function: '<S777>/Linear extended state observer' incorporates:
   *  Integrator: '<S1376>/Integrator Limited2'
   *  Integrator: '<S766>/Integrator'
   *  Integrator: '<S777>/Integrator'
   *  Sum: '<S771>/Sum'
   */
  R44_Linearextendedstateobserver(R44circlenoise_X.Integrator_CSTATE_b,
    R44circlenoise_X.Integrator_CSTATE_n[0] -
    R44circlenoise_X.IntegratorLimited2_CSTATE_b, rtb_Filter_a, 0.0, 0.0,
    R44circlenoise_B.estimatedExtendedStateDerivat_a, 1.0, 10.0);

  /* MATLAB Function: '<S790>/Extended state feedback robust controller' incorporates:
   *  Integrator: '<S788>/Integrator'
   */
  Extendedstatefeedbackrobustcont(0.0, R44circlenoise_X.Integrator_CSTATE_ak,
    0.0, &rtb_Filter_a, 2.0, 1.0);

  /* MATLAB Function: '<S788>/Linear extended state observer' incorporates:
   *  Integrator: '<S1376>/Integrator Limited1'
   *  Integrator: '<S764>/Integrator'
   *  Integrator: '<S788>/Integrator'
   *  Sum: '<S771>/Sum1'
   */
  R44_Linearextendedstateobserver(R44circlenoise_X.Integrator_CSTATE_ak,
    R44circlenoise_X.Integrator_CSTATE_a[0] -
    R44circlenoise_X.IntegratorLimited1_CSTATE_j, rtb_Filter_a, 0.0, 0.0,
    R44circlenoise_B.estimatedExtendedStateDerivat_n, 1.0, 10.0);

  /* MATLAB Function: '<S801>/Extended state feedback robust controller' incorporates:
   *  Integrator: '<S799>/Integrator'
   */
  Extendedstatefeedbackrobustcont(0.0, R44circlenoise_X.Integrator_CSTATE_ar,
    0.0, &rtb_Filter_a, 2.0, 1.0);

  /* MATLAB Function: '<S799>/Linear extended state observer' incorporates:
   *  Integrator: '<S1376>/Integrator Limited'
   *  Integrator: '<S799>/Integrator'
   *  Sum: '<S771>/Sum2'
   */
  R44_Linearextendedstateobserver(R44circlenoise_X.Integrator_CSTATE_ar, 0.0 -
    R44circlenoise_X.IntegratorLimited_CSTATE_o, rtb_Filter_a, 0.0, 0.0,
    R44circlenoise_B.estimatedExtendedStateDerivativ, 1.0, 10.0);

  /* MATLAB Function: '<S983>/MATLAB Function2' incorporates:
   *  Integrator: '<S1376>/Integrator Limited1'
   */
  R44circlenoise_MATLABFunction2(rtb_StateSpace_hu,
    R44circlenoise_X.IntegratorLimited1_CSTATE_j, &rtb_Filter_a);

  /* SignalConversion generated from: '<S983>/State-Space' */
  R44circlenoise_B.TmpSignalConversionAtStateSpace[0] = rtb_s_d[1];
  R44circlenoise_B.TmpSignalConversionAtStateSpace[1] = rtb_Filter_a;

  /* MATLAB Function: '<S984>/MATLAB Function2' incorporates:
   *  Integrator: '<S1376>/Integrator Limited'
   */
  R44circlenoise_MATLABFunction2(rtb_StateSpace_d,
    R44circlenoise_X.IntegratorLimited_CSTATE_o, &rtb_Filter_a);

  /* SignalConversion generated from: '<S984>/State-Space' */
  R44circlenoise_B.TmpSignalConversionAtStateSpa_h[0] = rtb_s_d[2];
  R44circlenoise_B.TmpSignalConversionAtStateSpa_h[1] = rtb_Filter_a;

  /* MATLAB Function: '<S985>/MATLAB Function2' incorporates:
   *  Integrator: '<S1376>/Integrator Limited2'
   */
  R44circlenoise_MATLABFunction2(rtb_StateSpace,
    R44circlenoise_X.IntegratorLimited2_CSTATE_b, &rtb_Filter_a);

  /* SignalConversion generated from: '<S985>/State-Space' */
  R44circlenoise_B.TmpSignalConversionAtStateSp_hl[0] = rtb_s_d[0];
  R44circlenoise_B.TmpSignalConversionAtStateSp_hl[1] = rtb_Filter_a;

  /* MATLAB Function: '<S1202>/MATLAB Function2' incorporates:
   *  Integrator: '<S1385>/Integrator Limited1'
   */
  R44circlenoise_MATLABFunction2(rtb_StateSpace_e,
    R44circlenoise_X.IntegratorLimited1_CSTATE, &rtb_Filter_a);

  /* SignalConversion generated from: '<S1202>/State-Space' */
  R44circlenoise_B.TmpSignalConversionAtStateS_hlc[0] = rtb_tau_m[1];
  R44circlenoise_B.TmpSignalConversionAtStateS_hlc[1] = rtb_Filter_a;

  /* MATLAB Function: '<S1203>/MATLAB Function2' incorporates:
   *  Integrator: '<S1385>/Integrator Limited'
   */
  R44circlenoise_MATLABFunction2(rtb_StateSpace_a,
    R44circlenoise_X.IntegratorLimited_CSTATE, &rtb_Filter_a);

  /* SignalConversion generated from: '<S1203>/State-Space' */
  R44circlenoise_B.TmpSignalConversionAtState_hlco[0] = rtb_tau_m[2];
  R44circlenoise_B.TmpSignalConversionAtState_hlco[1] = rtb_Filter_a;

  /* MATLAB Function: '<S1204>/MATLAB Function2' incorporates:
   *  Integrator: '<S1385>/Integrator Limited2'
   */
  R44circlenoise_MATLABFunction2(rtb_StateSpace_o,
    R44circlenoise_X.IntegratorLimited2_CSTATE, &rtb_Filter_a);

  /* SignalConversion generated from: '<S1204>/State-Space' */
  R44circlenoise_B.TmpSignalConversionAtStat_hlcoi[0] = rtb_tau_m[0];
  R44circlenoise_B.TmpSignalConversionAtStat_hlcoi[1] = rtb_Filter_a;

  /* MATLAB Function: '<S803>/Last element of estimated extended state' incorporates:
   *  Integrator: '<S799>/Integrator'
   */
  Lastelementofestimatedextendeds(R44circlenoise_X.Integrator_CSTATE_ar,
    &rtb_Filter_a);

  /* MATLAB Function: '<S792>/Last element of estimated extended state' incorporates:
   *  Integrator: '<S788>/Integrator'
   */
  Lastelementofestimatedextendeds(R44circlenoise_X.Integrator_CSTATE_ak,
    &rtb_Filter_a);

  /* MATLAB Function: '<S781>/Last element of estimated extended state' incorporates:
   *  Integrator: '<S777>/Integrator'
   */
  Lastelementofestimatedextendeds(R44circlenoise_X.Integrator_CSTATE_b,
    &rtb_Filter_a);

  /* Outport: '<Root>/LogU_PID' */
  R44circlenoise_Y.LogU_PID[0] = rtb_theta_d_j;
  R44circlenoise_Y.LogU_PID[1] = rtb_ds_d_idx_1;
  R44circlenoise_Y.LogU_PID[2] = rtb_ds_d_idx_2;
  R44circlenoise_Y.LogU_PID[3] = rtb_Sum_nb;

  /* MATLAB Function: '<S397>/RotorAllocation' */
  R44circlenoise_u_b(rtb_theta_d_j, rtb_ds_d_idx_1, rtb_ds_d_idx_2, rtb_Sum_nb,
                     &rtb_w2_p, &rtb_w3, &rtb_theta_d_j, &rtb_Filter_a);

  /* MATLAB Function: '<S397>/ControlEffectiveness' */
  R44circlenoise_u(rtb_w2_p, rtb_w3, rtb_theta_d_j, rtb_Filter_a,
                   &rtb_ds_d_idx_1, &rtb_ds_d_idx_2, &rtb_Sum_nb, &rtb_w4__o);

  /* Gain: '<S710>/Integral Gain' */
  R44circlenoise_B.IntegralGain = 0.5 * rtb_Filter;

  /* Gain: '<S658>/Integral Gain' */
  R44circlenoise_B.IntegralGain_l = 0.5 * rtb_ds_d_idx_0;

  /* Gain: '<S606>/Integral Gain' */
  R44circlenoise_B.IntegralGain_n = 0.5 * rtb_phi_d_k;

  /* Outport: '<Root>/LogU_ADRC' */
  R44circlenoise_Y.LogU_ADRC[0] = rtb_w1_f;
  R44circlenoise_Y.LogU_ADRC[1] = rtb_Sum_n;
  R44circlenoise_Y.LogU_ADRC[2] = rtb_Sum_jj;
  R44circlenoise_Y.LogU_ADRC[3] = rtb_Sum_j;

  /* MATLAB Function: '<S24>/RotorAllocation' */
  R44circlenoise_u_b(rtb_w1_f, rtb_Sum_n, rtb_Sum_jj, rtb_Sum_j, &rtb_w1_f,
                     &rtb_w2_p, &rtb_w3, &rtb_theta_d_j);

  /* MATLAB Function: '<S24>/ControlEffectiveness' */
  R44circlenoise_u(rtb_w1_f, rtb_w2_p, rtb_w3, rtb_theta_d_j, &rtb_Filter_a,
                   &rtb_Filter, &rtb_phi_d_k, &rtb_Sum_n);

  /* MATLAB Function: '<S229>/Last element of estimated extended state' incorporates:
   *  Integrator: '<S225>/Integrator'
   */
  Lastelementofestimatedextendeds(R44circlenoise_X.Integrator_CSTATE_kd,
    &rtb_Filter_a);

  /* MATLAB Function: '<S218>/Last element of estimated extended state' incorporates:
   *  Integrator: '<S214>/Integrator'
   */
  Lastelementofestimatedextendeds(R44circlenoise_X.Integrator_CSTATE_j,
    &rtb_Filter_a);

  /* MATLAB Function: '<S207>/Last element of estimated extended state' incorporates:
   *  Integrator: '<S203>/Integrator'
   */
  Lastelementofestimatedextendeds(R44circlenoise_X.Integrator_CSTATE_a0,
    &rtb_Filter_a);

  /* MATLAB Function: '<S758>/RotorAllocation' */
  R44circlenoise_u_a(rtb_w1, ds, &rtb_w1, &rtb_Filter_a, &rtb_Filter,
                     &rtb_phi_d_k);

  /* TransferFcn: '<S977>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn = 0.0;

  /* TransferFcn: '<S978>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_j = 0.0;

  /* TransferFcn: '<S979>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_a = 0.0;

  /* TransferFcn: '<S980>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_o = 0.0;

  /* TransferFcn: '<S981>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_d = 0.0;

  /* TransferFcn: '<S982>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_d1 = 0.0;
  for (i = 0; i < 13; i++) {
    /* TransferFcn: '<S978>/Transfer Fcn' incorporates:
     *  TransferFcn: '<S977>/Transfer Fcn'
     */
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd
      (R44circlenoise_ConstP.pooled40[i], R44circlenoise_ConstP.pooled37[i]),
      _mm_set_pd(R44circlenoise_X.TransferFcn_CSTATE_f[i],
                 R44circlenoise_X.TransferFcn_CSTATE[i])), _mm_set_pd
      (R44circlenoise_B.TransferFcn_j, R44circlenoise_B.TransferFcn)));

    /* TransferFcn: '<S977>/Transfer Fcn' */
    R44circlenoise_B.TransferFcn = tmp_0[0];

    /* TransferFcn: '<S978>/Transfer Fcn' */
    R44circlenoise_B.TransferFcn_j = tmp_0[1];

    /* TransferFcn: '<S978>/Transfer Fcn' incorporates:
     *  TransferFcn: '<S977>/Transfer Fcn'
     *  TransferFcn: '<S979>/Transfer Fcn'
     *  TransferFcn: '<S980>/Transfer Fcn'
     */
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd
      (R44circlenoise_ConstP.pooled40[i], R44circlenoise_ConstP.pooled37[i]),
      _mm_set_pd(R44circlenoise_X.TransferFcn_CSTATE_i[i],
                 R44circlenoise_X.TransferFcn_CSTATE_a[i])), _mm_set_pd
      (R44circlenoise_B.TransferFcn_o, R44circlenoise_B.TransferFcn_a)));

    /* TransferFcn: '<S979>/Transfer Fcn' */
    R44circlenoise_B.TransferFcn_a = tmp_0[0];

    /* TransferFcn: '<S980>/Transfer Fcn' */
    R44circlenoise_B.TransferFcn_o = tmp_0[1];

    /* TransferFcn: '<S978>/Transfer Fcn' incorporates:
     *  TransferFcn: '<S977>/Transfer Fcn'
     *  TransferFcn: '<S981>/Transfer Fcn'
     *  TransferFcn: '<S982>/Transfer Fcn'
     */
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd
      (R44circlenoise_ConstP.pooled40[i], R44circlenoise_ConstP.pooled37[i]),
      _mm_set_pd(R44circlenoise_X.TransferFcn_CSTATE_iw[i],
                 R44circlenoise_X.TransferFcn_CSTATE_n[i])), _mm_set_pd
      (R44circlenoise_B.TransferFcn_d1, R44circlenoise_B.TransferFcn_d)));

    /* TransferFcn: '<S981>/Transfer Fcn' */
    R44circlenoise_B.TransferFcn_d = tmp_0[0];

    /* TransferFcn: '<S982>/Transfer Fcn' */
    R44circlenoise_B.TransferFcn_d1 = tmp_0[1];
  }

  /* TransferFcn: '<S978>/Transfer Fcn' incorporates:
   *  TransferFcn: '<S977>/Transfer Fcn'
   */
  tmp_1 = _mm_set_pd(1154.4204511089124, 0.21378156502016893);

  /* TransferFcn: '<S977>/Transfer Fcn' incorporates:
   *  TransferFcn: '<S978>/Transfer Fcn'
   */
  _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(tmp_1, _mm_set1_pd
    (R44circlenoise_B.e_j[2])), _mm_set_pd(R44circlenoise_B.TransferFcn_j,
    R44circlenoise_B.TransferFcn)));

  /* TransferFcn: '<S977>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn = tmp_0[0];

  /* TransferFcn: '<S978>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_j = tmp_0[1];

  /* TransferFcn: '<S979>/Transfer Fcn' incorporates:
   *  TransferFcn: '<S980>/Transfer Fcn'
   */
  _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(tmp_1, _mm_set1_pd
    (R44circlenoise_B.e_j[1])), _mm_set_pd(R44circlenoise_B.TransferFcn_o,
    R44circlenoise_B.TransferFcn_a)));

  /* TransferFcn: '<S979>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_a = tmp_0[0];

  /* TransferFcn: '<S980>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_o = tmp_0[1];

  /* TransferFcn: '<S981>/Transfer Fcn' incorporates:
   *  TransferFcn: '<S982>/Transfer Fcn'
   */
  _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(tmp_1, _mm_set1_pd
    (R44circlenoise_B.e_j[0])), _mm_set_pd(R44circlenoise_B.TransferFcn_d1,
    R44circlenoise_B.TransferFcn_d)));

  /* TransferFcn: '<S981>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_d = tmp_0[0];

  /* TransferFcn: '<S982>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_d1 = tmp_0[1];

  /* Sum: '<S772>/Sum1' incorporates:
   *  Integrator: '<S1376>/Integrator Limited1'
   *  Integrator: '<S764>/Integrator'
   */
  R44circlenoise_B.Sum1_n = R44circlenoise_X.Integrator_CSTATE_a[0] -
    R44circlenoise_X.IntegratorLimited1_CSTATE_j;

  /* Gain: '<S902>/Filter Coefficient' incorporates:
   *  Gain: '<S892>/Derivative Gain'
   *  Integrator: '<S894>/Filter'
   *  Sum: '<S894>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_k = (0.6 * R44circlenoise_B.Sum1_n -
    R44circlenoise_X.Filter_CSTATE_fo) * 100.0;

  /* Sum: '<S772>/Sum' incorporates:
   *  Integrator: '<S1376>/Integrator Limited2'
   *  Integrator: '<S766>/Integrator'
   */
  R44circlenoise_B.Sum_i = R44circlenoise_X.Integrator_CSTATE_n[0] -
    R44circlenoise_X.IntegratorLimited2_CSTATE_b;

  /* Gain: '<S850>/Filter Coefficient' incorporates:
   *  Gain: '<S840>/Derivative Gain'
   *  Integrator: '<S842>/Filter'
   *  Sum: '<S842>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_c = (0.6 * R44circlenoise_B.Sum_i -
    R44circlenoise_X.Filter_CSTATE_a) * 100.0;

  /* Outport: '<Root>/LogTheta' incorporates:
   *  Integrator: '<S1376>/Integrator Limited'
   *  Integrator: '<S1376>/Integrator Limited1'
   *  Integrator: '<S1376>/Integrator Limited2'
   */
  R44circlenoise_Y.LogTheta[0] = R44circlenoise_X.IntegratorLimited2_CSTATE_b;
  R44circlenoise_Y.LogTheta[1] = R44circlenoise_X.IntegratorLimited1_CSTATE_j;
  R44circlenoise_Y.LogTheta[2] = R44circlenoise_X.IntegratorLimited_CSTATE_o;

  /* Sum: '<S772>/Sum2' incorporates:
   *  Integrator: '<S1376>/Integrator Limited'
   */
  R44circlenoise_B.Sum2_f = 0.0 - R44circlenoise_X.IntegratorLimited_CSTATE_o;

  /* Gain: '<S954>/Filter Coefficient' incorporates:
   *  Gain: '<S944>/Derivative Gain'
   *  Integrator: '<S946>/Filter'
   *  Sum: '<S946>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_ic = (0.6 * R44circlenoise_B.Sum2_f -
    R44circlenoise_X.Filter_CSTATE_lp) * 100.0;

  /* MATLAB Function: '<S1180>/RotorAllocation' */
  R44circlenoise_u_a(rtb_phi_d, rtb_TmpSignalConversionAtSFu_aj, &rtb_phi_d,
                     &rtb_Filter_a, &rtb_Filter, &rtb_phi_d_k);

  /* MATLAB Function: '<S1180>/ControlEffectiveness' */
  R44circlenoise_u(rtb_phi_d, rtb_Filter_a, rtb_Filter, rtb_phi_d_k, &rtb_w1,
                   &rtb_theta_d_j, &rtb_w1_f, &rtb_w2_p);

  /* Gain: '<S1354>/Integral Gain' */
  R44circlenoise_B.IntegralGain_p = 0.5 * rtb_Sum2_c;

  /* Gain: '<S1302>/Integral Gain' */
  R44circlenoise_B.IntegralGain_i = 0.5 * rtb_Sum1_ig;

  /* Gain: '<S1250>/Integral Gain' */
  R44circlenoise_B.IntegralGain_e = 0.5 * rtb_theta_d;

  /* MATLAB Function: '<S1181>/RotorAllocation' */
  R44circlenoise_u_a(rtb_w1_g, rtb_TmpSignalConversionAtSFu_aj, &rtb_w1_g,
                     &rtb_phi_d, &rtb_Filter_a, &rtb_Filter);

  /* MATLAB Function: '<S1181>/ControlEffectiveness' */
  R44circlenoise_u(rtb_w1_g, rtb_phi_d, rtb_Filter_a, rtb_Filter, &rtb_theta_d,
                   &rtb_Sum1_ig, &rtb_Sum2_c, &rtb_w1);

  /* TransferFcn: '<S1172>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_p = 0.0;

  /* TransferFcn: '<S1173>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_m = 0.0;

  /* TransferFcn: '<S1174>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_n = 0.0;

  /* TransferFcn: '<S1175>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_i = 0.0;

  /* TransferFcn: '<S1176>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_dh = 0.0;

  /* TransferFcn: '<S1177>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_ms = 0.0;
  for (i = 0; i < 13; i++) {
    /* TransferFcn: '<S1173>/Transfer Fcn' incorporates:
     *  TransferFcn: '<S1172>/Transfer Fcn'
     */
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd
      (R44circlenoise_ConstP.pooled40[i], R44circlenoise_ConstP.pooled37[i]),
      _mm_set_pd(R44circlenoise_X.TransferFcn_CSTATE_ab[i],
                 R44circlenoise_X.TransferFcn_CSTATE_c[i])), _mm_set_pd
      (R44circlenoise_B.TransferFcn_m, R44circlenoise_B.TransferFcn_p)));

    /* TransferFcn: '<S1172>/Transfer Fcn' */
    R44circlenoise_B.TransferFcn_p = tmp_0[0];

    /* TransferFcn: '<S1173>/Transfer Fcn' */
    R44circlenoise_B.TransferFcn_m = tmp_0[1];

    /* TransferFcn: '<S1173>/Transfer Fcn' incorporates:
     *  TransferFcn: '<S1172>/Transfer Fcn'
     *  TransferFcn: '<S1174>/Transfer Fcn'
     *  TransferFcn: '<S1175>/Transfer Fcn'
     */
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd
      (R44circlenoise_ConstP.pooled40[i], R44circlenoise_ConstP.pooled37[i]),
      _mm_set_pd(R44circlenoise_X.TransferFcn_CSTATE_cq[i],
                 R44circlenoise_X.TransferFcn_CSTATE_h[i])), _mm_set_pd
      (R44circlenoise_B.TransferFcn_i, R44circlenoise_B.TransferFcn_n)));

    /* TransferFcn: '<S1174>/Transfer Fcn' */
    R44circlenoise_B.TransferFcn_n = tmp_0[0];

    /* TransferFcn: '<S1175>/Transfer Fcn' */
    R44circlenoise_B.TransferFcn_i = tmp_0[1];

    /* TransferFcn: '<S1173>/Transfer Fcn' incorporates:
     *  TransferFcn: '<S1172>/Transfer Fcn'
     *  TransferFcn: '<S1176>/Transfer Fcn'
     *  TransferFcn: '<S1177>/Transfer Fcn'
     */
    _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(_mm_set_pd
      (R44circlenoise_ConstP.pooled40[i], R44circlenoise_ConstP.pooled37[i]),
      _mm_set_pd(R44circlenoise_X.TransferFcn_CSTATE_e[i],
                 R44circlenoise_X.TransferFcn_CSTATE_f5[i])), _mm_set_pd
      (R44circlenoise_B.TransferFcn_ms, R44circlenoise_B.TransferFcn_dh)));

    /* TransferFcn: '<S1176>/Transfer Fcn' */
    R44circlenoise_B.TransferFcn_dh = tmp_0[0];

    /* TransferFcn: '<S1177>/Transfer Fcn' */
    R44circlenoise_B.TransferFcn_ms = tmp_0[1];
  }

  /* TransferFcn: '<S1172>/Transfer Fcn' incorporates:
   *  TransferFcn: '<S1173>/Transfer Fcn'
   */
  _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(tmp_1, _mm_set1_pd
    (R44circlenoise_B.e[1])), _mm_set_pd(R44circlenoise_B.TransferFcn_m,
    R44circlenoise_B.TransferFcn_p)));

  /* TransferFcn: '<S1172>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_p = tmp_0[0];

  /* TransferFcn: '<S1173>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_m = tmp_0[1];

  /* TransferFcn: '<S1174>/Transfer Fcn' incorporates:
   *  TransferFcn: '<S1175>/Transfer Fcn'
   */
  _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(tmp_1, _mm_set1_pd
    (R44circlenoise_B.e[2])), _mm_set_pd(R44circlenoise_B.TransferFcn_i,
    R44circlenoise_B.TransferFcn_n)));

  /* TransferFcn: '<S1174>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_n = tmp_0[0];

  /* TransferFcn: '<S1175>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_i = tmp_0[1];

  /* TransferFcn: '<S1176>/Transfer Fcn' incorporates:
   *  TransferFcn: '<S1177>/Transfer Fcn'
   */
  _mm_storeu_pd(&tmp_0[0], _mm_add_pd(_mm_mul_pd(tmp_1, _mm_set1_pd
    (R44circlenoise_B.e[0])), _mm_set_pd(R44circlenoise_B.TransferFcn_ms,
    R44circlenoise_B.TransferFcn_dh)));

  /* TransferFcn: '<S1176>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_dh = tmp_0[0];

  /* TransferFcn: '<S1177>/Transfer Fcn' */
  R44circlenoise_B.TransferFcn_ms = tmp_0[1];

  /* Integrator: '<S372>/Filter' incorporates:
   *  MATLAB Function: '<S14>/Circle'
   *  Sum: '<S990>/Sum'
   */
  rtb_Filter_a = rtb_x_hope_b_tmp_tmp - R44circlenoise_Y.LogOmega[0];

  /* Gain: '<S1032>/Filter Coefficient' incorporates:
   *  Gain: '<S1022>/Derivative Gain'
   *  Integrator: '<S1024>/Filter'
   *  Sum: '<S1024>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_km = (0.3 * rtb_Filter_a -
    R44circlenoise_X.Filter_CSTATE_p5) * 100.0;

  /* Gain: '<S1026>/Integral Gain' */
  R44circlenoise_B.IntegralGain_g = 0.5 * rtb_Filter_a;

  /* Integrator: '<S372>/Filter' incorporates:
   *  MATLAB Function: '<S14>/Circle'
   *  Sum: '<S990>/Sum1'
   */
  rtb_Filter_a = rtb_y_p - R44circlenoise_Y.LogOmega[1];

  /* Gain: '<S1084>/Filter Coefficient' incorporates:
   *  Gain: '<S1074>/Derivative Gain'
   *  Integrator: '<S1076>/Filter'
   *  Sum: '<S1076>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_bg = (0.3 * rtb_Filter_a -
    R44circlenoise_X.Filter_CSTATE_k) * 100.0;

  /* Gain: '<S1078>/Integral Gain' */
  R44circlenoise_B.IntegralGain_ep = 0.5 * rtb_Filter_a;

  /* Integrator: '<S372>/Filter' incorporates:
   *  Sum: '<S990>/Sum2'
   */
  rtb_Filter_a = rtb_x_hope_h[2] - R44circlenoise_Y.LogOmega[2];

  /* Gain: '<S1136>/Filter Coefficient' incorporates:
   *  Gain: '<S1126>/Derivative Gain'
   *  Integrator: '<S1128>/Filter'
   *  Sum: '<S1128>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_ka = (0.3 * rtb_Filter_a -
    R44circlenoise_X.Filter_CSTATE_i3) * 100.0;

  /* Gain: '<S1130>/Integral Gain' */
  R44circlenoise_B.IntegralGain_g2 = 0.5 * rtb_Filter_a;

  /* MATLAB Function: '<S735>/MATLAB Function' incorporates:
   *  Constant: '<S735>/Constant'
   *  Constant: '<S735>/Constant1'
   *  Constant: '<S735>/Constant2'
   *  Constant: '<S735>/Constant3'
   *  Constant: '<S735>/Constant4'
   *  Constant: '<S735>/Constant5'
   *  Constant: '<S735>/Constant6'
   *  Constant: '<S735>/Constant7'
   *  Constant: '<S735>/Constant8'
   *  Constant: '<S735>/Constant9'
   *  Integrator: '<S735>/Integrator'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_bp, 2.0, R44circlenoise_B.dx_k);

  /* MATLAB Function: '<S737>/MATLAB Function' incorporates:
   *  Constant: '<S737>/Constant'
   *  Constant: '<S737>/Constant1'
   *  Constant: '<S737>/Constant2'
   *  Constant: '<S737>/Constant3'
   *  Constant: '<S737>/Constant4'
   *  Constant: '<S737>/Constant5'
   *  Constant: '<S737>/Constant6'
   *  Constant: '<S737>/Constant7'
   *  Constant: '<S737>/Constant8'
   *  Constant: '<S737>/Constant9'
   *  Integrator: '<S737>/Integrator'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_jf, 2.0, R44circlenoise_B.dx_fk);

  /* MATLAB Function: '<S739>/MATLAB Function' incorporates:
   *  Constant: '<S739>/Constant'
   *  Constant: '<S739>/Constant1'
   *  Constant: '<S739>/Constant2'
   *  Constant: '<S739>/Constant3'
   *  Constant: '<S739>/Constant4'
   *  Constant: '<S739>/Constant5'
   *  Constant: '<S739>/Constant6'
   *  Constant: '<S739>/Constant7'
   *  Constant: '<S739>/Constant8'
   *  Constant: '<S739>/Constant9'
   *  Integrator: '<S739>/Integrator'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_c, 2.0, R44circlenoise_B.dx_j);

  /* MATLAB Function: '<S5>/MATLAB Function' */
  rtb_y_p = rtb_Clock_tmp / 36.0;
  rtb_x_hope_b_tmp_tmp = cos(6.2831853071795862 * rtb_y_p);
  if (rtIsNaN(rtb_x_hope_b_tmp_tmp)) {
    rtb_w1_g = (rtNaN);
  } else if (rtb_x_hope_b_tmp_tmp < 0.0) {
    rtb_w1_g = -1.0;
  } else {
    rtb_w1_g = (rtb_x_hope_b_tmp_tmp > 0.0);
  }

  rtb_y_p *= 3.1415926535897931;
  rtb_Filter_a = 2.0 * sqrt(fabs(rtb_x_hope_b_tmp_tmp)) * rtb_w1_g;
  rtb_Filter = rtb_Filter_a * sin(rtb_y_p);

  /* MATLAB Function: '<S745>/MATLAB Function' incorporates:
   *  Constant: '<S745>/Constant'
   *  Constant: '<S745>/Constant1'
   *  Constant: '<S745>/Constant2'
   *  Constant: '<S745>/Constant3'
   *  Constant: '<S745>/Constant4'
   *  Constant: '<S745>/Constant5'
   *  Constant: '<S745>/Constant6'
   *  Constant: '<S745>/Constant7'
   *  Constant: '<S745>/Constant8'
   *  Constant: '<S745>/Constant9'
   *  Integrator: '<S745>/Integrator'
   *  MATLAB Function: '<S5>/MATLAB Function'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_a2, rtb_Filter,
    R44circlenoise_B.dx_cp);

  /* MATLAB Function: '<S747>/MATLAB Function' incorporates:
   *  Constant: '<S747>/Constant'
   *  Constant: '<S747>/Constant1'
   *  Constant: '<S747>/Constant2'
   *  Constant: '<S747>/Constant3'
   *  Constant: '<S747>/Constant4'
   *  Constant: '<S747>/Constant5'
   *  Constant: '<S747>/Constant6'
   *  Constant: '<S747>/Constant7'
   *  Constant: '<S747>/Constant8'
   *  Constant: '<S747>/Constant9'
   *  Integrator: '<S747>/Integrator'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_bpa, rtb_Filter,
    R44circlenoise_B.dx_c);

  /* MATLAB Function: '<S749>/MATLAB Function' incorporates:
   *  Constant: '<S749>/Constant'
   *  Constant: '<S749>/Constant1'
   *  Constant: '<S749>/Constant2'
   *  Constant: '<S749>/Constant3'
   *  Constant: '<S749>/Constant4'
   *  Constant: '<S749>/Constant5'
   *  Constant: '<S749>/Constant6'
   *  Constant: '<S749>/Constant7'
   *  Constant: '<S749>/Constant8'
   *  Constant: '<S749>/Constant9'
   *  Integrator: '<S749>/Integrator'
   *  MATLAB Function: '<S5>/MATLAB Function'
   */
  R44circlenoise_MATLABFunction(0.6, 0.4, 0.2, 1.4, 1.6, 1.8, 5.0, 50.0, 80.0,
    100.0, R44circlenoise_X.Integrator_CSTATE_ow, rtb_Filter_a * cos(rtb_y_p),
    R44circlenoise_B.dx_f);

  /* Gain: '<S276>/Filter Coefficient' incorporates:
   *  Integrator: '<S268>/Filter'
   *  Sum: '<S268>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_cy = (R44circlenoise_ConstB.DerivativeGain
    - R44circlenoise_X.Filter_CSTATE_m) * 100.0;

  /* Gain: '<S328>/Filter Coefficient' incorporates:
   *  Integrator: '<S320>/Filter'
   *  Sum: '<S320>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_c3 =
    (R44circlenoise_ConstB.DerivativeGain_d - R44circlenoise_X.Filter_CSTATE_lz)
    * 100.0;

  /* Gain: '<S380>/Filter Coefficient' incorporates:
   *  Integrator: '<S372>/Filter'
   *  Sum: '<S372>/SumD'
   */
  R44circlenoise_B.FilterCoefficient_p = (R44circlenoise_ConstB.DerivativeGain_e
    - R44circlenoise_X.Filter_CSTATE_ee) * 100.0;

  /* MATLAB Function: '<S13>/MATLAB Function' */
  R44circlenoise_MATLABFunction_i(rtb_Clock_tmp, &rtb_y_p);

  /* MATLAB Function: '<S7>/MATLAB Function' */
  R44circlenoise_MATLABFunction_i(rtb_Clock_tmp, &rtb_y_p);
  if (rtmIsMajorTimeStep(R44circlenoise_M)) {
    if (rtmIsMajorTimeStep(R44circlenoise_M) &&
        R44circlenoise_M->Timing.TaskCounters.TID[2] == 0) {
      /* Update for RandomNumber: '<S2>/White Noise' */
      R44circlenoise_DW.NextOutput = rt_nrand_Upu32_Yd_f_pw_snf
        (&R44circlenoise_DW.RandSeed);
    }
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(R44circlenoise_M)) {
    observe410();
    rt_ertODEUpdateContinuousStates(&R44circlenoise_M->solverInfo);

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     */
    ++R44circlenoise_M->Timing.clockTick0;
    R44circlenoise_M->Timing.t[0] = rtsiGetSolverStopTime
      (&R44circlenoise_M->solverInfo);

    {
      /* Update absolute timer for sample time: [0.0001s, 0.0s] */
      /* The "clockTick1" counts the number of times the code of this task has
       * been executed. The resolution of this integer timer is 0.0001, which is the step size
       * of the task. Size of "clockTick1" ensures timer will not overflow during the
       * application lifespan selected.
       */
      R44circlenoise_M->Timing.clockTick1++;
    }

    rate_scheduler();
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void R44circlenoise_derivatives(void)
{
  __m128d tmp;
  __m128d tmp_0;
  XDot_R44circlenoise_T *_rtXdot;
  int_T is;
  uint32_T ri;
  boolean_T lsat;
  boolean_T usat;
  _rtXdot = ((XDot_R44circlenoise_T *) R44circlenoise_M->derivs);

  /* Derivatives for TransferFcn: '<S1176>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE = -1000.0 * R44circlenoise_X.TransferFcn1_CSTATE;
  _rtXdot->TransferFcn1_CSTATE += R44circlenoise_B.TransferFcn_dh;

  /* Derivatives for TransferFcn: '<S1172>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_f = -1000.0 *
    R44circlenoise_X.TransferFcn1_CSTATE_f;
  _rtXdot->TransferFcn1_CSTATE_f += R44circlenoise_B.TransferFcn_p;

  /* Derivatives for TransferFcn: '<S1174>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_f5 = -1000.0 *
    R44circlenoise_X.TransferFcn1_CSTATE_f5;
  _rtXdot->TransferFcn1_CSTATE_f5 += R44circlenoise_B.TransferFcn_n;

  /* Derivatives for TransferFcn: '<S1177>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_p = -1000.0 *
    R44circlenoise_X.TransferFcn1_CSTATE_p;
  _rtXdot->TransferFcn1_CSTATE_p += R44circlenoise_B.TransferFcn_ms;

  /* Derivatives for TransferFcn: '<S1173>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_m = -1000.0 *
    R44circlenoise_X.TransferFcn1_CSTATE_m;
  _rtXdot->TransferFcn1_CSTATE_m += R44circlenoise_B.TransferFcn_m;

  /* Derivatives for TransferFcn: '<S1175>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_l = -1000.0 *
    R44circlenoise_X.TransferFcn1_CSTATE_l;
  _rtXdot->TransferFcn1_CSTATE_l += R44circlenoise_B.TransferFcn_i;

  /* Derivatives for Integrator: '<S1377>/Integrator7' */
  _rtXdot->Integrator7_CSTATE = R44circlenoise_B.Integrator6_n;

  /* Derivatives for Integrator: '<S1377>/Integrator9' */
  _rtXdot->Integrator9_CSTATE = R44circlenoise_B.Integrator8_p;

  /* Derivatives for Integrator: '<S1377>/Integrator11' */
  _rtXdot->Integrator11_CSTATE = R44circlenoise_B.Integrator10_i;

  /* Derivatives for Integrator: '<S1159>/Integrator' */
  _rtXdot->Integrator_CSTATE[0] = R44circlenoise_B.dx_hat_c[0];

  /* Derivatives for Integrator: '<S1162>/Integrator' */
  _rtXdot->Integrator_CSTATE_g[0] = R44circlenoise_B.dx_hat_b[0];

  /* Derivatives for Integrator: '<S1165>/Integrator' */
  _rtXdot->Integrator_CSTATE_m[0] = R44circlenoise_B.dx_hat[0];

  /* Derivatives for Integrator: '<S1159>/Integrator' */
  _rtXdot->Integrator_CSTATE[1] = R44circlenoise_B.dx_hat_c[1];

  /* Derivatives for Integrator: '<S1162>/Integrator' */
  _rtXdot->Integrator_CSTATE_g[1] = R44circlenoise_B.dx_hat_b[1];

  /* Derivatives for Integrator: '<S1165>/Integrator' */
  _rtXdot->Integrator_CSTATE_m[1] = R44circlenoise_B.dx_hat[1];

  /* Derivatives for Integrator: '<S1159>/Integrator' */
  _rtXdot->Integrator_CSTATE[2] = R44circlenoise_B.dx_hat_c[2];

  /* Derivatives for Integrator: '<S1162>/Integrator' */
  _rtXdot->Integrator_CSTATE_g[2] = R44circlenoise_B.dx_hat_b[2];

  /* Derivatives for Integrator: '<S1165>/Integrator' */
  _rtXdot->Integrator_CSTATE_m[2] = R44circlenoise_B.dx_hat[2];

  /* Derivatives for Integrator: '<S1159>/Integrator' */
  _rtXdot->Integrator_CSTATE[3] = R44circlenoise_B.dx_hat_c[3];

  /* Derivatives for Integrator: '<S1162>/Integrator' */
  _rtXdot->Integrator_CSTATE_g[3] = R44circlenoise_B.dx_hat_b[3];

  /* Derivatives for Integrator: '<S1165>/Integrator' */
  _rtXdot->Integrator_CSTATE_m[3] = R44circlenoise_B.dx_hat[3];

  /* Derivatives for StateSpace: '<S985>/State-Space' */
  _rtXdot->StateSpace_CSTATE[3] = 0.0;
  _rtXdot->StateSpace_CSTATE[0U] = R44circlenoise_X.StateSpace_CSTATE[1U];
  _rtXdot->StateSpace_CSTATE[1U] = R44circlenoise_X.StateSpace_CSTATE[2U];
  _rtXdot->StateSpace_CSTATE[2U] = R44circlenoise_X.StateSpace_CSTATE[3U];
  _rtXdot->StateSpace_CSTATE[R44circlenoise_ConstP.pooled44[0U]] +=
    R44circlenoise_ConstP.pooled25[0U] *
    R44circlenoise_B.TmpSignalConversionAtStateSp_hl[0U];
  for (ri = 1U; ri < 5U; ri++) {
    _rtXdot->StateSpace_CSTATE[R44circlenoise_ConstP.pooled44[ri]] +=
      R44circlenoise_ConstP.pooled25[ri] *
      R44circlenoise_B.TmpSignalConversionAtStateSp_hl[1U];
  }

  /* End of Derivatives for StateSpace: '<S985>/State-Space' */

  /* Derivatives for StateSpace: '<S983>/State-Space' */
  _rtXdot->StateSpace_CSTATE_m[3] = 0.0;
  _rtXdot->StateSpace_CSTATE_m[0U] = R44circlenoise_X.StateSpace_CSTATE_m[1U];
  _rtXdot->StateSpace_CSTATE_m[1U] = R44circlenoise_X.StateSpace_CSTATE_m[2U];
  _rtXdot->StateSpace_CSTATE_m[2U] = R44circlenoise_X.StateSpace_CSTATE_m[3U];
  _rtXdot->StateSpace_CSTATE_m[R44circlenoise_ConstP.pooled44[0U]] +=
    R44circlenoise_ConstP.pooled25[0U] *
    R44circlenoise_B.TmpSignalConversionAtStateSpace[0U];
  for (ri = 1U; ri < 5U; ri++) {
    _rtXdot->StateSpace_CSTATE_m[R44circlenoise_ConstP.pooled44[ri]] +=
      R44circlenoise_ConstP.pooled25[ri] *
      R44circlenoise_B.TmpSignalConversionAtStateSpace[1U];
  }

  /* End of Derivatives for StateSpace: '<S983>/State-Space' */

  /* Derivatives for StateSpace: '<S984>/State-Space' */
  _rtXdot->StateSpace_CSTATE_n[3] = 0.0;
  _rtXdot->StateSpace_CSTATE_n[0U] = R44circlenoise_X.StateSpace_CSTATE_n[1U];
  _rtXdot->StateSpace_CSTATE_n[1U] = R44circlenoise_X.StateSpace_CSTATE_n[2U];
  _rtXdot->StateSpace_CSTATE_n[2U] = R44circlenoise_X.StateSpace_CSTATE_n[3U];
  _rtXdot->StateSpace_CSTATE_n[R44circlenoise_ConstP.pooled44[0U]] +=
    R44circlenoise_ConstP.pooled27[0U] *
    R44circlenoise_B.TmpSignalConversionAtStateSpa_h[0U];
  for (ri = 1U; ri < 5U; ri++) {
    _rtXdot->StateSpace_CSTATE_n[R44circlenoise_ConstP.pooled44[ri]] +=
      R44circlenoise_ConstP.pooled27[ri] *
      R44circlenoise_B.TmpSignalConversionAtStateSpa_h[1U];
  }

  /* End of Derivatives for StateSpace: '<S984>/State-Space' */

  /* Derivatives for StateSpace: '<S1204>/State-Space' */
  _rtXdot->StateSpace_CSTATE_mk[3] = 0.0;
  _rtXdot->StateSpace_CSTATE_mk[0U] = R44circlenoise_X.StateSpace_CSTATE_mk[1U];
  _rtXdot->StateSpace_CSTATE_mk[1U] = R44circlenoise_X.StateSpace_CSTATE_mk[2U];
  _rtXdot->StateSpace_CSTATE_mk[2U] = R44circlenoise_X.StateSpace_CSTATE_mk[3U];
  _rtXdot->StateSpace_CSTATE_mk[R44circlenoise_ConstP.pooled44[0U]] +=
    R44circlenoise_ConstP.pooled25[0U] *
    R44circlenoise_B.TmpSignalConversionAtStat_hlcoi[0U];
  for (ri = 1U; ri < 5U; ri++) {
    _rtXdot->StateSpace_CSTATE_mk[R44circlenoise_ConstP.pooled44[ri]] +=
      R44circlenoise_ConstP.pooled25[ri] *
      R44circlenoise_B.TmpSignalConversionAtStat_hlcoi[1U];
  }

  /* End of Derivatives for StateSpace: '<S1204>/State-Space' */

  /* Derivatives for StateSpace: '<S1202>/State-Space' */
  _rtXdot->StateSpace_CSTATE_l[3] = 0.0;
  _rtXdot->StateSpace_CSTATE_l[0U] = R44circlenoise_X.StateSpace_CSTATE_l[1U];
  _rtXdot->StateSpace_CSTATE_l[1U] = R44circlenoise_X.StateSpace_CSTATE_l[2U];
  _rtXdot->StateSpace_CSTATE_l[2U] = R44circlenoise_X.StateSpace_CSTATE_l[3U];
  _rtXdot->StateSpace_CSTATE_l[R44circlenoise_ConstP.pooled44[0U]] +=
    R44circlenoise_ConstP.pooled25[0U] *
    R44circlenoise_B.TmpSignalConversionAtStateS_hlc[0U];
  for (ri = 1U; ri < 5U; ri++) {
    _rtXdot->StateSpace_CSTATE_l[R44circlenoise_ConstP.pooled44[ri]] +=
      R44circlenoise_ConstP.pooled25[ri] *
      R44circlenoise_B.TmpSignalConversionAtStateS_hlc[1U];
  }

  /* End of Derivatives for StateSpace: '<S1202>/State-Space' */

  /* Derivatives for StateSpace: '<S1203>/State-Space' */
  _rtXdot->StateSpace_CSTATE_e[3] = 0.0;
  _rtXdot->StateSpace_CSTATE_e[0U] = R44circlenoise_X.StateSpace_CSTATE_e[1U];
  _rtXdot->StateSpace_CSTATE_e[1U] = R44circlenoise_X.StateSpace_CSTATE_e[2U];
  _rtXdot->StateSpace_CSTATE_e[2U] = R44circlenoise_X.StateSpace_CSTATE_e[3U];
  _rtXdot->StateSpace_CSTATE_e[R44circlenoise_ConstP.pooled44[0U]] +=
    R44circlenoise_ConstP.pooled27[0U] *
    R44circlenoise_B.TmpSignalConversionAtState_hlco[0U];
  for (ri = 1U; ri < 5U; ri++) {
    _rtXdot->StateSpace_CSTATE_e[R44circlenoise_ConstP.pooled44[ri]] +=
      R44circlenoise_ConstP.pooled27[ri] *
      R44circlenoise_B.TmpSignalConversionAtState_hlco[1U];
  }

  /* End of Derivatives for StateSpace: '<S1203>/State-Space' */

  /* Derivatives for Integrator: '<S1385>/Integrator6' */
  _rtXdot->Integrator6_CSTATE = R44circlenoise_B.ddTheta[0];

  /* Derivatives for Integrator: '<S1385>/Integrator8' */
  _rtXdot->Integrator8_CSTATE = R44circlenoise_B.ddTheta[1];

  /* Derivatives for Integrator: '<S1385>/Integrator10' */
  _rtXdot->Integrator10_CSTATE = R44circlenoise_B.ddTheta[2];

  /* Derivatives for Integrator: '<S1190>/Integrator' */
  _rtXdot->Integrator_CSTATE_k[0] = R44circlenoise_B.dx[0];

  /* Derivatives for Integrator: '<S1188>/Integrator' */
  _rtXdot->Integrator_CSTATE_o[0] = R44circlenoise_B.dx_e[0];

  /* Derivatives for Integrator: '<S1190>/Integrator' */
  _rtXdot->Integrator_CSTATE_k[1] = R44circlenoise_B.dx[1];

  /* Derivatives for Integrator: '<S1188>/Integrator' */
  _rtXdot->Integrator_CSTATE_o[1] = R44circlenoise_B.dx_e[1];

  /* Derivatives for Integrator: '<S1190>/Integrator' */
  _rtXdot->Integrator_CSTATE_k[2] = R44circlenoise_B.dx[2];

  /* Derivatives for Integrator: '<S1188>/Integrator' */
  _rtXdot->Integrator_CSTATE_o[2] = R44circlenoise_B.dx_e[2];

  /* Derivatives for Integrator: '<S1385>/Integrator Limited2' */
  lsat = (R44circlenoise_X.IntegratorLimited2_CSTATE <= -1.5607963267948965);
  usat = (R44circlenoise_X.IntegratorLimited2_CSTATE >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (R44circlenoise_B.Integrator6 > 0.0)) ||
      (usat && (R44circlenoise_B.Integrator6 < 0.0))) {
    _rtXdot->IntegratorLimited2_CSTATE = R44circlenoise_B.Integrator6;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited2_CSTATE = 0.0;
  }

  /* End of Derivatives for Integrator: '<S1385>/Integrator Limited2' */

  /* Derivatives for Integrator: '<S1385>/Integrator Limited1' */
  lsat = (R44circlenoise_X.IntegratorLimited1_CSTATE <= -1.5607963267948965);
  usat = (R44circlenoise_X.IntegratorLimited1_CSTATE >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (R44circlenoise_B.Integrator8 > 0.0)) ||
      (usat && (R44circlenoise_B.Integrator8 < 0.0))) {
    _rtXdot->IntegratorLimited1_CSTATE = R44circlenoise_B.Integrator8;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited1_CSTATE = 0.0;
  }

  /* End of Derivatives for Integrator: '<S1385>/Integrator Limited1' */

  /* Derivatives for Integrator: '<S1385>/Integrator Limited' */
  lsat = (R44circlenoise_X.IntegratorLimited_CSTATE <= -1.5607963267948965);
  usat = (R44circlenoise_X.IntegratorLimited_CSTATE >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (R44circlenoise_B.Integrator10 > 0.0)) ||
      (usat && (R44circlenoise_B.Integrator10 < 0.0))) {
    _rtXdot->IntegratorLimited_CSTATE = R44circlenoise_B.Integrator10;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited_CSTATE = 0.0;
  }

  /* End of Derivatives for Integrator: '<S1385>/Integrator Limited' */

  /* Derivatives for Integrator: '<S1386>/Integrator6' */
  _rtXdot->Integrator6_CSTATE_d = R44circlenoise_B.ddW[0];

  /* Derivatives for Integrator: '<S1386>/Integrator8' */
  _rtXdot->Integrator8_CSTATE_e = R44circlenoise_B.ddW[1];

  /* Derivatives for Integrator: '<S1386>/Integrator10' */
  _rtXdot->Integrator10_CSTATE_j = R44circlenoise_B.ddW[2];

  /* Derivatives for Integrator: '<S1386>/Integrator7' */
  _rtXdot->Integrator7_CSTATE_h = R44circlenoise_B.Integrator6_g;

  /* Derivatives for Integrator: '<S1386>/Integrator9' */
  _rtXdot->Integrator9_CSTATE_a = R44circlenoise_B.Integrator8_i;

  /* Derivatives for Integrator: '<S1386>/Integrator11' */
  _rtXdot->Integrator11_CSTATE_a = R44circlenoise_B.Integrator10_b;

  /* Derivatives for Integrator: '<S1253>/Integrator' */
  _rtXdot->Integrator_CSTATE_gs = R44circlenoise_B.IntegralGain_e;

  /* Derivatives for Integrator: '<S1248>/Filter' */
  _rtXdot->Filter_CSTATE = R44circlenoise_B.FilterCoefficient;

  /* Derivatives for Integrator: '<S1305>/Integrator' */
  _rtXdot->Integrator_CSTATE_e = R44circlenoise_B.IntegralGain_i;

  /* Derivatives for Integrator: '<S1300>/Filter' */
  _rtXdot->Filter_CSTATE_l = R44circlenoise_B.FilterCoefficient_b;

  /* Derivatives for Integrator: '<S1357>/Integrator' */
  _rtXdot->Integrator_CSTATE_f = R44circlenoise_B.IntegralGain_p;

  /* Derivatives for Integrator: '<S1352>/Filter' */
  _rtXdot->Filter_CSTATE_p = R44circlenoise_B.FilterCoefficient_j;

  /* Derivatives for Integrator: '<S1376>/Integrator Limited2' */
  lsat = (R44circlenoise_X.IntegratorLimited2_CSTATE_b <= -1.5607963267948965);
  usat = (R44circlenoise_X.IntegratorLimited2_CSTATE_b >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (R44circlenoise_B.Integrator6_m > 0.0)) ||
      (usat && (R44circlenoise_B.Integrator6_m < 0.0))) {
    _rtXdot->IntegratorLimited2_CSTATE_b = R44circlenoise_B.Integrator6_m;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited2_CSTATE_b = 0.0;
  }

  /* End of Derivatives for Integrator: '<S1376>/Integrator Limited2' */

  /* Derivatives for Integrator: '<S1376>/Integrator Limited1' */
  lsat = (R44circlenoise_X.IntegratorLimited1_CSTATE_j <= -1.5607963267948965);
  usat = (R44circlenoise_X.IntegratorLimited1_CSTATE_j >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (R44circlenoise_B.Integrator8_m > 0.0)) ||
      (usat && (R44circlenoise_B.Integrator8_m < 0.0))) {
    _rtXdot->IntegratorLimited1_CSTATE_j = R44circlenoise_B.Integrator8_m;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited1_CSTATE_j = 0.0;
  }

  /* End of Derivatives for Integrator: '<S1376>/Integrator Limited1' */

  /* Derivatives for Integrator: '<S1376>/Integrator Limited' */
  lsat = (R44circlenoise_X.IntegratorLimited_CSTATE_o <= -1.5607963267948965);
  usat = (R44circlenoise_X.IntegratorLimited_CSTATE_o >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (R44circlenoise_B.Integrator10_ib > 0.0))
      || (usat && (R44circlenoise_B.Integrator10_ib < 0.0))) {
    _rtXdot->IntegratorLimited_CSTATE_o = R44circlenoise_B.Integrator10_ib;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited_CSTATE_o = 0.0;
  }

  /* End of Derivatives for Integrator: '<S1376>/Integrator Limited' */

  /* Derivatives for Integrator: '<S1377>/Integrator6' */
  _rtXdot->Integrator6_CSTATE_h = R44circlenoise_B.ddW_f[0];

  /* Derivatives for Integrator: '<S1377>/Integrator8' */
  _rtXdot->Integrator8_CSTATE_f = R44circlenoise_B.ddW_f[1];

  /* Derivatives for Integrator: '<S1377>/Integrator10' */
  _rtXdot->Integrator10_CSTATE_e = R44circlenoise_B.ddW_f[2];

  /* Derivatives for Integrator: '<S1376>/Integrator6' */
  _rtXdot->Integrator6_CSTATE_h4 = R44circlenoise_B.ddTheta_e[0];

  /* Derivatives for Integrator: '<S1376>/Integrator8' */
  _rtXdot->Integrator8_CSTATE_g = R44circlenoise_B.ddTheta_e[1];

  /* Derivatives for Integrator: '<S1376>/Integrator10' */
  _rtXdot->Integrator10_CSTATE_g = R44circlenoise_B.ddTheta_e[2];

  /* Derivatives for TransferFcn: '<S981>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_k = -1000.0 *
    R44circlenoise_X.TransferFcn1_CSTATE_k;
  _rtXdot->TransferFcn1_CSTATE_k += R44circlenoise_B.TransferFcn_d;

  /* Derivatives for TransferFcn: '<S979>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_pg = -1000.0 *
    R44circlenoise_X.TransferFcn1_CSTATE_pg;
  _rtXdot->TransferFcn1_CSTATE_pg += R44circlenoise_B.TransferFcn_a;

  /* Derivatives for TransferFcn: '<S977>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_kg = -1000.0 *
    R44circlenoise_X.TransferFcn1_CSTATE_kg;
  _rtXdot->TransferFcn1_CSTATE_kg += R44circlenoise_B.TransferFcn;

  /* Derivatives for TransferFcn: '<S982>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_d = -1000.0 *
    R44circlenoise_X.TransferFcn1_CSTATE_d;
  _rtXdot->TransferFcn1_CSTATE_d += R44circlenoise_B.TransferFcn_d1;

  /* Derivatives for TransferFcn: '<S980>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_ft = -1000.0 *
    R44circlenoise_X.TransferFcn1_CSTATE_ft;
  _rtXdot->TransferFcn1_CSTATE_ft += R44circlenoise_B.TransferFcn_o;

  /* Derivatives for TransferFcn: '<S978>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE_ks = -1000.0 *
    R44circlenoise_X.TransferFcn1_CSTATE_ks;
  _rtXdot->TransferFcn1_CSTATE_ks += R44circlenoise_B.TransferFcn_j;

  /* Derivatives for Integrator: '<S766>/Integrator' */
  _rtXdot->Integrator_CSTATE_n[0] = R44circlenoise_B.dx_g[0];

  /* Derivatives for Integrator: '<S764>/Integrator' */
  _rtXdot->Integrator_CSTATE_a[0] = R44circlenoise_B.dx_l[0];

  /* Derivatives for Integrator: '<S766>/Integrator' */
  _rtXdot->Integrator_CSTATE_n[1] = R44circlenoise_B.dx_g[1];

  /* Derivatives for Integrator: '<S764>/Integrator' */
  _rtXdot->Integrator_CSTATE_a[1] = R44circlenoise_B.dx_l[1];

  /* Derivatives for Integrator: '<S766>/Integrator' */
  _rtXdot->Integrator_CSTATE_n[2] = R44circlenoise_B.dx_g[2];

  /* Derivatives for Integrator: '<S764>/Integrator' */
  _rtXdot->Integrator_CSTATE_a[2] = R44circlenoise_B.dx_l[2];

  /* Derivatives for Integrator: '<S1382>/Integrator Limited' */
  lsat = (R44circlenoise_X.IntegratorLimited_CSTATE_h <= -1.5607963267948965);
  usat = (R44circlenoise_X.IntegratorLimited_CSTATE_h >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (R44circlenoise_B.Integrator10_l > 0.0)) ||
      (usat && (R44circlenoise_B.Integrator10_l < 0.0))) {
    _rtXdot->IntegratorLimited_CSTATE_h = R44circlenoise_B.Integrator10_l;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited_CSTATE_h = 0.0;
  }

  /* End of Derivatives for Integrator: '<S1382>/Integrator Limited' */

  /* Derivatives for Integrator: '<S203>/Integrator' */
  _rtXdot->Integrator_CSTATE_a0[0] =
    R44circlenoise_B.estimatedExtendedStateDerivat_h[0];

  /* Derivatives for Integrator: '<S214>/Integrator' */
  _rtXdot->Integrator_CSTATE_j[0] =
    R44circlenoise_B.estimatedExtendedStateDerivat_f[0];

  /* Derivatives for Integrator: '<S225>/Integrator' */
  _rtXdot->Integrator_CSTATE_kd[0] =
    R44circlenoise_B.estimatedExtendedStateDerivat_b[0];

  /* Derivatives for Integrator: '<S203>/Integrator' */
  _rtXdot->Integrator_CSTATE_a0[1] =
    R44circlenoise_B.estimatedExtendedStateDerivat_h[1];

  /* Derivatives for Integrator: '<S214>/Integrator' */
  _rtXdot->Integrator_CSTATE_j[1] =
    R44circlenoise_B.estimatedExtendedStateDerivat_f[1];

  /* Derivatives for Integrator: '<S225>/Integrator' */
  _rtXdot->Integrator_CSTATE_kd[1] =
    R44circlenoise_B.estimatedExtendedStateDerivat_b[1];

  /* Derivatives for Integrator: '<S203>/Integrator' */
  _rtXdot->Integrator_CSTATE_a0[2] =
    R44circlenoise_B.estimatedExtendedStateDerivat_h[2];

  /* Derivatives for Integrator: '<S214>/Integrator' */
  _rtXdot->Integrator_CSTATE_j[2] =
    R44circlenoise_B.estimatedExtendedStateDerivat_f[2];

  /* Derivatives for Integrator: '<S225>/Integrator' */
  _rtXdot->Integrator_CSTATE_kd[2] =
    R44circlenoise_B.estimatedExtendedStateDerivat_b[2];

  /* Derivatives for Integrator: '<S1382>/Integrator Limited2' */
  lsat = (R44circlenoise_X.IntegratorLimited2_CSTATE_m <= -1.5607963267948965);
  usat = (R44circlenoise_X.IntegratorLimited2_CSTATE_m >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (R44circlenoise_B.Integrator6_mg > 0.0)) ||
      (usat && (R44circlenoise_B.Integrator6_mg < 0.0))) {
    _rtXdot->IntegratorLimited2_CSTATE_m = R44circlenoise_B.Integrator6_mg;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited2_CSTATE_m = 0.0;
  }

  /* End of Derivatives for Integrator: '<S1382>/Integrator Limited2' */

  /* Derivatives for Integrator: '<S32>/Integrator' */
  _rtXdot->Integrator_CSTATE_eh[0] = R44circlenoise_B.dx_et[0];
  _rtXdot->Integrator_CSTATE_eh[1] = R44circlenoise_B.dx_et[1];
  _rtXdot->Integrator_CSTATE_eh[2] = R44circlenoise_B.dx_et[2];

  /* Derivatives for Integrator: '<S75>/Integrator' */
  _rtXdot->Integrator_CSTATE_d = R44circlenoise_B.Sum;

  /* Derivatives for Integrator: '<S70>/Filter' */
  _rtXdot->Filter_CSTATE_e = R44circlenoise_B.FilterCoefficient_i;

  /* Derivatives for Integrator: '<S1382>/Integrator Limited1' */
  lsat = (R44circlenoise_X.IntegratorLimited1_CSTATE_m <= -1.5607963267948965);
  usat = (R44circlenoise_X.IntegratorLimited1_CSTATE_m >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (R44circlenoise_B.Integrator8_pn > 0.0)) ||
      (usat && (R44circlenoise_B.Integrator8_pn < 0.0))) {
    _rtXdot->IntegratorLimited1_CSTATE_m = R44circlenoise_B.Integrator8_pn;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited1_CSTATE_m = 0.0;
  }

  /* End of Derivatives for Integrator: '<S1382>/Integrator Limited1' */

  /* Derivatives for Integrator: '<S30>/Integrator' */
  _rtXdot->Integrator_CSTATE_gf[0] = R44circlenoise_B.dx_gn[0];
  _rtXdot->Integrator_CSTATE_gf[1] = R44circlenoise_B.dx_gn[1];
  _rtXdot->Integrator_CSTATE_gf[2] = R44circlenoise_B.dx_gn[2];

  /* Derivatives for Integrator: '<S127>/Integrator' */
  _rtXdot->Integrator_CSTATE_h = R44circlenoise_B.Sum1;

  /* Derivatives for Integrator: '<S122>/Filter' */
  _rtXdot->Filter_CSTATE_g = R44circlenoise_B.FilterCoefficient_f;

  /* Derivatives for Integrator: '<S179>/Integrator' */
  _rtXdot->Integrator_CSTATE_eo = R44circlenoise_B.Sum2;

  /* Derivatives for Integrator: '<S174>/Filter' */
  _rtXdot->Filter_CSTATE_n = R44circlenoise_B.FilterCoefficient_bu;

  /* Derivatives for Integrator: '<S1383>/Integrator6' */
  _rtXdot->Integrator6_CSTATE_p = R44circlenoise_B.ddW_o[0];

  /* Derivatives for Integrator: '<S1383>/Integrator8' */
  _rtXdot->Integrator8_CSTATE_c = R44circlenoise_B.ddW_o[1];

  /* Derivatives for Integrator: '<S1383>/Integrator10' */
  _rtXdot->Integrator10_CSTATE_h = R44circlenoise_B.ddW_o[2];

  /* Derivatives for Integrator: '<S1382>/Integrator6' */
  _rtXdot->Integrator6_CSTATE_g = R44circlenoise_B.ddTheta_b[0];

  /* Derivatives for Integrator: '<S1382>/Integrator8' */
  _rtXdot->Integrator8_CSTATE_cb = R44circlenoise_B.ddTheta_b[1];

  /* Derivatives for Integrator: '<S1382>/Integrator10' */
  _rtXdot->Integrator10_CSTATE_eg = R44circlenoise_B.ddTheta_b[2];

  /* Derivatives for Integrator: '<S1383>/Integrator7' */
  _rtXdot->Integrator7_CSTATE_k = R44circlenoise_B.Integrator6_mb;

  /* Derivatives for Integrator: '<S1383>/Integrator9' */
  _rtXdot->Integrator9_CSTATE_a2 = R44circlenoise_B.Integrator8_mt;

  /* Derivatives for Integrator: '<S1383>/Integrator11' */
  _rtXdot->Integrator11_CSTATE_e = R44circlenoise_B.Integrator10_m;

  /* Derivatives for Integrator: '<S1379>/Integrator Limited' */
  lsat = (R44circlenoise_X.IntegratorLimited_CSTATE_a <= -1.5607963267948965);
  usat = (R44circlenoise_X.IntegratorLimited_CSTATE_a >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (R44circlenoise_B.Integrator10_f > 0.0)) ||
      (usat && (R44circlenoise_B.Integrator10_f < 0.0))) {
    _rtXdot->IntegratorLimited_CSTATE_a = R44circlenoise_B.Integrator10_f;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited_CSTATE_a = 0.0;
  }

  /* End of Derivatives for Integrator: '<S1379>/Integrator Limited' */

  /* Derivatives for Integrator: '<S1380>/Integrator7' */
  _rtXdot->Integrator7_CSTATE_d = R44circlenoise_B.Integrator6_e;

  /* Derivatives for Integrator: '<S1380>/Integrator9' */
  _rtXdot->Integrator9_CSTATE_f = R44circlenoise_B.Integrator8_e;

  /* Derivatives for Integrator: '<S1380>/Integrator11' */
  _rtXdot->Integrator11_CSTATE_f = R44circlenoise_B.Integrator10_i5;

  /* Derivatives for Integrator: '<S609>/Integrator' */
  _rtXdot->Integrator_CSTATE_i = R44circlenoise_B.IntegralGain_n;

  /* Derivatives for Integrator: '<S604>/Filter' */
  _rtXdot->Filter_CSTATE_b = R44circlenoise_B.FilterCoefficient_e;

  /* Derivatives for Integrator: '<S661>/Integrator' */
  _rtXdot->Integrator_CSTATE_mb = R44circlenoise_B.IntegralGain_l;

  /* Derivatives for Integrator: '<S656>/Filter' */
  _rtXdot->Filter_CSTATE_i = R44circlenoise_B.FilterCoefficient_n;

  /* Derivatives for Integrator: '<S713>/Integrator' */
  _rtXdot->Integrator_CSTATE_ii = R44circlenoise_B.IntegralGain;

  /* Derivatives for Integrator: '<S708>/Filter' */
  _rtXdot->Filter_CSTATE_pu = R44circlenoise_B.FilterCoefficient_iu;

  /* Derivatives for Integrator: '<S1379>/Integrator Limited2' */
  lsat = (R44circlenoise_X.IntegratorLimited2_CSTATE_j <= -1.5607963267948965);
  usat = (R44circlenoise_X.IntegratorLimited2_CSTATE_j >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (R44circlenoise_B.Integrator6_j > 0.0)) ||
      (usat && (R44circlenoise_B.Integrator6_j < 0.0))) {
    _rtXdot->IntegratorLimited2_CSTATE_j = R44circlenoise_B.Integrator6_j;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited2_CSTATE_j = 0.0;
  }

  /* End of Derivatives for Integrator: '<S1379>/Integrator Limited2' */

  /* Derivatives for Integrator: '<S405>/Integrator' */
  _rtXdot->Integrator_CSTATE_kt[0] = R44circlenoise_B.dx_gr[0];
  _rtXdot->Integrator_CSTATE_kt[1] = R44circlenoise_B.dx_gr[1];
  _rtXdot->Integrator_CSTATE_kt[2] = R44circlenoise_B.dx_gr[2];

  /* Derivatives for Integrator: '<S448>/Integrator' */
  _rtXdot->Integrator_CSTATE_kw = R44circlenoise_B.Sum_l;

  /* Derivatives for Integrator: '<S443>/Filter' */
  _rtXdot->Filter_CSTATE_nm = R44circlenoise_B.FilterCoefficient_im;

  /* Derivatives for Integrator: '<S1379>/Integrator Limited1' */
  lsat = (R44circlenoise_X.IntegratorLimited1_CSTATE_i <= -1.5607963267948965);
  usat = (R44circlenoise_X.IntegratorLimited1_CSTATE_i >= 1.5607963267948965);
  if (((!lsat) && (!usat)) || (lsat && (R44circlenoise_B.Integrator8_g > 0.0)) ||
      (usat && (R44circlenoise_B.Integrator8_g < 0.0))) {
    _rtXdot->IntegratorLimited1_CSTATE_i = R44circlenoise_B.Integrator8_g;
  } else {
    /* in saturation */
    _rtXdot->IntegratorLimited1_CSTATE_i = 0.0;
  }

  /* End of Derivatives for Integrator: '<S1379>/Integrator Limited1' */

  /* Derivatives for Integrator: '<S500>/Integrator' */
  _rtXdot->Integrator_CSTATE_e5 = R44circlenoise_B.Sum1_a;

  /* Derivatives for Integrator: '<S495>/Filter' */
  _rtXdot->Filter_CSTATE_f = R44circlenoise_B.FilterCoefficient_jb;

  /* Derivatives for Integrator: '<S552>/Integrator' */
  _rtXdot->Integrator_CSTATE_il = R44circlenoise_B.Sum2_k;

  /* Derivatives for Integrator: '<S547>/Filter' */
  _rtXdot->Filter_CSTATE_d = R44circlenoise_B.FilterCoefficient_g;

  /* Derivatives for Integrator: '<S1380>/Integrator6' */
  _rtXdot->Integrator6_CSTATE_o = R44circlenoise_B.ddW_a[0];

  /* Derivatives for Integrator: '<S1380>/Integrator8' */
  _rtXdot->Integrator8_CSTATE_a = R44circlenoise_B.ddW_a[1];

  /* Derivatives for Integrator: '<S1380>/Integrator10' */
  _rtXdot->Integrator10_CSTATE_b = R44circlenoise_B.ddW_a[2];

  /* Derivatives for Integrator: '<S1379>/Integrator6' */
  _rtXdot->Integrator6_CSTATE_i = R44circlenoise_B.ddTheta_l[0];

  /* Derivatives for Integrator: '<S1379>/Integrator8' */
  _rtXdot->Integrator8_CSTATE_cm = R44circlenoise_B.ddTheta_l[1];

  /* Derivatives for Integrator: '<S1379>/Integrator10' */
  _rtXdot->Integrator10_CSTATE_l = R44circlenoise_B.ddTheta_l[2];

  /* Derivatives for Integrator: '<S403>/Integrator' */
  _rtXdot->Integrator_CSTATE_gu[0] = R44circlenoise_B.dx_gw[0];

  /* Derivatives for Integrator: '<S777>/Integrator' */
  _rtXdot->Integrator_CSTATE_b[0] =
    R44circlenoise_B.estimatedExtendedStateDerivat_a[0];

  /* Derivatives for Integrator: '<S788>/Integrator' */
  _rtXdot->Integrator_CSTATE_ak[0] =
    R44circlenoise_B.estimatedExtendedStateDerivat_n[0];

  /* Derivatives for Integrator: '<S799>/Integrator' */
  _rtXdot->Integrator_CSTATE_ar[0] =
    R44circlenoise_B.estimatedExtendedStateDerivativ[0];

  /* Derivatives for Integrator: '<S403>/Integrator' */
  _rtXdot->Integrator_CSTATE_gu[1] = R44circlenoise_B.dx_gw[1];

  /* Derivatives for Integrator: '<S777>/Integrator' */
  _rtXdot->Integrator_CSTATE_b[1] =
    R44circlenoise_B.estimatedExtendedStateDerivat_a[1];

  /* Derivatives for Integrator: '<S788>/Integrator' */
  _rtXdot->Integrator_CSTATE_ak[1] =
    R44circlenoise_B.estimatedExtendedStateDerivat_n[1];

  /* Derivatives for Integrator: '<S799>/Integrator' */
  _rtXdot->Integrator_CSTATE_ar[1] =
    R44circlenoise_B.estimatedExtendedStateDerivativ[1];

  /* Derivatives for Integrator: '<S403>/Integrator' */
  _rtXdot->Integrator_CSTATE_gu[2] = R44circlenoise_B.dx_gw[2];

  /* Derivatives for Integrator: '<S777>/Integrator' */
  _rtXdot->Integrator_CSTATE_b[2] =
    R44circlenoise_B.estimatedExtendedStateDerivat_a[2];

  /* Derivatives for Integrator: '<S788>/Integrator' */
  _rtXdot->Integrator_CSTATE_ak[2] =
    R44circlenoise_B.estimatedExtendedStateDerivat_n[2];

  /* Derivatives for Integrator: '<S799>/Integrator' */
  _rtXdot->Integrator_CSTATE_ar[2] =
    R44circlenoise_B.estimatedExtendedStateDerivativ[2];

  /* Derivatives for TransferFcn: '<S977>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE[0] += R44circlenoise_ConstP.pooled36[is] *
      R44circlenoise_X.TransferFcn_CSTATE[is];
  }

  for (is = 0; is <= 10; is += 2) {
    tmp = _mm_loadu_pd(&_rtXdot->TransferFcn_CSTATE[is + 1]);
    tmp_0 = _mm_loadu_pd(&R44circlenoise_X.TransferFcn_CSTATE[is]);
    _mm_storeu_pd(&_rtXdot->TransferFcn_CSTATE[is + 1], _mm_add_pd(tmp, tmp_0));
  }

  _rtXdot->TransferFcn_CSTATE[0] += R44circlenoise_B.e_j[2];

  /* End of Derivatives for TransferFcn: '<S977>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S978>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_f[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_f[0] += R44circlenoise_ConstP.pooled39[is] *
      R44circlenoise_X.TransferFcn_CSTATE_f[is];
  }

  for (is = 0; is <= 10; is += 2) {
    tmp = _mm_loadu_pd(&_rtXdot->TransferFcn_CSTATE_f[is + 1]);
    tmp_0 = _mm_loadu_pd(&R44circlenoise_X.TransferFcn_CSTATE_f[is]);
    _mm_storeu_pd(&_rtXdot->TransferFcn_CSTATE_f[is + 1], _mm_add_pd(tmp, tmp_0));
  }

  _rtXdot->TransferFcn_CSTATE_f[0] += R44circlenoise_B.e_j[2];

  /* End of Derivatives for TransferFcn: '<S978>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S979>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_a[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_a[0] += R44circlenoise_ConstP.pooled36[is] *
      R44circlenoise_X.TransferFcn_CSTATE_a[is];
  }

  for (is = 0; is <= 10; is += 2) {
    tmp = _mm_loadu_pd(&_rtXdot->TransferFcn_CSTATE_a[is + 1]);
    tmp_0 = _mm_loadu_pd(&R44circlenoise_X.TransferFcn_CSTATE_a[is]);
    _mm_storeu_pd(&_rtXdot->TransferFcn_CSTATE_a[is + 1], _mm_add_pd(tmp, tmp_0));
  }

  _rtXdot->TransferFcn_CSTATE_a[0] += R44circlenoise_B.e_j[1];

  /* End of Derivatives for TransferFcn: '<S979>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S980>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_i[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_i[0] += R44circlenoise_ConstP.pooled39[is] *
      R44circlenoise_X.TransferFcn_CSTATE_i[is];
  }

  for (is = 0; is <= 10; is += 2) {
    tmp = _mm_loadu_pd(&_rtXdot->TransferFcn_CSTATE_i[is + 1]);
    tmp_0 = _mm_loadu_pd(&R44circlenoise_X.TransferFcn_CSTATE_i[is]);
    _mm_storeu_pd(&_rtXdot->TransferFcn_CSTATE_i[is + 1], _mm_add_pd(tmp, tmp_0));
  }

  _rtXdot->TransferFcn_CSTATE_i[0] += R44circlenoise_B.e_j[1];

  /* End of Derivatives for TransferFcn: '<S980>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S981>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_n[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_n[0] += R44circlenoise_ConstP.pooled36[is] *
      R44circlenoise_X.TransferFcn_CSTATE_n[is];
  }

  for (is = 0; is <= 10; is += 2) {
    tmp = _mm_loadu_pd(&_rtXdot->TransferFcn_CSTATE_n[is + 1]);
    tmp_0 = _mm_loadu_pd(&R44circlenoise_X.TransferFcn_CSTATE_n[is]);
    _mm_storeu_pd(&_rtXdot->TransferFcn_CSTATE_n[is + 1], _mm_add_pd(tmp, tmp_0));
  }

  _rtXdot->TransferFcn_CSTATE_n[0] += R44circlenoise_B.e_j[0];

  /* End of Derivatives for TransferFcn: '<S981>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S982>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_iw[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_iw[0] += R44circlenoise_ConstP.pooled39[is] *
      R44circlenoise_X.TransferFcn_CSTATE_iw[is];
  }

  for (is = 0; is <= 10; is += 2) {
    tmp = _mm_loadu_pd(&_rtXdot->TransferFcn_CSTATE_iw[is + 1]);
    tmp_0 = _mm_loadu_pd(&R44circlenoise_X.TransferFcn_CSTATE_iw[is]);
    _mm_storeu_pd(&_rtXdot->TransferFcn_CSTATE_iw[is + 1], _mm_add_pd(tmp, tmp_0));
  }

  _rtXdot->TransferFcn_CSTATE_iw[0] += R44circlenoise_B.e_j[0];

  /* End of Derivatives for TransferFcn: '<S982>/Transfer Fcn' */

  /* Derivatives for Integrator: '<S894>/Filter' */
  _rtXdot->Filter_CSTATE_fo = R44circlenoise_B.FilterCoefficient_k;

  /* Derivatives for Integrator: '<S842>/Filter' */
  _rtXdot->Filter_CSTATE_a = R44circlenoise_B.FilterCoefficient_c;

  /* Derivatives for Integrator: '<S946>/Filter' */
  _rtXdot->Filter_CSTATE_lp = R44circlenoise_B.FilterCoefficient_ic;

  /* Derivatives for TransferFcn: '<S1172>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_c[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_c[0] += R44circlenoise_ConstP.pooled36[is] *
      R44circlenoise_X.TransferFcn_CSTATE_c[is];
  }

  for (is = 0; is <= 10; is += 2) {
    tmp = _mm_loadu_pd(&_rtXdot->TransferFcn_CSTATE_c[is + 1]);
    tmp_0 = _mm_loadu_pd(&R44circlenoise_X.TransferFcn_CSTATE_c[is]);
    _mm_storeu_pd(&_rtXdot->TransferFcn_CSTATE_c[is + 1], _mm_add_pd(tmp, tmp_0));
  }

  _rtXdot->TransferFcn_CSTATE_c[0] += R44circlenoise_B.e[1];

  /* End of Derivatives for TransferFcn: '<S1172>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S1173>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_ab[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_ab[0] += R44circlenoise_ConstP.pooled39[is] *
      R44circlenoise_X.TransferFcn_CSTATE_ab[is];
  }

  for (is = 0; is <= 10; is += 2) {
    tmp = _mm_loadu_pd(&_rtXdot->TransferFcn_CSTATE_ab[is + 1]);
    tmp_0 = _mm_loadu_pd(&R44circlenoise_X.TransferFcn_CSTATE_ab[is]);
    _mm_storeu_pd(&_rtXdot->TransferFcn_CSTATE_ab[is + 1], _mm_add_pd(tmp, tmp_0));
  }

  _rtXdot->TransferFcn_CSTATE_ab[0] += R44circlenoise_B.e[1];

  /* End of Derivatives for TransferFcn: '<S1173>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S1174>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_h[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_h[0] += R44circlenoise_ConstP.pooled36[is] *
      R44circlenoise_X.TransferFcn_CSTATE_h[is];
  }

  for (is = 0; is <= 10; is += 2) {
    tmp = _mm_loadu_pd(&_rtXdot->TransferFcn_CSTATE_h[is + 1]);
    tmp_0 = _mm_loadu_pd(&R44circlenoise_X.TransferFcn_CSTATE_h[is]);
    _mm_storeu_pd(&_rtXdot->TransferFcn_CSTATE_h[is + 1], _mm_add_pd(tmp, tmp_0));
  }

  _rtXdot->TransferFcn_CSTATE_h[0] += R44circlenoise_B.e[2];

  /* End of Derivatives for TransferFcn: '<S1174>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S1175>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_cq[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_cq[0] += R44circlenoise_ConstP.pooled39[is] *
      R44circlenoise_X.TransferFcn_CSTATE_cq[is];
  }

  for (is = 0; is <= 10; is += 2) {
    tmp = _mm_loadu_pd(&_rtXdot->TransferFcn_CSTATE_cq[is + 1]);
    tmp_0 = _mm_loadu_pd(&R44circlenoise_X.TransferFcn_CSTATE_cq[is]);
    _mm_storeu_pd(&_rtXdot->TransferFcn_CSTATE_cq[is + 1], _mm_add_pd(tmp, tmp_0));
  }

  _rtXdot->TransferFcn_CSTATE_cq[0] += R44circlenoise_B.e[2];

  /* End of Derivatives for TransferFcn: '<S1175>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S1176>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_f5[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_f5[0] += R44circlenoise_ConstP.pooled36[is] *
      R44circlenoise_X.TransferFcn_CSTATE_f5[is];
  }

  for (is = 0; is <= 10; is += 2) {
    tmp = _mm_loadu_pd(&_rtXdot->TransferFcn_CSTATE_f5[is + 1]);
    tmp_0 = _mm_loadu_pd(&R44circlenoise_X.TransferFcn_CSTATE_f5[is]);
    _mm_storeu_pd(&_rtXdot->TransferFcn_CSTATE_f5[is + 1], _mm_add_pd(tmp, tmp_0));
  }

  _rtXdot->TransferFcn_CSTATE_f5[0] += R44circlenoise_B.e[0];

  /* End of Derivatives for TransferFcn: '<S1176>/Transfer Fcn' */

  /* Derivatives for TransferFcn: '<S1177>/Transfer Fcn' */
  for (is = 0; is < 13; is++) {
    _rtXdot->TransferFcn_CSTATE_e[is] = 0.0;
    _rtXdot->TransferFcn_CSTATE_e[0] += R44circlenoise_ConstP.pooled39[is] *
      R44circlenoise_X.TransferFcn_CSTATE_e[is];
  }

  for (is = 0; is <= 10; is += 2) {
    tmp = _mm_loadu_pd(&_rtXdot->TransferFcn_CSTATE_e[is + 1]);
    tmp_0 = _mm_loadu_pd(&R44circlenoise_X.TransferFcn_CSTATE_e[is]);
    _mm_storeu_pd(&_rtXdot->TransferFcn_CSTATE_e[is + 1], _mm_add_pd(tmp, tmp_0));
  }

  _rtXdot->TransferFcn_CSTATE_e[0] += R44circlenoise_B.e[0];

  /* End of Derivatives for TransferFcn: '<S1177>/Transfer Fcn' */

  /* Derivatives for Integrator: '<S1024>/Filter' */
  _rtXdot->Filter_CSTATE_p5 = R44circlenoise_B.FilterCoefficient_km;

  /* Derivatives for Integrator: '<S1076>/Filter' */
  _rtXdot->Filter_CSTATE_k = R44circlenoise_B.FilterCoefficient_bg;

  /* Derivatives for Integrator: '<S1128>/Filter' */
  _rtXdot->Filter_CSTATE_i3 = R44circlenoise_B.FilterCoefficient_ka;

  /* Derivatives for Integrator: '<S735>/Integrator' */
  _rtXdot->Integrator_CSTATE_bp[0] = R44circlenoise_B.dx_k[0];

  /* Derivatives for Integrator: '<S737>/Integrator' */
  _rtXdot->Integrator_CSTATE_jf[0] = R44circlenoise_B.dx_fk[0];

  /* Derivatives for Integrator: '<S739>/Integrator' */
  _rtXdot->Integrator_CSTATE_c[0] = R44circlenoise_B.dx_j[0];

  /* Derivatives for Integrator: '<S745>/Integrator' */
  _rtXdot->Integrator_CSTATE_a2[0] = R44circlenoise_B.dx_cp[0];

  /* Derivatives for Integrator: '<S747>/Integrator' */
  _rtXdot->Integrator_CSTATE_bpa[0] = R44circlenoise_B.dx_c[0];

  /* Derivatives for Integrator: '<S749>/Integrator' */
  _rtXdot->Integrator_CSTATE_ow[0] = R44circlenoise_B.dx_f[0];

  /* Derivatives for Integrator: '<S735>/Integrator' */
  _rtXdot->Integrator_CSTATE_bp[1] = R44circlenoise_B.dx_k[1];

  /* Derivatives for Integrator: '<S737>/Integrator' */
  _rtXdot->Integrator_CSTATE_jf[1] = R44circlenoise_B.dx_fk[1];

  /* Derivatives for Integrator: '<S739>/Integrator' */
  _rtXdot->Integrator_CSTATE_c[1] = R44circlenoise_B.dx_j[1];

  /* Derivatives for Integrator: '<S745>/Integrator' */
  _rtXdot->Integrator_CSTATE_a2[1] = R44circlenoise_B.dx_cp[1];

  /* Derivatives for Integrator: '<S747>/Integrator' */
  _rtXdot->Integrator_CSTATE_bpa[1] = R44circlenoise_B.dx_c[1];

  /* Derivatives for Integrator: '<S749>/Integrator' */
  _rtXdot->Integrator_CSTATE_ow[1] = R44circlenoise_B.dx_f[1];

  /* Derivatives for Integrator: '<S735>/Integrator' */
  _rtXdot->Integrator_CSTATE_bp[2] = R44circlenoise_B.dx_k[2];

  /* Derivatives for Integrator: '<S737>/Integrator' */
  _rtXdot->Integrator_CSTATE_jf[2] = R44circlenoise_B.dx_fk[2];

  /* Derivatives for Integrator: '<S739>/Integrator' */
  _rtXdot->Integrator_CSTATE_c[2] = R44circlenoise_B.dx_j[2];

  /* Derivatives for Integrator: '<S745>/Integrator' */
  _rtXdot->Integrator_CSTATE_a2[2] = R44circlenoise_B.dx_cp[2];

  /* Derivatives for Integrator: '<S747>/Integrator' */
  _rtXdot->Integrator_CSTATE_bpa[2] = R44circlenoise_B.dx_c[2];

  /* Derivatives for Integrator: '<S749>/Integrator' */
  _rtXdot->Integrator_CSTATE_ow[2] = R44circlenoise_B.dx_f[2];

  /* Derivatives for Integrator: '<S268>/Filter' */
  _rtXdot->Filter_CSTATE_m = R44circlenoise_B.FilterCoefficient_cy;

  /* Derivatives for Integrator: '<S320>/Filter' */
  _rtXdot->Filter_CSTATE_lz = R44circlenoise_B.FilterCoefficient_c3;

  /* Derivatives for Integrator: '<S372>/Filter' */
  _rtXdot->Filter_CSTATE_ee = R44circlenoise_B.FilterCoefficient_p;

  /* Derivatives for Integrator: '<S273>/Integrator' */
  _rtXdot->Integrator_CSTATE_hb = R44circlenoise_ConstB.IntegralGain;

  /* Derivatives for Integrator: '<S325>/Integrator' */
  _rtXdot->Integrator_CSTATE_d1 = R44circlenoise_ConstB.IntegralGain_g;

  /* Derivatives for Integrator: '<S377>/Integrator' */
  _rtXdot->Integrator_CSTATE_b3 = R44circlenoise_ConstB.IntegralGain_b;

  /* Derivatives for Integrator: '<S847>/Integrator' */
  _rtXdot->Integrator_CSTATE_gq = R44circlenoise_B.Sum_i;

  /* Derivatives for Integrator: '<S899>/Integrator' */
  _rtXdot->Integrator_CSTATE_bb = R44circlenoise_B.Sum1_n;

  /* Derivatives for Integrator: '<S951>/Integrator' */
  _rtXdot->Integrator_CSTATE_p = R44circlenoise_B.Sum2_f;

  /* Derivatives for Integrator: '<S1029>/Integrator' */
  _rtXdot->Integrator_CSTATE_l = R44circlenoise_B.IntegralGain_g;

  /* Derivatives for Integrator: '<S1081>/Integrator' */
  _rtXdot->Integrator_CSTATE_ft = R44circlenoise_B.IntegralGain_ep;

  /* Derivatives for Integrator: '<S1133>/Integrator' */
  _rtXdot->Integrator_CSTATE_et = R44circlenoise_B.IntegralGain_g2;
}

/* Model initialize function */
void R44circlenoise_initialize(void)
{
  /* Registration code */
  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&R44circlenoise_M->solverInfo,
                          &R44circlenoise_M->Timing.simTimeStep);
    rtsiSetTPtr(&R44circlenoise_M->solverInfo, &rtmGetTPtr(R44circlenoise_M));
    rtsiSetStepSizePtr(&R44circlenoise_M->solverInfo,
                       &R44circlenoise_M->Timing.stepSize0);
    rtsiSetdXPtr(&R44circlenoise_M->solverInfo, &R44circlenoise_M->derivs);
    rtsiSetContStatesPtr(&R44circlenoise_M->solverInfo, (real_T **)
                         &R44circlenoise_M->contStates);
    rtsiSetNumContStatesPtr(&R44circlenoise_M->solverInfo,
      &R44circlenoise_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&R44circlenoise_M->solverInfo,
      &R44circlenoise_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&R44circlenoise_M->solverInfo,
      &R44circlenoise_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&R44circlenoise_M->solverInfo,
      &R44circlenoise_M->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&R44circlenoise_M->solverInfo, (boolean_T**)
      &R44circlenoise_M->contStateDisabled);
    rtsiSetErrorStatusPtr(&R44circlenoise_M->solverInfo, (&rtmGetErrorStatus
      (R44circlenoise_M)));
    rtsiSetRTModelPtr(&R44circlenoise_M->solverInfo, R44circlenoise_M);
  }

  rtsiSetSimTimeStep(&R44circlenoise_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&R44circlenoise_M->solverInfo, false);
  rtsiSetIsContModeFrozen(&R44circlenoise_M->solverInfo, false);
  R44circlenoise_M->intgData.y = R44circlenoise_M->odeY;
  R44circlenoise_M->intgData.f[0] = R44circlenoise_M->odeF[0];
  R44circlenoise_M->intgData.f[1] = R44circlenoise_M->odeF[1];
  R44circlenoise_M->intgData.f[2] = R44circlenoise_M->odeF[2];
  R44circlenoise_M->intgData.f[3] = R44circlenoise_M->odeF[3];
  R44circlenoise_M->contStates = ((X_R44circlenoise_T *) &R44circlenoise_X);
  R44circlenoise_M->contStateDisabled = ((XDis_R44circlenoise_T *)
    &R44circlenoise_XDis);
  R44circlenoise_M->Timing.tStart = (0.0);
  rtsiSetSolverData(&R44circlenoise_M->solverInfo, (void *)
                    &R44circlenoise_M->intgData);
  rtsiSetSolverName(&R44circlenoise_M->solverInfo,"ode4");
  rtmSetTPtr(R44circlenoise_M, &R44circlenoise_M->Timing.tArray[0]);
  R44circlenoise_M->Timing.stepSize0 = 0.0001;

  /* InitializeConditions for Integrator: '<S1159>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE[0] = 0.0;

  /* InitializeConditions for Integrator: '<S1162>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_g[0] = 0.0;

  /* InitializeConditions for Integrator: '<S1165>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_m[0] = 0.0;

  /* InitializeConditions for Integrator: '<S1159>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE[1] = 0.0;

  /* InitializeConditions for Integrator: '<S1162>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_g[1] = 0.0;

  /* InitializeConditions for Integrator: '<S1165>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_m[1] = 0.0;

  /* InitializeConditions for Integrator: '<S1159>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE[2] = 0.0;

  /* InitializeConditions for Integrator: '<S1162>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_g[2] = 0.0;

  /* InitializeConditions for Integrator: '<S1165>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_m[2] = 0.0;

  /* InitializeConditions for Integrator: '<S1159>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE[3] = 0.0;

  /* InitializeConditions for Integrator: '<S1162>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_g[3] = 0.0;

  /* InitializeConditions for Integrator: '<S1165>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_m[3] = 0.0;

  /* InitializeConditions for TransferFcn: '<S1176>/Transfer Fcn1' */
  R44circlenoise_X.TransferFcn1_CSTATE = 0.0;

  /* InitializeConditions for TransferFcn: '<S1172>/Transfer Fcn1' */
  R44circlenoise_X.TransferFcn1_CSTATE_f = 0.0;

  /* InitializeConditions for TransferFcn: '<S1174>/Transfer Fcn1' */
  R44circlenoise_X.TransferFcn1_CSTATE_f5 = 0.0;

  /* InitializeConditions for TransferFcn: '<S1177>/Transfer Fcn1' */
  R44circlenoise_X.TransferFcn1_CSTATE_p = 0.0;

  /* InitializeConditions for TransferFcn: '<S1173>/Transfer Fcn1' */
  R44circlenoise_X.TransferFcn1_CSTATE_m = 0.0;

  /* InitializeConditions for TransferFcn: '<S1175>/Transfer Fcn1' */
  R44circlenoise_X.TransferFcn1_CSTATE_l = 0.0;

  /* InitializeConditions for Integrator: '<S1377>/Integrator7' */
  R44circlenoise_X.Integrator7_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S1377>/Integrator9' */
  R44circlenoise_X.Integrator9_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S1377>/Integrator11' */
  R44circlenoise_X.Integrator11_CSTATE = 0.0;

  /* InitializeConditions for RandomNumber: '<S2>/White Noise' */
  R44circlenoise_DW.RandSeed = 1529675776U;
  R44circlenoise_DW.NextOutput = rt_nrand_Upu32_Yd_f_pw_snf
    (&R44circlenoise_DW.RandSeed);

  /* InitializeConditions for StateSpace: '<S985>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE[0] = 0.0;

  /* InitializeConditions for StateSpace: '<S983>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_m[0] = 0.0;

  /* InitializeConditions for StateSpace: '<S984>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_n[0] = 0.0;

  /* InitializeConditions for StateSpace: '<S1204>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_mk[0] = 0.0;

  /* InitializeConditions for StateSpace: '<S1202>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_l[0] = 0.0;

  /* InitializeConditions for StateSpace: '<S1203>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_e[0] = 0.0;

  /* InitializeConditions for StateSpace: '<S985>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE[1] = 0.0;

  /* InitializeConditions for StateSpace: '<S983>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_m[1] = 0.0;

  /* InitializeConditions for StateSpace: '<S984>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_n[1] = 0.0;

  /* InitializeConditions for StateSpace: '<S1204>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_mk[1] = 0.0;

  /* InitializeConditions for StateSpace: '<S1202>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_l[1] = 0.0;

  /* InitializeConditions for StateSpace: '<S1203>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_e[1] = 0.0;

  /* InitializeConditions for StateSpace: '<S985>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE[2] = 0.0;

  /* InitializeConditions for StateSpace: '<S983>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_m[2] = 0.0;

  /* InitializeConditions for StateSpace: '<S984>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_n[2] = 0.0;

  /* InitializeConditions for StateSpace: '<S1204>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_mk[2] = 0.0;

  /* InitializeConditions for StateSpace: '<S1202>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_l[2] = 0.0;

  /* InitializeConditions for StateSpace: '<S1203>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_e[2] = 0.0;

  /* InitializeConditions for StateSpace: '<S985>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE[3] = 0.0;

  /* InitializeConditions for StateSpace: '<S983>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_m[3] = 0.0;

  /* InitializeConditions for StateSpace: '<S984>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_n[3] = 0.0;

  /* InitializeConditions for StateSpace: '<S1204>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_mk[3] = 0.0;

  /* InitializeConditions for StateSpace: '<S1202>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_l[3] = 0.0;

  /* InitializeConditions for StateSpace: '<S1203>/State-Space' */
  R44circlenoise_X.StateSpace_CSTATE_e[3] = 0.0;

  /* InitializeConditions for Integrator: '<S1385>/Integrator6' */
  R44circlenoise_X.Integrator6_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S1385>/Integrator8' */
  R44circlenoise_X.Integrator8_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S1385>/Integrator10' */
  R44circlenoise_X.Integrator10_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S1385>/Integrator Limited2' */
  R44circlenoise_X.IntegratorLimited2_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S1385>/Integrator Limited1' */
  R44circlenoise_X.IntegratorLimited1_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S1385>/Integrator Limited' */
  R44circlenoise_X.IntegratorLimited_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S1386>/Integrator6' */
  R44circlenoise_X.Integrator6_CSTATE_d = 0.0;

  /* InitializeConditions for Integrator: '<S1386>/Integrator8' */
  R44circlenoise_X.Integrator8_CSTATE_e = 0.0;

  /* InitializeConditions for Integrator: '<S1386>/Integrator10' */
  R44circlenoise_X.Integrator10_CSTATE_j = 0.0;

  /* InitializeConditions for Integrator: '<S1386>/Integrator7' */
  R44circlenoise_X.Integrator7_CSTATE_h = 0.0;

  /* InitializeConditions for Integrator: '<S1386>/Integrator9' */
  R44circlenoise_X.Integrator9_CSTATE_a = 0.0;

  /* InitializeConditions for Integrator: '<S1386>/Integrator11' */
  R44circlenoise_X.Integrator11_CSTATE_a = 0.0;

  /* InitializeConditions for Integrator: '<S1253>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_gs = 0.0;

  /* InitializeConditions for Integrator: '<S1248>/Filter' */
  R44circlenoise_X.Filter_CSTATE = 0.0;

  /* InitializeConditions for Integrator: '<S1305>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_e = 0.0;

  /* InitializeConditions for Integrator: '<S1300>/Filter' */
  R44circlenoise_X.Filter_CSTATE_l = 0.0;

  /* InitializeConditions for Integrator: '<S1357>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_f = 0.0;

  /* InitializeConditions for Integrator: '<S1352>/Filter' */
  R44circlenoise_X.Filter_CSTATE_p = 0.0;

  /* InitializeConditions for Integrator: '<S1376>/Integrator Limited2' */
  R44circlenoise_X.IntegratorLimited2_CSTATE_b = 0.0;

  /* InitializeConditions for Integrator: '<S1376>/Integrator Limited1' */
  R44circlenoise_X.IntegratorLimited1_CSTATE_j = 0.0;

  /* InitializeConditions for Integrator: '<S1376>/Integrator Limited' */
  R44circlenoise_X.IntegratorLimited_CSTATE_o = 0.0;

  /* InitializeConditions for Integrator: '<S1377>/Integrator6' */
  R44circlenoise_X.Integrator6_CSTATE_h = 0.0;

  /* InitializeConditions for Integrator: '<S1377>/Integrator8' */
  R44circlenoise_X.Integrator8_CSTATE_f = 0.0;

  /* InitializeConditions for Integrator: '<S1377>/Integrator10' */
  R44circlenoise_X.Integrator10_CSTATE_e = 0.0;

  /* InitializeConditions for Integrator: '<S1376>/Integrator6' */
  R44circlenoise_X.Integrator6_CSTATE_h4 = 0.0;

  /* InitializeConditions for Integrator: '<S1376>/Integrator8' */
  R44circlenoise_X.Integrator8_CSTATE_g = 0.0;

  /* InitializeConditions for Integrator: '<S1376>/Integrator10' */
  R44circlenoise_X.Integrator10_CSTATE_g = 0.0;

  /* InitializeConditions for TransferFcn: '<S981>/Transfer Fcn1' */
  R44circlenoise_X.TransferFcn1_CSTATE_k = 0.0;

  /* InitializeConditions for TransferFcn: '<S979>/Transfer Fcn1' */
  R44circlenoise_X.TransferFcn1_CSTATE_pg = 0.0;

  /* InitializeConditions for TransferFcn: '<S977>/Transfer Fcn1' */
  R44circlenoise_X.TransferFcn1_CSTATE_kg = 0.0;

  /* InitializeConditions for TransferFcn: '<S982>/Transfer Fcn1' */
  R44circlenoise_X.TransferFcn1_CSTATE_d = 0.0;

  /* InitializeConditions for TransferFcn: '<S980>/Transfer Fcn1' */
  R44circlenoise_X.TransferFcn1_CSTATE_ft = 0.0;

  /* InitializeConditions for TransferFcn: '<S978>/Transfer Fcn1' */
  R44circlenoise_X.TransferFcn1_CSTATE_ks = 0.0;

  /* InitializeConditions for Integrator: '<S1382>/Integrator Limited' */
  R44circlenoise_X.IntegratorLimited_CSTATE_h = 0.0;

  /* InitializeConditions for Integrator: '<S1382>/Integrator Limited2' */
  R44circlenoise_X.IntegratorLimited2_CSTATE_m = 0.0;

  /* InitializeConditions for Integrator: '<S75>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_d = 0.0;

  /* InitializeConditions for Integrator: '<S70>/Filter' */
  R44circlenoise_X.Filter_CSTATE_e = 0.0;

  /* InitializeConditions for Integrator: '<S1382>/Integrator Limited1' */
  R44circlenoise_X.IntegratorLimited1_CSTATE_m = 0.0;

  /* InitializeConditions for Integrator: '<S127>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_h = 0.0;

  /* InitializeConditions for Integrator: '<S122>/Filter' */
  R44circlenoise_X.Filter_CSTATE_g = 0.0;

  /* InitializeConditions for Integrator: '<S179>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_eo = 0.0;

  /* InitializeConditions for Integrator: '<S174>/Filter' */
  R44circlenoise_X.Filter_CSTATE_n = 0.0;

  /* InitializeConditions for Integrator: '<S1383>/Integrator6' */
  R44circlenoise_X.Integrator6_CSTATE_p = 0.0;

  /* InitializeConditions for Integrator: '<S1383>/Integrator8' */
  R44circlenoise_X.Integrator8_CSTATE_c = 0.0;

  /* InitializeConditions for Integrator: '<S1383>/Integrator10' */
  R44circlenoise_X.Integrator10_CSTATE_h = 0.0;

  /* InitializeConditions for Integrator: '<S1382>/Integrator6' */
  R44circlenoise_X.Integrator6_CSTATE_g = 0.0;

  /* InitializeConditions for Integrator: '<S1382>/Integrator8' */
  R44circlenoise_X.Integrator8_CSTATE_cb = 0.0;

  /* InitializeConditions for Integrator: '<S1382>/Integrator10' */
  R44circlenoise_X.Integrator10_CSTATE_eg = 0.0;

  /* InitializeConditions for Integrator: '<S1383>/Integrator7' */
  R44circlenoise_X.Integrator7_CSTATE_k = 0.0;

  /* InitializeConditions for Integrator: '<S1383>/Integrator9' */
  R44circlenoise_X.Integrator9_CSTATE_a2 = 0.0;

  /* InitializeConditions for Integrator: '<S1383>/Integrator11' */
  R44circlenoise_X.Integrator11_CSTATE_e = 0.0;

  /* InitializeConditions for Integrator: '<S1379>/Integrator Limited' */
  R44circlenoise_X.IntegratorLimited_CSTATE_a = 0.0;

  /* InitializeConditions for Integrator: '<S1380>/Integrator7' */
  R44circlenoise_X.Integrator7_CSTATE_d = 0.0;

  /* InitializeConditions for Integrator: '<S1380>/Integrator9' */
  R44circlenoise_X.Integrator9_CSTATE_f = 0.0;

  /* InitializeConditions for Integrator: '<S1380>/Integrator11' */
  R44circlenoise_X.Integrator11_CSTATE_f = 0.0;

  /* InitializeConditions for Integrator: '<S609>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_i = 0.0;

  /* InitializeConditions for Integrator: '<S604>/Filter' */
  R44circlenoise_X.Filter_CSTATE_b = 0.0;

  /* InitializeConditions for Integrator: '<S661>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_mb = 0.0;

  /* InitializeConditions for Integrator: '<S656>/Filter' */
  R44circlenoise_X.Filter_CSTATE_i = 0.0;

  /* InitializeConditions for Integrator: '<S713>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_ii = 0.0;

  /* InitializeConditions for Integrator: '<S708>/Filter' */
  R44circlenoise_X.Filter_CSTATE_pu = 0.0;

  /* InitializeConditions for Integrator: '<S1379>/Integrator Limited2' */
  R44circlenoise_X.IntegratorLimited2_CSTATE_j = 0.0;

  /* InitializeConditions for Integrator: '<S448>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_kw = 0.0;

  /* InitializeConditions for Integrator: '<S443>/Filter' */
  R44circlenoise_X.Filter_CSTATE_nm = 0.0;

  /* InitializeConditions for Integrator: '<S1379>/Integrator Limited1' */
  R44circlenoise_X.IntegratorLimited1_CSTATE_i = 0.0;

  /* InitializeConditions for Integrator: '<S500>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_e5 = 0.0;

  /* InitializeConditions for Integrator: '<S495>/Filter' */
  R44circlenoise_X.Filter_CSTATE_f = 0.0;

  /* InitializeConditions for Integrator: '<S552>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_il = 0.0;

  /* InitializeConditions for Integrator: '<S547>/Filter' */
  R44circlenoise_X.Filter_CSTATE_d = 0.0;

  /* InitializeConditions for Integrator: '<S1380>/Integrator6' */
  R44circlenoise_X.Integrator6_CSTATE_o = 0.0;

  /* InitializeConditions for Integrator: '<S1380>/Integrator8' */
  R44circlenoise_X.Integrator8_CSTATE_a = 0.0;

  /* InitializeConditions for Integrator: '<S1380>/Integrator10' */
  R44circlenoise_X.Integrator10_CSTATE_b = 0.0;

  /* InitializeConditions for Integrator: '<S1379>/Integrator6' */
  R44circlenoise_X.Integrator6_CSTATE_i = 0.0;

  /* InitializeConditions for Integrator: '<S1379>/Integrator8' */
  R44circlenoise_X.Integrator8_CSTATE_cm = 0.0;

  /* InitializeConditions for Integrator: '<S1379>/Integrator10' */
  R44circlenoise_X.Integrator10_CSTATE_l = 0.0;

  /* InitializeConditions for Integrator: '<S1190>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_k[0] = 0.0;

  /* InitializeConditions for Integrator: '<S1188>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_o[0] = 0.0;

  /* InitializeConditions for Integrator: '<S766>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_n[0] = 0.0;

  /* InitializeConditions for Integrator: '<S764>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_a[0] = 0.0;

  /* InitializeConditions for Integrator: '<S203>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_a0[0] = 0.0;

  /* InitializeConditions for Integrator: '<S214>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_j[0] = 0.0;

  /* InitializeConditions for Integrator: '<S225>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_kd[0] = 0.0;

  /* InitializeConditions for Integrator: '<S32>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_eh[0] = 0.0;

  /* InitializeConditions for Integrator: '<S30>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_gf[0] = 0.0;

  /* InitializeConditions for Integrator: '<S405>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_kt[0] = 0.0;

  /* InitializeConditions for Integrator: '<S403>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_gu[0] = 0.0;

  /* InitializeConditions for Integrator: '<S777>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_b[0] = 0.0;

  /* InitializeConditions for Integrator: '<S788>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_ak[0] = 0.0;

  /* InitializeConditions for Integrator: '<S799>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_ar[0] = 0.0;

  /* InitializeConditions for Integrator: '<S1190>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_k[1] = 0.0;

  /* InitializeConditions for Integrator: '<S1188>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_o[1] = 0.0;

  /* InitializeConditions for Integrator: '<S766>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_n[1] = 0.0;

  /* InitializeConditions for Integrator: '<S764>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_a[1] = 0.0;

  /* InitializeConditions for Integrator: '<S203>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_a0[1] = 0.0;

  /* InitializeConditions for Integrator: '<S214>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_j[1] = 0.0;

  /* InitializeConditions for Integrator: '<S225>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_kd[1] = 0.0;

  /* InitializeConditions for Integrator: '<S32>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_eh[1] = 0.0;

  /* InitializeConditions for Integrator: '<S30>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_gf[1] = 0.0;

  /* InitializeConditions for Integrator: '<S405>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_kt[1] = 0.0;

  /* InitializeConditions for Integrator: '<S403>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_gu[1] = 0.0;

  /* InitializeConditions for Integrator: '<S777>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_b[1] = 0.0;

  /* InitializeConditions for Integrator: '<S788>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_ak[1] = 0.0;

  /* InitializeConditions for Integrator: '<S799>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_ar[1] = 0.0;

  /* InitializeConditions for Integrator: '<S1190>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_k[2] = 0.0;

  /* InitializeConditions for Integrator: '<S1188>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_o[2] = 0.0;

  /* InitializeConditions for Integrator: '<S766>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_n[2] = 0.0;

  /* InitializeConditions for Integrator: '<S764>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_a[2] = 0.0;

  /* InitializeConditions for Integrator: '<S203>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_a0[2] = 0.0;

  /* InitializeConditions for Integrator: '<S214>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_j[2] = 0.0;

  /* InitializeConditions for Integrator: '<S225>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_kd[2] = 0.0;

  /* InitializeConditions for Integrator: '<S32>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_eh[2] = 0.0;

  /* InitializeConditions for Integrator: '<S30>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_gf[2] = 0.0;

  /* InitializeConditions for Integrator: '<S405>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_kt[2] = 0.0;

  /* InitializeConditions for Integrator: '<S403>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_gu[2] = 0.0;

  /* InitializeConditions for Integrator: '<S777>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_b[2] = 0.0;

  /* InitializeConditions for Integrator: '<S788>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_ak[2] = 0.0;

  /* InitializeConditions for Integrator: '<S799>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_ar[2] = 0.0;

  /* InitializeConditions for Integrator: '<S894>/Filter' */
  R44circlenoise_X.Filter_CSTATE_fo = 0.0;

  /* InitializeConditions for Integrator: '<S842>/Filter' */
  R44circlenoise_X.Filter_CSTATE_a = 0.0;

  /* InitializeConditions for Integrator: '<S946>/Filter' */
  R44circlenoise_X.Filter_CSTATE_lp = 0.0;

  /* InitializeConditions for TransferFcn: '<S977>/Transfer Fcn' */
  memset(&R44circlenoise_X.TransferFcn_CSTATE[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S978>/Transfer Fcn' */
  memset(&R44circlenoise_X.TransferFcn_CSTATE_f[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S979>/Transfer Fcn' */
  memset(&R44circlenoise_X.TransferFcn_CSTATE_a[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S980>/Transfer Fcn' */
  memset(&R44circlenoise_X.TransferFcn_CSTATE_i[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S981>/Transfer Fcn' */
  memset(&R44circlenoise_X.TransferFcn_CSTATE_n[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S982>/Transfer Fcn' */
  memset(&R44circlenoise_X.TransferFcn_CSTATE_iw[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S1172>/Transfer Fcn' */
  memset(&R44circlenoise_X.TransferFcn_CSTATE_c[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S1173>/Transfer Fcn' */
  memset(&R44circlenoise_X.TransferFcn_CSTATE_ab[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S1174>/Transfer Fcn' */
  memset(&R44circlenoise_X.TransferFcn_CSTATE_h[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S1175>/Transfer Fcn' */
  memset(&R44circlenoise_X.TransferFcn_CSTATE_cq[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S1176>/Transfer Fcn' */
  memset(&R44circlenoise_X.TransferFcn_CSTATE_f5[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for TransferFcn: '<S1177>/Transfer Fcn' */
  memset(&R44circlenoise_X.TransferFcn_CSTATE_e[0], 0, 13U * sizeof(real_T));

  /* InitializeConditions for Integrator: '<S1024>/Filter' */
  R44circlenoise_X.Filter_CSTATE_p5 = 0.0;

  /* InitializeConditions for Integrator: '<S1076>/Filter' */
  R44circlenoise_X.Filter_CSTATE_k = 0.0;

  /* InitializeConditions for Integrator: '<S1128>/Filter' */
  R44circlenoise_X.Filter_CSTATE_i3 = 0.0;

  /* InitializeConditions for Integrator: '<S735>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_bp[0] = 0.0;

  /* InitializeConditions for Integrator: '<S737>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_jf[0] = 0.0;

  /* InitializeConditions for Integrator: '<S739>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_c[0] = 0.0;

  /* InitializeConditions for Integrator: '<S745>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_a2[0] = 0.0;

  /* InitializeConditions for Integrator: '<S747>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_bpa[0] = 0.0;

  /* InitializeConditions for Integrator: '<S749>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_ow[0] = 0.0;

  /* InitializeConditions for Integrator: '<S735>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_bp[1] = 0.0;

  /* InitializeConditions for Integrator: '<S737>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_jf[1] = 0.0;

  /* InitializeConditions for Integrator: '<S739>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_c[1] = 0.0;

  /* InitializeConditions for Integrator: '<S745>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_a2[1] = 0.0;

  /* InitializeConditions for Integrator: '<S747>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_bpa[1] = 0.0;

  /* InitializeConditions for Integrator: '<S749>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_ow[1] = 0.0;

  /* InitializeConditions for Integrator: '<S735>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_bp[2] = 0.0;

  /* InitializeConditions for Integrator: '<S737>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_jf[2] = 0.0;

  /* InitializeConditions for Integrator: '<S739>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_c[2] = 0.0;

  /* InitializeConditions for Integrator: '<S745>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_a2[2] = 0.0;

  /* InitializeConditions for Integrator: '<S747>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_bpa[2] = 0.0;

  /* InitializeConditions for Integrator: '<S749>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_ow[2] = 0.0;

  /* InitializeConditions for Integrator: '<S268>/Filter' */
  R44circlenoise_X.Filter_CSTATE_m = 0.0;

  /* InitializeConditions for Integrator: '<S320>/Filter' */
  R44circlenoise_X.Filter_CSTATE_lz = 0.0;

  /* InitializeConditions for Integrator: '<S372>/Filter' */
  R44circlenoise_X.Filter_CSTATE_ee = 0.0;

  /* InitializeConditions for Integrator: '<S273>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_hb = 0.0;

  /* InitializeConditions for Integrator: '<S325>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_d1 = 0.0;

  /* InitializeConditions for Integrator: '<S377>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_b3 = 0.0;

  /* InitializeConditions for Integrator: '<S847>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_gq = 0.0;

  /* InitializeConditions for Integrator: '<S899>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_bb = 0.0;

  /* InitializeConditions for Integrator: '<S951>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_p = 0.0;

  /* InitializeConditions for Integrator: '<S1029>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_l = 0.0;

  /* InitializeConditions for Integrator: '<S1081>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_ft = 0.0;

  /* InitializeConditions for Integrator: '<S1133>/Integrator' */
  R44circlenoise_X.Integrator_CSTATE_et = 0.0;
}

/* Model terminate function */
void R44circlenoise_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
