#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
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
    	perror("fopen"); // while file opening any error, print that error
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
    /*
    1.check argv[2]==NULL
    yes-> printf(".bmp file not passed\n");
    return failure

    2.check strstr(argv[2],".bmp")==NULL
    yes->printf("invalid image file\n");
    return failure 
    
    3.encInfo->src_image_fname =argv[2]; // collecting address of .bmp file

    4.check argv[3] == NULL
    yes->print(".txt file not passed\n");
        retuen failure

    5.check strstr(argv[3], ".txt")==NULL
    yes->printf("invalid sec file name\n");
        return failure

    6.ecnInfo->sec_fname=argv[3]

    7.check argv[4]==NULL
    yes->encinfo->stego_image_fname="stego.bmp"
    no-validate and store to encInfo->stego_image_fname=argv[4]

    8. copy sec dile extn to encInfo->sec_fname array
        1.char *chr=strchr(encInfo->sec_fname, '.');
        2. strcpy(encInfo->extn_sec_file, chr);
    
    9.return success
    */

    if(argv[2]==NULL)
    {
        printf(".bmp file not passed\n");
        return e_failure;
    }
    if(strstr(argv[2],".bmp")==NULL)
    {
    printf("invalid image file\n");
    return e_failure;
    }
    encInfo->src_image_fname =argv[2];
    if(argv[3] == NULL)
    {
        printf(".txt file not passed\n");
        return e_failure;
    }
    if(strstr(argv[3], ".txt")==NULL)
    {
        printf("invalid secret file name\n");
        return e_failure;
    }
    encInfo->secret_fname=argv[3];
    if(argv[4]==NULL)
    {
        encInfo->stego_image_fname = "stego.bmp";
    }
    else
    {
       encInfo->stego_image_fname = argv[4];
    }
        char *chr=strchr(encInfo->secret_fname, '.');
         strcpy(encInfo->extn_secret_file, chr);
        printf("%s\n",encInfo->extn_secret_file);
    
        return e_success;
}

 Status do_encoding(EncodeInfo *encInfo)
{
    /*
        1.Open files
           ret = open_files(encInfo)
        2.check ret == failure
        yes->printf("Open file failed\n");
            return failure

        3.ret = check_capacity(EncodeInfo *encInfo);
        4.check ret == failure
            yes->printf()
            return failure
        5.copy_bmp_header(encInfo->fptr_src_image, encInfo->_stego_image);
        d-3/02/2026
        6.encode_magic_string(MAGIC_STRING, encInfo);
        7.encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo);
        8.encode_secret_file_extn(encInfo->extn_secret_file, encInfo);
        9. cal sec_file_size --> make sure to set offset back to first byte
        9.encode_secret_file_size(sec_file_size, encInfo);
        10.encode_secret_file_data(encInfo);
        11.copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);
        12.close 3 files
        13. return success
        

    */
        Status ret=open_files(encInfo);
    
        if(ret == e_failure)
        {
            printf(" File open failed\n");
            return e_failure;
        }
        ret = check_capacity(encInfo);
        if(ret == e_failure)
        {
            printf("invalid\n");
            return e_failure;
        }
        ret =copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image);
        if(ret == e_failure)
        {
            printf("ERROR\n");
            return e_failure;
        }

        
        ret =encode_magic_string(MAGIC_STRING, encInfo);
        if(ret == e_failure)
        {
            printf("ERROR\n");
            return e_failure;
        }
        ret =encode_secret_file_size(strlen(encInfo->extn_secret_file), encInfo);
        if(ret == e_failure)
        {
            printf("ERROR\n");
            return e_failure;
        }
        ret= encode_secret_file_extn(encInfo->extn_secret_file, encInfo);
        if(ret == e_failure)
        {
            printf("ERROR\n");
            return e_failure;
        }
        
        fseek(encInfo->fptr_secret,0,SEEK_END);
        long secret_file_size = ftell(encInfo->fptr_secret);
        rewind(encInfo->fptr_secret);
        encInfo->size_secret_file =secret_file_size;
        ret = encode_secret_file_size(encInfo->size_secret_file, encInfo);
        if(ret == e_failure)
        {
            printf("ERROR\n");
            return e_failure;
        }
        ret =encode_secret_file_data(encInfo);
        if(ret == e_failure)
        {
            printf("ERROR\n");
            return e_failure;
        }

        ret = copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image);
        if(ret == e_failure)
        {
            printf("ERROR\n");
            return e_failure;
        }
        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);
        fclose(encInfo->fptr_stego_image);
        return e_success;
    
}
Status check_capacity(EncodeInfo *encInfo)
{
    /*
    1.calcu;ate no of bytes for encoding from src file
         count = (magic_str_length + 
         exten_size(int) +
         exten_len +
          file_size(int) +
          file_data_len +) *8 +54

    2. check count<= src_file_size
        yes-> return success
        no-> return failure  */

       uint image_capacity;
       uint required_capacity;
       long secret_file_size;
       int magic_str_len;
       int extn_len;
       
       image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
       fseek(encInfo->fptr_secret, 0, SEEK_END);
       secret_file_size=ftell(encInfo->fptr_secret);
       rewind(encInfo->fptr_secret);

       encInfo->size_secret_file = secret_file_size;
       magic_str_len = strlen(MAGIC_STRING);
       extn_len = strlen(encInfo->extn_secret_file);

       required_capacity = (magic_str_len + sizeof(int) + extn_len + sizeof(int) + secret_file_size)*8 + 54;
       
       
        if(required_capacity>= image_capacity)
        {
            printf("ERROR: Image size is less than sourc file size\n");
            return e_failure;
        }  
        return e_success;      
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    /*
    char tem[55];
    fread(fptr_src_image, 54, 1,temp);
    fwrite(fptr_dest_image,54,1,temp);
    */
    char temp[54];
    rewind(fptr_src_image);
    fread(temp, 1, 54, fptr_src_image);
    fwrite(temp, 1, 54, fptr_dest_image);
    //printf("%ld\n", ftell(fptr_src_image));
    return e_success;

}

