#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

/****************** Function Definitions ******************/
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo){
    if(strcmp(strchr(argv[2], '.'), ".bmp") == 0){
        decInfo->stego_image_fname = argv[2];
    }
    else{
        return e_failure;
    }
    if(argv[3] !=NULL){
        strcpy(decInfo->secret_fname, argv[3]);
    }
    else{
        strcpy(decInfo->secret_fname, "output.txt");
    }
    return e_success;
}
//open the required files in required modes for decoding
Status open_decode_files(DecodeInfo *decInfo){
    // Stego Image file
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    // Do Error handling
    if (decInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

    	return e_failure;
    }
     // Secret file
    decInfo->fptr_secret = fopen(decInfo->secret_fname, "w");
    if (decInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->secret_fname);

    	return e_failure;
    }
    return e_success;
}
//decode the magic string from the image and compare it with the predefined magic string to check the presence of secret file in the image.
Status decode_magic_string(DecodeInfo *decInfo){
    fseek(decInfo -> fptr_stego_image, 54, SEEK_SET); //move the file pointer to the end of the header of the image file
    char magic[3];  //buffer to store the decoded magic string
    decode_data_from_image(magic, 2, decInfo);  //decode the magic string from the image by calling the decode_data_from_image function with the magic buffer, its size and the structure pointer as arguments.
    magic[2] = '\0';  //null terminate the magic string
    if(strcmp(magic, MAGIC_STRING) == 0){  //compare the decoding magic string with the predefined magic string to check the presence of secret file in the image
        return e_success;
    }
    else{
        return e_failure;
    }
}

Status decode_data_from_image(char* data, int size, DecodeInfo *decInfo){
    char image_data[MAX_IMAGE_BUF_SIZE]; //buffer to store the image data read from the image file for decoding the secret data
    for(int i = 0; i < size; i++){ //loop to read the image data and decode the secret data byte by byte
        fread(image_data, 8, 1, decInfo->fptr_stego_image); //read 8 bytes of image data from the image file and store it in the image_data buffer
        decode_data_from_lsb(image_data, &data[i]); //decode the secret data byte from the LSB's of the image data by calling the decode_data_from_lsb function.
    }
    return e_success;
}

Status decode_data_from_lsb(char *image_data, char *data){
    char ch =0;
    for(int i = 0; i < 8; i++){
        ch = (ch<<1) | (image_data[i] & 0x01); //decode the secret data byte from the LSB's of the image data by using bitwise operations to extract the LSB of each byte in the image data and combine them to form the secret data byte
    }
    *data = ch; //store the decoded secret data byte in the location pointed by data
    return e_success;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo){
    int extn_size; //variable to store the decoded size of the secret file extension
    decode_size_from_lsb(&extn_size, decInfo);  //decode the size of the secret file extension from the image by calling the decode_size_from_lsb function.
    decInfo->extn_secret_file_size = extn_size; //store the decoded size of the secret file extension in the structure member.
    return e_success;
}

Status decode_size_from_lsb(int *size, DecodeInfo *decInfo){
    char str[32];// buffer to store the image data read from the image file for decoding the size of the secret file extension or the size of the secret file
    fread(str, 32, 1, decInfo -> fptr_stego_image);//read 32 bytes of image data from the image file and store it in the str buffer
    *size = 0;//initialize the size variable to 0 before decoding
    for(int i = 0; i < 32; i++){
        *size = (*size << 1) | (str[i] & 0x01);//decode the size of secret file extension or the size of the secret file using bitwise opeartions.
    }
    return e_success;
}

Status decode_secret_file_extn(DecodeInfo *decInfo){
    char extn[MAX_FILE_SUFFIX+1];//buffer to store the decoded secret file extension
    decode_data_from_image(extn, decInfo->extn_secret_file_size, decInfo);//decode the secret file extension from the image by calling the decode_data_from_image function.
    extn[decInfo->extn_secret_file_size] = '\0';//null terminate the decoded secret file extension
    strcpy(decInfo->extn_secret_file, extn);//copy the decoded secret file extension to the structure member
    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo){
    int file_size;//variable to store the decoded size of the secret file
    decode_size_from_lsb(&file_size, decInfo);//decode the size of the secret file from the image by calling the decode_size_from_lsb function.
    decInfo->size_secret_file= file_size;//store the decoded size of the secret file in the structure member
    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo){
    char secret_data[decInfo->size_secret_file];//buffer to store the decoded secret file data
    decode_data_from_image(secret_data, decInfo -> size_secret_file, decInfo);//decode the secret file data from the image by calling the decode_data_from_image function.
    fwrite(secret_data, decInfo -> size_secret_file, 1, decInfo -> fptr_secret);//write the decoded secret file data to the secret file.
    return e_success;
}
//main function to perform the decoding by calling the do_decoding function.
Status do_decoding(DecodeInfo *decInfo)
{
    if(open_decode_files(decInfo) == e_success)
    {
        printf("Opened the files in required mode successfully\n");
    }
    else
    {
        printf("Failed to open the files in required mode\n");
        return e_failure;
    }
    if(decode_magic_string(decInfo) == e_success)
    {
        printf("Decoded the magic string successfully\n");
    }
    else
    {
        printf("Failed to decode the magic string\n");
        return e_failure;
    }
    if(decode_secret_file_extn_size(decInfo) == e_success)
    {
        printf("Decoded the secret file extension size successfully\n");
    }
    else
    {
        printf("Failed to decode the secret file extension size\n");
        return e_failure;
    }
    if(decode_secret_file_extn(decInfo) == e_success)
    {
        printf("Decoded the secret file extension successfully\n");
    }
    else
    {
        printf("Failed to decode the secret file extension\n");
        return e_failure;
    }
    if(decode_secret_file_size(decInfo) == e_success)
    {
        printf("Decoded the secret file size successfully\n");
    }
    else
    {
        printf("Failed to decode the secret file size\n");
        return e_failure;
    }
    if(decode_secret_file_data(decInfo) == e_success)
    {
        printf("Decoded the secret file data successfully\n");
    }
    else
    {
        printf("Failed to decode the secret file data\n");
        return e_failure;
    }
    return e_success;
}