#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    //Reads BMP width & height from header and returns total pixel capacity in bytes.
    uint width = 0, height = 0;
    // Seek to 18th byte (width)
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    if (fread(&width, sizeof(int), 1, fptr_image) != 1) {
        return 0;
    }
    // Read the height (an int)
    if (fread(&height, sizeof(int), 1, fptr_image) != 1) {
        return 0;
    }

    // Return image capacity (3 bytes per pixel - 24-bit BMP)
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{

    //Returns the size of the secret file without disturbing the file pointer.
    long cur = ftell(fptr);
    fseek(fptr, 0, SEEK_END);
    long size = ftell(fptr);
    fseek(fptr, cur, SEEK_SET); // restore original pos
    if (size < 0) return 0;
    return (uint)size;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //its used to read the command line argu and file name  and validate it
    // argv[1] is operation, argv[2] src image, argv[3] secret, argv[4] optional stego name
    encInfo->src_image_fname = argv[2];
    encInfo->secret_fname = argv[3];
    if (argv[4] != NULL)
    {
        encInfo->stego_image_fname = argv[4];
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }

    char *ext = strrchr(encInfo->secret_fname, '.');
    if (ext == NULL)
    {
        // allow default extension if none found, but original code returned failure
        // to keep logic same, return failure if no extension
        return e_failure;
    }
    strncpy(encInfo->extn_secret_file, ext, sizeof(encInfo->extn_secret_file)-1);
    encInfo->extn_secret_file[sizeof(encInfo->extn_secret_file)-1] = '\0';
    return e_success;
}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file (binary mode)
    //Opens source BMP, secret file, and creates stego BMP in binary mode.
    printf("INFO : Opening required files.\n");
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen src_image");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);
        return e_failure;
    }

    // Secret file (binary)
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen secret");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
        fclose(encInfo->fptr_src_image);
        return e_failure;
    }

    // Stego Image file (binary write)
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen stego");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);
        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);
        return e_failure;
    }
    printf("INFO:open beautiful .bmp\n");
    printf("INFO:open secret .txt\n");
    printf("INFO:open %s\n",encInfo->stego_image_fname);
    printf("INFO:Done\n");

    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    //Copies the first 54 bytes (BMP header) unchanged to the stego image.
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    uint required_capacity = (strlen(MAGIC_STRING) * 8) + (4 * 8) +
                             (strlen(encInfo->extn_secret_file) * 8) + (4 * 8) +
                             (encInfo->size_secret_file * 8);

    if (encInfo->image_capacity > required_capacity)
    {
        return e_success;
    }
    else
    {
        fprintf(stderr, "Error: Image capacity (%u) is not sufficient; required %u\n", encInfo->image_capacity, required_capacity);
        return e_failure;
    }
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    //Copies the first 54 bytes (BMP header) unchanged to the stego image.
    unsigned char header[54];
    fseek(fptr_src_image, 0, SEEK_SET);
    if (fread(header, 1, 54, fptr_src_image) != 54) {
        return e_failure;
    }
    if (fwrite(header, 1, 54, fptr_dest_image) != 54) {
        return e_failure;
    }
    return e_success;
}

/* encode a single byte into 8 image bytes (LSB) */
Status encode_byte_to_lsb(char data, unsigned char *image_buffer)
{
    //Encodes one character by storing its 8 bits into LSBs of 8 image bytes.
    for (int i = 7; i >= 0; i--)
    {
        unsigned char bit = (data >> i) & 1;
        image_buffer[7 - i] &= 0xFE; /* clear LSB */
        image_buffer[7 - i] |= bit;
    }
    return e_success;
}

/* encode a 32-bit integer (size) into 32 image bytes (LSB) */
Status encode_size_to_lsb(int size, unsigned char *imageBuffer)
{
    //Encodes a 32-bit integer size into LSBs of 32 image bytes.
    for (int i = 31; i >= 0; i--)
    {
        unsigned char bit = (size >> i) & 1;
        imageBuffer[31 - i] &= 0xFE;// get bits and make other bits 1
        imageBuffer[31 - i] |= bit; //set bits from lsb position
    }
    return e_success;
}

