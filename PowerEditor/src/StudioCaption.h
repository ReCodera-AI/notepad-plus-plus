// Developer Studio caption tools. Keep native system buttons and window styles.
#pragma once
#include <commctrl.h>
#include <dwmapi.h>
#include "dpiManagerV2.h"
#ifdef _MSC_VER
#pragma comment(lib, "dwmapi.lib")
#endif

namespace Studio
{
	inline constexpr UINT toggle = 0x1E10;
	inline constexpr UINT palette = 0x1E20;
	inline constexpr COLORREF blue = RGB(103, 170, 255);
	inline COLORREF accent = blue;
	inline bool customAccent = false;
	inline HWND strip = nullptr;

	inline void tint(HWND owner)
	{
		const bool dark = NppDarkMode::isEnabled();
		const COLORREF base = dark ? RGB(34, 37, 44) : RGB(244, 247, 251);
		const auto mix = [](int a, int b) { return (a * 4 + b) / 5; };
		const COLORREF color = accent == blue ? base : RGB(mix(GetRValue(base), GetRValue(accent)),
			mix(GetGValue(base), GetGValue(accent)), mix(GetBValue(base), GetBValue(accent)));
		// Windows 11 caption and border attributes. Older systems retain native chrome.
		::DwmSetWindowAttribute(owner, 35, &color, sizeof(color));
		::DwmSetWindowAttribute(owner, 34, &accent, sizeof(accent));
		if (strip)
		{
			::SetWindowTextW(::GetDlgItem(strip, toggle), dark ? L"Switch to light mode" : L"Switch to dark mode");
			::RedrawWindow(strip, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
		}
	}

	inline void choose(HWND owner)
	{
		static constexpr const wchar_t* families[] = { L"Azure", L"Indigo", L"Violet", L"Orchid",
			L"Rose", L"Coral", L"Orange", L"Amber", L"Lime", L"Emerald", L"Teal", L"Cyan" };
		static constexpr COLORREF hues[] = { RGB(30,130,255), RGB(77,86,255), RGB(138,75,252), RGB(201,58,230),
			RGB(240,55,140), RGB(251,70,68), RGB(249,117,30), RGB(244,183,16), RGB(137,190,24),
			RGB(26,183,104), RGB(0,176,158), RGB(15,176,224) };
		HMENU menu = ::CreatePopupMenu();
		if (!menu) return;
		COLORREF colors[96]{};
		HBITMAP samples[96]{};
		HDC dc = ::GetDC(owner);
		HDC mem = ::CreateCompatibleDC(dc);
		const int size = ::MulDiv(18, static_cast<int>(DPIManagerV2::getDpiForWindow(owner)), 96);
		for (int i = 0; i < 12; ++i)
		{
			HMENU sub = ::CreatePopupMenu();
			if (!sub) continue;
			if (!::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(sub), families[i]))
			{
				::DestroyMenu(sub);
				continue;
			}
			for (int j = 0; j < 8; ++j)
			{
				const int index = 8 * i + j;
				const auto shade = [j](int c) { return j < 4 ? c + (255 - c) * (4 - j) / 5 : c * (9 - j) / 5; };
				const COLORREF hue = hues[i];
				colors[index] = RGB(shade(GetRValue(hue)), shade(GetGValue(hue)), shade(GetBValue(hue)));
				const UINT id = static_cast<UINT>(index + 1);
				const std::wstring label = std::wstring(families[i]) + L" " + std::to_wstring((j + 1) * 100);
				::AppendMenuW(sub, MF_STRING, id, label.c_str());
				samples[index] = ::CreateCompatibleBitmap(dc, size * 2, size);
				if (!samples[index] || !mem) continue;
				auto old = ::SelectObject(mem, samples[index]);
				::SetDCBrushColor(mem, colors[index]);
				RECT swatch{0, 0, size * 2, size};
				::FillRect(mem, &swatch, static_cast<HBRUSH>(::GetStockObject(DC_BRUSH)));
				::SelectObject(mem, old);
				MENUITEMINFOW item{};
				item.cbSize = sizeof(item);
				item.fMask = MIIM_BITMAP;
				item.hbmpItem = samples[index];
				::SetMenuItemInfoW(sub, id, FALSE, &item);
				if (j == 4) ::SetMenuItemInfoW(menu, i, TRUE, &item);
			}
		}
		::DeleteDC(mem);
		::ReleaseDC(owner, dc);
		::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
		::AppendMenuW(menu, MF_STRING, 97, L"Reset to Studio Blue");
		RECT r{};
		::GetWindowRect(strip ? strip : owner, &r);
		const int selected = ::TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTALIGN,
			r.right, strip ? r.bottom : r.top, 0, owner, nullptr);
		::DestroyMenu(menu);
		for (auto bitmap : samples) if (bitmap) ::DeleteObject(bitmap);
		if (selected > 0 && selected <= 97)
		{
			customAccent = selected != 97;
			accent = selected == 97 ? blue : colors[selected - 1];
			tint(owner);
			::RedrawWindow(owner, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
		}
	}

