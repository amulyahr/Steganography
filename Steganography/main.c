/*Name : Aishwarya H S

Project Name :LSB Image Steganography

Project Description : Image Steganography is a technique used to hide secret information inside an
image without noticeably altering its appearance. In this project, the Least Significant Bit (LSB) 
method is used to embed a secret text file into a BMP image. The hidden information can later be 
extracted from the stego image using a decoding process.

Applications:  
Secure transmission of confidential information.
Digital watermarking.
Copyright protection.
Military and intelligence communications.
Authentication and data integrity verification.*/

#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h> 
#include "decode.h"

OperationType check_operation_type(char *);

int main(int argc,char *argv[])//int argc, char *argv[]
{
    // read inputs from user(option, source_file, secret_file)with extn
    EncodeInfo encInfo;
    DecodeInfo decInfo;
    // step1 -> check  check_operation_type(option) is returned _encode or e_decode
                //e_encode 
                    // EncodeInfo encInfo;

                    // step 1 -> call read_and_validate_encode_args(&encInfo inputs)
    switch(check_operation_type(argv[1]))
    {
        case e_encode:
        if(read_and_validate_encode_args(argv,&encInfo)==e_success)
        {
            printf("Read and vaidated successfully\n");
        
        if(do_encoding(&encInfo)==e_success)
        {
            printf("Encoding completed successfully\n");
        }
        else
        {
            printf("Encoding failed\n");
        }
    }
        else
        {
             printf("Invalid argument\n");
        }
    break;
case e_decode:
printf("Select decoding\n");
if(read_and_validate_decode_args(argv,&decInfo)==e_success)
{
    printf("Read and Validated Successfully\n");
    if(do_decoding(&decInfo)==e_success)
    {
        printf("Decoding completed successfully\n");
    }
    else
    {
        printf("Decoding Failed\n");
    }
}
else
{
    printf("Invalid Decoding Arguments\n");
}
break;
        
   //e_unsupported
    default:
 // print error msg and stop the program
    printf("Unsupported operation\n");
    printf("Usage:\n");
    printf("./stego -e <source.bmp> <secret_file> [output.bmp]\n");
    printf("./stego -d <stego.bmp> [output_file]\n");
    break;
    }
return 0;
}
OperationType check_operation_type(char *symbol)
{
    // step 1 -> check symbol is -e or -d
            if(strcmp(symbol,"-e")==0)
            { //  -e -> return e_encode
                return e_encode;
            }
            else if (strcmp(symbol,"-d")==0)
            {
               // - d -> return e_decode
                return e_decode;
            }
            //return error message and stop the program
            return e_unsupported;
}
