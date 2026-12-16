#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5986531168315407032);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4474266627660801438);
void pose_H_mod_fun(double *state, double *out_4071777927163479621);
void pose_f_fun(double *state, double dt, double *out_5636537382799590617);
void pose_F_fun(double *state, double dt, double *out_5978680882278889589);
void pose_h_4(double *state, double *unused, double *out_5838841171818260209);
void pose_H_4(double *state, double *unused, double *out_9222447761506991260);
void pose_h_10(double *state, double *unused, double *out_4654556015620660828);
void pose_H_10(double *state, double *unused, double *out_436094553324443267);
void pose_h_13(double *state, double *unused, double *out_6146568428799228612);
void pose_H_13(double *state, double *unused, double *out_6010173936174658459);
void pose_h_14(double *state, double *unused, double *out_8746614972653430743);
void pose_H_14(double *state, double *unused, double *out_6141507879907188060);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}