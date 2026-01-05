#ifndef __PID_H
#define __PID_H

typedef struct
{
    float set_value,scale;
    float kp,ki,kd;
    float Pmax,Imax,Dmax,Umax;
}PID_InitArgStruct;

typedef struct
{
    float se,e,de;
    float p,i,d;
}PID_RuntimeArgStruct;

typedef struct
{
    PID_InitArgStruct init_arg;
    PID_RuntimeArgStruct runtime_arg;
}PID;

typedef float (*PID_DifferMethod)(float,float);

void PID_Init(PID* pid,float input_value);
float PID_Calc_Normal(PID* pid,float input_value);
float PID_Calc_Cycle(PID* pid,float input_value);
float PID_Calc_Custom(PID* pid,float input_value,PID_DifferMethod differ);
float PID_Calc_ExternalDerivative(PID* pid,float input_value,float external_derivative);

#endif
