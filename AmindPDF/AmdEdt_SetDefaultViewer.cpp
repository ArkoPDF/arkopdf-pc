#include "pch.h"
#include "AmdEdt_SetDefaultViewer.h"

#include <string>
#include <atlbase.h>
#include <algorithm>
#include <afx.h>

#include <functional>
#include <lmaccess.h>

#include <memory>
#include <sddl.h>

struct md5_context
{
	DWORD total[2];
	DWORD state[4];
	unsigned char buffer[64];
};

#define GET_DWORD(n,b,i)                                       \
{                                                               \
    (n) = (DWORD) ((unsigned char *) b)[(i)]                           \
      | (((DWORD) ((unsigned char *) b)[(i)+1]) <<  8)                 \
      | (((DWORD) ((unsigned char *) b)[(i)+2]) << 16)                 \
      | (((DWORD) ((unsigned char *) b)[(i)+3]) << 24);                \
}

#define PUT_DWORD(n,b,i)                                       \
{                                                               \
    (((unsigned char *) b)[(i)]  ) = (unsigned char) (((n)      ) & 0xFF);      \
    (((unsigned char *) b)[(i)+1]) = (unsigned char) (((n) >>  8) & 0xFF);      \
    (((unsigned char *) b)[(i)+2]) = (unsigned char) (((n) >> 16) & 0xFF);      \
    (((unsigned char *) b)[(i)+3]) = (unsigned char) (((n) >> 24) & 0xFF);      \
}

void md5_process(struct md5_context *ctx, const unsigned char data[64])
{
	DWORD A, B, C, D, X[16];

	GET_DWORD(X[0], data, 0);
	GET_DWORD(X[1], data, 4);
	GET_DWORD(X[2], data, 8);
	GET_DWORD(X[3], data, 12);
	GET_DWORD(X[4], data, 16);
	GET_DWORD(X[5], data, 20);
	GET_DWORD(X[6], data, 24);
	GET_DWORD(X[7], data, 28);
	GET_DWORD(X[8], data, 32);
	GET_DWORD(X[9], data, 36);
	GET_DWORD(X[10], data, 40);
	GET_DWORD(X[11], data, 44);
	GET_DWORD(X[12], data, 48);
	GET_DWORD(X[13], data, 52);
	GET_DWORD(X[14], data, 56);
	GET_DWORD(X[15], data, 60);

#define S(x,n) ((x << n) | ((x & 0xFFFFFFFF) >> (32 - n)))

#define P(a,b,c,d,k,s,t)                                \
{                                                       \
    a += F(b,c,d) + X[k] + t; a = S(a,s) + b;           \
}

	A = ctx->state[0];
	B = ctx->state[1];
	C = ctx->state[2];
	D = ctx->state[3];

#define F(x,y,z) (z ^ (x & (y ^ z)))

	P(A, B, C, D, 0, 7, 0xD76AA478);
	P(D, A, B, C, 1, 12, 0xE8C7B756);
	P(C, D, A, B, 2, 17, 0x242070DB);
	P(B, C, D, A, 3, 22, 0xC1BDCEEE);
	P(A, B, C, D, 4, 7, 0xF57C0FAF);
	P(D, A, B, C, 5, 12, 0x4787C62A);
	P(C, D, A, B, 6, 17, 0xA8304613);
	P(B, C, D, A, 7, 22, 0xFD469501);
	P(A, B, C, D, 8, 7, 0x698098D8);
	P(D, A, B, C, 9, 12, 0x8B44F7AF);
	P(C, D, A, B, 10, 17, 0xFFFF5BB1);
	P(B, C, D, A, 11, 22, 0x895CD7BE);
	P(A, B, C, D, 12, 7, 0x6B901122);
	P(D, A, B, C, 13, 12, 0xFD987193);
	P(C, D, A, B, 14, 17, 0xA679438E);
	P(B, C, D, A, 15, 22, 0x49B40821);

#undef F

#define F(x,y,z) (y ^ (z & (x ^ y)))

	P(A, B, C, D, 1, 5, 0xF61E2562);
	P(D, A, B, C, 6, 9, 0xC040B340);
	P(C, D, A, B, 11, 14, 0x265E5A51);
	P(B, C, D, A, 0, 20, 0xE9B6C7AA);
	P(A, B, C, D, 5, 5, 0xD62F105D);
	P(D, A, B, C, 10, 9, 0x02441453);
	P(C, D, A, B, 15, 14, 0xD8A1E681);
	P(B, C, D, A, 4, 20, 0xE7D3FBC8);
	P(A, B, C, D, 9, 5, 0x21E1CDE6);
	P(D, A, B, C, 14, 9, 0xC33707D6);
	P(C, D, A, B, 3, 14, 0xF4D50D87);
	P(B, C, D, A, 8, 20, 0x455A14ED);
	P(A, B, C, D, 13, 5, 0xA9E3E905);
	P(D, A, B, C, 2, 9, 0xFCEFA3F8);
	P(C, D, A, B, 7, 14, 0x676F02D9);
	P(B, C, D, A, 12, 20, 0x8D2A4C8A);

#undef F

#define F(x,y,z) (x ^ y ^ z)

	P(A, B, C, D, 5, 4, 0xFFFA3942);
	P(D, A, B, C, 8, 11, 0x8771F681);
	P(C, D, A, B, 11, 16, 0x6D9D6122);
	P(B, C, D, A, 14, 23, 0xFDE5380C);
	P(A, B, C, D, 1, 4, 0xA4BEEA44);
	P(D, A, B, C, 4, 11, 0x4BDECFA9);
	P(C, D, A, B, 7, 16, 0xF6BB4B60);
	P(B, C, D, A, 10, 23, 0xBEBFBC70);
	P(A, B, C, D, 13, 4, 0x289B7EC6);
	P(D, A, B, C, 0, 11, 0xEAA127FA);
	P(C, D, A, B, 3, 16, 0xD4EF3085);
	P(B, C, D, A, 6, 23, 0x04881D05);
	P(A, B, C, D, 9, 4, 0xD9D4D039);
	P(D, A, B, C, 12, 11, 0xE6DB99E5);
	P(C, D, A, B, 15, 16, 0x1FA27CF8);
	P(B, C, D, A, 2, 23, 0xC4AC5665);

#undef F

#define F(x,y,z) (y ^ (x | ~z))

	P(A, B, C, D, 0, 6, 0xF4292244);
	P(D, A, B, C, 7, 10, 0x432AFF97);
	P(C, D, A, B, 14, 15, 0xAB9423A7);
	P(B, C, D, A, 5, 21, 0xFC93A039);
	P(A, B, C, D, 12, 6, 0x655B59C3);
	P(D, A, B, C, 3, 10, 0x8F0CCC92);
	P(C, D, A, B, 10, 15, 0xFFEFF47D);
	P(B, C, D, A, 1, 21, 0x85845DD1);
	P(A, B, C, D, 8, 6, 0x6FA87E4F);
	P(D, A, B, C, 15, 10, 0xFE2CE6E0);
	P(C, D, A, B, 6, 15, 0xA3014314);
	P(B, C, D, A, 13, 21, 0x4E0811A1);
	P(A, B, C, D, 4, 6, 0xF7537E82);
	P(D, A, B, C, 11, 10, 0xBD3AF235);
	P(C, D, A, B, 2, 15, 0x2AD7D2BB);
	P(B, C, D, A, 9, 21, 0xEB86D391);

#undef F

	ctx->state[0] += A;
	ctx->state[1] += B;
	ctx->state[2] += C;
	ctx->state[3] += D;
}

