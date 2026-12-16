#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_3862507630673684426);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5677242580691917632);
void car_H_mod_fun(double *state, double *out_3735765895274565586);
void car_f_fun(double *state, double dt, double *out_8696445099963132009);
void car_F_fun(double *state, double dt, double *out_7408464854855424581);
void car_h_25(double *state, double *unused, double *out_1430354129289793373);
void car_H_25(double *state, double *unused, double *out_2860457150935562606);
void car_h_24(double *state, double *unused, double *out_5919895462701392736);
void car_H_24(double *state, double *unused, double *out_697468447866760530);
void car_h_30(double *state, double *unused, double *out_4378080119645278334);
void car_H_30(double *state, double *unused, double *out_342124192428313979);
void car_h_26(double *state, double *unused, double *out_623593148015567311);
void car_H_26(double *state, double *unused, double *out_6601960469809618830);
void car_h_27(double *state, double *unused, double *out_8988276562449603306);
void car_H_27(double *state, double *unused, double *out_2516887504228738890);
void car_h_29(double *state, double *unused, double *out_2687632284909597374);
void car_H_29(double *state, double *unused, double *out_168107151886078205);
void car_h_28(double *state, double *unused, double *out_8290723710183806573);
void car_H_28(double *state, double *unused, double *out_4914291865183452369);
void car_h_31(double *state, double *unused, double *out_5907425636227985832);
void car_H_31(double *state, double *unused, double *out_7228168572042970306);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}