#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"
#include <string.h>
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
	encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
	// Do Error handling
	if (encInfo->fptr_src_image == NULL)
	{
		perror("fopen");
		fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

		return e_failure;
	}

	// Secret file
	encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
	// Do Error handling
	if (encInfo->fptr_secret == NULL)
	{
		perror("fopen");
		fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

		return e_failure;
	}

	// Stego Image file
	encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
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

Status encode_size_to_lsb(int data, char *image_buffer)
{
	int i;
	int bit;

	for( i =0; i < 32 ; i++)
	{
		// Get the i-th bit from the data
		bit = (data >> i) & 1;
		image_buffer[i] = (image_buffer[i] & ~1) | bit;
	}
	return e_success;
}

Status encode_data_to_image( const char *data, int size, FILE *fptr_src_image,FILE *fptr_stego_image)
{
	int i;
	char image_buffer[8];

	for( i = 0; i < size; i++)
	{
		fread( image_buffer, 1, 8, fptr_src_image);
		encode_byte_to_lsb(data[i], image_buffer);
		fwrite(image_buffer, 1, 8, fptr_stego_image);
	}
	return e_success;
}

Status encode_byte_to_lsb( char data, char *image_buffer)
{
	int bit;
	int i;

	for( i = 0 ; i < 8; i++)
	{
		bit = (data >> i) & 1;
		image_buffer[i] = (image_buffer[i] & ~1) | bit;
	}
	return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
	char buffer[1024];
	int bytes_read = fread(buffer, 1, 1024, fptr_src);

	while( bytes_read > 0)
	{
		fwrite(buffer, 1, bytes_read, fptr_dest);

		bytes_read = fread(buffer, 1, 1024, fptr_src);
	}
	return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
	int len = strlen(magic_string);

	return 	encode_data_to_image(magic_string, len, encInfo -> fptr_src_image, encInfo -> fptr_stego_image);

}

Status encode_secret_file_extn( const char *file_extn, EncodeInfo *encInfo)
{
	int len = strlen(file_extn);

	return encode_data_to_image(file_extn, len, encInfo -> fptr_src_image, encInfo -> fptr_stego_image);

}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
	char image_buffer[32];

	fread( image_buffer,1, 32, encInfo -> fptr_src_image);
	printf("Encoding secret size = %ld\n", file_size);
	encode_size_to_lsb(file_size, image_buffer);
	fwrite(image_buffer, 1, 32, encInfo -> fptr_stego_image);

	return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
	long required_capacity = 0;

	encInfo -> image_capacity = get_image_size_for_bmp(encInfo -> fptr_src_image);

	encInfo->size_secret_file =
		get_file_size(encInfo->fptr_secret);

	required_capacity += encInfo -> size_secret_file * 8;
	required_capacity += strlen(encInfo -> extn_secret_file) * 8;
	required_capacity += strlen(MAGIC_STRING) * 8;
	required_capacity += 32;
	required_capacity += 32;

	if(required_capacity > encInfo -> image_capacity)
	{
		return e_failure;
	}
	return e_success;
}

uint get_file_size(FILE *fptr)
{
	uint size;

	fseek(fptr, 0, SEEK_END);
	size = ftell(fptr);
	rewind(fptr);

	return size;

}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
	char buffer[54];

	rewind(fptr_src_image);

	fread(buffer, 1, 54, fptr_src_image);
	fwrite(buffer, 1, 54, fptr_dest_image);

	return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
	char data;
	char image_buffer[8];

	for( int i = 0; i < encInfo -> size_secret_file; i++)
	{
		fread(&data, 1, 1, encInfo -> fptr_secret);
		fread(image_buffer, 1, 8, encInfo -> fptr_src_image);
		encode_byte_to_lsb(data, image_buffer);
		fwrite(image_buffer, 1, 8, encInfo -> fptr_stego_image);
	}
	return e_success;
}

Status encode_secret_file_extn_size(int extn_size, EncodeInfo *encInfo)
{
	char image_buffer[32];

	fread(image_buffer, 1, 32, encInfo->fptr_src_image);

	encode_size_to_lsb(extn_size, image_buffer);

	fwrite(image_buffer, 1, 32, encInfo->fptr_stego_image);

	return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
	if(open_files(encInfo) == e_failure)
	{
		return e_failure;
	}

	if(check_capacity(encInfo) == e_failure)
	{
		return e_failure;
	}
	if(copy_bmp_header(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_failure)
	{
		return e_failure;
	}
	printf("source position = %ld\n", ftell(encInfo->fptr_src_image));
	printf("stego position = %ld\n", ftell(encInfo->fptr_stego_image));

	if(encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
	{
		return e_failure;
	}
	if (encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_failure)
	{
		return e_failure;
	}
	if(encode_secret_file_extn(encInfo -> extn_secret_file, encInfo) == e_failure)
	{
		return e_failure;
	}
	if(encode_secret_file_size(encInfo -> size_secret_file, encInfo) == e_failure)
	{
		return e_failure;
	}
	if (encode_secret_file_data(encInfo) == e_failure)
	{
		return e_failure;
	}
	if (copy_remaining_img_data( encInfo -> fptr_src_image,encInfo -> fptr_stego_image) == e_failure)
	{
		return e_failure;
	}

	return e_success;
}

