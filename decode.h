#ifndef DECODE_H
#define DECODE_H
#include "types.h"
#include<stdio.h>


#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

//structure for decoding
typedef struct _DecodeInfo
{
    //bmp image info
    char *stego_image_fname;
    FILE *fptr_stego_image;

    //secret file info
    char *secret_fname;
    FILE *fptr_secret;
    char extn_secret_file[MAX_FILE_SUFFIX];
    char secret_data[MAX_SECRET_BUF_SIZE];
    int size_secret_data;
    char secret_file_name[100];
    int secret_file_extn_size;


}DecodeInfo;

//read and validate function
Status read_and_validate_decode_args(char* argv[],DecodeInfo *decInfo);
//decoding function
Status do_decoding(DecodeInfo *decInfo);
//open file function
Status open_files_decode(DecodeInfo *decInfo);
//magic string decodinng function
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);
//decoding data from image function
Status decode_data_from_image(const char *data, int size, FILE *fptr_stego_image);
//decode byte from lsb function
int decode_byte_from_lsb(char *arr);
//decoding secret file extension
Status decode_secret_file_extension_size( DecodeInfo *decInfo);
//decode integer from lsb
int decode_integer_from_lsb(char *arr);
//decode secret file extension
Status decode_secret_file_extn( DecodeInfo *decInfo);
//decode data size 
Status decode_data_size(DecodeInfo *decInfo);
//decode string from lsb
Status decode_string_from_lsb(DecodeInfo *decInfo);
#endif