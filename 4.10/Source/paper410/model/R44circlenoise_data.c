/*
 * File: R44circlenoise_data.c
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

/* Invariant block signals (default storage) */
const ConstB_R44circlenoise_T R44circlenoise_ConstB = {
  0.0,                                 /* '<S199>/Sum' */
  0.0,                                 /* '<S266>/Derivative Gain' */
  0.0,                                 /* '<S270>/Integral Gain' */
  0.0,                                 /* '<S199>/Sum1' */
  0.0,                                 /* '<S318>/Derivative Gain' */
  0.0,                                 /* '<S322>/Integral Gain' */
  0.0,                                 /* '<S199>/Sum2' */
  0.0,                                 /* '<S370>/Derivative Gain' */
  0.0                                  /* '<S374>/Integral Gain' */
};

/* Constant parameters (default storage) */
const ConstP_R44circlenoise_T R44circlenoise_ConstP = {
  /* Pooled Parameter (Expression: c_Theta_1)
   * Referenced by:
   *   '<S773>/Constant4'
   *   '<S1197>/Constant4'
   */
  { 2.0, 0.0, 0.0, 0.0, 2.0, 0.0, 0.0, 0.0, 2.0 },

  /* Pooled Parameter (Expression: [0 4*w_Theta_o;1/5.445e-3 6*w_Theta_o^2; 0 4*w_Theta_o^3;0 w_Theta_o^4];)
   * Referenced by:
   *   '<S983>/State-Space'
   *   '<S985>/State-Space'
   *   '<S1202>/State-Space'
   *   '<S1204>/State-Space'
   */
  { 183.65472910927457, 40.0, 600.0, 4000.0, 10000.0 },

  /* Pooled Parameter (Expression: [0 4*w_Theta_o;1/1.089e-2 6*w_Theta_o^2; 0 4*w_Theta_o^3;0 w_Theta_o^4];)
   * Referenced by:
   *   '<S984>/State-Space'
   *   '<S1203>/State-Space'
   */
  { 91.827364554637285, 40.0, 600.0, 4000.0, 10000.0 },

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S977>/Transfer Fcn'
   *   '<S979>/Transfer Fcn'
   *   '<S981>/Transfer Fcn'
   *   '<S1172>/Transfer Fcn'
   *   '<S1174>/Transfer Fcn'
   *   '<S1176>/Transfer Fcn'
   */
  { -1584.0405034333589, -705373.89521094738, -9.2648942161529943E+7,
    -3.5152132464389443E+9, -3.81511196370902E+10, -1.180613548947917E+11,
    -1.0404063221703018E+11, -2.6070356060116261E+10, -1.8494004543661885E+9,
    -3.6570080126482226E+7, -190132.03417084159, -197.1626794880824,
    0.041864773858493125 },

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S977>/Transfer Fcn'
   *   '<S979>/Transfer Fcn'
   *   '<S981>/Transfer Fcn'
   *   '<S1172>/Transfer Fcn'
   *   '<S1174>/Transfer Fcn'
   *   '<S1176>/Transfer Fcn'
   */
  { 79.764804004144764, 84089.47883909574, 1.9587035083639976E+7,
    1.1660302466502552E+9, 1.8582240224182404E+10, 8.1118238985993866E+10,
    9.8260775189315048E+10, 3.3263939225591282E+10, 3.152861623378583E+9,
    8.297262881085676E+7, 581696.33091638156, 903.49440900077593,
    0.0089499168746841155 },

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S978>/Transfer Fcn'
   *   '<S980>/Transfer Fcn'
   *   '<S982>/Transfer Fcn'
   *   '<S1173>/Transfer Fcn'
   *   '<S1175>/Transfer Fcn'
   *   '<S1177>/Transfer Fcn'
   */
  { -6788.7421171273872, -7.18814545033554E+6, -1.8974967586084659E+9,
    -1.3765366681388797E+11, -2.8157336257080308E+12, -1.6356486535820502E+13,
    -2.7034277603963574E+13, -1.2715779702085191E+13, -1.6999528925742839E+12,
    -6.4279151727636131E+10, -6.7548021926723409E+8, -1.849146873374487E+6,
    -1004.7545726038353 },

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S978>/Transfer Fcn'
   *   '<S980>/Transfer Fcn'
   *   '<S982>/Transfer Fcn'
   *   '<S1173>/Transfer Fcn'
   *   '<S1175>/Transfer Fcn'
   *   '<S1177>/Transfer Fcn'
   */
  { -6.0331436413903143E+6, -7.6668302670367851E+9, -2.1311462071200715E+12,
    -1.5734557891576241E+14, -3.238848377765532E+15, -1.8857412968733928E+16,
    -3.1193892623857436E+16, -1.4676770695282848E+16, -1.9623343235725865E+15,
    -7.4203445909249078E+13, -7.79781882196445E+11, -2.1346878612491724E+9,
    -1.159909226959062E+6 },

  /* Pooled Parameter (Mixed Expressions)
   * Referenced by:
   *   '<S983>/State-Space'
   *   '<S984>/State-Space'
   *   '<S985>/State-Space'
   *   '<S1202>/State-Space'
   *   '<S1203>/State-Space'
   *   '<S1204>/State-Space'
   */
  { 1U, 0U, 1U, 2U, 3U }
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
