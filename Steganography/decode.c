#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"decode.h"
#include"common.h"

#define MAGIC_STRING "#*"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(argv[2]!=NULL)
    {
        decInfo->stego_fname=argv[2];
        if(strstr(decInfo->stego_fname,".bmp")!=NULL)
        {
            if(argv[3]!=NULL)
            {
                strcpy(decInfo->output_fname,argv[3]);
            }
            else
            {
                strcpy(decInfo->output_fname,"decoded");
            }
            return e_success;
        }
    }
    return e_failure;
}
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_fname,"r");

    if(decInfo->fptr_stego_image==NULL)
    {
        perror("fopen");
        return e_failure;
    }
    return e_success;
}
Status skip_bmp_header(FILE *fptr_stego_image)
{
    fseek(fptr_stego_image,54,SEEK_SET);
    return e_success;
}
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char image_buffer[8];
    char decode_magic[3];

    for(int i=0;i<strlen(magic_string);i++)
    {
        fread(image_buffer,8,1,decInfo->fptr_stego_image);
        decode_lsb_to_byte(&decode_magic[i],image_buffer);
    }
    decode_magic[strlen(magic_string)]='\0';

    if(strcmp(decode_magic,magic_string)==0)
    {
        return e_success;
    }
    return e_failure;
}
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    fread(image_buffer,32,1,decInfo->fptr_stego_image);
    int size;
    decode_lsb_to_size(&size,image_buffer);

     printf("Decoded extn size = %d\n", size);
    decInfo->extn_size=size;
    
    return e_success;
}
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char image_buffer[8];
    for(int i=0;i<decInfo->extn_size;i++)
    {
        fread(image_buffer,8,1,decInfo->fptr_stego_image);
        decode_lsb_to_byte(&decInfo->extn_secret_file[i],image_buffer);
    }
    decInfo->extn_secret_file[decInfo->extn_size]='\0';
    strcat(decInfo->output_fname,decInfo->extn_secret_file);
    decInfo->fptr_output=fopen(decInfo->output_fname,"w");
    if(decInfo->fptr_output==NULL)
    {
        return e_failure;
    }
    return e_success;
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    fread(image_buffer,32,1,decInfo->fptr_stego_image);
    int size;
    decode_lsb_to_size(&size,image_buffer);

    decInfo->size_output_file=size;
    return e_success;
}
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char ch;

    for(int i=0;i<decInfo->size_output_file;i++)
    {
        fread(image_buffer,8,1,decInfo->fptr_stego_image);
        decode_lsb_to_byte(&ch,image_buffer);
        fputc(ch,decInfo->fptr_output);
    }
    return e_success;
}
Status decode_lsb_to_byte(char *data, char *image_buffer)
{
    *data=0;
    for(int i=0;i<8;i++)
{
    *data=(*data<<1) | (image_buffer[i] & 1);
}
return e_success;
}
Status decode_lsb_to_size(int *size, char *image_buffer)
{
    *size=0;
    for(int i=0;i<32;i++)
    {
        *size=(*size<<1) | (image_buffer[i] & 1);
    }
    return e_success;
}
Status do_decoding(DecodeInfo *decInfo)
{
    if(open_decode_files(decInfo)==e_failure)
    return e_failure;

    skip_bmp_header(decInfo->fptr_stego_image);
    if(decode_magic_string(MAGIC_STRING,decInfo)==e_failure)
    {
        printf("magic string missmatch\n");
        return e_failure;
    }
    decode_secret_file_extn_size(decInfo);
    printf("extn_size = %d\n", decInfo->extn_size);
    decode_secret_file_extn(decInfo);
    decode_secret_file_size(decInfo);
      printf("file_size = %ld\n", decInfo->size_output_file);
    decode_secret_file_data(decInfo);

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);
    return e_success;
}

