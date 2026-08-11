#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "decode.h"

int main(int argc,char **argv)
{
    if(argc >=3){
        if(check_operation_type(argv)==e_encode){
            printf("Selected Encoding\n");
            EncodeInfo encoding;
            if(read_and_validate_encode_args(argv, &encoding) == e_success){
                printf("Validated the agruments successfully\n");
                printf("<------------------Started Encoding------------------>\n");
                if(do_encoding(&encoding) == e_success){
                    printf("<------------------Encoding Completed Successfully------------------>\n");
                }
                else{
                    printf("Failed to complete the encoding\n");
                    return 1;
                }
            }
            else{
                printf("Error in encoding\n");
            }
        }
        else if(check_operation_type(argv)==e_decode){
            printf("Decoding\n");
            DecodeInfo decoding;
            if(read_and_validate_decode_args(argv, &decoding) == e_success){
                printf("Validated the arguments successfully\n");
                printf("<------------------Started Decoding------------------>\n");
                if(do_decoding(&decoding) == e_success){
                    printf("<------------------Decoding Completed Successfully------------------>\n");
            }
                else{
                    printf("Failed to complete the decoding\n");
                    return 1;
                }
            }
            else{
                printf("Error in decoding\n");
            }
        }
        else{
            printf("Unsupported operation\n");
            printf("For encoding: ./a.out -e beautiful.bmp secret.txt [stego.bmp]\n");
            printf("For decoding: ./a.out -d stego.bmp\n");
        }
    }
    else{
        printf("Error: Insufficient arguments in Command line\n");
    }
    return 0;
}
OperationType check_operation_type(char *argv[]){
    if (strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
