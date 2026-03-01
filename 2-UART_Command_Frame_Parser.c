#include <stdio.h>

typedef enum
{
    cmd_led = 0x01,
    cmd_motor = 0x02,
    cmd_sensor = 0x03
}commands_specs;

typedef struct
{
    unsigned int led_id;
    unsigned int state;
}led_command;

typedef struct
{
    unsigned int speed;
    unsigned int direction;
}motor_command;

typedef struct
{
    unsigned int sensor_id;
}sensor_command;

typedef union
{
    led_command led;
    motor_command motor;
    sensor_command sensor;
}payload;

typedef struct
{
    commands_specs specs;
    payload pl;
}Frame;

unsigned int checksum(unsigned int *frame);
void execute(Frame *cmd);
unsigned int parser(unsigned int *frame, Frame *cmd);

int main(void)
{
    unsigned int led_frame[8]   = {0xAA, 0x01, 0x02, 0x01, 0, 0, 0, 0x55};
    unsigned int motor_frame[8] = {0xAA, 0x02, 0xDC, 0x05, 0x01, 0, 0, 0x55};
    unsigned int sens_frame[8]  = {0xAA, 0x03, 0x04, 0, 0, 0, 0, 0x55};

    led_frame[6]   = checksum(led_frame);
    motor_frame[6] = checksum(motor_frame);
    sens_frame[6]  = checksum(sens_frame);

    Frame cmd;

    if(parser(led_frame, &cmd))
        execute(&cmd);

    if(parser(motor_frame, &cmd))
        execute(&cmd);

    if(parser(sens_frame, &cmd))
        execute(&cmd);

    return 0;
}

unsigned int checksum(unsigned int *frame)
{
    unsigned int checksum = 0;

    for(int i = 0; i <= 5; i++)
        checksum ^= frame[i];
    
    return checksum;
}

unsigned int parser(unsigned int *frame, Frame *cmd)
{
    if(frame[0] != 0xAA || frame[7] != 0x55)
        return (0);
    
    if(frame[6] != checksum(frame))
        return (0);
    
    cmd -> specs = frame[1];

    switch(cmd -> specs)
    {
        case cmd_led:
            cmd -> pl.led.led_id = frame[2];
            cmd -> pl.led.state= frame[3];
            break;
        
        case cmd_motor:
            cmd -> pl.motor.speed = (unsigned int)(frame[2] | (frame[3] << 8));
            cmd -> pl.motor.direction = frame[4];
            break;
        
        case cmd_sensor:
            cmd->pl.sensor.sensor_id = frame[2];
            break;

        default:
            return (0);
    }
    return (1);
}

void execute(Frame *cmd)
{
    switch(cmd->specs)
    {
        case cmd_led:
            printf("LED %d is %s\n", cmd->pl.led.led_id, cmd->pl.led.state ? "ON" : "OFF");
            break;

        case cmd_motor:
            printf("Motor Speed = %d , Direction = %s\n", cmd->pl.motor.speed, cmd->pl.motor.direction ? "CCW" : "CW");
            break;

        case cmd_sensor:
            printf("Read Sensor %d\n", cmd->pl.sensor.sensor_id);
            break;
    }
}
