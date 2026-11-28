#include <stdio.h>
#include <string.h>
#include "types.h"
#include "encode.h"
#include "decode.h"

void print_usage(void)
{
	printf("INFO: Usage:\n");
	printf("Encoding: ./lsb_steg -e <.bmp file> <.txt file> [output file]\n");
	printf("Decoding: ./lsb_steg -d <.bmp file> [output file]\n");
}


int main(int argc, char *argv[])
{
	EncodeInfo encInfo;
	DecodeInfo decInfo;
	Status ret;
	if (argc < 2)
	{
		print_usage();
		return 1;
	}

	if (strcmp(argv[1], "-e") == 0)
	{
		if (argc < 4 || argc > 5)
		{
			print_usage();
			return 1;
		}

		encInfo.src_image_fname = argv[2];
		encInfo.secret_fname = argv[3];

		char *dot = strrchr(argv[3], '.');

		if (dot == NULL || strlen(dot + 1) >= MAX_FILE_SUFFIX)
		{
			printf("ERROR: Invalid secret file extension.\n");
			return 1;
		}

		strcpy(encInfo.extn_secret_file, dot + 1);

		if (argc == 5)
		{
			encInfo.stego_image_fname = argv[4];
		}
		else
		{
			encInfo.stego_image_fname = "steged_img.bmp";
			printf("INFO: Output File not mentioned. Creating steged_img.bmp as default\n");
		}

		ret = do_encoding(&encInfo);

		if (ret == e_failure)
		{
			printf("ERROR: Encoding failed.\n");
			return 1;
		}

		printf("INFO: Encoding completed successfully.\n");
	}

	else if (strcmp(argv[1], "-d") == 0)
	{
		if (argc < 3 || argc > 4)
		{
			print_usage();
			return 1;
		}

		ret = read_and_validate_decode_args(argv, &decInfo);

		if (ret == e_failure)
		{
			printf("ERROR: Invalid decoding arguments.\n");
			return 1;
		}

		ret = do_decoding(&decInfo);

		if (ret == e_failure)
		{
			printf("ERROR: Decoding failed.\n");
			return 1;
		}

		printf("INFO: Decoding completed successfully.\n");
	}
	else
	{
		print_usage();
		return 1;
	}

	return 0;
}
