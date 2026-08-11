#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

/* 
 * Structure to store information required for
 * decoding secret file from source Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    /* Source Image info */
    char *stego_image_fname;
    FILE *fptr_stego_image;
    char image_data[MAX_IMAGE_BUF_SIZE];

    /* Output Info */
    char secret_fname[20];
    FILE *fptr_secret;
    int extn_secret_file_size;
    char extn_secret_file[MAX_FILE_SUFFIX+1];
    char secret_data[MAX_SECRET_BUF_SIZE];
    long size_secret_file;

} DecodeInfo;

/* Decoding function prototype */

/* read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_decode_files(DecodeInfo *decInfo);

/*decode the magic string*/
Status decode_magic_string(DecodeInfo *decInfo);

/*decode the secret file extension size*/
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/*decode the secret file extension*/
Status decode_secret_file_extn(DecodeInfo *decInfo);

/*decode the secret file size*/
Status decode_secret_file_size(DecodeInfo *decInfo);

/*decode the secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Extract LSB from image data */
Status extract_lsb(char *image_buffer, char *data);

/* generic function to read integer from image */
Status read_image_data(DecodeInfo *decInfo);

/* Decode a byte from 8 bytes of image data */
Status decode_data_from_lsb(char *image_data, char *data);

/* Decode data from image */
Status decode_data_from_image(char *buffer, int size, DecodeInfo *decInfo);

/* Generic function to decode secret file extension size */
Status decode_size_from_lsb(int *size, DecodeInfo *decInfo);

#endif