/*Encoded in UTF-8*/

#include "PID.h"

/*计算所用宏函数*/
#define limit_in(a,M)  (a)>(float)0?             \
                            ((a)>(M)? (M):(a))  \
                        :   (-(a)>(M)?-(M):(a))
#define cycle_differ(a,b,M)  ((a)-(b)>(M)/(float)2.0)?((a)-(b)-(M)): \
                       ((a)-(b)<-(M)/(float)2.0?(a)-(b)+(M):(a)-(b))

/*简化成员访问*/
#define e pid->runtime_arg.e
#define se pid->runtime_arg.se
#define de pid->runtime_arg.de
#define p pid->runtime_arg.p
#define i pid->runtime_arg.i
#define d pid->runtime_arg.d

#define set_value pid->init_arg.set_value
#define kp pid->init_arg.kp
#define ki pid->init_arg.ki
#define kd pid->init_arg.kd
#define Pmax pid->init_arg.Pmax
#define Imax pid->init_arg.Imax
#define Dmax pid->init_arg.Dmax
#define Umax pid->init_arg.Umax
#define scale pid->init_arg.scale

/// @brief PID的初始化，在第一次计算前调用
/// @warning PID的参数初始化需直接赋值成员,此函数仅用于计算临时变量!!!
/// @param pid pid指针对象
/// @param input_value 反馈初始值,不确定可以给0
void PID_Init(PID* pid,float input_value)
{
    se=(float)0.0,e=set_value-input_value*(float)1.0,de=(float)0.0;
}
/// @brief PID输出计算,用常规方法作差
/// @param pid pid指针对象
/// @param input_value 输入反馈值
/// @return PID输出
float PID_Calc_Normal(PID* pid,float input_value)
{
    de=e;
    e=set_value-input_value;
    de=e-de;
    se+=e;
    p=limit_in(kp*e,Pmax);
    i=limit_in(ki*se,Imax);
    d=limit_in(kd*de,Dmax);
    return limit_in(p+i+d,Umax);
}
/// @brief PID输出计算,用角度作差
/// @param pid pid指针对象
/// @param input_value 输入反馈值
/// @return PID输出
float PID_Calc_Cycle(PID* pid,float input_value)
{
    de=e;
    e=cycle_differ(set_value,input_value,scale);
    de=e-de;
    se+=e;
    p=limit_in(kp*e,Pmax);
    i=limit_in(ki*se,Imax);
    d=limit_in(kd*de,Dmax);
    return limit_in(p+i+d,Umax);
}

/// @brief PID输出计算,用自定义函数作差
/// @param pid pid指针对象
/// @param input_value 输入反馈值
/// @param differ 作差函数float differ(float a,float b) ,用于计算a-b的值
/// @return PID输出
float PID_Calc_Custom(PID* pid,float input_value,PID_DifferMethod differ)
{
    de=e;
    e=differ(set_value,input_value);
    de=e-de;
    se+=e;
    p=limit_in(kp*e,Pmax);
    i=limit_in(ki*se,Imax);
    d=limit_in(kd*de,Dmax);
    return limit_in(p+i+d,Umax);
}

/// @brief PID输出计算,使用外部微分值(如陀螺仪数据)
/// @param pid pid指针对象
/// @param input_value 输入反馈值
/// @param external_derivative 外部微分值(例如陀螺仪角速度)
/// @return PID输出
float PID_Calc_ExternalDerivative(PID* pid,float input_value,float external_derivative)
{
    e=set_value-input_value;
    se+=e;
    p=limit_in(kp*e,Pmax);
    i=limit_in(ki*se,Imax);
    d=limit_in(kd*external_derivative,Dmax);
    return limit_in(p+i+d,Umax);
}

