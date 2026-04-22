#include <stdio.h>
#include<string.h>
#include "common.h"
#include "encode.h"
#include "types.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //argv[2] -> .bmp -> store argv[2] in structure encInfo->src_image_fname = argv[2];

    //argv[3] -> .txt -> encInfo->secret_fname = argv[3] -> strcpy(encInfo->extn_secret_file, strstr(argv[3], "."))

    //argv[4] -> NULL-> store "stego.bmp" in structure
        //   -> no NULL -> .bmp -> store argv[4] in structure
    
    if(strstr(argv[2],".bmp")==NULL)
    {
        printf("Picture file invalid format\n");
        return e_failure;
    }
    encInfo->src_image_fname=argv[2];
   // printf("src-image name-->%s\n",argv[2]);
    if(strstr(argv[3],".")==NULL)
    {
        printf("file format invalid(.txt)\n");
        return e_failure;
    }
    strcpy(encInfo->extn_secret_file, strstr(argv[3], "."));
    printf("extn-secret file-->%s\n",encInfo->extn_secret_file);
    encInfo->secret_fname=argv[3];
    if(argv[4]!=NULL)
    {
        encInfo->stego_image_fname=argv[4];
    }
    else{
        encInfo->stego_image_fname="stego.bmp";
    }

    return e_success;
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    //printf("opening files-src_image_fname= %s\n",encInfo->src_image_fname);
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0,SEEK_END);

    return ftell(fptr);
}

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    if((encInfo->image_capacity-54) > (strlen(MAGIC_STRING) + sizeof(int) + strlen(encInfo->extn_secret_file) + sizeof(int) + encInfo->size_secret_file )*8)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char arr[8];
    for(int i = 0; i < size; i++)
    {
        if(fread(arr, 8, 1, fptr_src_image)!=1)
            return e_failure;
        encode_byte_to_lsb(data[i], arr);

        if(fwrite(arr, 8, 1, fptr_stego_image)!=1)
            return e_failure;
    }
    return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
     return encode_data_to_image(MAGIC_STRING, strlen(MAGIC_STRING), encInfo->fptr_src_image, encInfo->fptr_stego_image);
    
}

Status do_encoding(EncodeInfo *encInfo)
{
    // open_files() == e_failure -> error -> return e_failure
    if(open_files(encInfo)==e_failure)
    {
        return e_failure;
    }
    printf("opening files completed\n");

    

    //check_capacity() == e_failure -> error -> return e_failure
    if(check_capacity(encInfo)==e_failure)
    {
        return e_failure;
    }
    printf("check capacity completed\n");

    //copy_bmp_header() == e_failure -> error -> return e_failure
    
    if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_failure)
    {
        printf("copy bmp header failed\n");
        return e_failure;
    }
    printf("copy bmp header successfull\n");

    //encode_magic_string() == e_failure -> error -> return e_failure
    if(encode_magic_string(MAGIC_STRING, encInfo)==e_failure)
    {
        printf("Error occured in encoding magic string\n");
        return e_failure;
    }
    printf("ENcoding magic string completed\n");


     if(encode_secret_file_extension_size( strlen(encInfo->extn_secret_file),encInfo)==e_failure)
     {
        printf("error in secret file extension size fun\n");
        return e_failure;
     }  
     printf("encoding of secret file extension size complete\n");

    if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo)==e_failure)
    {
        printf("error in secret file extension encoding\n");
        return e_failure;
    }
    printf("encoding of secret file extension completed\n");
    //rintf("secret file size= %ld \n",encInfo->size_secret_file);
    
    if(encode_secret_file_size( encInfo->size_secret_file,encInfo)==e_failure)
    {
        printf("error in encode secret file size\n");
        return e_failure;
    }
    printf("encoding of secret file size completed\n");

if (encode_secret_file_data(encInfo) == e_failure)
{
    printf("error in encoding secret file data\n");
    return e_failure;
}
printf("encoding of secret file data completed\n");


if( copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image)==e_failure)
{
    printf("error in copy remaining datas\n");
    return e_failure;
}
printf("encoding of remaining data completed\n");

    return e_success;
}
//copy bmb header function
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char buffer[54];
    fseek(fptr_src_image,0,SEEK_SET);

    if(fread(buffer,1,54,fptr_src_image)!=54)
    {
        printf("error in reading from fptr_src\n");
        return e_failure;
    }
    if(fwrite(buffer,1,54,fptr_dest_image)!=54)
    {
        printf("error in writing dest_fptr\n");
        return e_failure;
    }
    return e_success;

}
//encoding byte to lsb
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i = 0; i < 8; i++)
    {
 
        image_buffer[i] = image_buffer[i] & 0xFE;

        int bit = (data >> i) & 1;

        image_buffer[i] = image_buffer[i] | bit;
    }
    return e_success;
}
//encode integer to lsb
Status encode_integer_to_lsb(int data,char *image_buffer)
{
    for(int i = 0; i < 32; i++)
    {
 
        image_buffer[i] = image_buffer[i] & 0xFE;

        int bit = (data >> i) & 1;

        image_buffer[i] = image_buffer[i] | bit;
    }
    return e_success;
}
//encode secret file extension size
Status encode_secret_file_extension_size(long file_size, EncodeInfo *encInfo)
{
    char extension_size_buffer[32];
   if( fread(extension_size_buffer,32,1,encInfo->fptr_src_image)!=1)
    return e_failure;

    if(encode_integer_to_lsb(file_size,extension_size_buffer)==e_failure)
        return e_failure;
    if(fwrite(extension_size_buffer,32,1,encInfo->fptr_stego_image)!=1)
        return e_failure;
    return e_success;
}
//encode secret file extension
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    return encode_data_to_image(file_extn,strlen(file_extn),encInfo->fptr_src_image,encInfo->fptr_stego_image);
}
//encode secret file size
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{

    char extension_secret_buffer[32];
   if( fread(extension_secret_buffer,32,1,encInfo->fptr_src_image)!=1)
    return e_failure;

    if(encode_integer_to_lsb(file_size,extension_secret_buffer)==e_failure)
        return e_failure;
    if(fwrite(extension_secret_buffer,32,1,encInfo->fptr_stego_image)!=1)
        return e_failure;
    return e_success;
    
}
// encode secret file data
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    rewind(encInfo->fptr_secret);
    char buffer[encInfo->size_secret_file];
    if(fread(buffer,encInfo->size_secret_file,1,encInfo->fptr_secret)!=1)
        return e_failure;
    if(encode_data_to_image(buffer,encInfo->size_secret_file,encInfo->fptr_src_image, encInfo->fptr_stego_image)==e_failure)
    {
        return e_failure;
    }
    return e_success;

}
//function for copying remaining image data upto eof
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while(fread(&ch,1,1,fptr_src)==1)
    {
        if(fwrite(&ch,1,1,fptr_dest)!=1)
            return e_failure;
    }
    return e_success;
}
