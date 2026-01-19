#include <stdio.h>
#include <stdlib.h>


typedef unsigned char U8;
typedef unsigned int U32;
typedef unsigned long long U64;

typedef signed int S32;

U8
dumpToFile(U32* arr_as_ints, U32 arrLength)
{
	U8* arr = (U8*)arr_as_ints;
	U8* image = (U8*)malloc(32*arrLength);
	if(!image)
	{
		fprintf(stderr, "Failed to allocate buffer");
		return 1;
	}
	else printf("allocation succeeded");

	for(U32 i = 0; i < arrLength*4; i += 4)
	{
		for(U32 j = 0; j < 4; ++j)
		{
			image[(i+j)*8]     = ((arr[i+3-j] & 128) >> 7) + '0';
			image[(i+j)*8 + 1] = ((arr[i+3-j] & 64)  >> 6) + '0';
			image[(i+j)*8 + 2] = ((arr[i+3-j] & 32)  >> 5) + '0';
			image[(i+j)*8 + 3] = ((arr[i+3-j] & 16)  >> 4) + '0';
			image[(i+j)*8 + 4] = ((arr[i+3-j] & 8)   >> 3) + '0';
			image[(i+j)*8 + 5] = ((arr[i+3-j] & 4)   >> 2) + '0';
			image[(i+j)*8 + 6] = ((arr[i+3-j] & 2)   >> 1) + '0';
			image[(i+j)*8 + 7] =  (arr[i+3-j] & 1)         + '0';
		}
	}

	FILE* f = fopen("dump.txt", "wb");
	if(f == NULL)
	{
		fprintf(stderr, "could not open file\n");
		return 2;
	}
	if(fwrite(image, 1, 32*arrLength, f) != 32*arrLength)
	{
		fclose(f);
		return 3;
	}

	fclose(f);
	return 0;
}

U8
dumpAsNumberList(U32* arr, U32 arrLength)
{
	FILE* f = fopen("dumpList.txt", "wb");
	if(!f)
	{
		fprintf(stderr, "could not open file\n");
		return 1;
	}
	
	for(U32 i = 0; i < arrLength; ++i)
	{
		fprintf(f, "%d\n", arr[i]);
	}

	fclose(f);

	return 0;
}


// Does not pass the view test
U8 
RNG_1(U32* buffer, U32 bufferLength, U64 seed)
{
	U32 val = (U32)seed;
	for(U32 i = 0; i < bufferLength; ++i)
	{
		val = val*2147476951 + 2147477113;
		buffer[i] = val;
	}

	return 0;
}


// Passes the view test
U8
RNG_2(U32* buffer, U32 bufferLength, U64 seed)
{
	U64 val = seed;
	U32* low = (U32*)&val;
	low = low;
	printf("low part of seed: %d\n", *low); 
	for(U32 i = 0; i < bufferLength; ++i)
	{
		val = (val*2147476951 + 2147477113)%4295006543;
		buffer[i] = *low;
	}

	return 0;
}



int
main(U32 argc, U8** charv)
{
	U32 length = 1 << 14;
	U32* rng = (U32*)malloc(length*4);
	RNG_2(rng, length, 70184230005);
	printf("generated\n");
	U8 r = dumpAsNumberList(rng, length);
	r = dumpToFile(rng, length);
	if(r) 
	{
		fprintf(stderr, "Failed to write to file\n");
		return 0;
	}


	
	return 0;
}