void encode_byte_to_lsb(char data, char *image_buffer)
{

    for(int i=0;i<8;i++)
    {
        char mask = 1 << (7-i);
        char bit = data & mask;
        image_buffer[i] = image_buffer[i] & 0xFe;
        bit = bit >> (7-i);
        image_buffer[i] = image_buffer[i] | bit;
    }
}
void encode_size_to_lsb(int data1, char * image_buffer1)
{
    for(int i=0;i<32;i++)
    {
        char mask = 1<<(31-i);
        char bit = data1 & mask;
        image_buffer1[i] = image_buffer1[i] & 0xFe;
        bit = (unsigned)(bit>>(31-i));
        image_buffer1[i] = image_buffer1[i] | bit;
    }
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    /*
        1.for(int i=1;i<=2;i++)
        {
            char temp[8];
            1.read 8 byte buffer src file and store to tem array
            2. byte_to_lsb(magic_string[i],temp)
            3.write temp array 8 bytes to stego file
        }
    */
    for(int i=0;magic_string[i]!='\0';i++)
    {
        char temp[8];
        fread(temp, 8,1 ,encInfo->fptr_src_image);
        encode_byte_to_lsb(magic_string[i],temp);
        fwrite(temp,8,1,encInfo->fptr_stego_image);
    }
    printf("Encoded magic string successfully\n");
    printf("\n");
    //printf("%ld\n", ftell(encInfo->fptr_src_image));
    return e_success;
}

Status encode_secret_file_extn_size(int file_extn_size, EncodeInfo *encInfo)
{
    /*
        char temp_buffer[32];
        1. read 32 bytes buffer from src file
        2.call size_to_lsb(file_extn_size,temp_buffer)
        3.write to temp_buffer to stego file
    */
    char temp_buffer[32];
    fread(temp_buffer,32,1,encInfo->fptr_src_image);
    encode_size_to_lsb(file_extn_size,temp_buffer);
    fwrite(temp_buffer,32,1,encInfo->fptr_stego_image);
    printf("Encoded Secret file extension size successfully\n");
    printf("\n");
   // printf("%ld\n",ftell(encInfo->fptr_src_image));
    return e_success;
}


Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    /*
        1.run a loop 0 to file_extn_len-1 times
        {
            1.char temp[8];
            2.read 8 bytes of buffer from src file
            3.call byte_to_lsb(file_extn[i], temp);
            4. write 8 bytes temp to stego file
        }  
    */
    for(int i=0;i<strlen(file_extn);i++)
    {
        char temp[8];
        fread(temp, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i],temp);
        fwrite(temp,8,1,encInfo->fptr_stego_image);
        
    }
    printf("Encoded secret file extension successfully\n");
    printf("\n");
   // printf("%ld\n",ftell(encInfo->fptr_src_image));
    return e_success;
} 

Status encode_secret_file_size(int sec_file_size, EncodeInfo *encInfo)
{
    /*
        1. char temp[32];
        2. read 32 bytes of buff from src file
        3. cal size_to_lsb(file_size, temp);
        4. write temp to stego file
    */
    char temp[32];
    fread(temp, 1, 32, encInfo->fptr_src_image);
    encode_size_to_lsb(sec_file_size,temp);
    fwrite(temp, 32, 1, encInfo->fptr_stego_image);
    //printf("%ld\n",ftell(encInfo->fptr_src_image));
    printf("Encoded secret file size successfully\n");
    printf("\n");
    return e_success; 
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    /*  1. run a loop until src_file reaching EOF
        {
            1. read a ch from sec file
            2. read 8 bytes buff from src file
            3.call byte_to_lsb(ch, temp)
            4.write temp to stego file
        }*/
    char temp[8];
    int ch;
    
   while ((ch = fgetc(encInfo->fptr_secret)) != EOF)
   {
        fread(temp, 1, 8, encInfo->fptr_src_image);
        encode_byte_to_lsb((unsigned char)ch, temp);
        fwrite(temp, 1, 8, encInfo->fptr_stego_image);
   }
   // printf("%ld\n", ftell(encInfo->fptr_src_image));
    printf("Encoded secret file data successfully\n");
    printf("\n");
    return e_success;
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    /* 1. run a loop until src file is reaching EOF
        {
            1. read a 1 byte from src file
            2.write 1 byte to dest file
        }*/
    int temp;
    while((temp = fgetc(fptr_src)) != EOF)
    {
        fputc(temp, fptr_dest);
    }
    printf("Last = %ld\n",ftell(fptr_src));
     printf("Copied remaining data successfully\n");
     printf("\n");
    return e_success;
}





