#include <stdio.h>
#include<string.h>

#include"decode.h"
#include"common.h"


Status open_decode_files(DecodeInfo *decInfo)
{
	decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

	if (decInfo->fptr_stego_image == NULL)
	{
		printf("ERROR: Unable to open %s\n",
				decInfo->stego_image_fname);

		return e_failure;
	}

	return e_success;
}


Status decode_byte_from_lsb(char *image_buffer, char *data)
{
	char value = 0;
	int i;
	int bit;

	for (i = 0; i < 8; i++)
	{
		bit = image_buffer[i] & 1;

		value = value | (bit << i);
	}

	*data = value;

	return e_success;
}

Status decode_size_from_lsb(char *image_buffer, int *data)
{
	int value = 0;
	int i;
	int bit;

	for (i = 0; i < 32; i++)
	{
		bit = image_buffer[i] & 1;

		value = value | (bit << i);
	}

	*data = value;

	return e_success;
}

Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
	int len = strlen(magic_string);
	char image_buffer[8];
	char decoded[100];

	int i;

	for (i = 0; i < len; i++)
	{
		fread(image_buffer, 1, 8, decInfo->fptr_stego_image);

		decode_byte_from_lsb(image_buffer, &decoded[i]);
	}

	decoded[len] = '\0';

	if (strcmp(decoded, magic_string) != 0)
	{
		return e_failure;
	}

	return e_success;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
	char image_buffer[32];

	fread(image_buffer, 1, 32, decInfo->fptr_stego_image);

	decode_size_from_lsb(image_buffer, &decInfo->extn_size);

	return e_success;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
	char image_buffer[8];
	int i;

	for (i = 0; i < decInfo->extn_size; i++)
	{
		fread(image_buffer, 1, 8, decInfo->fptr_stego_image);
		decode_byte_from_lsb(image_buffer, &decInfo->extn_secret_file[i]);
	}

	decInfo->extn_secret_file[decInfo->extn_size] = '\0';

	return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
	char image_buffer[32];

	fread (image_buffer, 1, 32, decInfo -> fptr_stego_image);
	decode_size_from_lsb(image_buffer, &decInfo -> size_secret_file);
	return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
	char image_buffer[8];
	char data;
	int i;

	for (i = 0; i < decInfo->size_secret_file; i++)
	{
		fread(image_buffer, 1, 8, decInfo->fptr_stego_image);

		decode_byte_from_lsb(image_buffer, &data);

		fwrite(&data, 1, 1, decInfo->fptr_output);
	}

	return e_success;
}

Status open_output_file(DecodeInfo *decInfo)
{
	decInfo->fptr_output = fopen(decInfo->output_fname, "w");

	if (decInfo->fptr_output == NULL)
	{
		printf("ERROR: Unable to open output file %s\n",
				decInfo->output_fname);
		return e_failure;
	}

	return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
	if (open_decode_files(decInfo) == e_failure)
	{
		return e_failure;
	}

	fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

	if (decode_magic_string(MAGIC_STRING, decInfo) == e_failure)
	{
		printf("ERROR: Magic string not found. Invalid stego image.\n");
		return e_failure;
	}
	if (decode_secret_file_extn_size(decInfo) == e_failure)
	{
		printf("ERROR: Unable to decode extension size.\n");
		return e_failure;
	}
	if (decode_secret_file_extn(decInfo) == e_failure)
	{
		printf("ERROR: Unable to decode file extension.\n");
		return e_failure;
	}

	if (decode_secret_file_size(decInfo) == e_failure)
	{
		printf("ERROR: Unable to decode secret file size.\n");
		return e_failure;
	}

	if (open_output_file(decInfo) == e_failure)
	{
		printf("ERROR: Unable to create output file.\n");
		return e_failure;
	}
	if (decode_secret_file_data(decInfo) == e_failure)
	{
		printf("ERROR: Unable to decode secret file data.\n");
		return e_failure;
	}

	fclose(decInfo->fptr_stego_image);
	fclose(decInfo->fptr_output);
	return e_success;
}

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    decInfo->stego_image_fname = argv[2];

    if (argv[3] != NULL)
    {
        decInfo->output_fname = argv[3];
    }
    else
    {
        decInfo->output_fname = "decoded.txt";
        printf("INFO: Output File not mentioned. Creating decoded.txt as default\n");
    }

    return e_success;
}
