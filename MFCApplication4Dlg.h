
// MFCApplication4Dlg.h : header file
//

#pragma once


// CMFCApplication4Dlg dialog
class CMFCApplication4Dlg : public CDialogEx
{
// Construction
public:
	CMFCApplication4Dlg(CWnd* pParent = nullptr);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MFCAPPLICATION4_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	CButton Button1;
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);

private:
	BOOL m_bButtonHover;      // Tracks if mouse is hovering over button
	BOOL m_bTrackingMouse;    // Tracks if we're monitoring mouse leave events

	// Message handlers (add to protected section)
protected:
	afx_msg void OnTimer(UINT_PTR nIDEvent);    // Add this line
	afx_msg void OnDestroy();

protected:

	afx_msg void OnMouseMove(UINT nFlags, CPoint point); // Add this line
	afx_msg LRESULT OnMouseLeave(WPARAM wParam, LPARAM lParam); // Add this line


};
