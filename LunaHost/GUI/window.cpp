#include "window.h"
#include "controls.h"
#include "Lang/Lang.h"
#include <shellapi.h>

#include <windows.h>
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")

void EnableDarkTitleBar(HWND hwnd)
{
    BOOL dark = TRUE;

    // DWMWA_USE_IMMERSIVE_DARK_MODE = 20 on Windows 10 1903+
    const DWORD DWMWA_USE_IMMERSIVE_DARK_MODE = 20;
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
}

HICON GetExeIcon(const std::wstring &filePath)
{
    SHFILEINFO fileInfo;
    HICON hIcon = NULL;
    if (SHGetFileInfo(filePath.c_str(), 0, &fileInfo, sizeof(fileInfo), SHGFI_ICON | SHGFI_LARGEICON))
    {
        hIcon = fileInfo.hIcon;
    }
    return hIcon;
}
void mainwindow::visfont()
{
    if (hfont == 0)
        hfont = parent->hfont;
    if (hfont)
    {
        for (auto ctr : controls)
        {
            SendMessage(ctr->winId, WM_SETFONT, (LPARAM)hfont, TRUE);
        }
    }
}
void mainwindow::viscolor()
{
    for (auto ctr : controls)
    {
        /*ctr->bgColor = this->bgColor;
        ctr->fgColor = this->fgColor;*/

        // trigger repaint
        InvalidateRect(ctr->winId, nullptr, TRUE);
    }
}
void mainwindow::setfont(const Font &font)
{
    hfont = font.hfont();
    SendMessage(winId, WM_SETFONT, (WPARAM)hfont, TRUE);
    visfont();
    for (auto child : childrens)
    {
        child->setfont(font);
    }
}
std::wstring basewindow::text()
{
    int textLength = GetWindowTextLength(winId);
    std::vector<wchar_t> buffer(textLength + 1);
    GetWindowText(winId, buffer.data(), buffer.size());
    return buffer.data();
}
void basewindow::settext(const std::wstring &text)
{
    SetWindowText(winId, text.c_str());
}

void basewindow::setgeo(int x, int y, int w, int h)
{
    MoveWindow(winId, x, y, w, h, TRUE);
    on_size(w, h);
}
RECT basewindow::getgeo()
{
    RECT rect;
    GetWindowRect(winId, &rect);
    return rect;
}

// Custom draw handler for ListView
LRESULT HandleListViewCustomDraw(LPNMLVCUSTOMDRAW lvcd)
{
    switch (lvcd->nmcd.dwDrawStage)
    {
    case CDDS_PREPAINT:
        return CDRF_NOTIFYITEMDRAW; // notify for each item

    case CDDS_ITEMPREPAINT:
        return CDRF_NOTIFYSUBITEMDRAW;

    case CDDS_SUBITEM | CDDS_ITEMPREPAINT:
    {
        // Determine selection
        bool selected = (ListView_GetItemState(lvcd->nmcd.hdr.hwndFrom,
            lvcd->nmcd.dwItemSpec,
            LVIS_SELECTED) & LVIS_SELECTED);
        lvcd->clrText = RGB(230, 230, 230);
        lvcd->clrTextBk = selected ? RGB(40, 40, 80) : RGB(30, 30, 30);
        return CDRF_DODEFAULT;
    }
    }
    return CDRF_DODEFAULT;
}

static BOOL IsCheckbox(LPARAM lParam)
{
    //wchar_t className[256] = {};
    //if (GetClassName(hwnd, className, _countof(className)))
    //{
    //    // Standard Windows checkbox uses BUTTON class with BS_AUTOCHECKBOX style
    //    if (wcscmp(className, L"Button") == 0)
    //    {
    //        LONG_PTR style = GetWindowLongPtr(hwnd, GWL_STYLE);
    //        if (style & BS_AUTOCHECKBOX)
    //            return TRUE;
    //    }
    //}

    LPDRAWITEMSTRUCT p = (LPDRAWITEMSTRUCT)lParam;
    //if (p->CtlType == ODT_BUTTON)
    //{
    //    LONG_PTR style = GetWindowLongPtr(p->hwndItem, GWL_STYLE);
    //    if (style & BS_AUTOCHECKBOX)
    //    {
    //        // draw the checkbox
    //        return true;
    //    }
    //}

    return p->CtlType == ODT_BUTTON && GetWindowLongPtr(p->hwndItem, GWLP_USERDATA) == CHECKBOX_MARKER;

    return FALSE;
}

