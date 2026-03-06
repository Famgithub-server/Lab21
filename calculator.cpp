#undef UNICODE
#undef _UNICODE
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <cstring>

#define btn1 1
#define btn2 2
#define btn_plus 3
#define btn_minus 4
#define btn_mul 5
#define btn_div 6

HWND hwndEdit1, hwndEdit2;

LRESULT CALLBACK WndProc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam)
{
	switch (Message)
	{
	case WM_CREATE:
	{
		CreateWindow("STATIC", "Please input two numbers",
					 WS_VISIBLE | WS_CHILD | SS_CENTER,
					 30, 20, 180, 20, hwnd, NULL, NULL, NULL);

		hwndEdit1 = CreateWindow("EDIT", "",
								 WS_VISIBLE | WS_CHILD | WS_BORDER,
								 65, 45, 120, 20, hwnd, (HMENU)btn1, NULL, NULL);

		hwndEdit2 = CreateWindow("EDIT", "",
								 WS_VISIBLE | WS_CHILD | WS_BORDER,
								 65, 70, 120, 20, hwnd, (HMENU)btn2, NULL, NULL);

		CreateWindow("BUTTON", "+", WS_VISIBLE | WS_CHILD | WS_BORDER, 55, 115, 25, 25, hwnd, (HMENU)btn_plus, NULL, NULL);
		CreateWindow("BUTTON", "-", WS_VISIBLE | WS_CHILD | WS_BORDER, 90, 115, 25, 25, hwnd, (HMENU)btn_minus, NULL, NULL);
		CreateWindow("BUTTON", "*", WS_VISIBLE | WS_CHILD | WS_BORDER, 125, 115, 25, 25, hwnd, (HMENU)btn_mul, NULL, NULL);
		CreateWindow("BUTTON", "/", WS_VISIBLE | WS_CHILD | WS_BORDER, 160, 115, 25, 25, hwnd, (HMENU)btn_div, NULL, NULL);
		break;
	}

	case WM_COMMAND:
	{
		int cid = LOWORD(wParam);
		if (cid >= btn_plus && cid <= btn_div)
		{
			char t1[100], t2[100], resultStr[200];

			GetWindowText(hwndEdit1, t1, 100);
			GetWindowText(hwndEdit2, t2, 100);

			double num1 = atof(t1);
			double num2 = atof(t2);
			double result;

			switch (cid)
			{
			case btn_plus:
				result = num1 + num2;
				break;
			case btn_minus:
				result = num1 - num2;
				break;
			case btn_mul:
				result = num1 * num2;
				break;
			case btn_div:
				if (num2 != 0)
					result = num1 / num2;
				else
				{
					MessageBox(hwnd, "Cannot divide by zero!", "Error", MB_ICONERROR);
					return 0;
				}
				break;
			}
			sprintf(resultStr, "%f", result);
			MessageBox(hwnd, resultStr, "Result", MB_OK);
		}
		break;
	}

	case WM_DESTROY:
	{
		PostQuitMessage(0);
		break;
	}

	default:
		return DefWindowProc(hwnd, Message, wParam, lParam);
	}
	return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	WNDCLASSEX wc;
	HWND hwnd;
	MSG msg;

	memset(&wc, 0, sizeof(wc));
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.lpfnWndProc = WndProc; 
	wc.hInstance = hInstance;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);

	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wc.lpszClassName = "WindowClass";
	wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	wc.hIconSm = LoadIcon(NULL, IDI_APPLICATION);
	wc.hbrBackground = CreateSolidBrush(RGB(255, 0, 0));

	if (!RegisterClassEx(&wc))
	{
		MessageBox(NULL, "Window Registration Failed!", "Error!", MB_ICONEXCLAMATION | MB_OK);
		return 0;
	}

	hwnd = CreateWindowEx(WS_EX_CLIENTEDGE, "WindowClass", "My Calculator", WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
						  CW_USEDEFAULT,
						  CW_USEDEFAULT,
						  250,
						  200,	
						  NULL, NULL, hInstance, NULL);

	if (hwnd == NULL)
	{
		MessageBox(NULL, "Window Creation Failed!", "Error!", MB_ICONEXCLAMATION | MB_OK);
		return 0;
	}

	while (GetMessage(&msg, NULL, 0, 0) > 0)
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return msg.wParam;
}
