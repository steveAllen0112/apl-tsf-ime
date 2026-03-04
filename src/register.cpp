#include "globals.h"
#include <strsafe.h>

// Helper: convert GUID to string
static BOOL GuidToString(REFGUID guid, WCHAR *pszBuf, int cchBuf)
{
	return StringFromGUID2(guid, pszBuf, cchBuf) > 0;
}

// Register COM server in registry
static HRESULT RegisterServer()
{
	WCHAR szClsid[64];
	if (!GuidToString(CLSID_AplTextService, szClsid, 64)) return E_FAIL;

	WCHAR szDllPath[MAX_PATH];
	GetModuleFileNameW(g_hInst, szDllPath, MAX_PATH);

	WCHAR szKey[128];
	HKEY hKey;
	DWORD dwDisp;

	// HKCR\CLSID\{clsid}
	StringCchPrintfW(szKey, 128, L"CLSID\\%s", szClsid);
	if (RegCreateKeyExW(HKEY_CLASSES_ROOT, szKey, 0, NULL, 0, KEY_WRITE, NULL, &hKey, &dwDisp) != ERROR_SUCCESS)
		return E_FAIL;
	RegSetValueExW(hKey, NULL, 0, REG_SZ, (BYTE *)g_szServiceName, (DWORD)((wcslen(g_szServiceName) + 1) * sizeof(WCHAR)));
	RegCloseKey(hKey);

	// HKCR\CLSID\{clsid}\InProcServer32
	StringCchPrintfW(szKey, 128, L"CLSID\\%s\\InProcServer32", szClsid);
	if (RegCreateKeyExW(HKEY_CLASSES_ROOT, szKey, 0, NULL, 0, KEY_WRITE, NULL, &hKey, &dwDisp) != ERROR_SUCCESS)
		return E_FAIL;
	RegSetValueExW(hKey, NULL, 0, REG_SZ, (BYTE *)szDllPath, (DWORD)((wcslen(szDllPath) + 1) * sizeof(WCHAR)));
	const WCHAR szModel[] = L"Apartment";
	RegSetValueExW(hKey, L"ThreadingModel", 0, REG_SZ, (BYTE *)szModel, sizeof(szModel));
	RegCloseKey(hKey);

	return S_OK;
}

static void UnregisterServer()
{
	WCHAR szClsid[64];
	if (!GuidToString(CLSID_AplTextService, szClsid, 64)) return;

	WCHAR szKey[128];
	StringCchPrintfW(szKey, 128, L"CLSID\\%s\\InProcServer32", szClsid);
	RegDeleteKeyW(HKEY_CLASSES_ROOT, szKey);
	StringCchPrintfW(szKey, 128, L"CLSID\\%s", szClsid);
	RegDeleteKeyW(HKEY_CLASSES_ROOT, szKey);
}

// Register/unregister with TSF
static HRESULT RegisterTIP()
{
	ITfInputProcessorProfiles *pProfiles = NULL;
	HRESULT hr = CoCreateInstance(CLSID_TF_InputProcessorProfiles, NULL,
		CLSCTX_INPROC_SERVER, IID_ITfInputProcessorProfiles, (void **)&pProfiles);
	if (FAILED(hr)) return hr;

	hr = pProfiles->Register(CLSID_AplTextService);
	if (SUCCEEDED(hr)) {
		hr = pProfiles->AddLanguageProfile(
			CLSID_AplTextService,
			MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US),  // en-US
			GUID_AplProfile,
			g_szServiceName,
			(ULONG)wcslen(g_szServiceName),
			NULL, 0,  // no icon file
			0);       // no icon index
	}
	pProfiles->Release();

	if (FAILED(hr)) return hr;

	// Register in the keyboard category + modern capability categories
	ITfCategoryMgr *pCatMgr = NULL;
	hr = CoCreateInstance(CLSID_TF_CategoryMgr, NULL,
		CLSCTX_INPROC_SERVER, IID_ITfCategoryMgr, (void **)&pCatMgr);
	if (SUCCEEDED(hr)) {
		pCatMgr->RegisterCategory(CLSID_AplTextService,
			GUID_TFCAT_TIP_KEYBOARD, CLSID_AplTextService);
		// Required for Windows 8+ to not be greyed out
		pCatMgr->RegisterCategory(CLSID_AplTextService,
			GUID_TFCAT_TIPCAP_SECUREMODE, CLSID_AplTextService);
		pCatMgr->RegisterCategory(CLSID_AplTextService,
			GUID_TFCAT_TIPCAP_UIELEMENTENABLED, CLSID_AplTextService);
		pCatMgr->RegisterCategory(CLSID_AplTextService,
			GUID_TFCAT_TIPCAP_COMLESS, CLSID_AplTextService);
		pCatMgr->RegisterCategory(CLSID_AplTextService,
			GUID_TFCAT_TIPCAP_IMMERSIVESUPPORT, CLSID_AplTextService);
		pCatMgr->RegisterCategory(CLSID_AplTextService,
			GUID_TFCAT_TIPCAP_SYSTRAYSUPPORT, CLSID_AplTextService);
		pCatMgr->Release();
	}

	return hr;
}

static void UnregisterTIP()
{
	ITfInputProcessorProfiles *pProfiles = NULL;
	if (SUCCEEDED(CoCreateInstance(CLSID_TF_InputProcessorProfiles, NULL,
		CLSCTX_INPROC_SERVER, IID_ITfInputProcessorProfiles, (void **)&pProfiles))) {
		pProfiles->Unregister(CLSID_AplTextService);
		pProfiles->Release();
	}

	ITfCategoryMgr *pCatMgr = NULL;
	if (SUCCEEDED(CoCreateInstance(CLSID_TF_CategoryMgr, NULL,
		CLSCTX_INPROC_SERVER, IID_ITfCategoryMgr, (void **)&pCatMgr))) {
		pCatMgr->UnregisterCategory(CLSID_AplTextService,
			GUID_TFCAT_TIP_KEYBOARD, CLSID_AplTextService);
		pCatMgr->UnregisterCategory(CLSID_AplTextService,
			GUID_TFCAT_TIPCAP_SECUREMODE, CLSID_AplTextService);
		pCatMgr->UnregisterCategory(CLSID_AplTextService,
			GUID_TFCAT_TIPCAP_UIELEMENTENABLED, CLSID_AplTextService);
		pCatMgr->UnregisterCategory(CLSID_AplTextService,
			GUID_TFCAT_TIPCAP_COMLESS, CLSID_AplTextService);
		pCatMgr->UnregisterCategory(CLSID_AplTextService,
			GUID_TFCAT_TIPCAP_IMMERSIVESUPPORT, CLSID_AplTextService);
		pCatMgr->UnregisterCategory(CLSID_AplTextService,
			GUID_TFCAT_TIPCAP_SYSTRAYSUPPORT, CLSID_AplTextService);
		pCatMgr->Release();
	}
}

// Exported functions
STDAPI DllRegisterServer()
{
	HRESULT hr = RegisterServer();
	if (SUCCEEDED(hr))
		hr = RegisterTIP();
	return hr;
}

STDAPI DllUnregisterServer()
{
	UnregisterTIP();
	UnregisterServer();
	return S_OK;
}
