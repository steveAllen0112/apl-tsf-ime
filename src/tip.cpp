#include "tip.h"
#include "keymap.h"

CAplTextService::CAplTextService()
	: _cRef(1), _pThreadMgr(NULL), _tfClientId(0)
{
	InterlockedIncrement(&g_cRefDll);
}

CAplTextService::~CAplTextService()
{
	InterlockedDecrement(&g_cRefDll);
}

// IUnknown

STDMETHODIMP CAplTextService::QueryInterface(REFIID riid, void **ppvObj)
{
	if (ppvObj == NULL) return E_INVALIDARG;
	*ppvObj = NULL;

	if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_ITfTextInputProcessor))
		*ppvObj = static_cast<ITfTextInputProcessor *>(this);
	else if (IsEqualIID(riid, IID_ITfTextInputProcessorEx))
		*ppvObj = static_cast<ITfTextInputProcessorEx *>(this);
	else if (IsEqualIID(riid, IID_ITfKeyEventSink))
		*ppvObj = static_cast<ITfKeyEventSink *>(this);
	else
		return E_NOINTERFACE;

	AddRef();
	return S_OK;
}

STDMETHODIMP_(ULONG) CAplTextService::AddRef()
{
	return InterlockedIncrement(&_cRef);
}

STDMETHODIMP_(ULONG) CAplTextService::Release()
{
	LONG cr = InterlockedDecrement(&_cRef);
	if (cr == 0) delete this;
	return cr;
}

// ITfTextInputProcessor

STDMETHODIMP CAplTextService::Activate(ITfThreadMgr *pThreadMgr, TfClientId tfClientId)
{
	_pThreadMgr = pThreadMgr;
	_pThreadMgr->AddRef();
	_tfClientId = tfClientId;

	return _InitKeystrokeSink();
}

STDMETHODIMP CAplTextService::Deactivate()
{
	_UninitKeystrokeSink();

	if (_pThreadMgr) {
		_pThreadMgr->Release();
		_pThreadMgr = NULL;
	}
	_tfClientId = 0;
	return S_OK;
}

// ITfTextInputProcessorEx

STDMETHODIMP CAplTextService::ActivateEx(ITfThreadMgr *pThreadMgr, TfClientId tfClientId, DWORD dwFlags)
{
	// dwFlags may include TF_TMAE_SECUREMODE, TF_TMAE_COMLESS — we handle all modes identically
	return Activate(pThreadMgr, tfClientId);
}

// Keystroke sink setup

HRESULT CAplTextService::_InitKeystrokeSink()
{
	ITfKeystrokeMgr *pKeystrokeMgr = NULL;
	HRESULT hr = _pThreadMgr->QueryInterface(IID_ITfKeystrokeMgr, (void **)&pKeystrokeMgr);
	if (SUCCEEDED(hr)) {
		hr = pKeystrokeMgr->AdviseKeyEventSink(_tfClientId, this, TRUE);
		pKeystrokeMgr->Release();
	}
	return hr;
}

void CAplTextService::_UninitKeystrokeSink()
{
	ITfKeystrokeMgr *pKeystrokeMgr = NULL;
	if (SUCCEEDED(_pThreadMgr->QueryInterface(IID_ITfKeystrokeMgr, (void **)&pKeystrokeMgr))) {
		pKeystrokeMgr->UnadviseKeyEventSink(_tfClientId);
		pKeystrokeMgr->Release();
	}
}

// ITfKeyEventSink

STDMETHODIMP CAplTextService::OnSetFocus(BOOL fForeground)
{
	return S_OK;
}

STDMETHODIMP CAplTextService::OnTestKeyDown(ITfContext *pContext, WPARAM wParam, LPARAM lParam, BOOL *pfEaten)
{
	bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
	bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
	bool alt = (GetKeyState(VK_MENU) & 0x8000) != 0;

	// Only eat Ctrl+key and Ctrl+Shift+key (not Ctrl+Alt which is AltGr)
	if (ctrl && !alt) {
		WCHAR ch = LookupAplKey((UINT)wParam, ctrl, shift);
		*pfEaten = (ch != 0) ? TRUE : FALSE;
	} else {
		*pfEaten = FALSE;
	}
	return S_OK;
}