	inline LRESULT CALLBACK controls(HWND wnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR)
	{
		if (msg == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
		if (msg == WM_COMMAND && (LOWORD(wp) == toggle || LOWORD(wp) == palette))
		{
			::PostMessage(::GetWindow(wnd, GW_OWNER), WM_SYSCOMMAND, LOWORD(wp), 0);
			return 0;
		}
		if (msg == WM_DRAWITEM && lp)
		{
			auto& d = *reinterpret_cast<DRAWITEMSTRUCT*>(lp);
			const bool dark = NppDarkMode::isEnabled();
			const bool pressed = (d.itemState & ODS_SELECTED) != 0;
			::SetDCBrushColor(d.hDC, pressed ? accent : (dark ? RGB(41,44,52) : RGB(238,242,248)));
			::FillRect(d.hDC, &d.rcItem, static_cast<HBRUSH>(::GetStockObject(DC_BRUSH)));
			const int height = d.rcItem.bottom;
			const auto font = ::CreateFontW(-height * 2 / 3, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
				DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe MDL2 Assets");
			auto old = ::SelectObject(d.hDC, font);
			::SetBkMode(d.hDC, TRANSPARENT);
			::SetTextColor(d.hDC, dark ? RGB(228,235,248) : RGB(34,45,66));
			::DrawTextW(d.hDC, d.CtlID == palette ? L"\xE790" : (dark ? L"\xE706" : L"\xE708"),
				1, &d.rcItem, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
			::SelectObject(d.hDC, old);
			::DeleteObject(font);
			RECT edge = d.rcItem;
			edge.top = edge.bottom - 2;
			::SetDCBrushColor(d.hDC, accent);
			::FillRect(d.hDC, &edge, static_cast<HBRUSH>(::GetStockObject(DC_BRUSH)));
			return TRUE;
		}
		return ::DefSubclassProc(wnd, msg, wp, lp);
	}

	inline void position(HWND owner)
	{
		if (!strip) return;
		RECT frame{};
		::GetWindowRect(owner, &frame);
		const int dpi = static_cast<int>(DPIManagerV2::getDpiForWindow(owner));
		const int width = ::MulDiv(38, dpi, 96);
		const int height = DPIManagerV2::getSystemMetricsForDpi(SM_CYCAPTION, dpi);
		if (!::IsWindowVisible(owner) || ::IsIconic(owner) || frame.right - frame.left < width * 10 ||
			(::GetWindowLongPtr(owner, GWL_STYLE) & WS_CAPTION) != WS_CAPTION)
		{
			::ShowWindow(strip, SW_HIDE);
			return;
		}
		RECT buttons{};
		int x = frame.right - ::MulDiv(150, dpi, 96);
		if (SUCCEEDED(::DwmGetWindowAttribute(owner, DWMWA_CAPTION_BUTTON_BOUNDS, &buttons, sizeof(buttons))) && buttons.left > width * 3)
			x = frame.left + buttons.left;
		const int top = frame.top + DPIManagerV2::getSystemMetricsForDpi(SM_CYFRAME, dpi) + DPIManagerV2::getSystemMetricsForDpi(SM_CXPADDEDBORDER, dpi);
		::SetWindowPos(strip, nullptr, x - width * 2 - 4, top, width * 2, height,
			SWP_NOACTIVATE | SWP_NOZORDER | SWP_SHOWWINDOW);
		::MoveWindow(::GetDlgItem(strip, toggle), 0, 0, width, height, TRUE);
		::MoveWindow(::GetDlgItem(strip, palette), width, 0, width, height, TRUE);
	}

	inline void attach(HWND owner)
	{
		strip = ::CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, L"Static", L"Studio appearance",
			WS_POPUP | WS_CLIPCHILDREN, 0, 0, 0, 0, owner, nullptr, nullptr, nullptr);
		if (!strip) return;
		::SetWindowSubclass(strip, controls, 1, 0);
		for (UINT id : {toggle, palette})
			::CreateWindowExW(0, L"Button", id == palette ? L"Accent colors" : L"Switch mode",
				WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 0, 0, strip,
				reinterpret_cast<HMENU>(static_cast<UINT_PTR>(id)), nullptr, nullptr);
		auto menu = ::GetSystemMenu(owner, FALSE);
		::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
		::AppendMenuW(menu, MF_STRING, toggle, L"Toggle dark / light mode");
		::AppendMenuW(menu, MF_STRING, palette, L"Accent colors...");
		tint(owner);
		position(owner);
	}
}

