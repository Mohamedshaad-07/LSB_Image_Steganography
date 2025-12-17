#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "decode.h"
#include "types.h"
#include "common.h"


 // Read and validate decode arguments

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    //Checks whether the given input file is a .bmp stego image.
    if (strstr(argv[2], ".bmp") != NULL)
    {
        decInfo->stego_image_fname = argv[2];
        return e_success;
    }
    return e_failure;
}


//  Perform decoding

Status do_decoding(DecodeInfo *decInfo)
{
    //it control the complete decoding process from  opening the stego image to extract the foile
    if (open_files_decode(decInfo) != e_success)
    {
        printf("ERROR: Unable to open stego image\n");
        return e_failure;
    }
    printf(" ##  Decoding Procedure started  ##\n");



    skip_bmp_header(decInfo->fptr_stego_image);

    if (decode_magic_string_size(decInfo) != e_success)
    {
        return e_failure;
    }
    printf("INFO :Magic string size Decoded successfully \n");
     printf("INFO:Done\n");


    if (decode_magic_string(decInfo) != e_success)
    {
        return e_failure;
    }
    printf("INFO :Decoding Magic Sting Signature\n");

    if (decode_secret_file_extn_size(decInfo) != e_success)
    {
        return e_failure;
    }
    printf("INFO : Opened Secret_msg.txt\n");

    if (decode_secret_file_extn(decInfo) != e_success)
    {
        return e_failure;
    }

    if (decode_secret_file_size(decInfo) != e_success)
    {
        return e_failure;
    }
    if (decode_secret_data(decInfo) != e_success)
    {
        return e_failure;
    }
    printf("INFO : Decoding  secret file data \n");
     printf("INFO:Done\n");

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_out);
    
    return e_success;
}

/*
  Open stego image
 */
Status open_files_decode(DecodeInfo *decInfo)
{

    //Opens the stego image in binary read mode.
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if (decInfo->fptr_stego_image == NULL)
        return e_failure;

    return e_success;
}

/*
 Skip BMP header
*/
Status skip_bmp_header(FILE *fptr_stego)
{
    //Skips the 54-byte BMP header to reach encoded pixel data.
    fseek(fptr_stego, 54, SEEK_SET);
    return e_success;
}

/*
  Decode magic string size
*/
Status decode_magic_string_size(DecodeInfo *decInfo)
{
    //Reads the size of the magic string encoded in the image
    return decode_size_from_lsb(&decInfo->magic_string_size, decInfo);
}

/*
 Decode and validate magic string
*/
Status decode_magic_string(DecodeInfo *decInfo)
{
    
    //Decodes the magic string and validates it against user input.
    char user_magic_string[20];

    printf("Enter the magic string: ");
    scanf("%s", user_magic_string);

    if (decode_data_from_image(decInfo->original_magic_string,
                               decInfo->magic_string_size,
                               decInfo) != e_success)
    {
        return e_failure;
    }

    if (strcmp(user_magic_string,
               decInfo->original_magic_string) == 0)
    {
        printf("INFO : Magic string matched successfully \n");
        return e_success;
    }
    else
    {
        printf("ERROR: Magic string mismatch \n");
        return e_failure;
    }
}

/*
 Decode secret file extension size
 */
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    //Decodes the length of the secret file extension.
    return decode_size_from_lsb(&decInfo->out_file_extn_size, decInfo);
}

/*
  Decode secret file extension
*/
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    /* Decode extension from image (but we will ignore it) */
    if (decode_data_from_image(decInfo->out_file_extn,
                               decInfo->out_file_extn_size,
                               decInfo) != e_success)
        return e_failure;

    /* Force output file name as output.txt */
    strcpy(decInfo->out_file_name, "output.txt");
    decInfo->out_fname = decInfo->out_file_name;

    decInfo->fptr_out = fopen(decInfo->out_fname, "wb");
    if (decInfo->fptr_out == NULL)
        return e_failure;

    return e_success;
}


/*
  Decode secret file size
 */
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    return decode_size_from_lsb(&decInfo->out_file_size, decInfo);
}

/*
  Decode secret file data
 */
Status decode_secret_data(DecodeInfo *decInfo)
{
   // Extracts secret file content from the image and writes it to output fil
    char *buffer = malloc(decInfo->out_file_size);
    if (buffer == NULL)
        return e_failure;

    decode_data_from_image(buffer,
                           decInfo->out_file_size,
                           decInfo);

    fwrite(buffer, decInfo->out_file_size,
           1, decInfo->fptr_out);

    free(buffer);
    return e_success;
}

/*
  Decode data from image
*/
Status decode_data_from_image(char *data, int size, DecodeInfo *decInfo)
{
    for (int i = 0; i < size; i++)
    {
        fread(decInfo->image_data, 8, 1,
              decInfo->fptr_stego_image);

        decode_byte_from_lsb(data, i,
                             decInfo->image_data);
    }
    data[size] = '\0';
    return e_success;
}

/*
  Decode one byte from LSB
 */
Status decode_byte_from_lsb(char *data,
                            int pos,
                            char *image_buffer)
{
    char ch = 0;

    for (int i = 0; i < 8; i++)
    {
        ch |= (image_buffer[i] & 1) << (7 - i);
    }

    data[pos] = ch;
    return e_success;
}

/*
  Decode size from LSB (32 bits)
*/
Status decode_size_from_lsb(int *size, DecodeInfo *decInfo)
{
    char buffer[32];
    *size = 0;

    fread(buffer, 32, 1,
          decInfo->fptr_stego_image);

    for (int i = 0; i < 32; i++)
    {
        *size |= (buffer[i] & 1) << (31 - i);
    }
    return e_success;
}