LRESULT mainwindow::wndproc(UINT message, WPARAM wParam, LPARAM lParam)
{
    // in your custom window class
    COLORREF bgColor = RGB(30, 30, 30);
    COLORREF fgColor = RGB(220, 220, 220);

    switch (message)
    {
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORBTN:
    {
       /* HWND hBtn = (HWND)wParam;

        if (IsCheckbox(hBtn))
        {
            HDC hdc = (HDC)wParam;
            SetTextColor(hdc, RGB(230, 230, 230));
            SetBkMode(hdc, TRANSPARENT);

            static HBRUSH hBrush = CreateSolidBrush(RGB(50, 50, 50));
            return (INT_PTR)hBrush;
        }*/

        HDC hdc = (HDC)wParam;
        SetTextColor(hdc, fgColor);
        SetBkColor(hdc, bgColor);
        static HBRUSH hBrush = CreateSolidBrush(bgColor);

        return (INT_PTR)hBrush;
    }
    //case WM_LBUTTONDOWN:
    //{
    //    // Check if this HWND corresponds to a checkbox
    //    control* controlObj = reinterpret_cast<control*>(GetWindowLongPtr((HWND)wParam, GWLP_USERDATA));
    //    checkbox* cb = dynamic_cast<checkbox*>(controlObj);

    //    if (cb)
    //    {
    //        cb->setcheck(!cb->ischecked());
    //        InvalidateRect(cb->winId, NULL, TRUE); // redraw
    //    }

    //    break;
    //}
    // Then handle WM_DRAWITEM in parent:
    case WM_DRAWITEM:
    {
        LPDRAWITEMSTRUCT p = (LPDRAWITEMSTRUCT)lParam;

        HWND hBtn = (HWND)wParam;

        wchar_t buf[256] = {};
        GetWindowText(p->hwndItem, buf, _countof(buf)); // get actual text of this checkbox

        // Handle checkbox BEFORE general button below
        /*if (p->CtlType == ODT_BUTTON)*/
        // Check if this HWND corresponds to a checkbox
        control* controlObj = reinterpret_cast<control*>(GetWindowLongPtr(p->hwndItem, GWLP_USERDATA));
        checkbox* cb = dynamic_cast<checkbox*>(controlObj);

        if (cb)
        {
            // Fill background
            HBRUSH bg = CreateSolidBrush(RGB(50, 50, 50));
            FillRect(p->hDC, &p->rcItem, bg);
            DeleteObject(bg);

            // Draw checkbox box
            RECT box = p->rcItem;
            box.right = box.left + 16; // size of checkbox

            HBRUSH hbg = CreateSolidBrush(RGB(30, 30, 30)); // darker gray / near black
            FillRect(p->hDC, &box, hbg);
            DeleteObject(hbg);

            //UINT state = DFCS_BUTTONCHECK;

            //if (p->itemState & ODS_SELECTED) {
            //    state |= DFCS_CHECKED;
            //} else if (p->itemState & ODS_DISABLED) {
            //    state |= DFCS_INACTIVE; 
            //} else {
            //    // help
            //}

            bool isChecked = cb->ischecked();
            UINT state = DFCS_BUTTONCHECK | (isChecked ? DFCS_CHECKED : 0);

            // FIXME
            // Retrieve the object pointer
            // checkbox* pThis = reinterpret_cast<checkbox*>(GetWindowLongPtr(hBtn, GWLP_USERDATA));

            DrawFrameControl(p->hDC, &box, DFC_BUTTON, state);

            // Draw text
            RECT rcText = p->rcItem;
            rcText.left += 20; // offset for checkbox
            SetTextColor(p->hDC, RGB(230, 230, 230));
            //SetBkMode(p->hDC, TRANSPARENT);
            DrawText(p->hDC, buf, -1, &rcText, DT_SINGLELINE | DT_VCENTER | DT_LEFT);

            return TRUE;
        }
        // Only handle your button ID
        else if (HIWORD(wParam) == BN_CLICKED)
        {
            HDC dc = p->hDC;
            RECT& r = p->rcItem;

            // Determine state
            bool isPressed = (p->itemState & ODS_SELECTED) != 0;
            bool hasFocus = (p->itemState & ODS_FOCUS) != 0;
            bool isDisabled = (p->itemState & ODS_DISABLED) != 0;

            // Background
            COLORREF bg = isPressed ? RGB(80, 80, 80) : RGB(50, 50, 50);
            HBRUSH hBrush = CreateSolidBrush(bg);
            FillRect(dc, &r, hBrush);
            DeleteObject(hBrush);

            // Border
            hBrush = (HBRUSH)GetStockObject(GRAY_BRUSH);
            FrameRect(dc, &r, hBrush); // do NOT DeleteObject(hBrush)

            // Text
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, isDisabled ? RGB(120, 120, 120) : RGB(220, 220, 220));

            // Use button font
            HFONT oldFont = (HFONT)SelectObject(dc, (HFONT)SendMessage(p->hwndItem, WM_GETFONT, 0, 0));

            wchar_t text[256];
            GetWindowText(p->hwndItem, text, 256);
            DrawText(dc, text, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

            SelectObject(dc, oldFont);

            // Focus rectangle
            if (hasFocus)
                DrawFocusRect(dc, &r);

            return TRUE;
        }

        break;
    }
    case WM_SHOWWINDOW:
    {
        on_show();
        visfont();
        viscolor();
        break;
    }
    case WM_SIZE:
    {
        int width = LOWORD(lParam);
        int height = HIWORD(lParam);
        on_size(width, height);
        break;
    }
    case WM_NOTIFY:
    {
        NMHDR *pnmhdr = (NMHDR *)lParam;
        for (auto ctl : controls)
        {
            if (pnmhdr->hwndFrom == ctl->winId)
            {
                ctl->dispatch_2(wParam, lParam);
                break;
            }
        }

        LPNMHDR hdr = (LPNMHDR)lParam;

        if (hdr->idFrom == ID_LISTVIEW && hdr->code == NM_CUSTOMDRAW)
        {
            //LPNMLVCUSTOMDRAW lvcd = (LPNMLVCUSTOMDRAW)lParam;

            /*switch (lvcd->nmcd.dwDrawStage)
            {
            case CDDS_PREPAINT:
                return CDRF_NOTIFYITEMDRAW;

            case CDDS_ITEMPREPAINT:
                return CDRF_NOTIFYSUBITEMDRAW;

            case CDDS_SUBITEM | CDDS_ITEMPREPAINT:
            {
                bool selected =
                    (ListView_GetItemState(hListView, lvcd->nmcd.dwItemSpec, LVIS_SELECTED) & LVIS_SELECTED);

                lvcd->clrText = RGB(230, 230, 230);
                lvcd->clrTextBk = selected ? RGB(40, 40, 80) : RGB(30, 30, 30);

                return CDRF_DODEFAULT;
            }
            }*/

            LPNMLVCUSTOMDRAW lvcd = (LPNMLVCUSTOMDRAW)lParam;
            return HandleListViewCustomDraw(lvcd);
        }
    }
    case WM_COMMAND:
    {
        if (lParam == 0)
        {
            for (auto ctl : controls)
            {
                if (lastcontexthwnd == ctl->winId)
                {
                    if (ctl->menu)
                        ctl->menu.value().dispatch(wParam);
                    break;
                }
            }
        }
        else
            for (auto ctl : controls)
            {
                if ((HWND)lParam == ctl->winId)
                {
                    ctl->dispatch(wParam);
                    break;
                }
            }
        break;
    }
    case WM_CONTEXTMENU:
    {
        bool succ = false;
        lastcontexthwnd = 0;
        for (auto ctl : controls)
        {
            if ((HWND)wParam == ctl->winId)
            {
                auto hm = ctl->on_menu();
                ctl->menu = hm;
                if (hm)
                {
                    int xPos = LOWORD(lParam);
                    int yPos = HIWORD(lParam);
                    TrackPopupMenu(hm.value().load(), TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RIGHTBUTTON,
                                   xPos, yPos, 0, winId, NULL);
                    lastcontexthwnd = ctl->winId;
                    succ = true;
                }
                break;
            }
        }
        if (succ == false)
            return DefWindowProc(winId, message, wParam, lParam);
        break;
    }
    case WM_CLOSE:
    {
        on_close();
        if (parent == 0)
            PostQuitMessage(0);
        else
            ShowWindow(winId, SW_HIDE);
        break;
    }
    default:
        return DefWindowProc(winId, message, wParam, lParam);
    }

    return 0;
}
std::pair<int, int> mainwindow::calculateXY(int w, int h)
{
    int cx, cy;
    if (parent == 0)
    {
        int screenWidth = GetSystemMetrics(SM_CXSCREEN);
        int screenHeight = GetSystemMetrics(SM_CYSCREEN);
        cx = screenWidth / 2;
        cy = screenHeight / 2;
    }
    else
    {
        auto rect = parent->getgeo();
        cx = (rect.left + rect.right) / 2;
        cy = (rect.top + rect.bottom) / 2;
    }
    return {cx - w / 2, cy - h / 2};
}
void mainwindow::setcentral(int w, int h)
{
    auto [x, y] = calculateXY(w, h);
    setgeo(x, y, w, h);
}
void mainwindow::setlayout(control *_l)
{
    layout = _l;
}
mainwindow::mainwindow(mainwindow *_parent)
{
    layout = 0;
    const wchar_t CLASS_NAME[] = L"LunaHostWindow";

    WNDCLASS wc = {};
    wc.lpfnWndProc = [](HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
    {
        mainwindow *_window = reinterpret_cast<mainwindow *>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));

        control* controlObj = reinterpret_cast<control*>(GetWindowLongPtr((HWND)wParam, GWLP_USERDATA));
        checkbox* cb = dynamic_cast<checkbox*>(controlObj);

        if ((!_window) || (_window->winId != hWnd)) {
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
            
        return _window->wndproc(message, wParam, lParam);
    };
    wc.hInstance = GetModuleHandle(0);
    wc.lpszClassName = CLASS_NAME;
    /*wc.hbrBackground = (HBRUSH)(COLOR_WINDOW);*/
    wc.hbrBackground = CreateSolidBrush(RGB(30, 30, 30)); // Background color for the client area
    //wc.hbrBackground = (HBRUSH)(COLOR_GRAYTEXT + 1);
    wc.hIcon = GetExeIcon(getModuleFilename().value()); // LoadIconW(GetModuleHandle(0),L"IDI_ICON1");

    static auto _ = RegisterClass(&wc);
    HWND hWnd = CreateWindowEx(
        WS_EX_CLIENTEDGE, CLASS_NAME, CLASS_NAME, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        _parent ? _parent->winId : NULL, NULL, GetModuleHandle(0), this);
    winId = hWnd;
    parent = _parent;
    if (parent)
        parent->childrens.push_back(this);
    SetWindowLongPtrW(hWnd, GWLP_USERDATA, (LONG_PTR)this);
}
void mainwindow::show()
{
    EnableDarkTitleBar(winId);

    ShowWindow(winId, SW_SHOW);
    SetForegroundWindow(winId);

    // close();
}
void mainwindow::close()
{
    ShowWindow(winId, SW_HIDE);
}
void mainwindow::run()
{
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

void mainwindow::on_close() {}
void mainwindow::on_show() {}
void mainwindow::on_size(int w, int h)
{
    if (layout)
    {
        layout->setgeo(0, 0, w, h);
    }
}
void basewindow::on_size(int w, int h) {}
