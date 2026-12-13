#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include <ctime>
#include <cstdlib>
#include <deque>

struct Point{int x; int y;};
std::deque<Point> g_Snake;
int g_dir_x = 1;
int g_dir_y = 0;
int g_Apple_x = 0;
int g_Apple_y = 0;
int score = 0;
bool g_gameover = false;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
	const wchar_t WIN_WINDOW[] = L"window";
	
	WNDCLASS wc = {};
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = WIN_WINDOW;
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	
	RegisterClass(&wc);
	
	RECT rect = { 0, 0, 600, 600 };
	AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
	int truewidth = rect.right - rect.left;
	int trueheight = rect.bottom - rect.top;
	
	HWND hwnd = CreateWindowEx(0, WIN_WINDOW, L"Snake", WS_OVERLAPPEDWINDOW, 0, 0, truewidth, trueheight, NULL, NULL, hInstance, NULL);
	
	if (hwnd == NULL) return 0;
	
	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);
	
	MSG msg = {};
	while (GetMessage(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	case WM_PAINT: {
		PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hwnd, &ps);
		FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));
		
		HBRUSH hBrushApple = CreateSolidBrush(RGB(255, 0, 0));
		RECT rectApple = { g_Apple_x, g_Apple_y, g_Apple_x + 40, g_Apple_y + 40 };
		FillRect(hdc, &rectApple, hBrushApple);
		DeleteObject(hBrushApple);
		
		HBRUSH hBrush = CreateSolidBrush(RGB(0, 255, 0));
		for (const auto& body:g_Snake) {
		    RECT rect = { body.x, body.y, body.x + 40, body.y + 40 };
		    FillRect(hdc, &rect, hBrush);
	    }
		DeleteObject(hBrush);
		
		EndPaint(hwnd, &ps);
		return 0;
	}
	case WM_CREATE: {
		SetTimer(hwnd, 1, 300, NULL);
		g_Snake.push_back({280, 280});
		srand((unsigned)time(NULL));
		bool Food = false;
		while (!Food) {
		    g_Apple_x = (rand()%15) * 40;
		    g_Apple_y = (rand()%15) * 40;
		    Food = true;
		    for (const auto& body:g_Snake) {
		    	if (body.x == g_Apple_x && body.y == g_Apple_y) {
		    		Food = false;
		    		break;
				}
			}
    	}
		return 0;
	}
	case WM_TIMER: {
		if (wParam == 1 && !g_gameover) {
			Point newHead = g_Snake.front();
			newHead.x += g_dir_x * 40;
			newHead.y += g_dir_y * 40;
			if (newHead.x > 560 || newHead.x < 0 || newHead.y > 560 || newHead.y < 0) {
			    g_gameover = true;
			    KillTimer(hwnd, 1);
			    wchar_t msg[128];
			    wsprintf(msg, L"Score:%d", score);
			    MessageBox(hwnd, msg, L"Game Over!", MB_OK);
			    PostQuitMessage(0);
			    return 0;
		    }
		    for (size_t i=1; i<g_Snake.size(); i++) {
		    	if (newHead.x == g_Snake[i].x && newHead.y == g_Snake[i].y) {
		    		g_gameover = true;
		    		KillTimer(hwnd, 1);
			        wchar_t msg[128];
			        wsprintf(msg, L"Score:%d", score);
			        MessageBox(hwnd, msg, L"Game Over!", MB_OK);
			        PostQuitMessage(0);
			        return 0;
				}
			}
		    g_Snake.push_front(newHead);
		    if (newHead.x == g_Apple_x && newHead.y == g_Apple_y) {
		    	score += 1;
		    	bool Food = false;
		        while (!Food) {
		        	if (g_Snake.size() == 225) {
		    	        KillTimer(hwnd, 1);
		    	        g_gameover = true;
		    	        MessageBox(hwnd, L"You Win!", L"Win!", MB_OK);
		    	        PostQuitMessage(0);
		    	        return 0;
			        }
		            g_Apple_x = (rand()%15) * 40;
		            g_Apple_y = (rand()%15) * 40;
		            Food = true;
		            for (const auto& body:g_Snake) {
		        	    if (body.x == g_Apple_x && body.y == g_Apple_y) {
		            		Food = false;
		            		break;
			    	    }
		        	}
		        }
		    } else {
		    	g_Snake.pop_back();
			}
			InvalidateRect(hwnd, NULL, TRUE);
	    }
	return 0;
    }
    case WM_KEYDOWN: {
		if (wParam == 'W' && g_dir_y != 1) {g_dir_x = 0; g_dir_y = -1;}
		else if (wParam == 'A' && g_dir_x != 1) {g_dir_x = -1; g_dir_y = 0;}
		else if (wParam == 'S' && g_dir_y != -1) {g_dir_x = 0; g_dir_y = 1;}
		else if (wParam == 'D' && g_dir_x != -1) {g_dir_x = 1; g_dir_y = 0;}
		return 0;
	}
    }
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
