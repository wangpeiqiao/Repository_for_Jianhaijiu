#include <stdio.h>
#include <stdlib.h>

int main(int argc,char *argv[]) {
    FILE *read_fp = NULL;
    FILE *write_fp = NULL;
    if (argc != 3)
    {   
        fprintf(stderr,"Usage : ./a.out <src_filename> <dst_filename>\n"); 
        exit(-1);
    }   
    
    read_fp = fopen(argv[1],"r");
    if (read_fp == NULL)
    {   
        fprintf(stderr,"fopen failed %s.\n", argv[1]);  
        exit(-1);
    }
    write_fp = fopen(argv[2],"w+");
    if (write_fp == NULL)
    {   
        fprintf(stderr,"fopen failed %s.\n", argv[2]);  
        exit(-1);
    }   

    char ch = fgetc(read_fp); 
    while (ch != EOF) {
        fputc(ch, write_fp);
        ch = fgetc(read_fp);
    }

    fclose(write_fp);
    fclose(read_fp);

    return 0;
}
