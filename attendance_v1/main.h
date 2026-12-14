#ifndef _MAIN_H_
#define _MAIN_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int employeeID;
    int line_num_attendance;
    int line_num_register;
    int salary;
    char status[10];
    char name[50];
    char timestamp_in[20];
    char timestamp_out[20];
} User;

#endif // _MAIN_H_
