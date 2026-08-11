#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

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


Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo){
    if(strcmp(strchr(argv[2], '.'), ".bmp") == 0){   //check if the source image file has .bmp extension
        encInfo->src_image_fname = argv[2];  //assign the source image file name to the structure member
    }
    else{
        return e_failure;  //return failure if the source image file does not have .bmp extension
    }
    if(strcmp(strchr(argv[3], '.'), ".txt") == 0){  //check if the secret file has .txt extension
        encInfo->secret_fname = argv[3];  //assign the secret file name to the structure member
    }
    else{
        return e_failure;  //return failure if the secret file does not have .txt extension
    }
    if(argv[4] != NULL){  //check if the stego image file name is provided as command line argument
        encInfo->stego_image_fname = argv[4];  //assign the stego image file name to the structure member
    }
    else{
        encInfo->stego_image_fname = "stego.bmp";  //assign the default stego image file name to the structure member
    }
    return e_success;
}

Status check_capacity(EncodeInfo *encInfo){  //check if the source image has enough capacity to hold the secret file data
    //get the size of beautiful.bmp
    encInfo->image_capacity=get_image_size_for_bmp(encInfo->fptr_src_image);
    //get the size of secret.txt
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    //compare if size of beatuiful.bmp > secret.txt
    if(encInfo->image_capacity > (2 + 4 + 4 + 4 + (encInfo->size_secret_file * 8))){
        return e_success;
    }
    else{
        return e_failure;
    }

}

uint get_file_size(FILE *fptr){
    fseek(fptr, 0, SEEK_END);  //get the file size by seeking to the end of the file and getting the current position
    return ftell(fptr);
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char str[54];  //BMP header is 54 bytes so str is buffer to hold the header data
    fseek(fptr_src_image, 0, SEEK_SET);  //seek to the beginning of the source image file
    fread(str, sizeof(char), 54, fptr_src_image);  //read the header data from the source image file and store it in str
    fwrite(str, sizeof(char), 54, fptr_dest_image);  //write the header data from str to the destination image file
    return e_success;
}

Status encode_magic_string( char *magic_string, EncodeInfo *encInfo){
    encode_data_to_image(magic_string, 2, encInfo);  //encode the magic string to the image by calling the encode_data_to_image function.
    return e_success;
}
Status encode_data_to_image(char *data, int size, EncodeInfo *encInfo){
    for(int i = 0; i < size; i++){
        fread(encInfo->image_data, 8, 1, encInfo->fptr_src_image);  //read 8 bytes of image data from the source image file and store it in the image_data buffer of the structure
        encode_byte_to_lsb(data[i], encInfo->image_data);  //encode the data byte to the LSB's of the image data by calling the encode_byte_to_lsb function.
        fwrite(encInfo->image_data, 8, 1, encInfo->fptr_stego_image); //write the modified image data from the image_data buffer to the destination image file
    }
    return e_success;
}
Status encode_byte_to_lsb(char data, char *image_buffer){
    for(int i = 0; i < 8; i++){
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> (7 - i)) & 0x01); //modify the LSB of each byte in the image buffer to encode the data byte by using bitwise operations to set the LSB to the corresponding bit of the data byte
    }
    return e_success;
}
//encode the size of the secret file extension to the image by calling the encode_size_to_lsb function.
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo){
    encode_size_to_lsb(size, encInfo);
    return e_success;
}
//encode the secret file extension to the image by calling the encode_secret_file_extn function.
Status encode_secret_file_extn(char *extn, int size, EncodeInfo *encInfo){
    encode_data_to_image(extn, size, encInfo);
    return e_success;
}
//Generic function to encode integer size of the secret file to the image by calling the encode_size_to_lsb function.
Status encode_size_to_lsb(int size, EncodeInfo *encInfo){
    char str[32];
    fread(str, 32, 1, encInfo -> fptr_src_image);
    for(int i = 0; i < 32; i++){
        str[i] = (str[i] & 0xFE) | ((size >> (31 - i)) & 0x01);
    }
    fwrite(str, 32, 1, encInfo -> fptr_stego_image);
    return e_success;
}
//encode the size of the secret file to the image by calling the encode_size_to_lsb function.
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo){
    encode_size_to_lsb(file_size, encInfo);
    return e_success;
}
//encode the data of the secret file to the image by calling the encode_data_to_image function.
Status encode_secret_file_data(EncodeInfo *encInfo){
    fseek(encInfo -> fptr_secret, 0, SEEK_SET);
    char secret_data[encInfo->size_secret_file];
    fread(secret_data, encInfo->size_secret_file, 1, encInfo->fptr_secret);
    encode_data_to_image(secret_data, encInfo->size_secret_file, encInfo);
    return e_success;
}
//copy the remaining data from the source image file to the destination image file after encoding the secret file data.
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest){
    char ch;
    while(fread(&ch, 1, 1, fptr_src) == 1){
        fwrite(&ch, 1, 1, fptr_dest);
        if(feof(fptr_src)){
            break;
        }
    }
    return e_success;
}
//main function to perform the encoding by calling the do_encoding function.
Status do_encoding(EncodeInfo *encInfo){
    //open the required files in required modes
    if(open_files(encInfo) == e_success){
        printf("Opened the files in required mode successfully\n");
    }
    else{
        printf("Failed to open the files in required mode\n");
        return e_failure;
    }
    //check if beautiful.bmp is suitable for encoding secret.txt
    if(check_capacity(encInfo) == e_success){
        printf("beautiful.bmp is suitable for encoding secret.txt\n");
    }
    else{
        printf("beautiful.bmp is not suitable for encoding secret.txt\n");
        return e_failure;
    }
    //copy header of beautiful.bmp to stego.bmp
    if(copy_bmp_header(encInfo -> fptr_src_image,encInfo -> fptr_stego_image) == e_success){
        printf("Copied the header of beautiful.bmp to stego.bmp successfully\n");
    }
    else{
        printf("Failed to copy the header of beautiful.bmp to stego.bmp\n");
        return e_failure;

    }
    //encode magic string to identify the presence of secret file
    if(encode_magic_string(MAGIC_STRING, encInfo)==e_success){
        printf("Encoded the magic string successfully\n");
    }
    else{
        printf("Failed to encode the magic string\n");
        return e_failure;
    };
    //encode secret file extension size
    strcpy(encInfo->extn_secret_file, strchr(encInfo->secret_fname, '.'));
    if(encode_secret_file_extn_size(4, encInfo)==e_success){
        printf("Encoded the secret file extension size successfully\n");
    }
    else{
        printf("Failed to encode the secret file extension size\n");
        return e_failure;
    }
    //encode secret file extension
    if(encode_secret_file_extn(encInfo->extn_secret_file, 4, encInfo)==e_success){
        printf("Encoded the secret file extension successfully\n");
    }
    //encode secret file size
    if(encode_secret_file_size(encInfo->size_secret_file, encInfo)==e_success){
        printf("Encoded the secret file size successfully\n");
    }
    else{
        printf("Failed to encode the secret file size\n");
        return e_failure;
    }
    //encode secret file data
    if(encode_secret_file_data(encInfo)==e_success){
        printf("Encoded the secret file data successfully\n");
    }
    else{
        printf("Failed to encode the secret file data\n");
        return e_failure;
    }
    //copy remaining data from beautiful.bmp to stego.bmp
        if(copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_success){
            printf("Copied the remaining data from beautiful.bmp to stego.bmp successfully\n");
        }
        else{
            printf("Failed to copy the remaining data from beautiful.bmp to stego.bmp\n");
            return e_failure;
        }
    return e_success;
}

