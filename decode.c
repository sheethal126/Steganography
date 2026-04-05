#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"
/* Function Definitions */

/* Read and validate decode arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // Validate stego image file (BMP)
    char *dot_bmp = strstr(argv[2], ".bmp");
    if (dot_bmp == NULL || strlen(dot_bmp) != 4)
    {
        printf("Error: Invalid stego image file format. Expected .bmp file.\n");
        return e_failure;
    }
    decInfo->stego_fname = argv[2];

    // Validate or set output file name
    if (argv[3] == NULL)
    {
        decInfo->output_fname = "decoded_secret.txt";
    }
    else
    {
        decInfo->output_fname = argv[3];
    }

    return e_success;
}

/* Open stego image file */
Status open_input_file(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_fname, "r");
    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_fname);
        return e_failure;
    }
    return e_success;
}

/* Open output file for decoded secret data */
Status open_secret_data_file(DecodeInfo *decInfo)
{
    decInfo->fptr_output = fopen(decInfo->output_fname, "w");
    if (decInfo->fptr_output == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->output_fname);
        return e_failure;
    }
    return e_success;
}

/* Skip BMP header */
Status skip_bmp_header(FILE *fptr_stego_image)
{
    fseek(fptr_stego_image, 54, SEEK_SET); // Skip the first 54 bytes (BMP header)
    return e_success;
}

/* Decode magic string */
Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic_string[MAGIC_BUFFER_SIZE];
    for (int i = 0; i < MAGIC_BUFFER_SIZE - 1; i++)
    {
        fread(decInfo->image_data, 8, 1, decInfo->fptr_stego_image);
        magic_string[i] = decode_byte_to_lsb(decInfo->image_data);
    }
    magic_string[MAGIC_BUFFER_SIZE - 1] = '\0';

    if (strcmp(magic_string, MAGIC_STRING) != 0)
    {
        printf("Error: Invalid magic string. This may not be a valid stego image.\n");
        return e_failure;
    }

    printf("Magic string decoded: %s\n", magic_string);
    return e_success;
}

/* Decode secret file extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, decInfo->fptr_stego_image);
    decInfo->extn_size = decode_size_to_lsb(buffer);
    printf("Secret file extension size: %u\n", decInfo->extn_size);
    return e_success;
}

/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    for (int i = 0; i < decInfo->extn_size; i++)
    {
        fread(decInfo->image_data, 8, 1, decInfo->fptr_stego_image);
        decInfo->file_extn[i] = decode_byte_to_lsb(decInfo->image_data);
    }
    decInfo->file_extn[decInfo->extn_size] = '\0';
    printf("Secret file extension: %s\n", decInfo->file_extn);
    return e_success;
}

/* Decode secret data size */
Status decode_secret_data_size(DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, decInfo->fptr_stego_image);
    decInfo->secret_data_size = decode_size_to_lsb(buffer);
    printf("Secret data size: %u\n", decInfo->secret_data_size);
    return e_success;
}

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char ch;
    for (uint i = 0; i < decInfo->secret_data_size; i++)
    {
        fread(decInfo->image_data, 8, 1, decInfo->fptr_stego_image);
        ch = decode_byte_to_lsb(decInfo->image_data);
        fwrite(&ch, 1, 1, decInfo->fptr_output);
    }
    return e_success;
}

/* Decode a byte from LSB */
char decode_byte_to_lsb(char *image_buffer)
{
    char byte = 0;
    for (int i = 0; i < 8; i++)
    {
        byte = (byte << 1) | (image_buffer[i] & 1);
    }
    return byte;
}

/* Decode a size from LSB */
uint decode_size_to_lsb(char *image_buffer)
{
    uint size = 0;
    for (int i = 0; i < 32; i++)
    {
        size = (size << 1) | (image_buffer[i] & 1);
    }
    return size;
}

/* Perform decoding */
Status do_decoding(DecodeInfo *decInfo)
{
    if (open_input_file(decInfo) == e_failure)
    {
        return e_failure;
    }
    if (open_secret_data_file(decInfo) == e_failure)
    {
        return e_failure;
    }
    if (skip_bmp_header(decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    if (decode_magic_string(decInfo) == e_failure)
    {
        return e_failure;
    }
    if (decode_secret_file_extn_size(decInfo) == e_failure)
    {
        return e_failure;
    }
    if (decode_secret_file_extn(decInfo) == e_failure)
    {
        return e_failure;
    }
    if (decode_secret_data_size(decInfo) == e_failure)
    {
        return e_failure;
    }
    if (decode_secret_file_data(decInfo) == e_failure)
    {
        return e_failure;
    }

    printf("Decoding successful! Secret data saved to %s\n", decInfo->output_fname);
    return e_success;
}