STDMETHODIMP CAplTextService::OnTestKeyUp(ITfContext *pContext, WPARAM wParam, LPARAM lParam, BOOL *pfEaten)
{
	*pfEaten = FALSE;
	return S_OK;
}

STDMETHODIMP CAplTextService::OnKeyDown(ITfContext *pContext, WPARAM wParam, LPARAM lParam, BOOL *pfEaten)
{
	bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
	bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
	bool alt = (GetKeyState(VK_MENU) & 0x8000) != 0;

	*pfEaten = FALSE;
	if (!ctrl || alt) return S_OK;

	WCHAR ch = LookupAplKey((UINT)wParam, ctrl, shift);
	if (ch == 0) return S_OK;

	*pfEaten = TRUE;

	// Insert the APL character via an edit session
	// We need to use ITfEditSession to insert text properly
	class CEditSession : public ITfEditSession
	{
	public:
		CEditSession(ITfContext *pCtx, WCHAR ch) : _cRef(1), _pContext(pCtx), _ch(ch) {
			_pContext->AddRef();
		}
		virtual ~CEditSession() { _pContext->Release(); }

		STDMETHODIMP QueryInterface(REFIID riid, void **ppv) {
			if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_ITfEditSession)) {
				*ppv = static_cast<ITfEditSession *>(this);
				AddRef();
				return S_OK;
			}
			*ppv = NULL;
			return E_NOINTERFACE;
		}
		STDMETHODIMP_(ULONG) AddRef() { return InterlockedIncrement(&_cRef); }
		STDMETHODIMP_(ULONG) Release() {
			LONG cr = InterlockedDecrement(&_cRef);
			if (cr == 0) delete this;
			return cr;
		}

		STDMETHODIMP DoEditSession(TfEditCookie ec) {
			ITfInsertAtSelection *pInsert = NULL;
			HRESULT hr = _pContext->QueryInterface(IID_ITfInsertAtSelection, (void **)&pInsert);
			if (SUCCEEDED(hr)) {
				WCHAR buf[2] = { _ch, 0 };
				ITfRange *pRange = NULL;
				hr = pInsert->InsertTextAtSelection(ec, 0, buf, 1, &pRange);
				if (pRange) pRange->Release();
				pInsert->Release();
			}
			return hr;
		}

	private:
		LONG _cRef;
		ITfContext *_pContext;
		WCHAR _ch;
	};

	CEditSession *pSession = new CEditSession(pContext, ch);
	HRESULT hrSession;
	HRESULT hr = pContext->RequestEditSession(_tfClientId, pSession,
		TF_ES_SYNC | TF_ES_READWRITE, &hrSession);
	pSession->Release();

	return hr;
}

STDMETHODIMP CAplTextService::OnKeyUp(ITfContext *pContext, WPARAM wParam, LPARAM lParam, BOOL *pfEaten)
{
	*pfEaten = FALSE;
	return S_OK;
}

STDMETHODIMP CAplTextService::OnPreservedKey(ITfContext *pContext, REFGUID rguid, BOOL *pfEaten)
{
	*pfEaten = FALSE;
	return S_OK;
}

// CreateInstance helper for class factory
HRESULT CAplTextService::CreateInstance(IUnknown *pUnkOuter, REFIID riid, void **ppvObj)
{
	if (pUnkOuter != NULL) return CLASS_E_NOAGGREGATION;

	CAplTextService *pService = new CAplTextService();
	if (pService == NULL) return E_OUTOFMEMORY;

	HRESULT hr = pService->QueryInterface(riid, ppvObj);
	pService->Release();
	return hr;
}
