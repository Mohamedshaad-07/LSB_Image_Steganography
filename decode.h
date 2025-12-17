
#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

/* Structure to store decoding information */
typedef struct _DecodeInfo
{
    /* Stego image info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output file info */
    FILE *fptr_out;
    char out_file_name[20];
    char *out_fname;

    /* Magic string */
    int magic_string_size;
    char original_magic_string[20];

    /* Secret file extension */
    int out_file_extn_size;
    char out_file_extn[10];

    /* Secret file size */
    int out_file_size;

    /* Buffer */
    char image_data[8];

} DecodeInfo;

/* Function prototypes */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);
Status do_decoding(DecodeInfo *decInfo);
Status open_files_decode(DecodeInfo *decInfo);

Status skip_bmp_header(FILE *fptr_stego);

Status decode_magic_string_size(DecodeInfo *decInfo);
Status decode_magic_string(DecodeInfo *decInfo);

Status decode_secret_file_extn_size(DecodeInfo *decInfo);
Status decode_secret_file_extn(DecodeInfo *decInfo);

Status decode_secret_file_size(DecodeInfo *decInfo);
Status decode_secret_data(DecodeInfo *decInfo);

Status decode_data_from_image(char *data, int size, DecodeInfo *decInfo);
Status decode_byte_from_lsb(char *data, int pos, char *image_buffer);
Status decode_size_from_lsb(int *size, DecodeInfo *decInfo);

#endif
