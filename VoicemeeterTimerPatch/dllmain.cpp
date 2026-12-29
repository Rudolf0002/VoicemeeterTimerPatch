// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"

HMODULE origModule = NULL;

extern "C" {
    _declspec(dllexport) HRESULT __stdcall DllCanUnloadNow() {
        return reinterpret_cast<HRESULT(__stdcall*)()>(GetProcAddress(origModule, "DllCanUnloadNow"))();
    }

    _declspec(dllexport) HRESULT __stdcall DllGetClassObject(const IID* const rclsid, const IID* const riid, LPVOID* ppv) {
        return reinterpret_cast<HRESULT(__stdcall*)(const IID* const rclsid, const IID* const riid, LPVOID * ppv)>(GetProcAddress(origModule, "DllGetClassObject"))(rclsid, riid, ppv);
    }

    _declspec(dllexport) HRESULT __stdcall MFCreateSinkWriterFromMediaSink(
        void* pMediaSink,
        void* pAttributes,
        void** ppSinkWriter) {
        return reinterpret_cast<HRESULT(__stdcall*)(void* pMediaSink,
            void* pAttributes,
            void** ppSinkWriter)>(GetProcAddress(origModule, "MFCreateSinkWriterFromMediaSink"))(pMediaSink, pAttributes, ppSinkWriter);
    }

    _declspec(dllexport) HRESULT __stdcall MFCreateSinkWriterFromURL(
        LPCWSTR pwszOutputURL,
        void* pByteStream,
        void* pAttributes,
        void** ppSinkWriter) {
        return reinterpret_cast<HRESULT(__stdcall*)(LPCWSTR pwszOutputURL,
            void* pByteStream,
            void* pAttributes,
            void** ppSinkWriter)>(GetProcAddress(origModule, "MFCreateSinkWriterFromURL"))(pwszOutputURL, pByteStream, pAttributes, ppSinkWriter);
    }

    _declspec(dllexport) HRESULT __stdcall MFCreateSourceReaderFromByteStream(
        void* pByteStream,
        void* pAttributes,
        void** ppSourceReader) {
        return reinterpret_cast<HRESULT(__stdcall*)(void* pByteStream,
            void* pAttributes,
            void** ppSourceReader)>(GetProcAddress(origModule, "MFCreateSourceReaderFromByteStream"))(pByteStream, pAttributes, ppSourceReader);
    }

    _declspec(dllexport) HRESULT __stdcall MFCreateSourceReaderFromMediaSource(
        void* pMediaSource,
        void* pAttributes,
        void** ppSourceReader) {
        return reinterpret_cast<HRESULT(__stdcall*)(void* pMediaSource,
            void* pAttributes,
            void** ppSourceReader)>(GetProcAddress(origModule, "MFCreateSourceReaderFromMediaSource"))(pMediaSource, pAttributes, ppSourceReader);
    }

    _declspec(dllexport) HRESULT __stdcall MFCreateSourceReaderFromURL(
        LPCWSTR pwszURL,
        void* pAttributes,
        void** ppSourceReader) {
        return reinterpret_cast<HRESULT(__stdcall*)(LPCWSTR pwszURL,
            void* pAttributes,
            void** ppSourceReader)>(GetProcAddress(origModule, "MFCreateSourceReaderFromURL"))(pwszURL, pAttributes, ppSourceReader);
    }
}

INT_PTR(*oDialogFunc)(HWND a1, unsigned int a2, HDC a3, LONG_PTR a4) = nullptr;
INT_PTR __fastcall hkDialogFunc(HWND a1, unsigned int a2, HDC a3, LONG_PTR a4) {
    if (a2 == 275) {
        LONG_PTR WindowLongPtrA = GetWindowLongPtrA(a1, 16);
        *(DWORD*)(WindowLongPtrA + 0x10FFC) = 1;
        *(DWORD*)(WindowLongPtrA + 0x10D70) = 0;
        EndDialog(a1, 0);
        return 0;
    }

    return oDialogFunc(a1, a2, a3, a4);
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH: {
        origModule = LoadLibraryA("C:\\Windows\\System32\\Mfreadwrite.dll");
        if (!origModule) {
            MessageBoxA(NULL, "Failed to load orig module", "ERROR", NULL);
            return FALSE;
        }

        uintptr_t processBase = (uintptr_t)GetModuleHandleA(NULL);

        // DialogFunc - 0x096140
        uintptr_t dialogFuncPtr = processBase + 0x096140;
       
        MH_Initialize();

        MH_CreateHook((LPVOID)dialogFuncPtr, hkDialogFunc, (void**)&oDialogFunc);

        MH_EnableHook(MH_ALL_HOOKS);

        break;
    }
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

