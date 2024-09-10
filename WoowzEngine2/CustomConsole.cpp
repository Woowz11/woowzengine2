#include "Windows.h"
#include "Info.h"

LRESULT CALLBACK ConsoleProcedure(HWND, UINT, WPARAM, LPARAM);

void AddMenu(HWND);
void AddControls(HWND);

HMENU hMenu;

int WINAPI WinCustomConsole(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR args, int ncmdshow) {
	WNDCLASSW wc = { 0 };
	wc.hbrBackground = (HBRUSH)COLOR_WINDOW;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hInstance = hInst;
	wc.lpszClassName = L"CustomConsole";
	wc.lpfnWndProc = ConsoleProcedure;

	if (!RegisterClassW(&wc)) {
		return -1;
	}

	CreateWindowW(L"CustomConsole", L"WoowzEngine Console", WS_VISIBLE, 100, 100, 500, 750, NULL, NULL, NULL, NULL);

	MSG msg = { 0 };

	while (GetMessage(&msg, NULL, NULL, NULL)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return 0;
}

const int CC_EXIT = 2;
LRESULT CALLBACK ConsoleProcedure(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp) {
	switch (msg) {
	case WM_CREATE:
		AddMenu(hWnd); AddControls(hWnd);
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	case WM_COMMAND:
		switch (wp) {
		case 1:
			MessageBeep(MB_OK);
			break;
		case CC_EXIT:
			DestroyWindow(hWnd);
			break;
		}
		break;
	default:
		return DefWindowProcW(hWnd, msg, wp, lp);
	}
}

void AddMenu(HWND hWnd) {
	hMenu = CreateMenu();

	HMENU hConsoleMenu = CreateMenu();
	AppendMenu(hConsoleMenu, MF_STRING, NULL, L"Открыть путь приложения");
	AppendMenu(hConsoleMenu, MF_STRING, NULL, L"Очистить консоль");
	AppendMenu(hConsoleMenu, MF_SEPARATOR, NULL, NULL);
	AppendMenu(hConsoleMenu, MF_STRING, CC_EXIT, L"Закрыть приложение");
	AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hConsoleMenu, L"Консоль");

	if (DevVersion) {
		HMENU hDebugMenu = CreateMenu();
		AppendMenu(hDebugMenu, MF_STRING, 1, L"Play Beep");
		AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hDebugMenu, L"Отладка");
	}

	AppendMenu(hMenu, MF_STRING, NULL, L"Сохранить лог");

	AppendMenu(hMenu, MF_STRING, NULL, L"Поиск");

	HMENU hOtherMenu = CreateMenu();
	AppendMenu(hOtherMenu, MF_STRING, NULL, L"Информация");
	AppendMenu(hOtherMenu, MF_SEPARATOR, NULL, NULL);
	AppendMenu(hOtherMenu, MF_STRING, NULL, L"Лицензия");
	AppendMenu(hOtherMenu, MF_STRING, NULL, L"Код движка");
	AppendMenu(hOtherMenu, MF_STRING, NULL, L"Помощь");
	AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hOtherMenu, L"Остальное");

	SetMenu(hWnd,hMenu);
}

void AddControls(HWND hWnd) {
	CreateWindowW(L"static", L"Я думаю консоль можно будет редактировать через код", WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL, 0, 0, 485, 700, hWnd, NULL, NULL, NULL);
	CreateWindowW(L"Edit", L"help", WS_VISIBLE | WS_CHILD | WS_BORDER, 0, 670, 385, 25, hWnd, NULL, NULL, NULL);
	CreateWindowW(L"Button", L">", WS_VISIBLE | WS_CHILD | WS_BORDER, 385, 670, 100, 25, hWnd, NULL, NULL, NULL);
}

/*Создание кастомной консоли*/
void CreateCustomConsole(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR args, int ncmdshow) {
	WinCustomConsole(hInst, hPrevInst, args, ncmdshow);
}