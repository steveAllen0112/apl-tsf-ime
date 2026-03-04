#include "keymap.h"

// Parsed from en-US.din — Dyalog APL key mappings
// Format: { VK_code, shift_state (2=Ctrl, 3=Ctrl+Shift), unicode_char }
static const AplKeyMapping g_keyMap[] = {
	// Ctrl + number row
	{ 192, 2, 0x22C4 },  // `  -> Diamond
	{  49, 2, 0x00A8 },  // 1  -> Diaeresis (Each)
	{  50, 2, 0x00AF },  // 2  -> Overbar (High Minus)
	{  51, 2, 0x003C },  // 3  -> Less Than
	{  52, 2, 0x2264 },  // 4  -> Less Than or Equal
	{  53, 2, 0x003D },  // 5  -> Equal
	{  54, 2, 0x2265 },  // 6  -> Greater Than or Equal
	{  55, 2, 0x003E },  // 7  -> Greater Than
	{  56, 2, 0x2260 },  // 8  -> Not-Equal
	{  57, 2, 0x2228 },  // 9  -> Or
	{  48, 2, 0x2227 },  // 0  -> And
	{ 189, 2, 0x00D7 },  // -  -> Multiply (Signum)
	{ 187, 2, 0x00F7 },  // =  -> Divide (Reciprocal)

	// Ctrl + QWERTY row
	{  81, 2, 0x003F },  // Q  -> Query
	{  87, 2, 0x2375 },  // W  -> Omega
	{  69, 2, 0x220A },  // E  -> Epsilon (Membership)
	{  82, 2, 0x2374 },  // R  -> Rho
	{  84, 2, 0x007E },  // T  -> Tilde (Not/Without)
	{  89, 2, 0x2191 },  // Y  -> Up-Arrow (Mix/Take)
	{  85, 2, 0x2193 },  // U  -> Down-Arrow (Split/Drop)
	{  73, 2, 0x2373 },  // I  -> Iota
	{  79, 2, 0x25CB },  // O  -> Circle (Trig)
	{  80, 2, 0x002A },  // P  -> Star (Power)
	{ 219, 2, 0x2190 },  // [  -> Left-Arrow (Assign)
	{ 221, 2, 0x2192 },  // ]  -> Right-Arrow (Branch)
	{ 220, 2, 0x22A2 },  // \  -> Right-Tack

	// Ctrl + ASDF row
	{  65, 2, 0x237A },  // A  -> Alpha
	{  83, 2, 0x2308 },  // S  -> Ceiling (Max)
	{  68, 2, 0x230A },  // D  -> Floor (Min)
	{  70, 2, 0x005F },  // F  -> Underscore
	{  71, 2, 0x2207 },  // G  -> Del
	{  72, 2, 0x2206 },  // H  -> Delta
	{  74, 2, 0x2218 },  // J  -> Jot (Compose/Outer)
	{  75, 2, 0x0027 },  // K  -> Single Quote
	{  76, 2, 0x2395 },  // L  -> Quad
	{ 186, 2, 0x234E },  // ;  -> Down-Tack Jot (Execute)
	{ 222, 2, 0x2355 },  // '  -> Up-Tack Jot (Format)

	// Ctrl + ZXCV row
	{  90, 2, 0x2282 },  // Z  -> Left-Shoe (Enclose)
	{  88, 2, 0x2283 },  // X  -> Right-Shoe (Disclose)
	{  67, 2, 0x2229 },  // C  -> Up-Shoe (Intersect)
	{  86, 2, 0x222A },  // V  -> Down-Shoe (Union)
	{  66, 2, 0x22A5 },  // B  -> Down-Tack (Decode/Base)
	{  78, 2, 0x22A4 },  // N  -> Up-Tack (Encode/Represent)
	{  77, 2, 0x007C },  // M  -> Vertical Bar
	{ 188, 2, 0x235D },  // ,  -> Up-Shoe Jot (Lamp/Comment)
	{ 190, 2, 0x2340 },  // .  -> Back-Slash Bar
	{ 191, 2, 0x233F },  // /  -> Slash Bar

	// Ctrl+Shift + number row
	{ 192, 3, 0x233A },  // `  -> Stencil
	{  49, 3, 0x2336 },  // 1  -> I-Beam
	{  50, 3, 0x236B },  // 2  -> Del-Tilde
	{  51, 3, 0x2352 },  // 3  -> Grade Down
	{  52, 3, 0x234B },  // 4  -> Grade Up
	{  53, 3, 0x233D },  // 5  -> Rotate
	{  54, 3, 0x2349 },  // 6  -> Transpose
	{  55, 3, 0x2296 },  // 7  -> Reflect
	{  56, 3, 0x235F },  // 8  -> Log
	{  57, 3, 0x2371 },  // 9  -> Nor
	{  48, 3, 0x2372 },  // 0  -> Nand
	{ 189, 3, 0x0021 },  // -  -> Exclamation
	{ 187, 3, 0x2339 },  // =  -> Domino

	// Ctrl+Shift + QWERTY row
	{  69, 3, 0x2377 },  // E  -> Epsilon Underbar
	{  84, 3, 0x2368 },  // T  -> Commute
	{  73, 3, 0x2378 },  // I  -> Iota Underbar
	{  79, 3, 0x2365 },  // O  -> Circle Diaeresis
	{  80, 3, 0x2363 },  // P  -> Power Operator
	{ 219, 3, 0x235E },  // [  -> Quote Quad
	{ 221, 3, 0x236C },  // ]  -> Zilde
	{ 220, 3, 0x22A3 },  // \  -> Left-Tack

	// Ctrl+Shift + ASDF row
	{  65, 3, 0x237A },  // A  -> Alpha (same as Ctrl+A)
	{  74, 3, 0x2364 },  // J  -> Rank
	{  75, 3, 0x2338 },  // K  -> Key
	{  76, 3, 0x2337 },  // L  -> Squad
	{ 186, 3, 0x2261 },  // ;  -> Equal Underbar (Match)
	{ 222, 3, 0x2262 },  // '  -> Not-Equal Underbar (Natch)

	// Ctrl+Shift + ZXCV row
	{  90, 3, 0x2286 },  // Z  -> Left-Shoe Underbar
	{  88, 3, 0x2283 },  // X  -> Right-Shoe (same as Ctrl+X)
	{  67, 3, 0x2229 },  // C  -> Up-Shoe (same as Ctrl+C)
	{  86, 3, 0x222A },  // V  -> Down-Shoe (same as Ctrl+V)
	{ 188, 3, 0x236A },  // ,  -> Comma Bar
	{ 190, 3, 0x2359 },  // .  -> Delta Underbar
	{ 191, 3, 0x2360 },  // /  -> Quad Colon (Variant)
};

static const int g_keyMapSize = sizeof(g_keyMap) / sizeof(g_keyMap[0]);

WCHAR LookupAplKey(UINT vkCode, bool ctrl, bool shift)
{
	if (!ctrl) return 0;
	UINT state = shift ? 3 : 2;
	for (int i = 0; i < g_keyMapSize; i++) {
		if (g_keyMap[i].vkCode == vkCode && g_keyMap[i].shiftState == state)
			return g_keyMap[i].unicode;
	}
	return 0;
}
