#include "DMP_Port.h"

#define MPU6050_hI2C    hi2c2
#define SCL_W(X)        HAL_GPIO_WritePin(MPU6050_SCL_GPIO_Port,MPU6050_SCL_Pin,(GPIO_PinState)(X))
#define SDA_W(X)        HAL_GPIO_WritePin(MPU6050_SDA_GPIO_Port,MPU6050_SDA_Pin,(GPIO_PinState)(X))
#define SDA_R(X)        HAL_GPIO_ReadPin(MPU6050_SDA_GPIO_Port,MPU6050_SDA_Pin)


void i2c_delay(void)
{
    for(uint32_t i=0;i<100;i++);
}

void i2c_start(void)
{
    SDA_W(1);        //SDA线高电平，这里就是配置了对应的GPIO管脚输出高电平而已
    SCL_W(1);
    i2c_delay();        //需要保证你的SDA线高电平一段时间，如下面SDA=0，这不延时的话，直接变成0
    SDA_W(0);
    i2c_delay();
    SCL_W(0);
    i2c_delay();
}
void i2c_stop(void)
{
    SDA_W(0);        //SDA线低电平，这里就是配置了对应的GPIO管脚输出高电平而已
    SCL_W(1);
    i2c_delay();         //需要保证你的SDA线高电平一段时间，如下面SDA=0，这不延时的话，直接变成0
    SDA_W(1);
}
uint8_t i2c_wait_ack(void)
{
    uint8_t r;
    SDA_W(1);        //CPU释放总线
    i2c_delay();        
    SCL_W(1);        //cpu驱动SCL=1，此时器件会返回ACK信号
    i2c_delay();
    if(SDA_R())    //CPU读取SDA线状态
    {
        r = 1;
    }
    else
    {
        r = 0; 
    }
    SCL_W(0);
    i2c_delay();
    return r;
}
void i2c_ack(void)
{
    SDA_W(0);    //cpu驱动SDA=0
    i2c_delay();
    SCL_W(1);    //产生一个高电平时钟
    i2c_delay();
    SCL_W(0);
    i2c_delay();
    SDA_W(1);    //cpu释放总线
}
void i2c_nack(void)
{
    SDA_W(1);    //cpu驱动SDA=1
    i2c_delay();
    SCL_W(1);    //产生一个高电平时钟
    i2c_delay();
    SCL_W(0);
    i2c_delay();
}
void i2c_send_byte(uint8_t byte)
{
    uint8_t i;
    /*先发送字节的高bit*/
    for(i=0;i<8;i++)
    {
        if(byte & 0x80)
        {
            SDA_W(1);
        }
        else
        {
            SDA_W(0);
        }
        i2c_delay();
        SCL_W(1);
        i2c_delay();
        SCL_W(0);
        if(i == 7)
        {
            SDA_W(1);    //释放总线
        }
        byte <<= 1;//左移一个bit
        i2c_delay();
    }
}
uint8_t i2c_read_byte(void)
{
    uint8_t i;
    uint8_t value = 0;
    /*读取到第一个bit为数据的bit7*/
    for(i = 0;i<8;i++)
    {
        value <<= 1;
        SCL_W(1);
        i2c_delay();
        if(SDA_R())
        {
            value++;
        }
        SCL_W(0);
        i2c_delay();
    }
    return value;
}

short i2c_read(unsigned char slave_addr, unsigned char reg_addr,
                     unsigned char length, unsigned char *data)
{
    uint16_t i;
    /* 采用串行EEPROM随即读取指令序列，连续读取若干字节 */
    /* 第1步：发起I2C总线启动信号 */
	i2c_start();
    
    /*第2步，发起控制字节，高7bit是地址，bit0是读写控制位，0表示写，1表示读*/
    i2c_send_byte((slave_addr<<1) | 0 );	/* 此处是写指令 */
 
    /* 第3步：等待ACK */
	if (i2c_wait_ack() != 0)
	{
		goto cmd_fail;	/* 无应答 */
	}
 
    /* 第4步：发送字节地址 */
	i2c_send_byte(reg_addr);
	
	/* 第5步：等待ACK */
	if (i2c_wait_ack() != 0)
	{
		goto cmd_fail;	/* 无应答 */
	}
    /* 第6步：重新启动I2C总线。前面的代码的目的向设备传送地址，下面开始读取数据 */
	i2c_start();
	
	/* 第7步：发起控制字节，高7bit是地址，bit0是读写控制位，0表示写，1表示读 */
	i2c_send_byte((slave_addr<<1) | 1);	/* 此处是读指令 */
	
	/* 第8步：发送ACK */
	if (i2c_wait_ack() != 0)
	{
		goto cmd_fail;	/* 器件无应答 */
	}	
	
    /* 第9步：循环读取数据 */
	for (i = 0; i < length; i++)
	{
		data[i] = i2c_read_byte();	/* 读1个字节 */
		
		/* 每读完1个字节后，需要发送Ack， 最后一个字节不需要Ack，发Nack */
		if (i != length - 1)
		{
			i2c_ack();	/* 中间字节读完后，CPU产生ACK信号(驱动SDA = 0) */
		}
		else
		{
			i2c_nack();	/* 最后1个字节读完后，CPU产生NACK信号(驱动SDA = 1) */
		}
	}
	/* 发送I2C总线停止信号 */
	i2c_stop();
	return 0;	/* 执行成功 */
 
cmd_fail: /* 命令执行失败后，切记发送停止信号，避免影响I2C总线上其他设备 */
	/* 发送I2C总线停止信号 */
	i2c_stop();
	return -1;
}
short i2c_write(unsigned char slave_addr, unsigned char reg_addr,
                unsigned char length, unsigned char const *data)
{
    uint16_t i;
    /* 采用串行EEPROM随即读取指令序列，连续读取若干字节 */
    /* 第1步：发起I2C总线启动信号 */
	i2c_start();
    
    /*第2步，发起控制字节，高7bit是地址，bit0是读写控制位，0表示写，1表示读*/
    i2c_send_byte((slave_addr<<1) | 0 );	/* 此处是写指令 */
 
    /* 第3步：等待ACK */
	if (i2c_wait_ack() != 0)
	{
		goto cmd_fail;	/* 无应答 */
	}
 
    /* 第4步：发送字节地址 */
	i2c_send_byte(reg_addr);
	
	/* 第5步：等待ACK */
	if (i2c_wait_ack() != 0)
	{
		goto cmd_fail;	/* 无应答 */
	}
	
    /* 第6步：循环写入数据 */
	for (i = 0; i < length; i++)
	{
		i2c_send_byte(data[i]);	/* 读1个字节 */
		
		/* 每写完1个字节后，需要读取Ack*/
        if(i2c_wait_ack() != 0)
        {
            goto cmd_fail;
        }
	}
	/* 发送I2C总线停止信号 */
	i2c_stop();
	return 0;	/* 执行成功 */
 
cmd_fail: /* 命令执行失败后，切记发送停止信号，避免影响I2C总线上其他设备 */
	/* 发送I2C总线停止信号 */
	i2c_stop();
	return -1;
}
/*软件i2c参考文档：https://blog.csdn.net/qq_43460068/article/details/122409361*/
