// TripleDes.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "TripleDes.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define KEYMAXNUM 20
static unsigned char MastKey[KEYMAXNUM][16];
static unsigned char IcTmpSubKey[16],IcTmpSessionKey[8];
static unsigned char IP[] = {
	58,50,42,34,26,18,10, 2,
	60,52,44,36,28,20,12, 4,
	62,54,46,38,30,22,14, 6,
	64,56,48,40,32,24,16, 8,
	57,49,41,33,25,17, 9, 1,
	59,51,43,35,27,19,11, 3,
	61,53,45,37,29,21,13, 5,
	63,55,47,39,31,23,15, 7,
};
//Fp = IP^(-1)
static unsigned char FP[] = {
	40, 8,48,16,56,24,64,32,
	39, 7,47,15,55,23,63,31,
	38, 6,46,14,54,22,62,30,
	37, 5,45,13,53,21,61,29,
	36, 4,44,12,52,20,60,28,
	35, 3,43,11,51,19,59,27,
	34, 2,42,10,50,18,58,26,
	33, 1,41, 9,49,17,57,25,
};
static unsigned char PC1_C[] = {
	57,49,41,33,25,17, 9,
	1,58,50,42,34,26,18,
	10, 2,59,51,43,35,27,
	19,11, 3,60,52,44,36,
};
static unsigned char PC1_D[] = {
	63,55,47,39,31,23,15,
	7,62,54,46,38,30,22,
	14, 6,61,53,45,37,29,
	21,13, 5,28,20,12, 4,
};
static unsigned char PC2_C[] = {
	14,17,11,24, 1, 5,
	3,28,15, 6,21,10,
	23,19,12, 4,26, 8,
	16, 7,27,20,13, 2,
};
static unsigned char PC2_D[] = {
	41,52,31,37,47,55,
	30,40,51,45,33,48,
	44,49,39,56,34,53,
	46,42,50,36,29,32,
};
static unsigned char E[] = {
	32, 1, 2, 3, 4, 5,
	4, 5, 6, 7, 8, 9,
	8, 9,10,11,12,13,
	12,13,14,15,16,17,
	16,17,18,19,20,21,
	20,21,22,23,24,25,
	24,25,26,27,28,29,
	28,29,30,31,32, 1,
};
static unsigned char S[8][64] = {
	{
		14, 4,13, 1, 2,15,11, 8, 3,10, 6,12, 5, 9, 0, 7,
		0,15, 7, 4,14, 2,13, 1,10, 6,12,11, 9, 5, 3, 8,
		4, 1,14, 8,13, 6, 2,11,15,12, 9, 7, 3,10, 5, 0,
		15,12, 8, 2, 4, 9, 1, 7, 5,11, 3,14,10, 0, 6,13
		},
	{
		15, 1, 8,14, 6,11, 3, 4, 9, 7, 2,13,12, 0, 5,10,
		3,13, 4, 7,15, 2, 8,14,12, 0, 1,10, 6, 9,11, 5,
		0,14, 7,11,10, 4,13, 1, 5, 8,12, 6, 9, 3, 2,15,
		13, 8,10, 1, 3,15, 4, 2,11, 6, 7,12, 0, 5,14, 9
		},
	{
		10, 0, 9,14, 6, 3,15, 5, 1,13,12, 7,11, 4, 2, 8,
		13, 7, 0, 9, 3, 4, 6,10, 2, 8, 5,14,12,11,15, 1,
		13, 6, 4, 9, 8,15, 3, 0,11, 1, 2,12, 5,10,14, 7,
		1,10,13, 0, 6, 9, 8, 7, 4,15,14, 3,11, 5, 2,12
		},
	{
		7,13,14, 3, 0, 6, 9,10, 1, 2, 8, 5,11,12, 4,15,
		13, 8,11, 5, 6,15, 0, 3, 4, 7, 2,12, 1,10,14, 9,
		10, 6, 9, 0,12,11, 7,13,15, 1, 3,14, 5, 2, 8, 4,
		3,15, 0, 6,10, 1,13, 8, 9, 4, 5,11,12, 7, 2,14
		},
	{
		2,12, 4, 1, 7,10,11, 6, 8, 5, 3,15,13, 0,14, 9,
		14,11, 2,12, 4, 7,13, 1, 5, 0,15,10, 3, 9, 8, 6,
		4, 2, 1,11,10,13, 7, 8,15, 9,12, 5, 6, 3, 0,14,
		11, 8,12, 7, 1,14, 2,13, 6,15, 0, 9,10, 4, 5, 3
		},
	{
		12, 1,10,15, 9, 2, 6, 8, 0,13, 3, 4,14, 7, 5,11,
		10,15, 4, 2, 7,12, 9, 5, 6, 1,13,14, 0,11, 3, 8,
		9,14,15, 5, 2, 8,12, 3, 7, 0, 4,10, 1,13,11, 6,
		4, 3, 2,12, 9, 5,15,10,11,14, 1, 7, 6, 0, 8,13
		},
	{
		4,11, 2,14,15, 0, 8,13, 3,12, 9, 7, 5,10, 6, 1,
		13, 0,11, 7, 4, 9, 1,10,14, 3, 5,12, 2,15, 8, 6,
		1, 4,11,13,12, 3, 7,14,10,15, 6, 8, 0, 5, 9, 2,
		6,11,13, 8, 1, 4,10, 7, 9, 5, 0,15,14, 2, 3,12
		},
	{
		13, 2, 8, 4, 6,15,11, 1,10, 9, 3,14, 5, 0,12, 7,
		1,15,13, 8,10, 3, 7, 4,12, 5, 6,11, 0,14, 9, 2,
		7,11, 4, 1, 9,12,14, 2, 0, 6,10,13,15, 3, 5, 8,
		2, 1,14, 7, 4,10, 8,13,15,12, 9, 0, 3, 5, 6,11
		},
};
/* P is a permutation on the selected combination of the current L and key.*/
unsigned char P[] = {
	16, 7,20,21,
	29,12,28,17,
	1,15,23,26,
	5,18,31,10,
	2, 8,24,14,
	32,27, 3, 9,
	19,13,30, 6,
	22,11, 4,25,
};