void CRYPT_MD5Start(void* context)
{
	struct md5_context *ctx = (struct md5_context*)context;
	ctx->total[0] = 0;
	ctx->total[1] = 0;
	ctx->state[0] = 0x67452301;
	ctx->state[1] = 0xEFCDAB89;
	ctx->state[2] = 0x98BADCFE;
	ctx->state[3] = 0x10325476;
}

void CRYPT_MD5Update(void* pctx, unsigned char const* input, DWORD length)
{
	struct md5_context *ctx = (struct md5_context *)pctx;
	DWORD left, fill;

	if (!length) return;

	left = (ctx->total[0] >> 3) & 0x3F;
	fill = 64 - left;

	ctx->total[0] += length << 3;
	ctx->total[1] += length >> 29;

	ctx->total[0] &= 0xFFFFFFFF;
	ctx->total[1] += ctx->total[0] < length << 3;

	if (left && length >= fill)
	{
		memcpy(&ctx->buffer[left], input, fill);
		md5_process(ctx, ctx->buffer);
		length -= fill;
		input += fill;
		left = 0;
	}

	while (length >= 64)
	{
		md5_process(ctx, input);
		length -= 64;
		input += 64;
	}

	if (length)
	{
		memcpy(&ctx->buffer[left], input, length);
	}
}

