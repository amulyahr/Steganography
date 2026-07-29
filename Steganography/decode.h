#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>

#include "types.h" // Contains user defined types

typedef struct _DecodeInfo
{
    /* Source Image info */
    char *stego_fname;
    FILE *fptr_stego_image;  

    /* Output File Info */
    char output_fname[100];       
    FILE *fptr_output;  
    int extn_size;   
    char extn_secret_file[20]; 
    char secret_data[100];    
    long size_output_file;   
} DecodeInfo;

/* Encoding function prototype */

/* Read and validate decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_decode_files(DecodeInfo *decInfo);

/* skip bmp image header */
Status skip_bmp_header(FILE *fptr_stego_image);

/* get Magic String */  
 Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);
//after encode magic string read the magic string from the decoder and compare 
//if same continue the decoding 
//else stop the decoding

/*decode extension size*/
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* decode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *decInfo);
//after decode extension merge the default name with extension and open the output file

/* decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* decode a LSB of buffer into 1 byte of  data */
Status decode_lsb_to_byte(char *data, char *image_buffer);

// decode a lsb of buffer into 4 bytes
Status decode_lsb_to_size(int *size, char *image_buffer);

#endif
