#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_5986531168315407032) {
   out_5986531168315407032[0] = delta_x[0] + nom_x[0];
   out_5986531168315407032[1] = delta_x[1] + nom_x[1];
   out_5986531168315407032[2] = delta_x[2] + nom_x[2];
   out_5986531168315407032[3] = delta_x[3] + nom_x[3];
   out_5986531168315407032[4] = delta_x[4] + nom_x[4];
   out_5986531168315407032[5] = delta_x[5] + nom_x[5];
   out_5986531168315407032[6] = delta_x[6] + nom_x[6];
   out_5986531168315407032[7] = delta_x[7] + nom_x[7];
   out_5986531168315407032[8] = delta_x[8] + nom_x[8];
   out_5986531168315407032[9] = delta_x[9] + nom_x[9];
   out_5986531168315407032[10] = delta_x[10] + nom_x[10];
   out_5986531168315407032[11] = delta_x[11] + nom_x[11];
   out_5986531168315407032[12] = delta_x[12] + nom_x[12];
   out_5986531168315407032[13] = delta_x[13] + nom_x[13];
   out_5986531168315407032[14] = delta_x[14] + nom_x[14];
   out_5986531168315407032[15] = delta_x[15] + nom_x[15];
   out_5986531168315407032[16] = delta_x[16] + nom_x[16];
   out_5986531168315407032[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4474266627660801438) {
   out_4474266627660801438[0] = -nom_x[0] + true_x[0];
   out_4474266627660801438[1] = -nom_x[1] + true_x[1];
   out_4474266627660801438[2] = -nom_x[2] + true_x[2];
   out_4474266627660801438[3] = -nom_x[3] + true_x[3];
   out_4474266627660801438[4] = -nom_x[4] + true_x[4];
   out_4474266627660801438[5] = -nom_x[5] + true_x[5];
   out_4474266627660801438[6] = -nom_x[6] + true_x[6];
   out_4474266627660801438[7] = -nom_x[7] + true_x[7];
   out_4474266627660801438[8] = -nom_x[8] + true_x[8];
   out_4474266627660801438[9] = -nom_x[9] + true_x[9];
   out_4474266627660801438[10] = -nom_x[10] + true_x[10];
   out_4474266627660801438[11] = -nom_x[11] + true_x[11];
   out_4474266627660801438[12] = -nom_x[12] + true_x[12];
   out_4474266627660801438[13] = -nom_x[13] + true_x[13];
   out_4474266627660801438[14] = -nom_x[14] + true_x[14];
   out_4474266627660801438[15] = -nom_x[15] + true_x[15];
   out_4474266627660801438[16] = -nom_x[16] + true_x[16];
   out_4474266627660801438[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4071777927163479621) {
   out_4071777927163479621[0] = 1.0;
   out_4071777927163479621[1] = 0.0;
   out_4071777927163479621[2] = 0.0;
   out_4071777927163479621[3] = 0.0;
   out_4071777927163479621[4] = 0.0;
   out_4071777927163479621[5] = 0.0;
   out_4071777927163479621[6] = 0.0;
   out_4071777927163479621[7] = 0.0;
   out_4071777927163479621[8] = 0.0;
   out_4071777927163479621[9] = 0.0;
   out_4071777927163479621[10] = 0.0;
   out_4071777927163479621[11] = 0.0;
   out_4071777927163479621[12] = 0.0;
   out_4071777927163479621[13] = 0.0;
   out_4071777927163479621[14] = 0.0;
   out_4071777927163479621[15] = 0.0;
   out_4071777927163479621[16] = 0.0;
   out_4071777927163479621[17] = 0.0;
   out_4071777927163479621[18] = 0.0;
   out_4071777927163479621[19] = 1.0;
   out_4071777927163479621[20] = 0.0;
   out_4071777927163479621[21] = 0.0;
   out_4071777927163479621[22] = 0.0;
   out_4071777927163479621[23] = 0.0;
   out_4071777927163479621[24] = 0.0;
   out_4071777927163479621[25] = 0.0;
   out_4071777927163479621[26] = 0.0;
   out_4071777927163479621[27] = 0.0;
   out_4071777927163479621[28] = 0.0;
   out_4071777927163479621[29] = 0.0;
   out_4071777927163479621[30] = 0.0;
   out_4071777927163479621[31] = 0.0;
   out_4071777927163479621[32] = 0.0;
   out_4071777927163479621[33] = 0.0;
   out_4071777927163479621[34] = 0.0;
   out_4071777927163479621[35] = 0.0;
   out_4071777927163479621[36] = 0.0;
   out_4071777927163479621[37] = 0.0;
   out_4071777927163479621[38] = 1.0;
   out_4071777927163479621[39] = 0.0;
   out_4071777927163479621[40] = 0.0;
   out_4071777927163479621[41] = 0.0;
   out_4071777927163479621[42] = 0.0;
   out_4071777927163479621[43] = 0.0;
   out_4071777927163479621[44] = 0.0;
   out_4071777927163479621[45] = 0.0;
   out_4071777927163479621[46] = 0.0;
   out_4071777927163479621[47] = 0.0;
   out_4071777927163479621[48] = 0.0;
   out_4071777927163479621[49] = 0.0;
   out_4071777927163479621[50] = 0.0;
   out_4071777927163479621[51] = 0.0;
   out_4071777927163479621[52] = 0.0;
   out_4071777927163479621[53] = 0.0;
   out_4071777927163479621[54] = 0.0;
   out_4071777927163479621[55] = 0.0;
   out_4071777927163479621[56] = 0.0;
   out_4071777927163479621[57] = 1.0;
   out_4071777927163479621[58] = 0.0;
   out_4071777927163479621[59] = 0.0;
   out_4071777927163479621[60] = 0.0;
   out_4071777927163479621[61] = 0.0;
   out_4071777927163479621[62] = 0.0;
   out_4071777927163479621[63] = 0.0;
   out_4071777927163479621[64] = 0.0;
   out_4071777927163479621[65] = 0.0;
   out_4071777927163479621[66] = 0.0;
   out_4071777927163479621[67] = 0.0;
   out_4071777927163479621[68] = 0.0;
   out_4071777927163479621[69] = 0.0;
   out_4071777927163479621[70] = 0.0;
   out_4071777927163479621[71] = 0.0;
   out_4071777927163479621[72] = 0.0;
   out_4071777927163479621[73] = 0.0;
   out_4071777927163479621[74] = 0.0;
   out_4071777927163479621[75] = 0.0;
   out_4071777927163479621[76] = 1.0;
   out_4071777927163479621[77] = 0.0;
   out_4071777927163479621[78] = 0.0;
   out_4071777927163479621[79] = 0.0;
   out_4071777927163479621[80] = 0.0;
   out_4071777927163479621[81] = 0.0;
   out_4071777927163479621[82] = 0.0;
   out_4071777927163479621[83] = 0.0;
   out_4071777927163479621[84] = 0.0;
   out_4071777927163479621[85] = 0.0;
   out_4071777927163479621[86] = 0.0;
   out_4071777927163479621[87] = 0.0;
   out_4071777927163479621[88] = 0.0;
   out_4071777927163479621[89] = 0.0;
   out_4071777927163479621[90] = 0.0;
   out_4071777927163479621[91] = 0.0;
   out_4071777927163479621[92] = 0.0;
   out_4071777927163479621[93] = 0.0;
   out_4071777927163479621[94] = 0.0;
   out_4071777927163479621[95] = 1.0;
   out_4071777927163479621[96] = 0.0;
   out_4071777927163479621[97] = 0.0;
   out_4071777927163479621[98] = 0.0;
   out_4071777927163479621[99] = 0.0;
   out_4071777927163479621[100] = 0.0;
   out_4071777927163479621[101] = 0.0;
   out_4071777927163479621[102] = 0.0;
   out_4071777927163479621[103] = 0.0;
   out_4071777927163479621[104] = 0.0;
   out_4071777927163479621[105] = 0.0;
   out_4071777927163479621[106] = 0.0;
   out_4071777927163479621[107] = 0.0;
   out_4071777927163479621[108] = 0.0;
   out_4071777927163479621[109] = 0.0;
   out_4071777927163479621[110] = 0.0;
   out_4071777927163479621[111] = 0.0;
   out_4071777927163479621[112] = 0.0;
   out_4071777927163479621[113] = 0.0;
   out_4071777927163479621[114] = 1.0;
   out_4071777927163479621[115] = 0.0;
   out_4071777927163479621[116] = 0.0;
   out_4071777927163479621[117] = 0.0;
   out_4071777927163479621[118] = 0.0;
   out_4071777927163479621[119] = 0.0;
   out_4071777927163479621[120] = 0.0;
   out_4071777927163479621[121] = 0.0;
   out_4071777927163479621[122] = 0.0;
   out_4071777927163479621[123] = 0.0;
   out_4071777927163479621[124] = 0.0;
   out_4071777927163479621[125] = 0.0;
   out_4071777927163479621[126] = 0.0;
   out_4071777927163479621[127] = 0.0;
   out_4071777927163479621[128] = 0.0;
   out_4071777927163479621[129] = 0.0;
   out_4071777927163479621[130] = 0.0;
   out_4071777927163479621[131] = 0.0;
   out_4071777927163479621[132] = 0.0;
   out_4071777927163479621[133] = 1.0;
   out_4071777927163479621[134] = 0.0;
   out_4071777927163479621[135] = 0.0;
   out_4071777927163479621[136] = 0.0;
   out_4071777927163479621[137] = 0.0;
   out_4071777927163479621[138] = 0.0;
   out_4071777927163479621[139] = 0.0;
   out_4071777927163479621[140] = 0.0;
   out_4071777927163479621[141] = 0.0;
   out_4071777927163479621[142] = 0.0;
   out_4071777927163479621[143] = 0.0;
   out_4071777927163479621[144] = 0.0;
   out_4071777927163479621[145] = 0.0;
   out_4071777927163479621[146] = 0.0;
   out_4071777927163479621[147] = 0.0;
   out_4071777927163479621[148] = 0.0;
   out_4071777927163479621[149] = 0.0;
   out_4071777927163479621[150] = 0.0;
   out_4071777927163479621[151] = 0.0;
   out_4071777927163479621[152] = 1.0;
   out_4071777927163479621[153] = 0.0;
   out_4071777927163479621[154] = 0.0;
   out_4071777927163479621[155] = 0.0;
   out_4071777927163479621[156] = 0.0;
   out_4071777927163479621[157] = 0.0;
   out_4071777927163479621[158] = 0.0;
   out_4071777927163479621[159] = 0.0;
   out_4071777927163479621[160] = 0.0;
   out_4071777927163479621[161] = 0.0;
   out_4071777927163479621[162] = 0.0;
   out_4071777927163479621[163] = 0.0;
   out_4071777927163479621[164] = 0.0;
   out_4071777927163479621[165] = 0.0;
   out_4071777927163479621[166] = 0.0;
   out_4071777927163479621[167] = 0.0;
   out_4071777927163479621[168] = 0.0;
   out_4071777927163479621[169] = 0.0;
   out_4071777927163479621[170] = 0.0;
   out_4071777927163479621[171] = 1.0;
   out_4071777927163479621[172] = 0.0;
   out_4071777927163479621[173] = 0.0;
   out_4071777927163479621[174] = 0.0;
   out_4071777927163479621[175] = 0.0;
   out_4071777927163479621[176] = 0.0;
   out_4071777927163479621[177] = 0.0;
   out_4071777927163479621[178] = 0.0;
   out_4071777927163479621[179] = 0.0;
   out_4071777927163479621[180] = 0.0;
   out_4071777927163479621[181] = 0.0;
   out_4071777927163479621[182] = 0.0;
   out_4071777927163479621[183] = 0.0;
   out_4071777927163479621[184] = 0.0;
   out_4071777927163479621[185] = 0.0;
   out_4071777927163479621[186] = 0.0;
   out_4071777927163479621[187] = 0.0;
   out_4071777927163479621[188] = 0.0;
   out_4071777927163479621[189] = 0.0;
   out_4071777927163479621[190] = 1.0;
   out_4071777927163479621[191] = 0.0;
   out_4071777927163479621[192] = 0.0;
   out_4071777927163479621[193] = 0.0;
   out_4071777927163479621[194] = 0.0;
   out_4071777927163479621[195] = 0.0;
   out_4071777927163479621[196] = 0.0;
   out_4071777927163479621[197] = 0.0;
   out_4071777927163479621[198] = 0.0;
   out_4071777927163479621[199] = 0.0;
   out_4071777927163479621[200] = 0.0;
   out_4071777927163479621[201] = 0.0;
   out_4071777927163479621[202] = 0.0;
   out_4071777927163479621[203] = 0.0;
   out_4071777927163479621[204] = 0.0;
   out_4071777927163479621[205] = 0.0;
   out_4071777927163479621[206] = 0.0;
   out_4071777927163479621[207] = 0.0;
   out_4071777927163479621[208] = 0.0;
   out_4071777927163479621[209] = 1.0;
   out_4071777927163479621[210] = 0.0;
   out_4071777927163479621[211] = 0.0;
   out_4071777927163479621[212] = 0.0;
   out_4071777927163479621[213] = 0.0;
   out_4071777927163479621[214] = 0.0;
   out_4071777927163479621[215] = 0.0;
   out_4071777927163479621[216] = 0.0;
   out_4071777927163479621[217] = 0.0;
   out_4071777927163479621[218] = 0.0;
   out_4071777927163479621[219] = 0.0;
   out_4071777927163479621[220] = 0.0;
   out_4071777927163479621[221] = 0.0;
   out_4071777927163479621[222] = 0.0;
   out_4071777927163479621[223] = 0.0;
   out_4071777927163479621[224] = 0.0;
   out_4071777927163479621[225] = 0.0;
   out_4071777927163479621[226] = 0.0;
   out_4071777927163479621[227] = 0.0;
   out_4071777927163479621[228] = 1.0;
   out_4071777927163479621[229] = 0.0;
   out_4071777927163479621[230] = 0.0;
   out_4071777927163479621[231] = 0.0;
   out_4071777927163479621[232] = 0.0;
   out_4071777927163479621[233] = 0.0;
   out_4071777927163479621[234] = 0.0;
   out_4071777927163479621[235] = 0.0;
   out_4071777927163479621[236] = 0.0;
   out_4071777927163479621[237] = 0.0;
   out_4071777927163479621[238] = 0.0;
   out_4071777927163479621[239] = 0.0;
   out_4071777927163479621[240] = 0.0;
   out_4071777927163479621[241] = 0.0;
   out_4071777927163479621[242] = 0.0;
   out_4071777927163479621[243] = 0.0;
   out_4071777927163479621[244] = 0.0;
   out_4071777927163479621[245] = 0.0;
   out_4071777927163479621[246] = 0.0;
   out_4071777927163479621[247] = 1.0;
   out_4071777927163479621[248] = 0.0;
   out_4071777927163479621[249] = 0.0;
   out_4071777927163479621[250] = 0.0;
   out_4071777927163479621[251] = 0.0;
   out_4071777927163479621[252] = 0.0;
   out_4071777927163479621[253] = 0.0;
   out_4071777927163479621[254] = 0.0;
   out_4071777927163479621[255] = 0.0;
   out_4071777927163479621[256] = 0.0;
   out_4071777927163479621[257] = 0.0;
   out_4071777927163479621[258] = 0.0;
   out_4071777927163479621[259] = 0.0;
   out_4071777927163479621[260] = 0.0;
   out_4071777927163479621[261] = 0.0;
   out_4071777927163479621[262] = 0.0;
   out_4071777927163479621[263] = 0.0;
   out_4071777927163479621[264] = 0.0;
   out_4071777927163479621[265] = 0.0;
   out_4071777927163479621[266] = 1.0;
   out_4071777927163479621[267] = 0.0;
   out_4071777927163479621[268] = 0.0;
   out_4071777927163479621[269] = 0.0;
   out_4071777927163479621[270] = 0.0;
   out_4071777927163479621[271] = 0.0;
   out_4071777927163479621[272] = 0.0;
   out_4071777927163479621[273] = 0.0;
   out_4071777927163479621[274] = 0.0;
   out_4071777927163479621[275] = 0.0;
   out_4071777927163479621[276] = 0.0;
   out_4071777927163479621[277] = 0.0;
   out_4071777927163479621[278] = 0.0;
   out_4071777927163479621[279] = 0.0;
   out_4071777927163479621[280] = 0.0;
   out_4071777927163479621[281] = 0.0;
   out_4071777927163479621[282] = 0.0;
   out_4071777927163479621[283] = 0.0;
   out_4071777927163479621[284] = 0.0;
   out_4071777927163479621[285] = 1.0;
   out_4071777927163479621[286] = 0.0;
   out_4071777927163479621[287] = 0.0;
   out_4071777927163479621[288] = 0.0;
   out_4071777927163479621[289] = 0.0;
   out_4071777927163479621[290] = 0.0;
   out_4071777927163479621[291] = 0.0;
   out_4071777927163479621[292] = 0.0;
   out_4071777927163479621[293] = 0.0;
   out_4071777927163479621[294] = 0.0;
   out_4071777927163479621[295] = 0.0;
   out_4071777927163479621[296] = 0.0;
   out_4071777927163479621[297] = 0.0;
   out_4071777927163479621[298] = 0.0;
   out_4071777927163479621[299] = 0.0;
   out_4071777927163479621[300] = 0.0;
   out_4071777927163479621[301] = 0.0;
   out_4071777927163479621[302] = 0.0;
   out_4071777927163479621[303] = 0.0;
   out_4071777927163479621[304] = 1.0;
   out_4071777927163479621[305] = 0.0;
   out_4071777927163479621[306] = 0.0;
   out_4071777927163479621[307] = 0.0;
   out_4071777927163479621[308] = 0.0;
   out_4071777927163479621[309] = 0.0;
   out_4071777927163479621[310] = 0.0;
   out_4071777927163479621[311] = 0.0;
   out_4071777927163479621[312] = 0.0;
   out_4071777927163479621[313] = 0.0;
   out_4071777927163479621[314] = 0.0;
   out_4071777927163479621[315] = 0.0;
   out_4071777927163479621[316] = 0.0;
   out_4071777927163479621[317] = 0.0;
   out_4071777927163479621[318] = 0.0;
   out_4071777927163479621[319] = 0.0;
   out_4071777927163479621[320] = 0.0;
   out_4071777927163479621[321] = 0.0;
   out_4071777927163479621[322] = 0.0;
   out_4071777927163479621[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5636537382799590617) {
   out_5636537382799590617[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5636537382799590617[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5636537382799590617[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5636537382799590617[3] = dt*state[12] + state[3];
   out_5636537382799590617[4] = dt*state[13] + state[4];
   out_5636537382799590617[5] = dt*state[14] + state[5];
   out_5636537382799590617[6] = state[6];
   out_5636537382799590617[7] = state[7];
   out_5636537382799590617[8] = state[8];
   out_5636537382799590617[9] = state[9];
   out_5636537382799590617[10] = state[10];
   out_5636537382799590617[11] = state[11];
   out_5636537382799590617[12] = state[12];
   out_5636537382799590617[13] = state[13];
   out_5636537382799590617[14] = state[14];
   out_5636537382799590617[15] = state[15];
   out_5636537382799590617[16] = state[16];
   out_5636537382799590617[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5978680882278889589) {
   out_5978680882278889589[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5978680882278889589[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5978680882278889589[2] = 0;
   out_5978680882278889589[3] = 0;
   out_5978680882278889589[4] = 0;
   out_5978680882278889589[5] = 0;
   out_5978680882278889589[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5978680882278889589[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5978680882278889589[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5978680882278889589[9] = 0;
   out_5978680882278889589[10] = 0;
   out_5978680882278889589[11] = 0;
   out_5978680882278889589[12] = 0;
   out_5978680882278889589[13] = 0;
   out_5978680882278889589[14] = 0;
   out_5978680882278889589[15] = 0;
   out_5978680882278889589[16] = 0;
   out_5978680882278889589[17] = 0;
   out_5978680882278889589[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5978680882278889589[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5978680882278889589[20] = 0;
   out_5978680882278889589[21] = 0;
   out_5978680882278889589[22] = 0;
   out_5978680882278889589[23] = 0;
   out_5978680882278889589[24] = 0;
   out_5978680882278889589[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5978680882278889589[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5978680882278889589[27] = 0;
   out_5978680882278889589[28] = 0;
   out_5978680882278889589[29] = 0;
   out_5978680882278889589[30] = 0;
   out_5978680882278889589[31] = 0;
   out_5978680882278889589[32] = 0;
   out_5978680882278889589[33] = 0;
   out_5978680882278889589[34] = 0;
   out_5978680882278889589[35] = 0;
   out_5978680882278889589[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5978680882278889589[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5978680882278889589[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5978680882278889589[39] = 0;
   out_5978680882278889589[40] = 0;
   out_5978680882278889589[41] = 0;
   out_5978680882278889589[42] = 0;
   out_5978680882278889589[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5978680882278889589[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5978680882278889589[45] = 0;
   out_5978680882278889589[46] = 0;
   out_5978680882278889589[47] = 0;
   out_5978680882278889589[48] = 0;
   out_5978680882278889589[49] = 0;
   out_5978680882278889589[50] = 0;
   out_5978680882278889589[51] = 0;
   out_5978680882278889589[52] = 0;
   out_5978680882278889589[53] = 0;
   out_5978680882278889589[54] = 0;
   out_5978680882278889589[55] = 0;
   out_5978680882278889589[56] = 0;
   out_5978680882278889589[57] = 1;
   out_5978680882278889589[58] = 0;
   out_5978680882278889589[59] = 0;
   out_5978680882278889589[60] = 0;
   out_5978680882278889589[61] = 0;
   out_5978680882278889589[62] = 0;
   out_5978680882278889589[63] = 0;
   out_5978680882278889589[64] = 0;
   out_5978680882278889589[65] = 0;
   out_5978680882278889589[66] = dt;
   out_5978680882278889589[67] = 0;
   out_5978680882278889589[68] = 0;
   out_5978680882278889589[69] = 0;
   out_5978680882278889589[70] = 0;
   out_5978680882278889589[71] = 0;
   out_5978680882278889589[72] = 0;
   out_5978680882278889589[73] = 0;
   out_5978680882278889589[74] = 0;
   out_5978680882278889589[75] = 0;
   out_5978680882278889589[76] = 1;
   out_5978680882278889589[77] = 0;
   out_5978680882278889589[78] = 0;
   out_5978680882278889589[79] = 0;
   out_5978680882278889589[80] = 0;
   out_5978680882278889589[81] = 0;
   out_5978680882278889589[82] = 0;
   out_5978680882278889589[83] = 0;
   out_5978680882278889589[84] = 0;
   out_5978680882278889589[85] = dt;
   out_5978680882278889589[86] = 0;
   out_5978680882278889589[87] = 0;
   out_5978680882278889589[88] = 0;
   out_5978680882278889589[89] = 0;
   out_5978680882278889589[90] = 0;
   out_5978680882278889589[91] = 0;
   out_5978680882278889589[92] = 0;
   out_5978680882278889589[93] = 0;
   out_5978680882278889589[94] = 0;
   out_5978680882278889589[95] = 1;
   out_5978680882278889589[96] = 0;
   out_5978680882278889589[97] = 0;
   out_5978680882278889589[98] = 0;
   out_5978680882278889589[99] = 0;
   out_5978680882278889589[100] = 0;
   out_5978680882278889589[101] = 0;
   out_5978680882278889589[102] = 0;
   out_5978680882278889589[103] = 0;
   out_5978680882278889589[104] = dt;
   out_5978680882278889589[105] = 0;
   out_5978680882278889589[106] = 0;
   out_5978680882278889589[107] = 0;
   out_5978680882278889589[108] = 0;
   out_5978680882278889589[109] = 0;
   out_5978680882278889589[110] = 0;
   out_5978680882278889589[111] = 0;
   out_5978680882278889589[112] = 0;
   out_5978680882278889589[113] = 0;
   out_5978680882278889589[114] = 1;
   out_5978680882278889589[115] = 0;
   out_5978680882278889589[116] = 0;
   out_5978680882278889589[117] = 0;
   out_5978680882278889589[118] = 0;
   out_5978680882278889589[119] = 0;
   out_5978680882278889589[120] = 0;
   out_5978680882278889589[121] = 0;
   out_5978680882278889589[122] = 0;
   out_5978680882278889589[123] = 0;
   out_5978680882278889589[124] = 0;
   out_5978680882278889589[125] = 0;
   out_5978680882278889589[126] = 0;
   out_5978680882278889589[127] = 0;
   out_5978680882278889589[128] = 0;
   out_5978680882278889589[129] = 0;
   out_5978680882278889589[130] = 0;
   out_5978680882278889589[131] = 0;
   out_5978680882278889589[132] = 0;
   out_5978680882278889589[133] = 1;
   out_5978680882278889589[134] = 0;
   out_5978680882278889589[135] = 0;
   out_5978680882278889589[136] = 0;
   out_5978680882278889589[137] = 0;
   out_5978680882278889589[138] = 0;
   out_5978680882278889589[139] = 0;
   out_5978680882278889589[140] = 0;
   out_5978680882278889589[141] = 0;
   out_5978680882278889589[142] = 0;
   out_5978680882278889589[143] = 0;
   out_5978680882278889589[144] = 0;
   out_5978680882278889589[145] = 0;
   out_5978680882278889589[146] = 0;
   out_5978680882278889589[147] = 0;
   out_5978680882278889589[148] = 0;
   out_5978680882278889589[149] = 0;
   out_5978680882278889589[150] = 0;
   out_5978680882278889589[151] = 0;
   out_5978680882278889589[152] = 1;
   out_5978680882278889589[153] = 0;
   out_5978680882278889589[154] = 0;
   out_5978680882278889589[155] = 0;
   out_5978680882278889589[156] = 0;
   out_5978680882278889589[157] = 0;
   out_5978680882278889589[158] = 0;
   out_5978680882278889589[159] = 0;
   out_5978680882278889589[160] = 0;
   out_5978680882278889589[161] = 0;
   out_5978680882278889589[162] = 0;
   out_5978680882278889589[163] = 0;
   out_5978680882278889589[164] = 0;
   out_5978680882278889589[165] = 0;
   out_5978680882278889589[166] = 0;
   out_5978680882278889589[167] = 0;
   out_5978680882278889589[168] = 0;
   out_5978680882278889589[169] = 0;
   out_5978680882278889589[170] = 0;
   out_5978680882278889589[171] = 1;
   out_5978680882278889589[172] = 0;
   out_5978680882278889589[173] = 0;
   out_5978680882278889589[174] = 0;
   out_5978680882278889589[175] = 0;
   out_5978680882278889589[176] = 0;
   out_5978680882278889589[177] = 0;
   out_5978680882278889589[178] = 0;
   out_5978680882278889589[179] = 0;
   out_5978680882278889589[180] = 0;
   out_5978680882278889589[181] = 0;
   out_5978680882278889589[182] = 0;
   out_5978680882278889589[183] = 0;
   out_5978680882278889589[184] = 0;
   out_5978680882278889589[185] = 0;
   out_5978680882278889589[186] = 0;
   out_5978680882278889589[187] = 0;
   out_5978680882278889589[188] = 0;
   out_5978680882278889589[189] = 0;
   out_5978680882278889589[190] = 1;
   out_5978680882278889589[191] = 0;
   out_5978680882278889589[192] = 0;
   out_5978680882278889589[193] = 0;
   out_5978680882278889589[194] = 0;
   out_5978680882278889589[195] = 0;
   out_5978680882278889589[196] = 0;
   out_5978680882278889589[197] = 0;
   out_5978680882278889589[198] = 0;
   out_5978680882278889589[199] = 0;
   out_5978680882278889589[200] = 0;
   out_5978680882278889589[201] = 0;
   out_5978680882278889589[202] = 0;
   out_5978680882278889589[203] = 0;
   out_5978680882278889589[204] = 0;
   out_5978680882278889589[205] = 0;
   out_5978680882278889589[206] = 0;
   out_5978680882278889589[207] = 0;
   out_5978680882278889589[208] = 0;
   out_5978680882278889589[209] = 1;
   out_5978680882278889589[210] = 0;
   out_5978680882278889589[211] = 0;
   out_5978680882278889589[212] = 0;
   out_5978680882278889589[213] = 0;
   out_5978680882278889589[214] = 0;
   out_5978680882278889589[215] = 0;
   out_5978680882278889589[216] = 0;
   out_5978680882278889589[217] = 0;
   out_5978680882278889589[218] = 0;
   out_5978680882278889589[219] = 0;
   out_5978680882278889589[220] = 0;
   out_5978680882278889589[221] = 0;
   out_5978680882278889589[222] = 0;
   out_5978680882278889589[223] = 0;
   out_5978680882278889589[224] = 0;
   out_5978680882278889589[225] = 0;
   out_5978680882278889589[226] = 0;
   out_5978680882278889589[227] = 0;
   out_5978680882278889589[228] = 1;
   out_5978680882278889589[229] = 0;
   out_5978680882278889589[230] = 0;
   out_5978680882278889589[231] = 0;
   out_5978680882278889589[232] = 0;
   out_5978680882278889589[233] = 0;
   out_5978680882278889589[234] = 0;
   out_5978680882278889589[235] = 0;
   out_5978680882278889589[236] = 0;
   out_5978680882278889589[237] = 0;
   out_5978680882278889589[238] = 0;
   out_5978680882278889589[239] = 0;
   out_5978680882278889589[240] = 0;
   out_5978680882278889589[241] = 0;
   out_5978680882278889589[242] = 0;
   out_5978680882278889589[243] = 0;
   out_5978680882278889589[244] = 0;
   out_5978680882278889589[245] = 0;
   out_5978680882278889589[246] = 0;
   out_5978680882278889589[247] = 1;
   out_5978680882278889589[248] = 0;
   out_5978680882278889589[249] = 0;
   out_5978680882278889589[250] = 0;
   out_5978680882278889589[251] = 0;
   out_5978680882278889589[252] = 0;
   out_5978680882278889589[253] = 0;
   out_5978680882278889589[254] = 0;
   out_5978680882278889589[255] = 0;
   out_5978680882278889589[256] = 0;
   out_5978680882278889589[257] = 0;
   out_5978680882278889589[258] = 0;
   out_5978680882278889589[259] = 0;
   out_5978680882278889589[260] = 0;
   out_5978680882278889589[261] = 0;
   out_5978680882278889589[262] = 0;
   out_5978680882278889589[263] = 0;
   out_5978680882278889589[264] = 0;
   out_5978680882278889589[265] = 0;
   out_5978680882278889589[266] = 1;
   out_5978680882278889589[267] = 0;
   out_5978680882278889589[268] = 0;
   out_5978680882278889589[269] = 0;
   out_5978680882278889589[270] = 0;
   out_5978680882278889589[271] = 0;
   out_5978680882278889589[272] = 0;
   out_5978680882278889589[273] = 0;
   out_5978680882278889589[274] = 0;
   out_5978680882278889589[275] = 0;
   out_5978680882278889589[276] = 0;
   out_5978680882278889589[277] = 0;
   out_5978680882278889589[278] = 0;
   out_5978680882278889589[279] = 0;
   out_5978680882278889589[280] = 0;
   out_5978680882278889589[281] = 0;
   out_5978680882278889589[282] = 0;
   out_5978680882278889589[283] = 0;
   out_5978680882278889589[284] = 0;
   out_5978680882278889589[285] = 1;
   out_5978680882278889589[286] = 0;
   out_5978680882278889589[287] = 0;
   out_5978680882278889589[288] = 0;
   out_5978680882278889589[289] = 0;
   out_5978680882278889589[290] = 0;
   out_5978680882278889589[291] = 0;
   out_5978680882278889589[292] = 0;
   out_5978680882278889589[293] = 0;
   out_5978680882278889589[294] = 0;
   out_5978680882278889589[295] = 0;
   out_5978680882278889589[296] = 0;
   out_5978680882278889589[297] = 0;
   out_5978680882278889589[298] = 0;
   out_5978680882278889589[299] = 0;
   out_5978680882278889589[300] = 0;
   out_5978680882278889589[301] = 0;
   out_5978680882278889589[302] = 0;
   out_5978680882278889589[303] = 0;
   out_5978680882278889589[304] = 1;
   out_5978680882278889589[305] = 0;
   out_5978680882278889589[306] = 0;
   out_5978680882278889589[307] = 0;
   out_5978680882278889589[308] = 0;
   out_5978680882278889589[309] = 0;
   out_5978680882278889589[310] = 0;
   out_5978680882278889589[311] = 0;
   out_5978680882278889589[312] = 0;
   out_5978680882278889589[313] = 0;
   out_5978680882278889589[314] = 0;
   out_5978680882278889589[315] = 0;
   out_5978680882278889589[316] = 0;
   out_5978680882278889589[317] = 0;
   out_5978680882278889589[318] = 0;
   out_5978680882278889589[319] = 0;
   out_5978680882278889589[320] = 0;
   out_5978680882278889589[321] = 0;
   out_5978680882278889589[322] = 0;
   out_5978680882278889589[323] = 1;
}
void h_4(double *state, double *unused, double *out_5838841171818260209) {
   out_5838841171818260209[0] = state[6] + state[9];
   out_5838841171818260209[1] = state[7] + state[10];
   out_5838841171818260209[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_9222447761506991260) {
   out_9222447761506991260[0] = 0;
   out_9222447761506991260[1] = 0;
   out_9222447761506991260[2] = 0;
   out_9222447761506991260[3] = 0;
   out_9222447761506991260[4] = 0;
   out_9222447761506991260[5] = 0;
   out_9222447761506991260[6] = 1;
   out_9222447761506991260[7] = 0;
   out_9222447761506991260[8] = 0;
   out_9222447761506991260[9] = 1;
   out_9222447761506991260[10] = 0;
   out_9222447761506991260[11] = 0;
   out_9222447761506991260[12] = 0;
   out_9222447761506991260[13] = 0;
   out_9222447761506991260[14] = 0;
   out_9222447761506991260[15] = 0;
   out_9222447761506991260[16] = 0;
   out_9222447761506991260[17] = 0;
   out_9222447761506991260[18] = 0;
   out_9222447761506991260[19] = 0;
   out_9222447761506991260[20] = 0;
   out_9222447761506991260[21] = 0;
   out_9222447761506991260[22] = 0;
   out_9222447761506991260[23] = 0;
   out_9222447761506991260[24] = 0;
   out_9222447761506991260[25] = 1;
   out_9222447761506991260[26] = 0;
   out_9222447761506991260[27] = 0;
   out_9222447761506991260[28] = 1;
   out_9222447761506991260[29] = 0;
   out_9222447761506991260[30] = 0;
   out_9222447761506991260[31] = 0;
   out_9222447761506991260[32] = 0;
   out_9222447761506991260[33] = 0;
   out_9222447761506991260[34] = 0;
   out_9222447761506991260[35] = 0;
   out_9222447761506991260[36] = 0;
   out_9222447761506991260[37] = 0;
   out_9222447761506991260[38] = 0;
   out_9222447761506991260[39] = 0;
   out_9222447761506991260[40] = 0;
   out_9222447761506991260[41] = 0;
   out_9222447761506991260[42] = 0;
   out_9222447761506991260[43] = 0;
   out_9222447761506991260[44] = 1;
   out_9222447761506991260[45] = 0;
   out_9222447761506991260[46] = 0;
   out_9222447761506991260[47] = 1;
   out_9222447761506991260[48] = 0;
   out_9222447761506991260[49] = 0;
   out_9222447761506991260[50] = 0;
   out_9222447761506991260[51] = 0;
   out_9222447761506991260[52] = 0;
   out_9222447761506991260[53] = 0;
}
void h_10(double *state, double *unused, double *out_4654556015620660828) {
   out_4654556015620660828[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4654556015620660828[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4654556015620660828[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_436094553324443267) {
   out_436094553324443267[0] = 0;
   out_436094553324443267[1] = 9.8100000000000005*cos(state[1]);
   out_436094553324443267[2] = 0;
   out_436094553324443267[3] = 0;
   out_436094553324443267[4] = -state[8];
   out_436094553324443267[5] = state[7];
   out_436094553324443267[6] = 0;
   out_436094553324443267[7] = state[5];
   out_436094553324443267[8] = -state[4];
   out_436094553324443267[9] = 0;
   out_436094553324443267[10] = 0;
   out_436094553324443267[11] = 0;
   out_436094553324443267[12] = 1;
   out_436094553324443267[13] = 0;
   out_436094553324443267[14] = 0;
   out_436094553324443267[15] = 1;
   out_436094553324443267[16] = 0;
   out_436094553324443267[17] = 0;
   out_436094553324443267[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_436094553324443267[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_436094553324443267[20] = 0;
   out_436094553324443267[21] = state[8];
   out_436094553324443267[22] = 0;
   out_436094553324443267[23] = -state[6];
   out_436094553324443267[24] = -state[5];
   out_436094553324443267[25] = 0;
   out_436094553324443267[26] = state[3];
   out_436094553324443267[27] = 0;
   out_436094553324443267[28] = 0;
   out_436094553324443267[29] = 0;
   out_436094553324443267[30] = 0;
   out_436094553324443267[31] = 1;
   out_436094553324443267[32] = 0;
   out_436094553324443267[33] = 0;
   out_436094553324443267[34] = 1;
   out_436094553324443267[35] = 0;
   out_436094553324443267[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_436094553324443267[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_436094553324443267[38] = 0;
   out_436094553324443267[39] = -state[7];
   out_436094553324443267[40] = state[6];
   out_436094553324443267[41] = 0;
   out_436094553324443267[42] = state[4];
   out_436094553324443267[43] = -state[3];
   out_436094553324443267[44] = 0;
   out_436094553324443267[45] = 0;
   out_436094553324443267[46] = 0;
   out_436094553324443267[47] = 0;
   out_436094553324443267[48] = 0;
   out_436094553324443267[49] = 0;
   out_436094553324443267[50] = 1;
   out_436094553324443267[51] = 0;
   out_436094553324443267[52] = 0;
   out_436094553324443267[53] = 1;
}
void h_13(double *state, double *unused, double *out_6146568428799228612) {
   out_6146568428799228612[0] = state[3];
   out_6146568428799228612[1] = state[4];
   out_6146568428799228612[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6010173936174658459) {
   out_6010173936174658459[0] = 0;
   out_6010173936174658459[1] = 0;
   out_6010173936174658459[2] = 0;
   out_6010173936174658459[3] = 1;
   out_6010173936174658459[4] = 0;
   out_6010173936174658459[5] = 0;
   out_6010173936174658459[6] = 0;
   out_6010173936174658459[7] = 0;
   out_6010173936174658459[8] = 0;
   out_6010173936174658459[9] = 0;
   out_6010173936174658459[10] = 0;
   out_6010173936174658459[11] = 0;
   out_6010173936174658459[12] = 0;
   out_6010173936174658459[13] = 0;
   out_6010173936174658459[14] = 0;
   out_6010173936174658459[15] = 0;
   out_6010173936174658459[16] = 0;
   out_6010173936174658459[17] = 0;
   out_6010173936174658459[18] = 0;
   out_6010173936174658459[19] = 0;
   out_6010173936174658459[20] = 0;
   out_6010173936174658459[21] = 0;
   out_6010173936174658459[22] = 1;
   out_6010173936174658459[23] = 0;
   out_6010173936174658459[24] = 0;
   out_6010173936174658459[25] = 0;
   out_6010173936174658459[26] = 0;
   out_6010173936174658459[27] = 0;
   out_6010173936174658459[28] = 0;
   out_6010173936174658459[29] = 0;
   out_6010173936174658459[30] = 0;
   out_6010173936174658459[31] = 0;
   out_6010173936174658459[32] = 0;
   out_6010173936174658459[33] = 0;
   out_6010173936174658459[34] = 0;
   out_6010173936174658459[35] = 0;
   out_6010173936174658459[36] = 0;
   out_6010173936174658459[37] = 0;
   out_6010173936174658459[38] = 0;
   out_6010173936174658459[39] = 0;
   out_6010173936174658459[40] = 0;
   out_6010173936174658459[41] = 1;
   out_6010173936174658459[42] = 0;
   out_6010173936174658459[43] = 0;
   out_6010173936174658459[44] = 0;
   out_6010173936174658459[45] = 0;
   out_6010173936174658459[46] = 0;
   out_6010173936174658459[47] = 0;
   out_6010173936174658459[48] = 0;
   out_6010173936174658459[49] = 0;
   out_6010173936174658459[50] = 0;
   out_6010173936174658459[51] = 0;
   out_6010173936174658459[52] = 0;
   out_6010173936174658459[53] = 0;
}
void h_14(double *state, double *unused, double *out_8746614972653430743) {
   out_8746614972653430743[0] = state[6];
   out_8746614972653430743[1] = state[7];
   out_8746614972653430743[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6141507879907188060) {
   out_6141507879907188060[0] = 0;
   out_6141507879907188060[1] = 0;
   out_6141507879907188060[2] = 0;
   out_6141507879907188060[3] = 0;
   out_6141507879907188060[4] = 0;
   out_6141507879907188060[5] = 0;
   out_6141507879907188060[6] = 1;
   out_6141507879907188060[7] = 0;
   out_6141507879907188060[8] = 0;
   out_6141507879907188060[9] = 0;
   out_6141507879907188060[10] = 0;
   out_6141507879907188060[11] = 0;
   out_6141507879907188060[12] = 0;
   out_6141507879907188060[13] = 0;
   out_6141507879907188060[14] = 0;
   out_6141507879907188060[15] = 0;
   out_6141507879907188060[16] = 0;
   out_6141507879907188060[17] = 0;
   out_6141507879907188060[18] = 0;
   out_6141507879907188060[19] = 0;
   out_6141507879907188060[20] = 0;
   out_6141507879907188060[21] = 0;
   out_6141507879907188060[22] = 0;
   out_6141507879907188060[23] = 0;
   out_6141507879907188060[24] = 0;
   out_6141507879907188060[25] = 1;
   out_6141507879907188060[26] = 0;
   out_6141507879907188060[27] = 0;
   out_6141507879907188060[28] = 0;
   out_6141507879907188060[29] = 0;
   out_6141507879907188060[30] = 0;
   out_6141507879907188060[31] = 0;
   out_6141507879907188060[32] = 0;
   out_6141507879907188060[33] = 0;
   out_6141507879907188060[34] = 0;
   out_6141507879907188060[35] = 0;
   out_6141507879907188060[36] = 0;
   out_6141507879907188060[37] = 0;
   out_6141507879907188060[38] = 0;
   out_6141507879907188060[39] = 0;
   out_6141507879907188060[40] = 0;
   out_6141507879907188060[41] = 0;
   out_6141507879907188060[42] = 0;
   out_6141507879907188060[43] = 0;
   out_6141507879907188060[44] = 1;
   out_6141507879907188060[45] = 0;
   out_6141507879907188060[46] = 0;
   out_6141507879907188060[47] = 0;
   out_6141507879907188060[48] = 0;
   out_6141507879907188060[49] = 0;
   out_6141507879907188060[50] = 0;
   out_6141507879907188060[51] = 0;
   out_6141507879907188060[52] = 0;
   out_6141507879907188060[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_5986531168315407032) {
  err_fun(nom_x, delta_x, out_5986531168315407032);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4474266627660801438) {
  inv_err_fun(nom_x, true_x, out_4474266627660801438);
}
void pose_H_mod_fun(double *state, double *out_4071777927163479621) {
  H_mod_fun(state, out_4071777927163479621);
}
void pose_f_fun(double *state, double dt, double *out_5636537382799590617) {
  f_fun(state,  dt, out_5636537382799590617);
}
void pose_F_fun(double *state, double dt, double *out_5978680882278889589) {
  F_fun(state,  dt, out_5978680882278889589);
}
void pose_h_4(double *state, double *unused, double *out_5838841171818260209) {
  h_4(state, unused, out_5838841171818260209);
}
void pose_H_4(double *state, double *unused, double *out_9222447761506991260) {
  H_4(state, unused, out_9222447761506991260);
}
void pose_h_10(double *state, double *unused, double *out_4654556015620660828) {
  h_10(state, unused, out_4654556015620660828);
}
void pose_H_10(double *state, double *unused, double *out_436094553324443267) {
  H_10(state, unused, out_436094553324443267);
}
void pose_h_13(double *state, double *unused, double *out_6146568428799228612) {
  h_13(state, unused, out_6146568428799228612);
}
void pose_H_13(double *state, double *unused, double *out_6010173936174658459) {
  H_13(state, unused, out_6010173936174658459);
}
void pose_h_14(double *state, double *unused, double *out_8746614972653430743) {
  h_14(state, unused, out_8746614972653430743);
}
void pose_H_14(double *state, double *unused, double *out_6141507879907188060) {
  H_14(state, unused, out_6141507879907188060);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
