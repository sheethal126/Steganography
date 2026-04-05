#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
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
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    // Validate source image file (BMP)
    char *dot_bmp = strstr(argv[2], ".bmp");
    if (dot_bmp == NULL || strlen(dot_bmp) != 4)
    {
        return e_failure;
    }
    encInfo->src_image_fname = argv[2];

    // Validate secret file (TXT)
    char *dot_text = strstr(argv[3], ".txt");
    if (dot_text == NULL || strlen(dot_text) != 4)
    {
        return e_failure;
    }
    encInfo->secret_fname = argv[3];
    strcpy(encInfo->extn_secret_file, dot_text);

    // Validate or set stego image file
    if (argv[4] == NULL)
    {
        encInfo->stego_image_fname = "stego_image.bmp";
    }
    else
    {
        dot_bmp = strstr(argv[4], ".bmp");
        if (dot_bmp == NULL || strlen(dot_bmp) != 4)
        {
            return e_failure;
        }
        encInfo->stego_image_fname = argv[4];
    }

    return e_success;
}
/* Perform encoding */
Status do_encoding(EncodeInfo *encInfo)
{
    printf("=====================================\n");
    printf("INFO: Starting Encoding Process...\n");
    printf("=====================================\n");
    if (open_files(encInfo) == e_failure)
    {
        printf("ERROR   : Could not open files.\n");
        return e_failure;
    }

    if (check_capacity(encInfo) == e_failure)
    {
        printf("ERROR   : Image does not have enough capacity.\n");
        return e_failure;
    }

    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR   : Failed to copy BMP header.\n");
        return e_failure;
    }

    if (encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
    {
        printf("ERROR   : Failed to encode magic string.\n");
        return e_failure;
    }

    if (encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_failure)
    {
        printf("ERROR   : Failed to encode file extension size.\n");
        return e_failure;
    }

    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
    {
        printf("ERROR   : Failed to encode file extension.\n");
        return e_failure;
    }

    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
    {
        printf("ERROR   : Failed to encode secret file size.\n");
        return e_failure;
    }

    if (encode_secret_file_data(encInfo) == e_failure)
    {
        printf("ERROR   : Failed to encode secret file data.\n");
        return e_failure;
    }

    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR   : Failed to copy remaining image data.\n");
        return e_failure;
    }

    printf("\nEncoding completed successfully!\n");

    return e_success;
} 
/* Check capacity */
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    if (encInfo->image_capacity > (8 * encInfo->size_secret_file))
    {
        return e_success;
    }
    else
    {
        printf("Error: Image does not have enough capacity.\n");
        return e_failure;
    }
}
/* Encode byte to LSB */
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for (int i = 7; i >= 0; --i)
    {
        image_buffer[7 - i] = (image_buffer[7 - i] & ~1) | ((data >> i) & 1);
    }
    return e_success;
}
/* Encode size to LSB */
Status encode_size_to_lsb(int data, char *image_buffer)
{
    for (int i = 31; i >= 0; --i)
    {
        image_buffer[31 - i] = (image_buffer[31 - i] & ~1) | ((data >> i) & 1);
    }
    return e_success;
}
/* Copy BMP header */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];
    rewind(fptr_src_image);
    rewind(fptr_dest_image);

    if (fread(header, 1, 54, fptr_src_image) != 54)
    {
        fprintf(stderr, "Error: Failed to read header from source image.\n");
        return e_failure;
    }

    if (fwrite(header, 1, 54, fptr_dest_image) != 54)
    {
        fprintf(stderr, "Error: Failed to write header to destination image.\n");
        return e_failure;
    }

    return e_success;
}
/* Encode magic string */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    int len = strlen(magic_string);
    for (int i = 0; i < len; i++)
    {
        fread(encInfo->image_data, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(magic_string[i], encInfo->image_data);
        fwrite(encInfo->image_data, 8, 1, encInfo->fptr_stego_image);
    }
    return e_success;
}
/* Encode secret file extension size */
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, encInfo->fptr_src_image);
    encode_size_to_lsb(size, buffer);
    fwrite(buffer, 1, 32, encInfo->fptr_stego_image);
    return e_success;
}
/* Encode secret file extension */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    int len = strlen(file_extn);
    for (int i = 0; i < len; i++)
    {
        fread(encInfo->image_data, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i], encInfo->image_data);
        fwrite(encInfo->image_data, 8, 1, encInfo->fptr_stego_image);
    }
    return e_success;
}

/* Encode secret file size */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, encInfo->fptr_src_image);
    encode_size_to_lsb(file_size, buffer);
    fwrite(buffer, 1, 32, encInfo->fptr_stego_image);
    return e_success;
}

/* Encode secret file data */
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    rewind(encInfo->fptr_secret);
    while (fread(&ch, 1, 1, encInfo->fptr_secret) == 1)
    {
        fread(encInfo->image_data, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(ch, encInfo->image_data);
        fwrite(encInfo->image_data, 8, 1, encInfo->fptr_stego_image);
    }
    return e_success;
}

/* Copy remaining image data */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while (fread(&ch, 1, 1, fptr_src) == 1)
    {
        fwrite(&ch, 1, 1, fptr_dest);
    }
    return e_success;
}

/* Get file size */
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    int size = ftell(fptr);
    rewind(fptr);
    return size;
}