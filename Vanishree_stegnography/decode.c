#include "decode.h"
#include<stdio.h>
#include "types.h"
#include<string.h>

Status decode_open_files(DecodeInfo *decInfo)
{
    // Src Image file
    decInfo->fptr_stego = fopen(decInfo->stego_fname, "rb");
    // Do Error handling
    if (decInfo->fptr_stego == NULL)
    {
    	perror("fopen"); // while file opening any error, print that error
    	fprintf(stderr, "ERROR: Unable to open file %s\n",decInfo->stego_fname);

    	return e_failure;
    }
    return e_success;

}
Status read_and_validate_decode_args(char*argv[], DecodeInfo*decInfo)
{
    /*check argv[2] is having ".bmp" extn
    yes->store argv[2] to  decInfo*/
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
    decInfo->stego_fname = argv[2];

    /*if argv[3] == NULL
    yes-> store default for output file to decInfo*/
    if(argv[3]==NULL)
    {
       strcpy(decInfo->dest_fname , "decoded");
       return e_success;
    }
    else
    {
        /*3.check argv[3] is not having "."*/
        if(strchr(argv[3], '.')!=NULL)
        {
           printf("invalid decode file\n");
           return e_failure;
        }
        else
        {
             strcpy(decInfo->dest_fname,argv[3]);
            return e_success;
        }
    }
}
Status do_decoding(DecodeInfo*decInfo)
{
    /*
        1.open stego file*/
        Status ret=decode_open_files(decInfo);
    
        if(ret == e_failure)
        {
            printf(" File open failed\n");
            return e_failure;
        }


        /*call skip_bmp_header(decInfo->fptr_stego)*/
        ret = skip_bmp_header(decInfo->fptr_stego);
        if(ftell(decInfo->fptr_stego)!=54)
        {
            return e_failure;
        }
        if(ret == e_failure)
        {
            printf(" File open failed\n");
            return e_failure;
        }




        /*3. char magic_string[50];*/
        char magic_string[50];
        /*4.call decode_agic_string(decInfo->fptr_stego, magic_string)*/
        ret = decode_magic_string(decInfo->fptr_stego, magic_string);
        //printf("Magic decoded bytes: %hd %hd\n", magic_string[0], magic_string[1]);
        if(ret == e_failure)
        {
            return e_failure;
        }


        /*after decoding magic string
        5.read magic string from user*/
        char user_magic_string[50];
        printf("Enter the magic string:");
        
        scanf("%s",user_magic_string) ;
         printf("\n");
        getchar();

        /*
        6.compare user entered and decode magic string are same?
            no->printf("ERROR : Invalid magic string");
             return e_failure;*/
    
        if(strcmp(user_magic_string,magic_string)!=0)
        {
            printf("ERROR : Invalid magic string\n");
            return e_failure;
        }
        
        
        /*7.int extn_size;*/
         int extn_size;   
        /* 8.decode_extn_size(decInfo->fptr_stego, &extn_size);*/
        ret = decode_extn_size(decInfo->fptr_stego, &extn_size);
        if(ret == e_failure || extn_size <= 0 || extn_size >= 50)
        {
            printf("Invalid extension size\n");
            return e_failure;
        }

        int file_size;
        /*9.char extn[10];*/
        char extn[50];
        /*10.decode_extn(decInfo->fptr_stego, extn, extn_size)*/
        ret = decode_extn(decInfo->fptr_stego, extn, extn_size);
        if(ret == e_failure)
        {
            return e_failure;
        }
       
        // /*11. concatinate output file name with decode extn*/
        //char out_file[100];
        strcpy(decInfo->output_fname, decInfo->dest_fname);
        strcat(decInfo->output_fname, extn);

        /*12.open output file*/
        decInfo->fptr_dest = fopen(decInfo->output_fname, "wb");

            if (decInfo->fptr_dest == NULL)
            {
                perror("fopen");
                return e_failure;
            }

        /*14.decode_sec_file_size(decInfo->fptr_stego, &file_size);*/
        ret = decode_sec_file_size(decInfo->fptr_stego, &file_size);
        if(ret == e_failure)
        {
            return e_failure;
        }

        //15.decode_sec_data(decInfo->fptr_stego, decInfo->fptr_dest, file_size);
        ret = decode_sec_data(decInfo->fptr_stego, decInfo->fptr_dest, file_size);
        if(ret == e_failure)
        {
            return e_failure;
        }
        //16.close files
        fclose(decInfo->fptr_stego);
        fclose(decInfo->fptr_dest);

        //17.return success
        return e_success;
        
    

}
Status skip_bmp_header(FILE*stego)
{
    fseek(stego,54,SEEK_SET);
    //printf("%ld\n",ftell(stego));
    return e_success;
}

Status decode_magic_string(FILE *stego , char *magic_string)
{
    for(int i = 0; i < 2; i++)   
    {
        char temp[8];
        fread(temp, 8, 1, stego);
        magic_string[i] = lsb_to_byte(temp);
    }

    magic_string[2] = '\0';
    //printf("%ld\n", ftell(stego));
    printf("Decoded magic string successfully\n");
    printf("\n");
    return e_success;
}
char lsb_to_byte(char *buffer)
{
    char data = 0;

    for (int i = 0; i < 8; i++)
    {
        char bit;

        bit = buffer[i] & 1;        
        bit = bit <<  (7-i);       
        data = data | bit;          
    }
    return data;

}

int lsb_to_size(char * buffer )//32 bytes
{
    //logic
    
    int data = 0;
    for (int i = 0; i < 32; i++)
    {
        int bit;

        bit = buffer[i] & 1;        
        bit = bit <<  (31-i);      
        data = data | bit;          
    }
    return data;
}

Status decode_extn_size(FILE*stego, int * extn_size)
{
    char temp[32];
    fread(temp,32,1,stego);
    *extn_size = lsb_to_size(temp);
    
    //printf("%ld\n", ftell(stego));
    printf("Extention size decoded successfully!\n");
     printf("\n");
    return e_success;
    

}

Status decode_extn(FILE *stego, char *extn, int extn_size)
{
    char temp_buffer[8];
    for(int i = 0; i < extn_size; i++)
    {
        fread(temp_buffer, 8, 1, stego);
        extn[i] = lsb_to_byte(temp_buffer);
    }

    extn[extn_size] = '\0';
    //printf("%ld\n", ftell(stego));
    printf("Extension decoded successfully!\n");
    printf("\n");
    return e_success;
}

 Status decode_sec_file_size(FILE*stego,int *file_size)
{
   
    char temp[32];
    fread(temp,32,1,stego);
    *file_size = lsb_to_size(temp);
    //printf("%ld\n", ftell(stego));
    printf("secret file size decoded successfully!\n");
    printf("\n");
    return e_success;
    
}



Status decode_sec_data(FILE*stego, FILE*dest, int file_size)
{
    char temp_buffer[8];
    for(int i=0; i<file_size;i++)
    {
        fread(temp_buffer,8,1,stego);
        char ch= lsb_to_byte(temp_buffer);
        fwrite(&ch,1,1,dest);

    }
    //printf("%ld\n", ftell(stego));
    printf("Decoded secret data successfully\n");
    printf("\n");
    return e_success;
}

