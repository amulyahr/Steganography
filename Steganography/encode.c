#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#define MAGIC_STRING "#*"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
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

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0,SEEK_END); // Find the size of secret file data
    uint size=ftell(fptr);// return secret file size
    rewind(fptr);
    return size;
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //step 1 -> check the source file having .bmp or not
              //no -> return e_failure
              //yes -> encInfo -> src_image_fname = src;
              char *extn;
              extn=strstr(argv[2],".bmp");
              if(extn!=NULL && strcmp(extn,".bmp")==0)
              {
                encInfo->src_image_fname=argv[2];
              }
              else
              {
                return e_failure;
              }
    // step 2 -> check secret file having (.)extn is there or not
                // no -> return e_failure
                //yes -> encInfo -> secret_fname = secret and store extn also
                extn=strchr(argv[3],'.');

                if(extn!=NULL)
                {
                    encInfo->secret_fname=argv[3];
                    strcpy(encInfo->extn_secret_file,extn);
                }
                else
                {
                    return e_failure;
                }
    // step 3 -> encInfo ->stego_image_fname = "stego.bmp"
                if(argv[4]!=NULL)
                {
                   encInfo->stego_image_fname=argv[4];
                }
                else
                {
                   encInfo->stego_image_fname="stego.bmp"; 
                }
                return e_success;

    //return e_success;
}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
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

Status check_capacity(EncodeInfo *encInfo)
{
    //step1 -> enc_Info -> call get_image_size for bmp(enc_Info -> file pointer(r_src_image))
    encInfo->image_capacity=get_image_size_for_bmp(encInfo->fptr_src_image);
    //step2 -> enc_Info -> size_secerate = call get_file_size(enc_Info->fptr_secerate)
    encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);
    //step3 -> check (enc_Info -> Image -> 16+32+32+32+(enc_Info -> size_secerate *8)+54)
    if(encInfo -> image_capacity >=(16+32+32+32+(encInfo -> size_secret_file *8)+(strlen(encInfo->extn_secret_file) * 8)+54))
    {
        return e_success;
    }   
    else
    {
        return e_failure;
    }
    //{if true-> e_success //false->e_failure
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];
    //step1 -> rewind source file pointer to 0th position
    rewind(fptr_src_image);
    //step2 -> read 54 bytes from source file
    fread(header,54,1,fptr_src_image);
    //step3 -> write 54 bytes to destination file
    fwrite(header,54,1,fptr_dest_image);
    //step4 -> return e_success  
    return e_success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    //declare character buffer[8]
    char buffer[8];
    int i;
    for(int i=0;magic_string[i]!='\0';i++)
    {
    //step1 -> read 8 bytes from src_file
    fread(buffer,8,1,encInfo->fptr_src_image);
    //step2 -> encode bytes to LSB(magic_sring[0],buffer)
    encode_byte_to_lsb(magic_string[i],buffer);
    //step3 -> write 8 bytes to destination file
    fwrite(buffer,8,1,encInfo->fptr_stego_image);
    //step4 -> repete these steps to 2 times
    }
    return e_success;
}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    // // declare char buffer[32]
    // char buffer[32];
    // // step1 -> read 32 bytes from src_file
    // if(fread(buffer,32,1,encInfo->fptr_src_image)!=1)
    // {
    //     return e_failure;
    // }
    // // step2 -> call encode size to LSB(size,buffer)
    // encode_byte_to_lsb(size,buffer);
    // // step3 -> write 32 bytes of buffer to destination file
    // if(fwrite(buffer,32,1,encInfo->fptr_stego_image)!=1)
    // {
    //     return e_failure;
    // }
    // return e_success;
    char buffer[32];

    fread(buffer, 32, 1, encInfo->fptr_src_image);

    encode_size_to_lsb(size, buffer);

    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);

    return e_success;
}
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    //declare char buffer[8]
    char buffer[8];
    int i;
    for(i=0;file_extn[i]!='\0';i++)
    {
    //step1 -> read 8 bytes from src_file
    if(fread(buffer,8,1,encInfo->fptr_src_image)!=1)
    {
        return e_failure;
    }
    //step2 -> call encode bytes to LSB(extn[i],buffer)
    encode_byte_to_lsb(file_extn[i],buffer);
    //step3 -> write 8 bytes of buffer to destination file
    if(fwrite(buffer,8,1,encInfo->fptr_stego_image)!=1)
    {
        return e_failure;
    }
}
    return e_success;
}
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    //declere char buffer[32]
    char buffer[32];
    //step1 -> read 32 bytes from src_file
    fread(buffer,32,1,encInfo->fptr_src_image);
    //step2 -> call encode size to LS(size,buffer)
    encode_size_to_lsb(file_size,buffer);
    //step3 -> write 32 bytes of buffer to destination file
    fwrite(buffer,32,1,encInfo->fptr_stego_image);
    return e_success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    char buffer[32];//declearing a char buffer of 32 bytes
    rewind(encInfo->fptr_secret);

    while (fread(&ch, 1, 1, encInfo->fptr_secret) == 1)
    {
        //read 8 bytes from source file
        fread(buffer, 8, 1, encInfo->fptr_src_image);
        //call encode byte to lsb function
        encode_byte_to_lsb(ch, buffer);
        //write 8 bytes from stego_image
        fwrite(buffer, 8, 1, encInfo->fptr_stego_image);
    }
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    //read 1 character from source file
    while (fread(&ch, 1, 1, fptr_src) == 1)
    {
        //write 1 character to destination file
        fwrite(&ch, 1, 1, fptr_dest);
    }
    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
       int i;
    for (i = 0; i < 8; i++)
    {
        image_buffer[i] =(image_buffer[i] & 0xFE) |((data >> (7 - i)) & 1);
    }
    return e_success;
}

