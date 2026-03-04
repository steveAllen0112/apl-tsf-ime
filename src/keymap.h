#pragma once

#include <windows.h>

struct AplKeyMapping {
	UINT vkCode;
	UINT shiftState;  // 2 = Ctrl, 3 = Ctrl+Shift
	WCHAR unicode;
};

// Returns the APL character for the given key + modifier, or 0 if no mapping.
WCHAR LookupAplKey(UINT vkCode, bool ctrl, bool shift);
