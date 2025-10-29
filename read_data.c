// @File        read_data.c		 		
// @Author		JOSIMAR PEREIRA LEITE
// @country		Brazil
// @Date		29/10/2025
//
//
// Copyright (C) 2025  JOSIMAR PEREIRA LEITE
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
#include <stdio.h>

unsigned char fat16_jmp[3];
unsigned char fat16_oem[8];
unsigned short fat16_bytes_per_sector;
unsigned char fat16_sector_per_cluster;
unsigned short fat16_reserved_sector_count;
unsigned char fat16_number_of_fats;
unsigned short fat16_root_entry_count;
unsigned short fat16_total_of_sector;
unsigned char fat16_media;
unsigned short fat16_fat_size_16; // sector_per_fat
unsigned short fat16_sector_per_track;
unsigned short fat16_number_heads;
unsigned long fat16_hidden_sectors;
unsigned long fat16_total_sectors32;

const unsigned char * target = 0;
static unsigned char fat16_buf[512] = { 0 };
int i;

///////////////////////////////////////////////////////////////////////////////////
//
//
//
//
static void fat16_get_bpb(void)
{
	fat16_jmp[0] = fat16_buf[0];
	fat16_jmp[1] = fat16_buf[1];
	fat16_jmp[2] = fat16_buf[2];
	fat16_oem[0] = fat16_buf[3];
	fat16_oem[1] = fat16_buf[4];
	fat16_oem[2] = fat16_buf[5];
	fat16_oem[3] = fat16_buf[6];
	fat16_oem[4] = fat16_buf[7];
	fat16_oem[5] = fat16_buf[8];
	fat16_oem[6] = fat16_buf[9];
	fat16_oem[7] = fat16_buf[10];
	fat16_bytes_per_sector = ((fat16_buf[12] << 8)|fat16_buf[11]);
	fat16_sector_per_cluster = (fat16_buf[13]);
	fat16_reserved_sector_count = ((fat16_buf[15]<<8)|fat16_buf[14]);
	fat16_number_of_fats = (fat16_buf[16]);
	fat16_root_entry_count = ((fat16_buf[18]<<8)|fat16_buf[17]);
	fat16_total_of_sector = ((fat16_buf[20]<<8)|fat16_buf[19]);
	fat16_media = (fat16_buf[21]);
	fat16_fat_size_16 = ((fat16_buf[23]<<8)|fat16_buf[22]); // sector_per_fat
	fat16_sector_per_track = ((fat16_buf[25]<<8)|fat16_buf[24]);
	fat16_number_heads = ((fat16_buf[27]<<8)|fat16_buf[26]);
	fat16_hidden_sectors = ((fat16_buf[31]<<24)|(fat16_buf[30]<<16)|(fat16_buf[29]<<8)|(fat16_buf[28]));
	fat16_total_sectors32 = ((fat16_buf[35]<<24)|(fat16_buf[34]<<16)|(fat16_buf[33]<<8)|(fat16_buf[32]));
}
///////////////////////////////////////////////////////////////////////////////////
//
//
//
//
static void fat16_read_bpb(const unsigned char *file)
{	
	FILE* fin = fopen(file, "rb");
	fread(fat16_buf, 512, 1, fin);
	fclose(fin);
	
	fat16_get_bpb();
}
///////////////////////////////////////////////////////////////////////////////////
//
//
//
//
int main(void)
{	
	target = "0.ima";

	fat16_read_bpb(target);
	
	printf("oem ---------------------- ");
	for(i = 0; i < 8; i++)	printf("%c", fat16_oem[i]);
	printf("\n");
	printf("Bytes per sector --------- %d\n", fat16_bytes_per_sector);
	printf("Sector per cluster ------- %d\n", fat16_sector_per_cluster);
	printf("Reserved sector count ---- %d\n", fat16_reserved_sector_count);
	printf("Number of FATS ----------- %d\n", fat16_number_of_fats);
	printf("Root entry count --------- %d\n", fat16_root_entry_count);
	printf("total sectors ------------ %d\n", fat16_total_of_sector);
	printf("fat size 16 -------------- %d\n", fat16_fat_size_16);
	printf("sector per track --------- %d\n", fat16_sector_per_track);	
	printf("number heads ------------- %d\n", fat16_number_heads);	
	printf("hidden sectors ----------- %d\n", fat16_hidden_sectors);	
	printf("total sectors32 ---------- %d\n", fat16_total_sectors32);
		
	printf("\n-----------------------------------------------------\n\n");
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////////////////
	
	long RootDirectorySizeInSectors = (fat16_root_entry_count * 32) / fat16_bytes_per_sector;
	long FirstDataSector = fat16_reserved_sector_count + (fat16_number_of_fats * fat16_fat_size_16) + RootDirectorySizeInSectors;
	
	int num = 0;
	int cluster_size = fat16_bytes_per_sector * fat16_sector_per_cluster;
	FirstDataSector = (num * cluster_size) + (512 * FirstDataSector);	

	printf("Data diretory ------------ %d\n\n\n", FirstDataSector);
	
	unsigned char fat_directory_table[32];
	
	// read data directory
	FILE * file = fopen(target, "rb");	
	fseek(file, FirstDataSector, SEEK_SET);
	fread(fat_directory_table, 32, 1, file);
	fclose(file);
	
	// read 16 bytes from file
	for(i = 0; i < 16; i++)
	{
		printf("%c", fat_directory_table[i]);
	}
	
	return 0;
}
