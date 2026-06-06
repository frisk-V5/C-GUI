#include <windows.h>

// 各コントロール（部品）を識別するためのID
#define ID_MYBUTTON 101
#define ID_MYEDIT   102

// グローバル変数で入力欄のハンドルを保持
HWND hEdit;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE:
        // 1. ラベル（静的テキスト）の作成
        CreateWindowEx(0, "STATIC", "名前を入力してください:", 
            WS_CHILD | WS_VISIBLE, 
            20, 20, 200, 20, hwnd, NULL, NULL, NULL);

        // 2. テキスト入力欄（エディットボックス）の作成
        hEdit = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "", 
            WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 
            20, 50, 200, 25, hwnd, (HMENU)ID_MYEDIT, NULL, NULL);

        // 3. クリックできるボタンの作成
        CreateWindowEx(0, "BUTTON", "送信", 
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 
            20, 90, 80, 30, hwnd, (HMENU)ID_MYBUTTON, NULL, NULL);
        return 0;

    case WM_COMMAND:
        // ボタンが押された時の処理
        if (LOWORD(wParam) == ID_MYBUTTON) {
            char textBuffer[256];
            // 入力欄からテキストを取得
            GetWindowText(hEdit, textBuffer, sizeof(textBuffer));
            
            // 挨拶メッセージを表示
            char message[300];
            wsprintf(message, "こんにちは、%s さん！", textBuffer);
            MessageBox(hwnd, message, "GUIのアクション", MB_OK | MB_ICONINFORMATION);
        }
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char CLASS_NAME[] = "MyGuiWindowClass";
    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1); // 背景を白にする
    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, "Win32 GUIの実装サンプル", 
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX, // サイズ固定
        CW_USEDEFAULT, CW_USEDEFAULT, 300, 200, 
        NULL, NULL, hInstance, NULL
    );

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