Status encode_size_to_lsb(int size, char *imageBuffer)
{
     int i;
    for (i = 0; i < 32; i++)
    {
        imageBuffer[31 - i] =
            (imageBuffer[31 - i] & 0xFE) |
            ((size >> i) & 1);
    }
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
   //step1 -> call openfiles(enc_Info)
        //e_success -> print success message and goto step 2
        //e_failure -> return e_failure
    if (open_files(encInfo) == e_failure)
    {
        printf("Unable to open files\n");
        return e_failure;
    }
    printf("Files opened successfully\n");
    //step2 -> call check_capacity(enc_Info)
        //e_success->print success message and go to step 3
        //e_failure->print error message and return e_failure
    if (check_capacity(encInfo) == e_failure)
    {
        printf("Insufficient image capacity\n");
        return e_failure;
    }
    printf("Capacity check passed\n");
    //step3 -> copy_bmp_header(source file pointer,dest_file pointer)
        //e_success -> print success go to step 4
        //e_failure -> print error message and return e_failure
    if (copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR: Failed to copy BMP header\n");
        return e_failure;
    }
    printf("BMP header copied successfully\n");
    //step4 -> encode_magic_string(MAGIC_STRING,encInfo)
    if (encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
    {
        printf("Failed to encode magic string\n");
        return e_failure;
    }
    printf("Magic string encoded successfully\n");
    //step5 -> Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
    if (encode_secret_file_extn_size(strlen(encInfo->extn_secret_file),encInfo) == e_failure)
    {
        printf("Failed to encode extension size\n");
        return e_failure;
    }
    printf("Extension size encoded successfully\n");
    //step6 -> Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
    {
        printf("Failed to encode extension\n");
        return e_failure;
    }
    printf("Extension encoded successfully\n");
    //step7 -> Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
    {
        printf("Failed to encode secret file size\n");
        return e_failure;
    }
    printf("Secret file size encoded successfully\n");
    //step8 -> Status encode_secret_file_data(EncodeInfo *encInfo)
    if (encode_secret_file_data(encInfo) == e_failure)
    {
        printf("Failed to encode secret file data\n");
        return e_failure;
    }
    printf("Secret file data encoded successfully\n");
    //step9 -> Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
    if (copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
    {
        printf("Failed to copy remaining image data\n");
        return e_failure;
    }
    printf("Remaining image data copied successfully\n");
    return e_success;
}