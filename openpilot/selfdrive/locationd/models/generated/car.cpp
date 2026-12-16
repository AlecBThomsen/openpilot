#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_3862507630673684426) {
   out_3862507630673684426[0] = delta_x[0] + nom_x[0];
   out_3862507630673684426[1] = delta_x[1] + nom_x[1];
   out_3862507630673684426[2] = delta_x[2] + nom_x[2];
   out_3862507630673684426[3] = delta_x[3] + nom_x[3];
   out_3862507630673684426[4] = delta_x[4] + nom_x[4];
   out_3862507630673684426[5] = delta_x[5] + nom_x[5];
   out_3862507630673684426[6] = delta_x[6] + nom_x[6];
   out_3862507630673684426[7] = delta_x[7] + nom_x[7];
   out_3862507630673684426[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5677242580691917632) {
   out_5677242580691917632[0] = -nom_x[0] + true_x[0];
   out_5677242580691917632[1] = -nom_x[1] + true_x[1];
   out_5677242580691917632[2] = -nom_x[2] + true_x[2];
   out_5677242580691917632[3] = -nom_x[3] + true_x[3];
   out_5677242580691917632[4] = -nom_x[4] + true_x[4];
   out_5677242580691917632[5] = -nom_x[5] + true_x[5];
   out_5677242580691917632[6] = -nom_x[6] + true_x[6];
   out_5677242580691917632[7] = -nom_x[7] + true_x[7];
   out_5677242580691917632[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3735765895274565586) {
   out_3735765895274565586[0] = 1.0;
   out_3735765895274565586[1] = 0.0;
   out_3735765895274565586[2] = 0.0;
   out_3735765895274565586[3] = 0.0;
   out_3735765895274565586[4] = 0.0;
   out_3735765895274565586[5] = 0.0;
   out_3735765895274565586[6] = 0.0;
   out_3735765895274565586[7] = 0.0;
   out_3735765895274565586[8] = 0.0;
   out_3735765895274565586[9] = 0.0;
   out_3735765895274565586[10] = 1.0;
   out_3735765895274565586[11] = 0.0;
   out_3735765895274565586[12] = 0.0;
   out_3735765895274565586[13] = 0.0;
   out_3735765895274565586[14] = 0.0;
   out_3735765895274565586[15] = 0.0;
   out_3735765895274565586[16] = 0.0;
   out_3735765895274565586[17] = 0.0;
   out_3735765895274565586[18] = 0.0;
   out_3735765895274565586[19] = 0.0;
   out_3735765895274565586[20] = 1.0;
   out_3735765895274565586[21] = 0.0;
   out_3735765895274565586[22] = 0.0;
   out_3735765895274565586[23] = 0.0;
   out_3735765895274565586[24] = 0.0;
   out_3735765895274565586[25] = 0.0;
   out_3735765895274565586[26] = 0.0;
   out_3735765895274565586[27] = 0.0;
   out_3735765895274565586[28] = 0.0;
   out_3735765895274565586[29] = 0.0;
   out_3735765895274565586[30] = 1.0;
   out_3735765895274565586[31] = 0.0;
   out_3735765895274565586[32] = 0.0;
   out_3735765895274565586[33] = 0.0;
   out_3735765895274565586[34] = 0.0;
   out_3735765895274565586[35] = 0.0;
   out_3735765895274565586[36] = 0.0;
   out_3735765895274565586[37] = 0.0;
   out_3735765895274565586[38] = 0.0;
   out_3735765895274565586[39] = 0.0;
   out_3735765895274565586[40] = 1.0;
   out_3735765895274565586[41] = 0.0;
   out_3735765895274565586[42] = 0.0;
   out_3735765895274565586[43] = 0.0;
   out_3735765895274565586[44] = 0.0;
   out_3735765895274565586[45] = 0.0;
   out_3735765895274565586[46] = 0.0;
   out_3735765895274565586[47] = 0.0;
   out_3735765895274565586[48] = 0.0;
   out_3735765895274565586[49] = 0.0;
   out_3735765895274565586[50] = 1.0;
   out_3735765895274565586[51] = 0.0;
   out_3735765895274565586[52] = 0.0;
   out_3735765895274565586[53] = 0.0;
   out_3735765895274565586[54] = 0.0;
   out_3735765895274565586[55] = 0.0;
   out_3735765895274565586[56] = 0.0;
   out_3735765895274565586[57] = 0.0;
   out_3735765895274565586[58] = 0.0;
   out_3735765895274565586[59] = 0.0;
   out_3735765895274565586[60] = 1.0;
   out_3735765895274565586[61] = 0.0;
   out_3735765895274565586[62] = 0.0;
   out_3735765895274565586[63] = 0.0;
   out_3735765895274565586[64] = 0.0;
   out_3735765895274565586[65] = 0.0;
   out_3735765895274565586[66] = 0.0;
   out_3735765895274565586[67] = 0.0;
   out_3735765895274565586[68] = 0.0;
   out_3735765895274565586[69] = 0.0;
   out_3735765895274565586[70] = 1.0;
   out_3735765895274565586[71] = 0.0;
   out_3735765895274565586[72] = 0.0;
   out_3735765895274565586[73] = 0.0;
   out_3735765895274565586[74] = 0.0;
   out_3735765895274565586[75] = 0.0;
   out_3735765895274565586[76] = 0.0;
   out_3735765895274565586[77] = 0.0;
   out_3735765895274565586[78] = 0.0;
   out_3735765895274565586[79] = 0.0;
   out_3735765895274565586[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8696445099963132009) {
   out_8696445099963132009[0] = state[0];
   out_8696445099963132009[1] = state[1];
   out_8696445099963132009[2] = state[2];
   out_8696445099963132009[3] = state[3];
   out_8696445099963132009[4] = state[4];
   out_8696445099963132009[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8696445099963132009[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8696445099963132009[7] = state[7];
   out_8696445099963132009[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7408464854855424581) {
   out_7408464854855424581[0] = 1;
   out_7408464854855424581[1] = 0;
   out_7408464854855424581[2] = 0;
   out_7408464854855424581[3] = 0;
   out_7408464854855424581[4] = 0;
   out_7408464854855424581[5] = 0;
   out_7408464854855424581[6] = 0;
   out_7408464854855424581[7] = 0;
   out_7408464854855424581[8] = 0;
   out_7408464854855424581[9] = 0;
   out_7408464854855424581[10] = 1;
   out_7408464854855424581[11] = 0;
   out_7408464854855424581[12] = 0;
   out_7408464854855424581[13] = 0;
   out_7408464854855424581[14] = 0;
   out_7408464854855424581[15] = 0;
   out_7408464854855424581[16] = 0;
   out_7408464854855424581[17] = 0;
   out_7408464854855424581[18] = 0;
   out_7408464854855424581[19] = 0;
   out_7408464854855424581[20] = 1;
   out_7408464854855424581[21] = 0;
   out_7408464854855424581[22] = 0;
   out_7408464854855424581[23] = 0;
   out_7408464854855424581[24] = 0;
   out_7408464854855424581[25] = 0;
   out_7408464854855424581[26] = 0;
   out_7408464854855424581[27] = 0;
   out_7408464854855424581[28] = 0;
   out_7408464854855424581[29] = 0;
   out_7408464854855424581[30] = 1;
   out_7408464854855424581[31] = 0;
   out_7408464854855424581[32] = 0;
   out_7408464854855424581[33] = 0;
   out_7408464854855424581[34] = 0;
   out_7408464854855424581[35] = 0;
   out_7408464854855424581[36] = 0;
   out_7408464854855424581[37] = 0;
   out_7408464854855424581[38] = 0;
   out_7408464854855424581[39] = 0;
   out_7408464854855424581[40] = 1;
   out_7408464854855424581[41] = 0;
   out_7408464854855424581[42] = 0;
   out_7408464854855424581[43] = 0;
   out_7408464854855424581[44] = 0;
   out_7408464854855424581[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7408464854855424581[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7408464854855424581[47] = -dt*stiffness_front*state[0]/state[1];
   out_7408464854855424581[48] = -dt*stiffness_front*state[0]/state[1];
   out_7408464854855424581[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7408464854855424581[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7408464854855424581[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7408464854855424581[52] = dt*stiffness_front*state[0]/state[1];
   out_7408464854855424581[53] = -9.8100000000000005*dt;
   out_7408464854855424581[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7408464854855424581[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7408464854855424581[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7408464854855424581[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7408464854855424581[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7408464854855424581[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7408464854855424581[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7408464854855424581[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7408464854855424581[62] = 0;
   out_7408464854855424581[63] = 0;
   out_7408464854855424581[64] = 0;
   out_7408464854855424581[65] = 0;
   out_7408464854855424581[66] = 0;
   out_7408464854855424581[67] = 0;
   out_7408464854855424581[68] = 0;
   out_7408464854855424581[69] = 0;
   out_7408464854855424581[70] = 1;
   out_7408464854855424581[71] = 0;
   out_7408464854855424581[72] = 0;
   out_7408464854855424581[73] = 0;
   out_7408464854855424581[74] = 0;
   out_7408464854855424581[75] = 0;
   out_7408464854855424581[76] = 0;
   out_7408464854855424581[77] = 0;
   out_7408464854855424581[78] = 0;
   out_7408464854855424581[79] = 0;
   out_7408464854855424581[80] = 1;
}
void h_25(double *state, double *unused, double *out_1430354129289793373) {
   out_1430354129289793373[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2860457150935562606) {
   out_2860457150935562606[0] = 0;
   out_2860457150935562606[1] = 0;
   out_2860457150935562606[2] = 0;
   out_2860457150935562606[3] = 0;
   out_2860457150935562606[4] = 0;
   out_2860457150935562606[5] = 0;
   out_2860457150935562606[6] = 1;
   out_2860457150935562606[7] = 0;
   out_2860457150935562606[8] = 0;
}
void h_24(double *state, double *unused, double *out_5919895462701392736) {
   out_5919895462701392736[0] = state[4];
   out_5919895462701392736[1] = state[5];
}
void H_24(double *state, double *unused, double *out_697468447866760530) {
   out_697468447866760530[0] = 0;
   out_697468447866760530[1] = 0;
   out_697468447866760530[2] = 0;
   out_697468447866760530[3] = 0;
   out_697468447866760530[4] = 1;
   out_697468447866760530[5] = 0;
   out_697468447866760530[6] = 0;
   out_697468447866760530[7] = 0;
   out_697468447866760530[8] = 0;
   out_697468447866760530[9] = 0;
   out_697468447866760530[10] = 0;
   out_697468447866760530[11] = 0;
   out_697468447866760530[12] = 0;
   out_697468447866760530[13] = 0;
   out_697468447866760530[14] = 1;
   out_697468447866760530[15] = 0;
   out_697468447866760530[16] = 0;
   out_697468447866760530[17] = 0;
}
void h_30(double *state, double *unused, double *out_4378080119645278334) {
   out_4378080119645278334[0] = state[4];
}
void H_30(double *state, double *unused, double *out_342124192428313979) {
   out_342124192428313979[0] = 0;
   out_342124192428313979[1] = 0;
   out_342124192428313979[2] = 0;
   out_342124192428313979[3] = 0;
   out_342124192428313979[4] = 1;
   out_342124192428313979[5] = 0;
   out_342124192428313979[6] = 0;
   out_342124192428313979[7] = 0;
   out_342124192428313979[8] = 0;
}
void h_26(double *state, double *unused, double *out_623593148015567311) {
   out_623593148015567311[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6601960469809618830) {
   out_6601960469809618830[0] = 0;
   out_6601960469809618830[1] = 0;
   out_6601960469809618830[2] = 0;
   out_6601960469809618830[3] = 0;
   out_6601960469809618830[4] = 0;
   out_6601960469809618830[5] = 0;
   out_6601960469809618830[6] = 0;
   out_6601960469809618830[7] = 1;
   out_6601960469809618830[8] = 0;
}
void h_27(double *state, double *unused, double *out_8988276562449603306) {
   out_8988276562449603306[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2516887504228738890) {
   out_2516887504228738890[0] = 0;
   out_2516887504228738890[1] = 0;
   out_2516887504228738890[2] = 0;
   out_2516887504228738890[3] = 1;
   out_2516887504228738890[4] = 0;
   out_2516887504228738890[5] = 0;
   out_2516887504228738890[6] = 0;
   out_2516887504228738890[7] = 0;
   out_2516887504228738890[8] = 0;
}
void h_29(double *state, double *unused, double *out_2687632284909597374) {
   out_2687632284909597374[0] = state[1];
}
void H_29(double *state, double *unused, double *out_168107151886078205) {
   out_168107151886078205[0] = 0;
   out_168107151886078205[1] = 1;
   out_168107151886078205[2] = 0;
   out_168107151886078205[3] = 0;
   out_168107151886078205[4] = 0;
   out_168107151886078205[5] = 0;
   out_168107151886078205[6] = 0;
   out_168107151886078205[7] = 0;
   out_168107151886078205[8] = 0;
}
void h_28(double *state, double *unused, double *out_8290723710183806573) {
   out_8290723710183806573[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4914291865183452369) {
   out_4914291865183452369[0] = 1;
   out_4914291865183452369[1] = 0;
   out_4914291865183452369[2] = 0;
   out_4914291865183452369[3] = 0;
   out_4914291865183452369[4] = 0;
   out_4914291865183452369[5] = 0;
   out_4914291865183452369[6] = 0;
   out_4914291865183452369[7] = 0;
   out_4914291865183452369[8] = 0;
}
void h_31(double *state, double *unused, double *out_5907425636227985832) {
   out_5907425636227985832[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7228168572042970306) {
   out_7228168572042970306[0] = 0;
   out_7228168572042970306[1] = 0;
   out_7228168572042970306[2] = 0;
   out_7228168572042970306[3] = 0;
   out_7228168572042970306[4] = 0;
   out_7228168572042970306[5] = 0;
   out_7228168572042970306[6] = 0;
   out_7228168572042970306[7] = 0;
   out_7228168572042970306[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_3862507630673684426) {
  err_fun(nom_x, delta_x, out_3862507630673684426);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5677242580691917632) {
  inv_err_fun(nom_x, true_x, out_5677242580691917632);
}
void car_H_mod_fun(double *state, double *out_3735765895274565586) {
  H_mod_fun(state, out_3735765895274565586);
}
void car_f_fun(double *state, double dt, double *out_8696445099963132009) {
  f_fun(state,  dt, out_8696445099963132009);
}
void car_F_fun(double *state, double dt, double *out_7408464854855424581) {
  F_fun(state,  dt, out_7408464854855424581);
}
void car_h_25(double *state, double *unused, double *out_1430354129289793373) {
  h_25(state, unused, out_1430354129289793373);
}
void car_H_25(double *state, double *unused, double *out_2860457150935562606) {
  H_25(state, unused, out_2860457150935562606);
}
void car_h_24(double *state, double *unused, double *out_5919895462701392736) {
  h_24(state, unused, out_5919895462701392736);
}
void car_H_24(double *state, double *unused, double *out_697468447866760530) {
  H_24(state, unused, out_697468447866760530);
}
void car_h_30(double *state, double *unused, double *out_4378080119645278334) {
  h_30(state, unused, out_4378080119645278334);
}
void car_H_30(double *state, double *unused, double *out_342124192428313979) {
  H_30(state, unused, out_342124192428313979);
}
void car_h_26(double *state, double *unused, double *out_623593148015567311) {
  h_26(state, unused, out_623593148015567311);
}
void car_H_26(double *state, double *unused, double *out_6601960469809618830) {
  H_26(state, unused, out_6601960469809618830);
}
void car_h_27(double *state, double *unused, double *out_8988276562449603306) {
  h_27(state, unused, out_8988276562449603306);
}
void car_H_27(double *state, double *unused, double *out_2516887504228738890) {
  H_27(state, unused, out_2516887504228738890);
}
void car_h_29(double *state, double *unused, double *out_2687632284909597374) {
  h_29(state, unused, out_2687632284909597374);
}
void car_H_29(double *state, double *unused, double *out_168107151886078205) {
  H_29(state, unused, out_168107151886078205);
}
void car_h_28(double *state, double *unused, double *out_8290723710183806573) {
  h_28(state, unused, out_8290723710183806573);
}
void car_H_28(double *state, double *unused, double *out_4914291865183452369) {
  H_28(state, unused, out_4914291865183452369);
}
void car_h_31(double *state, double *unused, double *out_5907425636227985832) {
  h_31(state, unused, out_5907425636227985832);
}
void car_H_31(double *state, double *unused, double *out_7228168572042970306) {
  H_31(state, unused, out_7228168572042970306);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
