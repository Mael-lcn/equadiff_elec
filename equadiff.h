
//TAU
//pour rc
float tau_rc(float, float);

//pour rl
float tau_lr(float, float);


float getArg(va_list args);


// temp pour uc donner
float equaRC_charge(float, float, double, ...);


// uc au cour du temp
float charge_uc_de_t(float, float, double, ...);


// temp pour val donner
float equaRC_charge_ic_ou_il_decharge(float, float, double, ...);


// ic au cour du temp
float charge_ic_de_t_OU_decharge_ul_de_t(float, float, double, ...);

// il au cour du temp
float charge_il_de_t(float, float, double, ...);

float charge_ul_de_t_OU_decharge_uc_de_t(float, float, double, ...);

// temp pour val donner
float equaRL_charge_ul_OU_uc_decharge(float, float, double, ...);

float decharge_ic_de_t(float, float, double, ...);

float decharge_ul_de_t(float, float, double, ...);