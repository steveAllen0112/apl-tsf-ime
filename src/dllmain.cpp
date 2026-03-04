#include "tip.h"

// Class factory
class CAplClassFactory : public IClassFactory
{
public:
	STDMETHODIMP QueryInterface(REFIID riid, void **ppvObj) {
		if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IClassFactory)) {
			*ppvObj = static_cast<IClassFactory *>(this);
			AddRef();
			return S_OK;
		}
		*ppvObj = NULL;
		return E_NOINTERFACE;
	}
	STDMETHODIMP_(ULONG) AddRef() { return 2; }   // Static instance, never freed
	STDMETHODIMP_(ULONG) Release() { return 1; }

	STDMETHODIMP CreateInstance(IUnknown *pUnkOuter, REFIID riid, void **ppvObj) {
		return CAplTextService::CreateInstance(pUnkOuter, riid, ppvObj);
	}
	STDMETHODIMP LockServer(BOOL fLock) {
		if (fLock) InterlockedIncrement(&g_cRefDll);
		else InterlockedDecrement(&g_cRefDll);
		return S_OK;
	}
};

static CAplClassFactory g_ClassFactory;

// DLL entry point
BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	switch (dwReason) {
	case DLL_PROCESS_ATTACH:
		g_hInst = hInstance;
		DisableThreadLibraryCalls(hInstance);
		break;
	}
	return TRUE;
}

// COM exports
STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, void **ppvObj)
{
	if (!IsEqualCLSID(rclsid, CLSID_AplTextService))
		return CLASS_E_CLASSNOTAVAILABLE;
	return g_ClassFactory.QueryInterface(riid, ppvObj);
}

STDAPI DllCanUnloadNow()
{
	return (g_cRefDll <= 0) ? S_OK : S_FALSE;
}

// DllRegisterServer and DllUnregisterServer are in register.cpp
