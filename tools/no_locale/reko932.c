#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string.h>
static WCHAR *wide(const char *s) {
    if (!s || (ULONG_PTR)s<=65535) return (WCHAR*)s;
    int n=MultiByteToWideChar(932,0,s,-1,0,0);
    WCHAR *w=HeapAlloc(GetProcessHeap(),0,n*sizeof(WCHAR));
    if(w) MultiByteToWideChar(932,0,s,-1,w,n);
    return w;
}
static void drop(void *p) {if((ULONG_PTR)p>65535) HeapFree(GetProcessHeap(),0,p);}
UINT WINAPI hGetACP(void){return 932;}
UINT WINAPI hGetOEMCP(void){return 932;}
int WINAPI hMultiByteToWideChar(UINT cp,DWORD f,LPCCH s,int n,LPWSTR w,int z){return MultiByteToWideChar(cp<=3?932:cp,f,s,n,w,z);}
int WINAPI hWideCharToMultiByte(UINT cp,DWORD f,LPCWCH s,int n,LPSTR w,int z,LPCCH d,LPBOOL u){return WideCharToMultiByte(cp<=3?932:cp,f,s,n,w,z,d,u);}
HANDLE WINAPI hCreateFileA(LPCSTR s,DWORD a,DWORD b,LPSECURITY_ATTRIBUTES c,DWORD d,DWORD e,HANDLE f){WCHAR*w=wide(s);HANDLE r=CreateFileW(w,a,b,c,d,e,f);DWORD err=GetLastError();drop(w);SetLastError(err);return r;}
DWORD WINAPI hGetFileAttributesA(LPCSTR s){WCHAR*w=wide(s);DWORD r=GetFileAttributesW(w),e=GetLastError();drop(w);SetLastError(e);return r;}
BOOL WINAPI hDeleteFileA(LPCSTR s){WCHAR*w=wide(s);BOOL r=DeleteFileW(w);DWORD e=GetLastError();drop(w);SetLastError(e);return r;}
BOOL WINAPI hCreateDirectoryA(LPCSTR s,LPSECURITY_ATTRIBUTES a){WCHAR*w=wide(s);BOOL r=CreateDirectoryW(w,a);DWORD e=GetLastError();drop(w);SetLastError(e);return r;}
BOOL WINAPI hSetCurrentDirectoryA(LPCSTR s){WCHAR*w=wide(s);BOOL r=SetCurrentDirectoryW(w);DWORD e=GetLastError();drop(w);SetLastError(e);return r;}
BOOL WINAPI hCopyFileA(LPCSTR a,LPCSTR b,BOOL x){WCHAR*w=wide(a),*v=wide(b);BOOL r=CopyFileW(w,v,x);DWORD e=GetLastError();drop(w);drop(v);SetLastError(e);return r;}
BOOL WINAPI hTextOutA(HDC dc,int x,int y,LPCSTR s,int n){int z=MultiByteToWideChar(932,0,s,n,0,0);WCHAR*w=HeapAlloc(GetProcessHeap(),0,(z+1)*2);if(!w)return FALSE;MultiByteToWideChar(932,0,s,n,w,z);BOOL r=TextOutW(dc,x,y,w,z);drop(w);return r;}
BOOL WINAPI hGetTextExtentPoint32A(HDC dc,LPCSTR s,int n,LPSIZE out){int z=MultiByteToWideChar(932,0,s,n,0,0);WCHAR*w=HeapAlloc(GetProcessHeap(),0,(z+1)*2);if(!w)return FALSE;MultiByteToWideChar(932,0,s,n,w,z);BOOL r=GetTextExtentPoint32W(dc,w,z,out);drop(w);return r;}
HFONT WINAPI hCreateFontIndirectA(const LOGFONTA*a){LOGFONTW w={0};CopyMemory(&w,a,FIELD_OFFSET(LOGFONTA,lfFaceName));MultiByteToWideChar(932,0,a->lfFaceName,-1,w.lfFaceName,LF_FACESIZE);return CreateFontIndirectW(&w);}
BOOL WINAPI DllMain(HINSTANCE h,DWORD r,LPVOID p){return TRUE;}
HWND WINAPI hCreateWindowExA(DWORD e,LPCSTR c,LPCSTR t,DWORD s,int x,int y,int w,int h,HWND parent,HMENU m,HINSTANCE i,LPVOID p){WCHAR*wc=wide(c),*wt=wide(t);HWND r=CreateWindowExA(e,c,t,s,x,y,w,h,parent,m,i,p);if(r)SetWindowTextW(r,wt);drop(wc);drop(wt);return r;}
BOOL WINAPI hSetWindowTextA(HWND h,LPCSTR s){WCHAR*w=wide(s);BOOL r=SetWindowTextW(h,w);drop(w);return r;}

