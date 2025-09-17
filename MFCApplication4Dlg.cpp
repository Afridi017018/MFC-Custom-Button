// MFCApplication4Dlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "MFCApplication4.h"
#include "MFCApplication4Dlg.h"
#include "afxdialogex.h"

#include <gdiplus.h>
using namespace Gdiplus;
#pragma comment(lib, "gdiplus.lib")


#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About
class CAboutDlg : public CDialogEx
{
public:
    CAboutDlg();

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_ABOUTBOX };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

protected:
    DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CMFCApplication4Dlg dialog

CMFCApplication4Dlg::CMFCApplication4Dlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_MFCAPPLICATION4_DIALOG, pParent)
    , m_bButtonHover(FALSE)  // Initialize hover state
    , m_bTrackingMouse(FALSE)  // Initialize mouse tracking state
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMFCApplication4Dlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_BUTTON1, Button1);
}

BEGIN_MESSAGE_MAP(CMFCApplication4Dlg, CDialogEx)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_WM_DRAWITEM()   // Added for owner-draw button
    /*ON_WM_MOUSEMOVE() */ // Added for mouse hover tracking
   
    ON_WM_TIMER()        // Add this line
    ON_WM_DESTROY()

    //ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)  // Added for mouse leave tracking

END_MESSAGE_MAP()


// CMFCApplication4Dlg message handlers

BOOL CMFCApplication4Dlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // ... your existing code ...

    // Make button owner-draw
    Button1.ModifyStyle(0, BS_OWNERDRAW);

    // Start a timer for hover detection (100ms intervals)
    SetTimer(1, 100, NULL);

    return TRUE;
}

// Add timer handler to your message map:
// ON_WM_TIMER()

// Add this timer handler:
void CMFCApplication4Dlg::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == 1)
    {
        // Check if mouse is over button
        CPoint mousePos;
        GetCursorPos(&mousePos);
        CRect buttonRect;
        Button1.GetWindowRect(&buttonRect);
        BOOL bMouseOver = buttonRect.PtInRect(mousePos);

        // If hover state changed, redraw button
        static BOOL lastHoverState = FALSE;
        if (bMouseOver != lastHoverState)
        {
            lastHoverState = bMouseOver;
            Button1.Invalidate();
        }
    }

    CDialogEx::OnTimer(nIDEvent);
}


void CMFCApplication4Dlg::OnSysCommand(UINT nID, LPARAM lParam)
{
    if ((nID & 0xFFF0) == IDM_ABOUTBOX)
    {
        CAboutDlg dlgAbout;
        dlgAbout.DoModal();
    }
    else
    {
        CDialogEx::OnSysCommand(nID, lParam);
    }
}

void CMFCApplication4Dlg::OnPaint()
{
    if (IsIconic())
    {
        CPaintDC dc(this);
        SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;

        dc.DrawIcon(x, y, m_hIcon);
    }
    else
    {
        CDialogEx::OnPaint();
    }
}

HCURSOR CMFCApplication4Dlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}

//// Mouse move handler for hover detection
//void CMFCApplication4Dlg::OnMouseMove(UINT nFlags, CPoint point)
//{
//    // Check if mouse is over the button
//    CRect buttonRect;
//    Button1.GetWindowRect(&buttonRect);
//    ScreenToClient(&buttonRect);
//
//    BOOL bOverButton = buttonRect.PtInRect(point);
//
//    if (bOverButton && !m_bButtonHover)
//    {
//        // Mouse entered button area
//        m_bButtonHover = TRUE;
//        Button1.Invalidate(); // Redraw button
//
//        // Start tracking mouse leave events
//        if (!m_bTrackingMouse)
//        {
//            TRACKMOUSEEVENT tme;
//            tme.cbSize = sizeof(tme);
//            tme.dwFlags = TME_LEAVE;
//            tme.hwndTrack = m_hWnd;
//            tme.dwHoverTime = HOVER_DEFAULT;
//            TrackMouseEvent(&tme);
//            m_bTrackingMouse = TRUE;
//        }
//    }
//    else if (!bOverButton && m_bButtonHover)
//    {
//        // Mouse left button area
//        m_bButtonHover = FALSE;
//        Button1.Invalidate(); // Redraw button
//    }
//
//    CDialogEx::OnMouseMove(nFlags, point);
//}
//
//// Mouse leave handler
//LRESULT CMFCApplication4Dlg::OnMouseLeave(WPARAM wParam, LPARAM lParam)
//{
//    m_bTrackingMouse = FALSE;
//    if (m_bButtonHover)
//    {
//        m_bButtonHover = FALSE;
//        Button1.Invalidate(); // Redraw button to remove hover effect
//    }
//    return 0;
//}

