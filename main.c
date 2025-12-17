/*
    NAME    : Mohamed Shaad K
    Date    : 15-12-2025
    Project Description : This project performs lsb image steganography. User has to provide the secret file that contains the data
    to be encoded and a bitmap image on which the program will encode the secret data. Pass the secret file and bitmap image via 
    command line arguments and follow the specified format while passing the CLA. 
    SAMPLE INPUT:  ./a.out -e beautiful.bmp secret.txt 
                    secret data will encode in beautiful.bmp.
    SAMPLE OUTPUT:   INFO :Decoding completed successfully
                        Output file generated successfully
                        Output.txt file will generate
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "encode.h"
#include "decode.h"
#include "types.h"
#include "common.h"


OperationType check_operation_type(char *symbol)
{
    //Identifies whether the user wants to encode (-e) or decode (-d).
    if (symbol == NULL)
    {
        return e_unsupported;
    }

    if (strcmp(symbol, "-e") == 0)
    {
        
        return e_encode;
    }
    else if (strcmp(symbol, "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}


int main(int argc, char *argv[]) //selects encoding or decoding based on command-line input.
{
    if (argc < 3)
    {
        printf("Usage:\n");
        printf("Encode : %s -e <src.bmp> <secret_file> [stego.bmp]\n", argv[0]);
        printf("Decode : %s -d <stego.bmp>\n", argv[0]);
        return 1;
    }

    OperationType operation = check_operation_type(argv[1]);

    /*---------------- ENCODING ----------------*/
    if (operation == e_encode)
    {
        EncodeInfo encInfo;  //Structure to store all encoding-related information.
        memset(&encInfo, 0, sizeof(EncodeInfo));// Initializes the structure to avoid garbage values.

        if (argc < 4 || argc > 5)
        {
            printf("Invalid arguments for encoding\n");
            printf("Usage: %s -e <src.bmp> <secret_file> [stego.bmp]\n", argv[0]);
            return 1;
        }

        if (read_and_validate_encode_args(argv, &encInfo) != e_success)
        {
            printf("ERROR: Encode argument validation failed\n");
            return 1;
        }

        if (do_encoding(&encInfo) != e_success)
        {
            printf("ERROR: Encoding failed\n");
            return 1;
        }

        printf("INFO : Encoding completed successfully \n");
        printf("Stego image created: %s\n", encInfo.stego_image_fname);//Confirms stego image creation.
    }

    /*---------------- DECODING ----------------*/
    
    
    else if (operation == e_decode)
    {
        DecodeInfo decInfo;//Structure to store all decoding-related information.
        memset(&decInfo, 0, sizeof(DecodeInfo));//Clears the structure before use.

        if (argc != 3 && argc != 4)
        {
            printf("Invalid arguments for decoding\n");
            printf("Usage: %s -d <stego.bmp> [output_file]\n", argv[0]);
            return 1;
        }

        if (read_and_validate_decode_args(argv, &decInfo) != e_success)
        {
            printf("ERROR: Decode argument validation failed\n");
            return 1;
        }

        if (do_decoding(&decInfo) != e_success)
        {
            printf("ERROR: Decoding failed\n");
            return 1;
        }

        printf("INFO :Decoding completed successfully \n");
        printf("Output file generated successfully\n");//Confirms output file generation.
    }

    /*------------- UNSUPPORTED ---------------*/
    else
    {
        printf("ERROR: Unsupported operation\n");
        printf("Use -e for encoding or -d for decoding\n");//Displays error when invalid flag is used.
        return 1;
    }

    return 0;
}

