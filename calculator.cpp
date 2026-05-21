#define UNICODE
#define _UNICODE
#include <iostream>
#include <windows.h>
#include <string>

using namespace std;

LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);

HWND hDisplay;
HBRUSH hRedBrush;
HBRUSH hBlackBrush;
string firstNum = "";
string secondNum = "";
char operation = ' ';
bool secondInput = false;

// Update calculator display
void UpdateDisplay()
{
    string text;

    if(!secondInput)
        text = firstNum;
    else
        text = firstNum + " " + operation + " " + secondNum;

    if(text == "")
        text = "0";

    SetWindowTextA(hDisplay, text.c_str());
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst,
                   LPSTR args, int nCmdShow)
{
    WNDCLASSW wc = {0};

    wc.hbrBackground = (HBRUSH)COLOR_WINDOW;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hInstance = hInst;
    wc.lpszClassName = L"Calculator";
    wc.lpfnWndProc = WindowProcedure;

    RegisterClassW(&wc);

    CreateWindowW(L"Calculator", L"GUI Calculator",
                  WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                  100, 100, 350, 500,
                  NULL, NULL, NULL, NULL);

    MSG msg = {0};

    while(GetMessage(&msg, NULL, NULL, NULL))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}

LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg,
                                 WPARAM wp, LPARAM lp)
{
    switch(msg)
    {

    // ================= WM_CREATE =================
   case WM_CREATE:
{
    // Create colors
    hRedBrush = CreateSolidBrush(RGB(255, 0, 0));
    hBlackBrush = CreateSolidBrush(RGB(0, 0, 0));

    // Display
    hDisplay = CreateWindowW(L"STATIC", L"0",
                             WS_VISIBLE | WS_CHILD | WS_BORDER,
                             50, 30, 220, 40,
                             hwnd, NULL, NULL, NULL);

    // Number buttons
    int x = 50;
    int y = 100;
    int num = 1;

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            wchar_t txt[2];

            wsprintfW(txt, L"%d", num);

            CreateWindowW(L"BUTTON", txt,
                          WS_VISIBLE | WS_CHILD,
                          x + j * 60,
                          y + i * 60,
                          50, 50,
                          hwnd,
                          (HMENU)num,
                          NULL,
                          NULL);

            num++;
        }
    }

    // Button 0
    CreateWindowW(L"BUTTON", L"0",
                  WS_VISIBLE | WS_CHILD,
                  110, 280, 50, 50,
                  hwnd, (HMENU)0, NULL, NULL);

    // + Button
    CreateWindowW(L"BUTTON", L"+",
                  WS_VISIBLE | WS_CHILD,
                  240, 100, 50, 50,
                  hwnd, (HMENU)100, NULL, NULL);

    // - Button
    CreateWindowW(L"BUTTON", L"-",
                  WS_VISIBLE | WS_CHILD,
                  240, 160, 50, 50,
                  hwnd, (HMENU)101, NULL, NULL);

    // * Button
    CreateWindowW(L"BUTTON", L"*",
                  WS_VISIBLE | WS_CHILD,
                  240, 220, 50, 50,
                  hwnd, (HMENU)102, NULL, NULL);

    // / Button
    CreateWindowW(L"BUTTON", L"/",
                  WS_VISIBLE | WS_CHILD,
                  240, 280, 50, 50,
                  hwnd, (HMENU)103, NULL, NULL);

    // = Button
    CreateWindowW(L"BUTTON", L"=",
                  WS_VISIBLE | WS_CHILD,
                  50, 350, 110, 50,
                  hwnd, (HMENU)200, NULL, NULL);

    // Clear button
    CreateWindowW(L"BUTTON", L"C",
                  WS_VISIBLE | WS_CHILD,
                  180, 350, 110, 50,
                  hwnd, (HMENU)201, NULL, NULL);

    break;
}

    // ================= WM_COMMAND =================
    case WM_COMMAND:
    {
        // Number buttons
        if(LOWORD(wp) >= 0 && LOWORD(wp) <= 9)
        {
            char digit = LOWORD(wp) + '0';

            if(!secondInput)
                firstNum += digit;
            else
                secondNum += digit;

            UpdateDisplay();
        }

        // Operation buttons
        else if(LOWORD(wp) >= 100 && LOWORD(wp) <= 103)
        {
            secondInput = true;

            switch(LOWORD(wp))
            {
            case 100:
                operation = '+';
                break;

            case 101:
                operation = '-';
                break;

            case 102:
                operation = '*';
                break;

            case 103:
                operation = '/';
                break;
            }

            UpdateDisplay();
        }

        // Equal button
        else if(LOWORD(wp) == 200)
        {
            int n1 = atoi(firstNum.c_str());
            int n2 = atoi(secondNum.c_str());

            int result = 0;

            switch(operation)
            {
            case '+':
                result = n1 + n2;
                break;

            case '-':
                result = n1 - n2;
                break;

            case '*':
                result = n1 * n2;
                break;

            case '/':
                if(n2 != 0)
                    result = n1 / n2;
                else
                    MessageBoxW(hwnd,
                                L"Cannot divide by zero",
                                L"Error",
                                MB_OK);
                break;
            }

            firstNum = to_string(result);
            secondNum = "";
            secondInput = false;

            UpdateDisplay();
        }

        // Clear button
        else if(LOWORD(wp) == 201)
        {
            firstNum = "";
            secondNum = "";
            operation = ' ';
            secondInput = false;

            UpdateDisplay();
        }

        break;
    }
    case WM_CTLCOLORSTATIC:
{
    HDC hdcStatic = (HDC)wp;

    SetBkColor(hdcStatic, RGB(255,255,255));
    SetTextColor(hdcStatic, RGB(0,0,0));

    return (INT_PTR)GetStockObject(WHITE_BRUSH);
}

case WM_CTLCOLORBTN:
{
    HDC hdcButton = (HDC)wp;

    SetBkColor(hdcButton, RGB(0,0,0));
    SetTextColor(hdcButton, RGB(255,255,255));

    return (INT_PTR)hBlackBrush;
}

case WM_ERASEBKGND:
{
    RECT rect;
    GetClientRect(hwnd, &rect);

    FillRect((HDC)wp, &rect, hRedBrush);

    return 1;
}

    // ================= CLOSE WINDOW =================
    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, msg, wp, lp);
    }

    return 0;
}
