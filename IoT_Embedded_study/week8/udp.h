#ifndef __UDP_H_
#define __UDP_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define END_MESS "stop transmission!!!"

typedef struct
{
    char file_name[20]; //文件名
    char file_data[100]; //文件内容
    int file_size; //文件内容大小
} packet_t;

#endif