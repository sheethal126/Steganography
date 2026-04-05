#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

#define MAGIC_BUFFER_SIZE 3
#define EXTENSION 5
#define DECODE_DATA_BUFFER 8

typedef struct _DecodeInfo
{
    /* Source Image info */
    char *stego_fname;
    FILE *fptr_stego_image;
    char magic_string[MAGIC_BUFFER_SIZE];
    uint extn_size;
    char file_extn[EXTENSION];
    uint secret_data_size;
    char image_data[DECODE_DATA_BUFFER];

    /* Output File Info */
    char *output_fname;
    FILE *fptr_output;

} DecodeInfo;


/* Decoding function prototypes */


/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers */
Status open_input_file(DecodeInfo *decInfo);
Status open_secret_data_file(DecodeInfo *decInfo);

/* skip bmp image header */
Status skip_bmp_header(FILE *fptr_stego_image);

/* Decode Magic String */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode secret file extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode secret data size */
Status decode_secret_data_size(DecodeInfo *decInfo);

/* Decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode a byte from LSB */
char decode_byte_to_lsb(char *image_buffer);

/* Decode a size from LSB */
uint decode_size_to_lsb(char *image_buffer);

#endif