const unsigned char md5_padding[64] =
{
	0x80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

void CRYPT_MD5Finish(void* pctx, unsigned char digest[16])
{
	struct md5_context *ctx = (struct md5_context *)pctx;

	DWORD last, padn;
	unsigned char msglen[8];

	PUT_DWORD(ctx->total[0], msglen, 0);
	PUT_DWORD(ctx->total[1], msglen, 4);

	last = (ctx->total[0] >> 3) & 0x3F;
	padn = (last < 56) ? (56 - last) : (120 - last);

	CRYPT_MD5Update(ctx, md5_padding, padn);
	CRYPT_MD5Update(ctx, msglen, 8);

	PUT_DWORD(ctx->state[0], digest, 0);
	PUT_DWORD(ctx->state[1], digest, 4);
	PUT_DWORD(ctx->state[2], digest, 8);
	PUT_DWORD(ctx->state[3], digest, 12);
}

void CRYPT_MD5Generate(unsigned char const* input, DWORD length, unsigned char digest[16])
{
	md5_context ctx = { 0 };
	CRYPT_MD5Start(&ctx);
	CRYPT_MD5Update(&ctx, input, length);
	CRYPT_MD5Finish(&ctx, digest);
}
std::wstring  GetCurUserSID()
{
	HANDLE hProcess = GetCurrentProcess();
	if (NULL == hProcess) return L"";
	HANDLE hToken;
	if (!OpenProcessToken(hProcess, TOKEN_QUERY, &hToken) || !hToken)
	{
		CloseHandle(hProcess);
		return L"";
	}

	DWORD dwSize = 0;
	GetTokenInformation(hToken, TokenUser, NULL, dwSize, &dwSize);
	DWORD dwRet = GetLastError();
	if ((dwRet != ERROR_INSUFFICIENT_BUFFER) || dwSize <= 0)
	{
		CloseHandle(hToken);
		CloseHandle(hProcess);
		return L"";
	}
	PTOKEN_USER ptu = (PTOKEN_USER)LocalAlloc(LMEM_ZEROINIT, dwSize);
	if (!GetTokenInformation(hToken, TokenUser, ptu, dwSize, &dwSize))
	{
		LocalFree(ptu);
		CloseHandle(hToken);
		CloseHandle(hProcess);
		return L"";
	}

	LPWSTR	pName = NULL;
	LPWSTR	pDomain = NULL;
	unsigned long  uNameLen = 0;
	unsigned long  uDomainLen = 0;
	SID_NAME_USE   sidNameUse = SidTypeUser;
	LookupAccountSid(NULL, ptu->User.Sid, pName, &uNameLen, pDomain, &uDomainLen, &sidNameUse);
	dwRet = GetLastError();
	if ((dwRet != ERROR_INSUFFICIENT_BUFFER) || uNameLen <= 0 || uDomainLen <= 0)
	{
		LocalFree(ptu);
		CloseHandle(hToken);
		CloseHandle(hProcess);
		return L"";
	}
	pName = (LPWSTR)malloc(uNameLen * sizeof(WCHAR));
	pDomain = (LPWSTR)malloc(uDomainLen * sizeof(WCHAR));
	if (!pName || !pDomain)
	{
		LocalFree(ptu);
		CloseHandle(hToken);
		CloseHandle(hProcess);
		return L"";
	}
	if (!LookupAccountSid(NULL, ptu->User.Sid, pName, &uNameLen, pDomain, &uDomainLen, &sidNameUse))
	{
		free(pName);
		free(pDomain);
		LocalFree(ptu);
		CloseHandle(hToken);
		CloseHandle(hProcess);
		return L"";
	}
	LPWSTR pSID = NULL;
	ConvertSidToStringSid(ptu->User.Sid, &pSID);
	free(pName);
	free(pDomain);
	LocalFree(ptu);
	CloseHandle(hToken);
	CloseHandle(hProcess);
	return std::wstring(pSID);
}

void ReCreateUserChoiceReg(std::wstring& wsUserChoice)
{
	HKEY hResultKey;
	LONG lRes = RegDeleteKey(HKEY_CURRENT_USER, wsUserChoice.c_str());
	lRes = RegCreateKeyEx(HKEY_CURRENT_USER, wsUserChoice.c_str(), 0, NULL, 0, KEY_WRITE, NULL, &hResultKey, NULL);
	RegCloseKey(hResultKey);
}


std::wstring  GetUserChoiceTimeStamp(std::wstring& wsUserChoice)
{
	HKEY hResultKey;
	LONG lRes = RegOpenKeyEx(HKEY_CURRENT_USER, wsUserChoice.c_str(), 0, KEY_READ, &hResultKey);
	if (lRes != ERROR_SUCCESS)
	{
		return L"";
	}
	lRes = RegDeleteKey(hResultKey, wsUserChoice.c_str());
	ASSERT(lRes != ERROR_SUCCESS);
	FILETIME lpftLastWriteTime; 
	lRes = RegQueryInfoKey(hResultKey, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &lpftLastWriteTime);
	if (lRes != ERROR_SUCCESS)
	{
		return L"";
	}
	SYSTEMTIME st = { 0 };
	FileTimeToSystemTime(&lpftLastWriteTime, &st);
	st.wSecond = 0x00;
	st.wMilliseconds = 0x00;
	SystemTimeToFileTime(&st, &lpftLastWriteTime);
	wchar_t buf[1024] = { 0 };
	swprintf_s(buf, L"%08x%08x", lpftLastWriteTime.dwHighDateTime, lpftLastWriteTime.dwLowDateTime);
	RegCloseKey(hResultKey);
	return std::wstring(buf, wcslen(buf));
}


void  GernerateMD5(unsigned char* pSrc, unsigned int nLen, unsigned int* pRet)
{

	unsigned char buf[16] = { 0 };

	CRYPT_MD5Generate(pSrc, nLen, buf);
	unsigned int* pRetTmp = (unsigned int*)buf;
	pRet[0] = pRetTmp[0];
	pRet[1] = pRetTmp[1];
	pRet[2] = pRetTmp[2];
	pRet[3] = pRetTmp[3];
	return;
}

unsigned int setusrf_004015D0(unsigned char* pData)
{
	unsigned char* pEbpAddC = pData;
	unsigned int c0 = pData[0];
	unsigned int c1 = pData[1] << 0x8;
	c1 |= c0;
	unsigned int c2 = pData[2] << 0x10;
	c1 |= c2;
	unsigned int c3 = pData[3] << 0x18;
	c3 |= c1;
	return c3;
}

unsigned int setuser00401EAD(unsigned int* pEbpAdd14, unsigned int* nEbpAdd10, unsigned int nEbpAddC, wchar_t* pEbpAdd8)
{
	if (nEbpAddC <= 0x01)
	{
		return 0;
	}
	else
	{
		unsigned int nEax = nEbpAddC;
		nEax &= 0x01;
		nEax &= nEax;
		if (nEax == 0x00)
		{
			
			unsigned int nEbp_C = 0x00;
			wchar_t* pEbp_18 = pEbpAdd8;
			nEax = nEbpAdd10[1];
			nEax |= 0x01;
			nEax += 0x13DB0000;
			unsigned int nEbp_20 = nEax;
			nEax = nEbpAdd10[0];
			nEax |= 0x01;
			nEax += 0x69FB0000;
			unsigned int nEbp_10 = nEax;
			unsigned int nEbp_14 = 0x00;
			nEax = nEbpAddC;
			nEax -= 2;
			nEax = nEax >> 0x01;
			nEax += 0x01;
			unsigned int nEbp_1C = nEax;
			unsigned int nEbp_8 = nEbpAddC;
			do {
				unsigned char* pTF_18 = (unsigned char*)pEbp_18;
				unsigned int nEdx = setusrf_004015D0(pTF_18);
				nEax = nEbp_14;
				nEax += nEdx;
				unsigned int nEbp_24 = nEax;
				pEbp_18 += 0x4;
				nEbp_8 -= 2;
				nEax = nEbp_10;
				nEax *= nEbp_24;
				nEdx = nEax;
				nEax = nEbp_24;
				nEax = nEax >> 0x10;
				nEax = nEax * 0x10FA9605;
				nEdx -= nEax;
				nEax = nEdx;
				nEdx = nEax * 0x79F8A395;

				nEax = nEbp_10;
				nEax *= nEbp_24;
				unsigned int nEcx = nEax;
				nEax = nEbp_24;
				nEax = nEax >> 0x10;
				nEax = nEax * 0x10FA9605;
				nEcx -= nEax;
				nEax = nEcx;
				nEax = nEax >> 0x10;
				nEax *= 0x689B6B9F;
				nEax += nEdx;

				unsigned int nEbp_28 = nEax;
				nEdx = nEax * 0xEA970001;
				nEax = nEbp_28;
				nEax = nEax >> 0x10;
				nEax *= 0x3C101569;
				nEdx -= nEax;
				nEax = nEdx;
				unsigned int  nEbp_2C = nEax;
				nEax = nEbp_C;
				nEdx = nEbp_2C;
				nEax += nEdx;
				unsigned int nEbp_30 = nEax;

				pTF_18 = (unsigned char*)pEbp_18;
				pTF_18 -= 0x04;
				nEdx = setusrf_004015D0(pTF_18);
				nEax = nEbp_2C;
				nEax += nEdx;
				unsigned int nEbp_34 = nEax;
				nEax = nEbp_20;
				nEax *= nEbp_34;
				unsigned int nEbp_38 = nEax;
				nEax = nEbp_34;
				nEax = nEax >> 0x10;
				nEax *= 0x3CE8EC25;
				unsigned int nEbp_3C = nEax;
				nEax = nEbpAdd10[0];
				nEax |= 0x01;
				nEax += 0x69FB0000;
				nEbp_10 = nEax;
				nEax = nEbp_3C;
				nEdx = nEbp_38;
				nEdx -= nEax;
				nEax = nEdx;
				nEax *= 0x59C3AF2D;
				nEdx = nEax;
				nEax = nEbp_3C;
				nEcx = nEbp_38;
				nEcx -= nEax;
				nEax = nEcx;
				nEax = nEax >> 0x10;
				nEax *= 0x2232E0F1;
				nEdx -= nEax;
				nEax = nEdx;
				unsigned int nEbp_40 = nEax;
				nEax = nEbp_40;
				nEdx = nEax * 0x1EC90001;
				nEax = nEbp_40;
				nEax = nEax >> 0x10;
				nEax *= 0x35BD1EC9;
				nEax += nEdx;
				nEbp_14 = nEax;
				nEax = nEbp_30;
				nEdx = nEbp_14;
				nEax += nEdx;
				nEbp_C = nEax;
				nEbp_1C -= 0x01;
			} while (nEbp_1C != 0x00);

			if (nEbp_8 - 1 == 0)
			{
				unsigned char* pTF_18 = (unsigned char*)pEbp_18;
				unsigned int nEdx = setusrf_004015D0(pTF_18);
				nEax = nEbp_14;
				nEdx += nEax;
				nEax = nEbpAdd10[0];
				nEax |= 0x01;
				nEax += 0x69FB0000;
				nEdx *= nEax;

				pTF_18 = (unsigned char*)pEbp_18;
				unsigned int nEcx = setusrf_004015D0(pTF_18);
				nEax = nEbp_14;
				nEax += nEcx;
				nEax = nEax >> 0x10;
				nEax = nEax * 0x10FA9605;
				nEdx -= nEax;
				nEax = nEdx;
				unsigned int nEbp_44 = nEax;
				nEdx = nEax * 0x28DBA395;
				nEax = nEbp_44;
				nEax = nEax >> 0x10;
				nEax *= 0x39646B9F;
				nEcx = nEdx + nEax;
				nEax = nEbp_44;
				nEdx = nEax * 0x79F8A395;
				nEax = nEbp_44;
				nEax = nEax >> 0x10;
				nEax *= 0x689B6B9F;
				nEax += nEdx;
				nEax = nEax >> 0x10;
				nEax *= 0x3C101569;
				nEcx -= nEax;
				nEax = nEcx;
				unsigned int nEbp_48 = nEax;
				nEax = nEbp_20;
				nEax *= nEbp_48;
				nEdx = nEax;
				nEax = nEbp_48;
				nEax = nEax >> 0x10;
				nEax *= 0x3CE8EC25;
				nEdx -= nEax;
				nEax = nEdx;
				nEdx = nEax * 0x2A18AF2D;
				nEax = nEbp_20;
				nEax *= nEbp_48;
				nEcx = nEax;
				nEax = nEbp_48;
				nEax = nEax >> 0x10;
				nEax *= 0x3CE8EC25;
				nEcx -= nEax;
				nEax = nEcx;
				nEax = nEax >> 0x10;
				nEax *= 0xFD6BE0F1;
				unsigned int nEbx = nEdx;
				nEbx -= nEax;
				nEax = nEbp_20;
				nEax *= nEbp_48;
				nEdx = nEax;
				nEax = nEbp_48;
				nEax = nEax >> 0x10;
				nEax *= 0x3CE8EC25;
				nEdx -= nEax;
				nEax = nEdx;
				nEdx = nEax * 0x59C3AF2D;
				nEax = nEbp_20;
				nEax *= nEbp_48;
				nEcx = nEax;
				nEax = nEbp_48;
				nEax = nEax >> 0x10;
				nEax *= 0x3CE8EC25;
				nEcx -= nEax;
				nEax = nEcx;
				nEax = nEax >> 0x10;
				nEax *= 0x2232E0F1;
				nEdx -= nEax;
				nEax = nEdx;
				nEax = nEax >> 0x10;
				nEax *= 0x35BD1EC9;
				nEax += nEbx;
				nEbp_14 = nEax;
				nEdx = nEbp_14;
				nEax = nEbp_48;
				nEdx += nEax;
				nEax = nEbp_C;
				nEax += nEdx;
				nEbp_C = nEax;
			}
			pEbpAdd14[0] = nEbp_14;
			pEbpAdd14[1] = nEbp_C;
			return nEax;

		}
		else
		{
			return 0;
		}
	}
}

unsigned int setuser00402171(unsigned int* pEbpAdd14, unsigned int* nEbpAdd10, unsigned int nEbpAddC, wchar_t* pEbpAdd8)
{
	if (nEbpAddC <= 0x01)
	{
		return 0;
	}
	else
	{
		unsigned int nEax = nEbpAddC;
		nEax = nEbpAddC;
		nEax &= 0x01;
		nEax &= nEax;
		if (nEax == 0x00)
		{
			wchar_t* pEaxC = pEbpAdd8;
			wchar_t* pEbp_8 = pEaxC;
			unsigned int nEbp_10 = 0;
			nEax = nEbpAdd10[0];
			nEax |= 0x01;
			unsigned int nEbp_14 = nEax;
			nEax = nEbpAdd10[1];
			nEax |= 0x01;
			unsigned int nEbp_20 = nEax;
			unsigned int nEbp_18 = 0x00;
			nEax = nEbpAddC;
			nEax -= 2;
			nEax = nEax >> 0x01; 
			nEax += 0x01;
			unsigned int nEbp_1C = nEax;
			unsigned int nEbp_C = nEbpAddC;
			do {
				unsigned char* pTF_18 = (unsigned char*)pEbp_8;
				nEax = setusrf_004015D0(pTF_18);
				unsigned int nEdx = nEax;
				nEax = nEbp_18;
				nEax += nEdx;
				unsigned int nEbp_24 = nEax;
				pEbp_8 += 0x4;
				nEbp_C -= 0x02;
				nEax = nEbp_14;
				nEax *= 0xB1110000;
				nEax *= nEbp_24;
				nEdx = nEax;
				nEax = nEbp_14;
				nEax *= nEbp_24;
				nEax = nEax >> 0x10;
				nEax = nEax * 0x30674EEF;
				nEdx -= nEax;
				nEax = nEdx;
				unsigned int nEbp_28 = nEax;
				nEax = nEbp_28;
				nEdx = nEax * 0x5B9F0000;
				nEax = nEbp_28;
				nEax = nEax >> 0x10;
				nEax = nEax * 0x78F7A461;
				nEdx -= nEax;
				nEax = nEdx;
				nEax = nEax >> 0x10;
				nEdx = nEax * 0x12CEB96D;

				nEax = nEbp_28;
				nEax = nEax >> 0x10;
				nEax = nEax * 0xE9B30000;
				nEax += nEdx;

				unsigned int nEbp_2C = nEax;
				nEax = nEbp_2C;
				nEdx = nEax * 0x1D830000;
				nEax = nEbp_2C;
				nEax = nEax >> 0x10;
				nEax = nEax * 0x257E1D83;
				nEax += nEdx;

				unsigned int nEbp_30 = nEax;
				nEax = nEbp_10;
				nEdx = nEbp_30;
				nEax += nEdx;

				unsigned int nEbp_34 = nEax;
				nEax = nEbp_20;
				nEax *= 0x16F50000;
				pTF_18 = (unsigned char*)pEbp_8;
				pTF_18 -= 0x04;
				unsigned int nEcx = setusrf_004015D0(pTF_18);
				nEdx = nEbp_30;
				nEdx += nEcx;
				nEax *= nEdx;
				nEdx = nEax;

				pTF_18 = (unsigned char*)pEbp_8;
				pTF_18 -= 0x04;
				nEcx = setusrf_004015D0(pTF_18);
				nEax = nEbp_30;
				nEax += nEcx;
				nEax *= nEbp_20;
				nEax = nEax >> 0x10;
				nEax *= 0x5D8BE90B;
				nEdx -= nEax;
				nEax = nEdx;

				unsigned int nEbp_38 = nEax;
				nEax = nEbpAdd10[0];
				nEax |= 0x01;
				nEbp_14 = nEax;
				nEax = nEbp_38;
				nEdx = nEax * 0x96FF0000;
				nEax = nEbp_38;
				nEax = nEax >> 0x10;
				nEax *= 0x2C7C6901;
				nEdx -= nEax;
				nEax = nEdx;
				nEax = nEax >> 0x10;
				nEdx = nEax * 0xF2310000;
				nEax = nEbp_38;
				nEcx = nEax * 0x96FF0000;
				nEax = nEbp_38;
				nEax = nEax >> 0x10;
				nEax *= 0x2C7C6901;
				nEcx -= nEax;
				nEax = nEcx;
				nEax = nEax >> 0x10;
				nEcx = nEax * 0x7C932B89;

				nEax = nEbp_38;
				nEax = nEax >> 0x10;
				nEax *= 0x5C890000;
				nEcx -= nEax;
				nEax = nEcx;
				nEax = nEax >> 0x10;
				nEax *= 0x405B6097;
				nEdx -= nEax;
				nEax = nEdx;
				nEbp_18 = nEax;
				nEdx = nEbp_34;
				nEax = nEbp_18;
				nEax += nEdx;
				nEbp_10 = nEax;
				nEbp_1C -= 0x01;
			} while (nEbp_1C != 0x00);

			if (nEbp_C - 1 == 0)
			{
				unsigned int* pEaxN = nEbpAdd10;
				nEax = (*pEaxN);
				nEax |= 0x01;
				unsigned int nEcx = nEax;

				unsigned char* pTF_18 = (unsigned char*)pEbp_8;
				nEax = setusrf_004015D0(pTF_18);
				unsigned int nEdx = nEax;
				nEax = nEbp_18;
				nEax += nEdx;
				nEax *= nEcx;
				nEdx = nEax * 0xB1110000;

				pEaxN = nEbpAdd10;
				nEax = (*pEaxN);
				nEax |= 0x01;
				unsigned int nEbx = nEax;

				pTF_18 = (unsigned char*)pEbp_8;
				nEax = setusrf_004015D0(pTF_18);
				nEcx = nEax;

				nEax = nEbp_18;
				nEax += nEcx;
				nEax *= nEbx;
				nEax = nEax >> 0x10;
				nEax *= 0x30674EEF;
				nEdx -= nEax;
				nEax = nEdx;
				unsigned int nEbp_3C = nEax;
				nEax = nEbp_3C;
				nEdx = nEax * 0x5B9F0000;
				nEax = nEbp_3C;
				nEax = nEax >> 0x10;
				nEax *= 0x78F7A461;
				nEdx -= nEax;
				nEax = nEdx;
				nEax = nEax >> 0x10;
				nEdx = nEax * 0x3BC70000;
				nEax = nEbp_3C;
				nEcx = nEax * 0x5B9F0000;
				nEax = nEbp_3C;
				nEax = nEax >> 0x10;
				nEax *= 0x78F7A461;
				nEcx -= nEax;
				nEax = nEcx;
				nEax = nEax >> 0x10;
				nEcx = nEax * 0x12CEB960;
				nEax = nEbp_3C;
				nEax = nEax >> 0x10;
				nEax = nEax * 0xE9B30000;
				nEax += nEcx;
				nEax = nEax >> 0x10;
				nEax = nEax * 0x257E1D83;
				nEax += nEdx;

				unsigned int nEbp_40 = nEax;
				nEdx = nEbp_10;
				nEax = nEbp_40;
				nEax += nEdx;

				unsigned int nEbp_44 = nEax;
				nEax = nEbp_20;
				nEax *= nEbp_44;
				nEdx = nEax * 0x16F50000;
				nEax = nEbp_20;
				nEax *= nEbp_40;
				nEax = nEax >> 0x10;
				nEax = nEax * 0x5D8BE90B;
				nEdx -= nEax;
				nEax = nEdx;
				unsigned int nEbp_48 = nEax;
				nEdx = nEax * 0x96FF0000;

				nEax = nEbp_48;
				nEax = nEax >> 0x10;
				nEax *= 0x2C7C6901;
				nEax = nEax >> 0x10;
				nEdx = nEax * 0xF2310000;

				nEax = nEbp_48;
				nEcx = nEax * 0x96FF0000;

				nEax = nEbp_48;
				nEax = nEax >> 0x10;
				nEax *= 0x2C7C6901;
				nEcx -= nEax;
				nEax = nEcx;
				nEax = nEax >> 0x10;
				nEcx = nEax * 0x7C932B89;

				nEax = nEbp_48;
				nEax = nEax >> 0x10;
				nEax *= 0x5C890000;
				nEax = nEax >> 0x10;
				nEax *= 0x405B6097;
				nEdx -= nEax;

				nEdx += nEbp_44;
				nEbp_10 = nEdx;
			}
			pEbpAdd14[0] = nEbp_18;
			pEbpAdd14[1] = nEbp_10;
			return nEax;
		}
		else
		{
			return 0;
		}
	}
}


void  setuserf00402495(unsigned int* pEbpAdd14, unsigned int* nEbpAdd10, unsigned int nEbpAddC, wchar_t* pEbpAdd8)
{
	unsigned int nEax = nEbpAddC; 
	nEax = nEax >> 2; 
	unsigned int nEbp_4 = nEax;
	nEax &= 0x01; 
	nEax &= nEax;
	if (nEax == 0x00)
	{
	}
	else
	{
		nEbp_4 -= 1;
	}
	unsigned int nEbp_C[2] = { 0 };
	unsigned int nEbp_8 = setuser00401EAD(nEbp_C, nEbpAdd10, nEbp_4, pEbpAdd8);
	unsigned int nEbp_14[2] = { 0 };

	unsigned int nEbp_10 = setuser00402171(nEbp_14, nEbpAdd10, nEbp_4, pEbpAdd8);
	unsigned int nEdx = nEbp_C[0];
	nEdx ^= nEbp_14[0];
	pEbpAdd14[0] = nEdx;
	nEbp_10 ^= nEbp_8;
	pEbpAdd14[1] = nEbp_10;
	return;
}

BOOL  SetHashToReg(std::wstring& wsUserChoice, std::wstring& wsProgID, std::wstring& wsHash)
{
	HKEY hResultKey;
	LSTATUS lRes = RegOpenKeyEx(HKEY_CURRENT_USER, wsUserChoice.c_str(), 0, KEY_SET_VALUE, &hResultKey);
	if (lRes != ERROR_SUCCESS)
	{
		return FALSE;
	}
	lRes = RegSetValueEx(hResultKey, L"Hash", 0, REG_SZ, (BYTE*)wsHash.c_str(), wsHash.length() * 2 + 2);
	lRes = RegSetValueEx(hResultKey, L"ProgId", 0, REG_SZ, (BYTE*)wsProgID.c_str(), wsProgID.length() * 2 + 2);
	RegCloseKey(hResultKey);
	return TRUE;
}

std::string		encode_base64(const void* buf, size_t size) {
	const char EncodeTable[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

	unsigned char* Data = (unsigned char*)buf;
	int DataByte = size;
	std::string strEncode;
	unsigned char Tmp[4] = { 0 };
	int LineLength = 0;
	for (int i = 0; i < (int)(DataByte / 3); i++) {
		Tmp[1] = *Data++;
		Tmp[2] = *Data++;
		Tmp[3] = *Data++;
		strEncode += EncodeTable[Tmp[1] >> 2];
		strEncode += EncodeTable[((Tmp[1] << 4) | (Tmp[2] >> 4)) & 0x3F];
		strEncode += EncodeTable[((Tmp[2] << 2) | (Tmp[3] >> 6)) & 0x3F];
		strEncode += EncodeTable[Tmp[3] & 0x3F];
		if (LineLength += 4, LineLength == 76) {
			strEncode += "\r\n";
			LineLength = 0;
		}
	}

	int Mod = DataByte % 3;
	if (Mod == 1) {
		Tmp[1] = *Data++;
		strEncode += EncodeTable[(Tmp[1] & 0xFC) >> 2];
		strEncode += EncodeTable[((Tmp[1] & 0x03) << 4)];
		strEncode += "==";
	}
	else if (Mod == 2) {
		Tmp[1] = *Data++;
		Tmp[2] = *Data++;
		strEncode += EncodeTable[(Tmp[1] & 0xFC) >> 2];
		strEncode += EncodeTable[((Tmp[1] & 0x03) << 4) | ((Tmp[2] & 0xF0) >> 4)];
		strEncode += EncodeTable[((Tmp[2] & 0x0F) << 2)];
		strEncode += "=";
	}

	return strEncode;
}

std::string		encode_base64(const std::string& str) {
	return encode_base64(str.data(), str.size());
}

inline
std::wstring StringToWString(const std::string& str)
{
	int len = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, NULL, 0);
	wchar_t* wide = new wchar_t[len + 1];
	memset(wide, '\0', sizeof(wchar_t) * (len + 1));
	MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, wide, len);
	std::wstring w_str(wide);
	delete[] wide;
	return w_str;
}
DWORD RegGetDword(HKEY hKey, LPCWSTR lpSubKey, LPCWSTR lpValueName, BOOL *pbKeyExist)
{
	HKEY hAppValuKey;
	*pbKeyExist = FALSE;
	if (::RegOpenKeyExW(hKey, lpSubKey, 0, KEY_QUERY_VALUE, &hAppValuKey) == ERROR_SUCCESS) {
		DWORD   dwDest;
		DWORD dwType = 0;
		DWORD dwSize = sizeof(DWORD);
		if (::RegQueryValueExW(hAppValuKey, lpValueName, NULL, &dwType, (BYTE*)&dwDest, &dwSize) == ERROR_SUCCESS) {
			*pbKeyExist = TRUE;
			return dwDest;
		}
	}
	return 0;
}
BOOL IsWIN10()
{
	TCHAR szValue[MAX_PATH] = { 0 };
	CRegKey hKey;
	BOOL bexit;
	if (hKey.Open(HKEY_LOCAL_MACHINE, _T("SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion"), KEY_READ) == ERROR_SUCCESS)
	{
		DWORD  Number = RegGetDword(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"CurrentMajorVersionNumber", &bexit);
		if (Number == 10)
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL SetDefault(std::wstring wsProgid, std::wstring wsExtension, std::wstring wsFilePath)
{
	if (wsProgid.empty()) return FALSE;
	if (wsExtension.empty()) return FALSE;
	if (_waccess(wsFilePath.c_str(), 0) == -1)
		return FALSE;

	CRegKey SetKey;
	CRegKey SetSubKey;
	std::wstring szDefaultIconExe = L"";
	szDefaultIconExe = wsFilePath;

	std::wstring szShellOpenCmd = L"\"" + wsFilePath + L"\" \"%1\"";

	CRegKey hKey;
	if (hKey.Create(HKEY_CLASSES_ROOT, wsExtension.c_str()) == ERROR_SUCCESS)
	{
		hKey.SetStringValue(L"", wsProgid.c_str());
	}
	std::wstring strTemp = wsProgid + L"\\DefaultIcon";
	if (hKey.Create(HKEY_CLASSES_ROOT, strTemp.c_str()) == ERROR_SUCCESS)
	{
		hKey.SetStringValue(L"", szDefaultIconExe.c_str());
	}
	strTemp = wsProgid + L"\\Shell\\Open\\Command";
	if (hKey.Create(HKEY_CLASSES_ROOT, strTemp.c_str()) == ERROR_SUCCESS)
	{
		hKey.SetStringValue(L"", szShellOpenCmd.c_str());
	}
	return TRUE;
}

BOOL  RegisterWin8Default(std::wstring wsProgid, std::wstring wsExtension, std::wstring wsFilePath)
{
	if (wsProgid.empty()) return FALSE;
	if (wsExtension.empty()) return FALSE;





	
	std::wstring wsUserChoice(L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Explorer\\FileExts\\");
	wsUserChoice += wsExtension;
	wsUserChoice += L"\\UserChoice";
	
	std::wstring wsSid = GetCurUserSID();
	if (wsSid.empty()) return FALSE;
	
	ReCreateUserChoiceReg(wsUserChoice);
	wchar_t pSrcHash[1024] = { 0 };
	BOOL bIsWin10OrGreater = IsWIN10();
	if (bIsWin10OrGreater)
	{
		
		std::wstring wsRegDate = GetUserChoiceTimeStamp(wsUserChoice);
		if (wsRegDate.empty()) return FALSE;
		
		std::wstring wsExperience(L"user choice set via windows user experience {d18b6dd5-6124-4341-9318-804003bafa0b}");
		swprintf_s(pSrcHash, L"%s%s%s%s%s", wsExtension.c_str(), wsSid.c_str(), wsProgid.c_str(), wsRegDate.c_str(), wsExperience.c_str());
	}
	else
	{
		swprintf_s(pSrcHash, L"%s%s%s", wsExtension.c_str(), wsSid.c_str(), wsProgid.c_str());
	}
	DWORD dwLen = CharLowerBuffW(pSrcHash, wcslen(pSrcHash) * 2 + 2);

	unsigned int pMD5[4] = { 0 };
	GernerateMD5((unsigned char*)pSrcHash, dwLen, pMD5);
	ASSERT(pMD5[0] != 0);
	ASSERT(pMD5[1] != 0);
	ASSERT(pMD5[2] != 0);
	ASSERT(pMD5[3] != 0);

	unsigned int pMicrosoftHash[2] = { 0 };
	setuserf00402495(pMicrosoftHash, pMD5, dwLen, pSrcHash);
	
	std::string strHash((char*)(pMicrosoftHash), sizeof(pMicrosoftHash));
	std::string strencode = encode_base64(strHash);
	std::wstring wsHash = StringToWString(strencode);
	BOOL bSub = SetHashToReg(wsUserChoice, wsProgid, wsHash);
	SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST + SHCNF_FLUSH, 0, 0);
	return bSub;
}
