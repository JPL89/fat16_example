// @File        read_root.c		 		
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

#define ATTR_READ_ONLY 0x01
#define ATTR_HIDDEN 0x02
#define ATTR_SYSTEM 0x04
#define ATTR_VOLUME_ID 0x08
#define ATTR_DIRECTORY 0x10
#define ATTR_ARCHIVE 0x20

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

long first_root_sector = 0;
long root_directory_sectors = 0;
long root_entry_data = 0;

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
void fat16_print_root(unsigned short number_of_cluster)
{
	number_of_cluster = (number_of_cluster * 32);
	
	root_entry_data = number_of_cluster + root_entry_data;
	
	unsigned char fat_directory_table[32];
	
	// read root directory
	FILE * file = fopen(target, "rb");	
	fseek(file, root_entry_data, SEEK_SET);
	fread(fat_directory_table, 32, 1, file);
	fclose(file);
	
	// filename
	printf("Filename           ");
	for(i = 0; i < 8; i++){
		printf("%c", fat_directory_table[i]);
	}	
	// extension
	printf("\nExtension          ");
	for(i = 8; i < 11; i++){
		printf("%c", fat_directory_table[i]);
	}
	// attributes
	if( fat_directory_table[11] == 0x01) {
		printf("\nAttribute          READ ONLY");
	}
	else if ( fat_directory_table[11] == 0x02){
		printf("\nAttribute          HIDDEN");
	} 
	else if ( fat_directory_table[11] == 0x04){
		printf("\nAttribute          SYSTEM");
	}
	else if ( fat_directory_table[11] == 0x08){
		printf("\nAttribute          VOLUME ID");
	}
	else if ( fat_directory_table[11] == 0x10){
		printf("\nAttribute          DIRECTORY");
	}	
	else {
		printf("\nAttribute          ARCHIVE\n");
	}
	// CREATION
	long crt = fat_directory_table[15]<<8|fat_directory_table[14];
	unsigned char seconds = (crt & 0x1F) << 1; // bits 0..4
	unsigned char minutes = (crt >> 5) & 0x3F; // bits 5..10
	unsigned char hours = (crt >> 11) & 0xFF; // bits 11..15
	printf("Create             %d:%d:%d\n", hours, minutes, seconds);
	
	// DATE
	long dt = fat_directory_table[17]<<8|fat_directory_table[16];
	unsigned char day = (dt & 0x1F); // bits 0..4
	unsigned char month = (dt >> 5) & 0x0F; // bits 5..8
	unsigned short year = (dt >> 9) & 0x7F; // bits 9..15
	year = (year + 1980);
	printf("Date               %d/%d/%d\n", day, month, year);
	
	// Cluster
	unsigned short cl = fat_directory_table[27]<<8|fat_directory_table[26];
	printf("Cluster            %d\n", cl);
	
	// Cluster
	unsigned short sz = fat_directory_table[31]<<24|fat_directory_table[30]<<16|
	fat_directory_table[29]<<8|fat_directory_table[28];
	
	printf("Filesize           %d", sz);
	
	printf("\n\n\n");
	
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
	
	first_root_sector = fat16_reserved_sector_count + fat16_number_of_fats * fat16_fat_size_16;
	root_directory_sectors = (fat16_root_entry_count * 32) / 32;	
	root_entry_data = (first_root_sector * root_directory_sectors);

	fat16_print_root( 0 );
	fat16_print_root( 1 );
	fat16_print_root( 2 );
	
	return 0;
}