Status encode_magic_string_size(int size, EncodeInfo *encInfo)
{
    // read 32 bytes from source image, encode size (32 bits), write 32 bytes to stego
    if (fread(encInfo->image_data, 1, 32, encInfo->fptr_src_image) != 32) return e_failure;
    encode_size_to_lsb(size, encInfo->image_data);
    if (fwrite(encInfo->image_data, 1, 32, encInfo->fptr_stego_image) != 32) return e_failure;
    return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    int len = strlen(magic_string);
    for (int i = 0; i < len; ++i)
    {
        if (fread(encInfo->image_data, 1, 8, encInfo->fptr_src_image) != 8) return e_failure;
        encode_byte_to_lsb(magic_string[i], encInfo->image_data);
        if (fwrite(encInfo->image_data, 1, 8, encInfo->fptr_stego_image) != 8) return e_failure;
    }
    return e_success;
}

Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    if (fread(encInfo->image_data, 1, 32, encInfo->fptr_src_image) != 32) return e_failure;
    encode_size_to_lsb(size, encInfo->image_data);
    if (fwrite(encInfo->image_data, 1, 32, encInfo->fptr_stego_image) != 32) return e_failure;
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    int len = strlen(file_extn);
    for (int i = 0; i < len; i++)
    {
        if (fread(encInfo->image_data, 1, 8, encInfo->fptr_src_image) != 8) return e_failure;
        encode_byte_to_lsb(file_extn[i], encInfo->image_data);
        if (fwrite(encInfo->image_data, 1, 8, encInfo->fptr_stego_image) != 8) return e_failure;
    }
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    if (fread(encInfo->image_data, 1, 32, encInfo->fptr_src_image) != 32) return e_failure;
    encode_size_to_lsb((int)file_size, encInfo->image_data);
    if (fwrite(encInfo->image_data, 1, 32, encInfo->fptr_stego_image) != 32) return e_failure;
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    int ch;
    while ((ch = fgetc(encInfo->fptr_secret)) != EOF)
    {
        if (fread(encInfo->image_data, 1, 8, encInfo->fptr_src_image) != 8) return e_failure;
        encode_byte_to_lsb((char)ch, encInfo->image_data);
        if (fwrite(encInfo->image_data, 1, 8, encInfo->fptr_stego_image) != 8) return e_failure;
    }
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
   char buffer[1024];
    int bytes;

    while ((bytes = fread(buffer, 1, sizeof(buffer), fptr_src)) > 0)
    {
        fwrite(buffer, 1, bytes, fptr_dest);
    }

    return e_success;
}

/* Since copy_remaining_img_data needs a buffer but we don't have access to encInfo here,
   declare a static buffer used only in this function */


Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) != e_success)
    {
        printf("ERROR: Opening files failed\n");
        return e_failure;
    }
    printf("INFO : ## Encoding procedure started ##\n");
    printf("INFO :Files opened successfully\n");
     printf("INFO:Done\n");
    
    if(check_capacity(encInfo) != e_success)
    {
        printf("ERROR: Image does not have enough capacity\n");
        return e_failure;
    }

    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        printf("ERROR: Copying BMP header failed\n");
        return e_failure;
    }
    printf("INFO :BMP header copied successfully\n");
     printf("INFO:Done\n");

    if(encode_magic_string_size(strlen(MAGIC_STRING), encInfo) != e_success)
    {
        printf("ERROR: Encoding magic string size failed\n");
        return e_failure;
    }
    printf("INFO :Magic string size encoded successfully\n");
     printf("INFO:Done\n");


    if(encode_magic_string(MAGIC_STRING, encInfo) != e_success)
    {
        printf("ERROR: Encoding magic string failed\n");
        return e_failure;
    }
    printf("INFO :Magic string encoded successfully\n");
     printf("INFO:Done\n");

    char *ext = strrchr(encInfo->secret_fname, '.');
    if (ext == NULL)
        ext = ".txt";  

    int ext_len = strlen(ext);

    if (encode_secret_file_extn_size(ext_len, encInfo) != e_success)
    {
        printf("ERROR: Encoding extension size failed\n");
        return e_failure;
    }
    printf("INFO :Extension size encoded successfully\n");
     printf("INFO:Done\n");

    if(encode_secret_file_extn(ext, encInfo) != e_success)
    {
        printf("ERROR: Encoding extension failed\n");
        return e_failure;
    }
    printf("INFO :Extension encoded successfully\n");
     printf("INFO:Done\n");

   
    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) != e_success)
    {
        printf("ERROR: Encoding secret file size failed\n");
        return e_failure;
    }
    printf("INFO :Secret file size encoded successfully\n");
     printf("INFO:Done\n");


    if(encode_secret_file_data(encInfo) != e_success)
    {
        printf("ERROR: Encoding secret data failed\n");
        return e_failure;
    }
    printf("INFO :Secret file data encoded successfully\n");
     printf("INFO:Done\n");


    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        printf("ERROR: Copying remaining image data failed\n");
        return e_failure;
    }
    printf("INFO :Remaining image data copied\n");
     printf("INFO:Done\n");

    return e_success;
}