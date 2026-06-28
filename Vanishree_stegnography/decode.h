#ifndef DECODE_H
#define DECODE_H
#include "types.h"
#include <stdio.h>

typedef struct _DecodeInfo
{
    char *stego_fname;
    FILE *fptr_stego;

    char dest_fname[20];
    FILE *fptr_dest;
    char output_fname[50];
}DecodeInfo;

/*Read_and_validate_decode_args*/
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/*Decode_open_files*/
Status decode_open_files(DecodeInfo *decInfo);

/*Do Decoding*/
Status do_decoding(DecodeInfo *decInfo);

/*Skip Bmp header*/
Status skip_bmp_header(FILE *stego);

/*Decode magic string*/
Status decode_magic_string(FILE *stego ,char *magic_string);

char lsb_to_byte(char *buffer);

int lsb_to_size(char * buffer );

/*Decode extension size*/
Status decode_extn_size(FILE *stego, int * extn_size);


Status decode_extn(FILE *stego, char *extn, int extn_size);

Status decode_sec_file_size(FILE *stego, int *file_size);

Status decode_sec_data(FILE * stego, FILE * dest, int file_size);

#endif

