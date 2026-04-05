/*Abstract:

Steganography is the art of hiding the fact that communication is taking place, by hiding information in other information. Many different carrier file formats can be used, but digital images are the most popular because of their frequency on the internet. For hiding secret information in images, there exists a large variety of steganography techniques some are more complex than others and all of them have respective strong and weak points. Different applications may require absolute invisibility of the secret information, while others require a large secret message to be hidden.

Steganography is the practice of hiding private or sensitive information within something that appears to be nothing out to the usual. Steganography is often confused with cryptology because the two are similar in the way that they both are used to protect important information. The difference between two is that steganography involves hiding information so it appears that no information is hidden at all. If a person or persons views the object that the information is hidden inside of he or she will have no idea that there is any hidden information, therefore the person will not attempt to decrypt the information.

What steganography essentially does is exploit human perception, human senses are not trained to look for files that have information inside of them, although this software is available that can do what is called Steganography. The most common use of steganography is to hide a file inside another file.

Requirements:

• The application accept an image file say .bmp along with the a text file which contains the message to be steged
• Analize the size of the message file and the data part of the .bmp file to check whether the messsage could fit in the provided .bmp image
• Provide a option to steg a magic string which could be usefull to identify whether the image is steged or not
• The appliaction should provide a option to decrpt the file
• This has to be an command line apliaction and all the options has to be passed as an command line argument*/
#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "decode.h"
#include <string.h>
int main(int argc, char *argv[])
{
    // Check if the minimum number of arguments is provided
    if (argc < 3)
    {
        // Print usage instructions for encoding and decoding
        printf("Usage:\n");
        printf("Encoding: %s -e <source_image.bmp> <secret_file.txt> [stego_image.bmp]\n", argv[0]);
        printf("Decoding: %s -d <stego_image.bmp> [output_file.txt]\n", argv[0]);
        return 1;  // Exit with error code 1
    }

    // Determine the operation type (encode or decode) based on the first argument
    OperationType operation = check_operation_type(argv);

    if (operation == e_encode)  // If the operation is encoding
    {
        EncodeInfo encInfo;  // Structure to store encoding information
        // Validate encoding arguments
        if (read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            printf("Error: Invalid arguments for encoding.\n");
            return 1;  // Exit with error code 1
        }
        // Perform encoding
        if (do_encoding(&encInfo) == e_failure)
        {
            printf("Error: Encoding failed.\n");
            return 1;  // Exit with error code 1
        }
        printf("Encoding successful!\n");  // Print success message
    }
    else if (operation == e_decode)  // If the operation is decoding
    {
        DecodeInfo decInfo;  // Structure to store decoding information
        // Validate decoding arguments
        if (read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            printf("Error: Invalid arguments for decoding.\n");
            return 1;  // Exit with error code 1
        }
        // Perform decoding
        if (do_decoding(&decInfo) == e_failure)
        {
            printf("Error: Decoding failed.\n");
            return 1;  // Exit with error code 1
        }
        printf("Decoding successful!\n");  // Print success message
    }
    else  // If the operation is unsupported
    {
        printf("Unsupported operation.\n");  // Print error message
    }

    return 0;  // Exit with success code 0
}

// Function to check the operation type based on the first argument
OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)  // If the first argument is "-e", return encode operation
    {
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0)  // If the first argument is "-d", return decode operation
    {
        return e_decode;
    }
    else  // If the first argument is neither "-e" nor "-d", return unsupported operation
    {
        return e_unsupported;
    }
}