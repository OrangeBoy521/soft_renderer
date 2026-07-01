// MiniFB.h - 极简版本，只包含窗口创建和像素更新
// 基于 MiniFB 的思路重写，避免依赖问题

#ifndef MINI_FB_H
#define MINI_FB_H

#include <cstdint>

#if defined(_WIN32)
#undef UNICODE
#include <windows.h>

struct mfb_window {
	HWND hwnd;
	HDC hdc;
	BITMAPINFO bmi;
	void* pixels;
	int width;
	int height;
	bool close;

	int mouse_x;
	int mouse_y;
	bool mouse_left_down;
	float mouse_wheel;
};

static LRESULT CALLBACK mfb_wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
	mfb_window* win = (mfb_window*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
	switch (msg) {
	case WM_CLOSE:
	case WM_DESTROY:
		if (win) win->close = true;
		PostQuitMessage(0);
		return 0;
	case WM_KEYDOWN:
		if (wp == VK_ESCAPE && win) win->close = true;
		return 0;
	case WM_LBUTTONDOWN:
		if (win) win->mouse_left_down = true;
		return 0;
	case WM_LBUTTONUP:
		if (win) win->mouse_left_down = false;
		return 0;
	case WM_MOUSEMOVE:
		if (win) {
			win->mouse_x = LOWORD(lp);
			win->mouse_y = HIWORD(lp);
		}
		return 0;
	case WM_MOUSEWHEEL:
		if (win) win->mouse_wheel += (float)GET_WHEEL_DELTA_WPARAM(wp) / 120.0f;
		return 0;
	}
	return DefWindowProc(hwnd, msg, wp, lp);
}

inline mfb_window* mfb_open(const char* title, int width, int height) {
	mfb_window* win = new mfb_window();
	win->width = width;
	win->height = height;
	win->close = false;

	WNDCLASS wc = {};
	wc.lpfnWndProc = mfb_wnd_proc;
	wc.hInstance = GetModuleHandle(0);
	wc.hCursor = LoadCursor(0, IDC_ARROW);
	wc.lpszClassName = "MiniFB";
	RegisterClass(&wc);

	RECT rect = { 0, 0, width, height };
	AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, 0);

	win->hwnd = CreateWindow("MiniFB", title,
		WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
		CW_USEDEFAULT, CW_USEDEFAULT,
		rect.right - rect.left, rect.bottom - rect.top,
		0, 0, wc.hInstance, 0);

	SetWindowLongPtr(win->hwnd, GWLP_USERDATA, (LONG_PTR)win);
	win->hdc = GetDC(win->hwnd);

	win->bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	win->bmi.bmiHeader.biWidth = width;
	win->bmi.bmiHeader.biHeight = -height; // top-down
	win->bmi.bmiHeader.biPlanes = 1;
	win->bmi.bmiHeader.biBitCount = 32;
	win->bmi.bmiHeader.biCompression = BI_RGB;

	ShowWindow(win->hwnd, SW_SHOW);
	UpdateWindow(win->hwnd);
	return win;
}

inline int mfb_update(mfb_window* win, uint32_t* buffer) {
	if (!win || win->close) return -1;

	MSG msg;
	while (PeekMessage(&msg, win->hwnd, 0, 0, PM_REMOVE)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	if (win->close) return -1;

	StretchDIBits(win->hdc,
		0, 0, win->width, win->height,
		0, 0, win->width, win->height,
		buffer, &win->bmi, DIB_RGB_COLORS, SRCCOPY);

	return 0;
}

inline bool mfb_wait_sync(mfb_window* win) {
	if (!win || win->close) return false;
	Sleep(1);
	return !win->close;
}

#else
// Linux/Mac 版本这里就不展开了，先保证 Windows 能用
#error "This minimal version only supports Windows. Get full MiniFB from github.com/emoon/minifb"
#endif

#endif // MINI_FB_H