BOOL savekey(unsigned char* KeyValue,int DataLen,int IndexNo)
{
	if((KeyValue!=NULL) && ((DataLen==8) || (DataLen==16)) && (IndexNo>0) && (IndexNo<=KEYMAXNUM))
	{
		memcpy(MastKey[IndexNo-1],KeyValue,DataLen);
		return(1);
	}
	return(0);
}
void expand(unsigned char* in_str,unsigned char* out_str)
{
	int i,j;
	unsigned char tmp;
	for(i=0;i<8;i++)
	{
		tmp=128;
		for(j=0;j<8;j++)
		{
			out_str[i*8+j]=((tmp & in_str[i])!=0)?1:0;
			tmp>>=1;
		}
	}
}
void compress(unsigned char* in_str,unsigned char* out_str)
{
	int i,j;
	unsigned char tmp;
	for(i=0;i<8;i++)
	{
		out_str[i]=0;
		tmp=128;
		for(j=0;j<8;j++)
		{
			if(in_str[i*8+j]!=0)
				out_str[i]+=tmp;
			tmp>>=1;
		}
	}
}
void setkey(unsigned char *keybuf,unsigned char *keyarray)
{
	unsigned char shifts[] = {1,1,2,2,2,2,2,2,1,2,2,2,2,2,2,1};
	unsigned char C[28],D[28],c_buf[28],d_buf[28];
	int shift_times;
//	register m, n, t;
	int m,n,t;
	
	for (m=0; m<28; m++)
	{
		C[m] = keybuf[PC1_C[m]-1];
		D[m] = keybuf[PC1_D[m]-1];
	}
	for(t=0;t<16;t++)
	{
		shift_times=shifts[t]%28;
		for(m=0;m<shift_times;m++)
		{
			c_buf[m]=C[m];
			d_buf[m]=D[m];
		}
		for(m=0,n=shift_times;n<28;m++,n++)
		{
			C[m]=C[n];
			D[m]=D[n];
		}
		for(m=28-shift_times,n=0;n<shift_times;m++,n++)
		{
			C[m]=c_buf[n];
			D[m]=d_buf[n];
		}
		n=t*48;
		for (m=0; m<24; m++)
		{
			keyarray[n+m] = C[PC2_C[m]-1];
			keyarray[n+m+24] = D[PC2_D[m]-29];
		}
	}
}
void en_decrypt(unsigned char *key_group,unsigned char *data_buf,BOOL en_de_flag)
{
	unsigned char L[64],R[32],f[32],preS[48];
//	register m,n,t;
	int m,n,t;
	unsigned char tmp_chr;

	// IP (data init)
	for(m=0;m<32;m++)
		L[m]=data_buf[IP[m]-1];
	for (m=0,n=32;m<32;m++,n++)
		R[m]=data_buf[IP[n]-1];

	// Perform an encryption operation 16 times.
	for(t=0; t<16; t++)
	{
		if(en_de_flag)
			n=t*48;
		else
			n=(15-t)*48;
		for (m=0; m<32; m++)
			L[m+32] = L[m];
		for (m=0; m<32; m++)
			L[m] = R[m];
		// Expand R(32->48) and XOR(K)
		for (m=0; m<48; m++)
			preS[m] = R[E[m]-1] ^ key_group[n+m];

		for (m=0; m<8; m++)
		{
			n = 6*m;
			tmp_chr = S[m][(preS[n]<<5)+
				(preS[n+1]<<3)+
				(preS[n+2]<<2)+
				(preS[n+3]<<1)+
				(preS[n+4]<<0)+
				(preS[n+5]<<4)];
			n = 4*m;
			f[n] = (tmp_chr>>3)&01;
			f[n+1] = (tmp_chr>>2)&01;
			f[n+2] = (tmp_chr>>1)&01;
			f[n+3] = (tmp_chr>>0)&01;
		}

		// get new R
		for (m=0; m<32; m++)
			R[m] = L[m+32] ^ f[P[m]-1];
	}
	// L<-->R
	for (m=0; m<32; m++)
	{
		tmp_chr = L[m];
		L[m] = R[m];
		R[m] = tmp_chr;
	}

	for (m=32;m<64;m++)
		L[m] = R[m-32];
	//The final output
	for (m=0; m<64; m++)
		data_buf[m] = L[FP[m]-1];
}
void Des_En_De(unsigned char *key_input,unsigned char *data_in,unsigned char *data_out,BOOL En_DeFlag)
{
	unsigned char arraykey[768],tmp_expand[64];
	expand(key_input,tmp_expand);
	setkey(tmp_expand,arraykey);
	expand(data_in,tmp_expand);
	en_decrypt(arraykey,tmp_expand,En_DeFlag);
	compress(tmp_expand,data_out);
}
void WINAPI TripleDes(unsigned char *KeyInput,unsigned char *DataIn,unsigned char *DataOut,BOOL FlagEn_De)
{
	int i;
	unsigned char Lkey[8],Rkey[8];
	for(i=0;i<8;i++)
	{
		Lkey[i]=KeyInput[i];
		Rkey[i]=KeyInput[i+8];
	}
	Des_En_De(Lkey,DataIn,DataOut,FlagEn_De);
	Des_En_De(Rkey,DataOut,DataOut,!FlagEn_De);
	Des_En_De(Lkey,DataOut,DataOut,FlagEn_De);
}

