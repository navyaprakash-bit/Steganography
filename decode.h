#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include"types.h"

#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
	char *stego_image_fname;
	FILE *fptr_stego_image;

	char *output_fname;
	FILE *fptr_output;

	int extn_size;
	char extn_secret_file[MAX_FILE_SUFFIX];
	int size_secret_file;
} DecodeInfo;

Status open_decode_files(DecodeInfo *decInfo);

Status decode_secret_file_extn(DecodeInfo *decInfo);

Status decode_secret_file_data(DecodeInfo *decInfo);

Status do_decoding(DecodeInfo *decInfo);

Status open_output_file(DecodeInfo *decInfo);

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);
#endif