// Owner-draw button
void CMFCApplication4Dlg::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
    if (nIDCtl == IDC_BUTTON1)
    {
        CDC dc;
        dc.Attach(lpDrawItemStruct->hDC);
        CRect rc = lpDrawItemStruct->rcItem;

        // Check if mouse is currently over the button
        CPoint mousePos;
        GetCursorPos(&mousePos);
        CRect buttonRect;
        Button1.GetWindowRect(&buttonRect);
        BOOL bMouseOver = buttonRect.PtInRect(mousePos);

        // Background (pressed/hover/normal)
        if (lpDrawItemStruct->itemState & ODS_SELECTED)
            dc.FillSolidRect(&rc, RGB(200, 200, 200));
        else if (bMouseOver)
            dc.FillSolidRect(&rc, RGB(210, 210, 210));   // Medium grey when hovered
        else
            dc.FillSolidRect(&rc, RGB(240, 240, 240));

        // Load PNG resource
        HRSRC hRsrc = FindResource(AfxGetResourceHandle(), MAKEINTRESOURCE(IDB_PNG1), _T("PNG"));
        if (hRsrc)
        {
            DWORD len = SizeofResource(AfxGetResourceHandle(), hRsrc);
            HGLOBAL hMem = LoadResource(AfxGetResourceHandle(), hRsrc);
            LPVOID lpData = LockResource(hMem);

            HGLOBAL hBuffer = GlobalAlloc(GMEM_MOVEABLE, len);
            if (hBuffer)
            {
                void* pBuffer = GlobalLock(hBuffer);
                memcpy(pBuffer, lpData, len);
                GlobalUnlock(hBuffer);

                IStream* pStream = nullptr;
                if (CreateStreamOnHGlobal(hBuffer, TRUE, &pStream) == S_OK)
                {
                    Image image(pStream);
                    Graphics graphics(dc.GetSafeHdc());

                    // Draw PNG scaled to button size
                    graphics.DrawImage(&image, rc.left, rc.top, rc.Width(), rc.Height());

                    // Add blue overlay if hovering
                    if (bMouseOver && !(lpDrawItemStruct->itemState & ODS_SELECTED))
                    {
                        // Create semi-transparent blue overlay using GDI+
                        Color blueOverlay(80, 100, 150, 255); // ARGB: 80 = ~31% opacity
                        SolidBrush brush(blueOverlay);

                        // Draw the overlay rectangle
                        graphics.FillRectangle(&brush, rc.left, rc.top, rc.Width(), rc.Height());
                    }

                    pStream->Release();
                }
            }
        }

        // Button border
        if (lpDrawItemStruct->itemState & ODS_SELECTED)
            dc.DrawEdge(&rc, EDGE_SUNKEN, BF_RECT);
        else
            dc.DrawEdge(&rc, EDGE_RAISED, BF_RECT);

        dc.Detach();
    }
    else
    {
        CDialogEx::OnDrawItem(nIDCtl, lpDrawItemStruct);
    }
}


void CMFCApplication4Dlg::OnDestroy()
{
    KillTimer(1);
    CDialogEx::OnDestroy();
}