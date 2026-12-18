
// ListControlDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "ListControl.h"
#include "ListControlDlg.h"
#include "afxdialogex.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation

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



// CListControlDlg dialog

CListControlDlg::CListControlDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_LISTCONTROL_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

// DoDataExchange: 화면에 있는 저 컨트롤(ID)를 코드 상의 이 변수(m_listCtrl)로 제어하겠다는 대상 지정
void CListControlDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_listCtrl);
	DDX_Control(pDX, IDC_EDIT_VALUE, m_editValue);
}

// MESSAGE_MAP: 사용자가 화면의 저 버튼을 눌렀을 때 이 함수(OnBnClickedBtnOpen)를 실행해라는 동작 지정
BEGIN_MESSAGE_MAP(CListControlDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_DRAWITEM()
	ON_BN_CLICKED(IDC_BTN_OPEN, &CListControlDlg::OnBnClickedBtnOpen)
	ON_BN_CLICKED(IDC_BTN_CLOSE, &CListControlDlg::OnBnClickedBtnClose)
	ON_BN_CLICKED(IDC_BTN_SAVE, &CListControlDlg::OnBnClickedBtnSave)
	ON_BN_CLICKED(IDC_BTN_EDIT, &CListControlDlg::OnBnClickedBtnEdit)
	ON_NOTIFY(NM_CLICK, IDC_LIST1, &CListControlDlg::OnNMClickList1)
	ON_NOTIFY(LVN_GETDISPINFO, IDC_LIST1, &CListControlDlg::OnLvnGetdispinfoList1)
	ON_BN_CLICKED(IDC_BTN_FONT, &CListControlDlg::OnBnClickedBtnFont)
END_MESSAGE_MAP()


// CListControlDlg message handlers

BOOL CListControlDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here
	m_listCtrl.ModifyStyle(LVS_TYPEMASK, LVS_REPORT);						// 리스트 컨트롤의 보기 모드를 report로 설정 (없어도 되지만 확실하게 하기 위해)
	m_listCtrl.SetExtendedStyle(LVS_EX_FULLROWSELECT);	// 셀 사이 격자선 표시, 특정 셀 클릭 시 해당 행 전체 하이라이트됨

	return TRUE;  // return TRUE  unless you set the focus to a control
}


void CListControlDlg::OnSysCommand(UINT nID, LPARAM lParam)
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


// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CListControlDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}


// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CListControlDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


// array는 Btnopen 함수 내 arr의 참조, text는 자를 글자
bool mRowString(std::vector<CString>& array, const CString& text)
{
	array.clear();

	CString strTemp{};
	bool bQuote = false;

	for (int i{}; i < text.GetLength(); i++)
	{
		TCHAR ch = text[i];

		if (ch == _T('"'))
		{
			if (bQuote && i + 1 < text.GetLength() && text[i + 1] == _T('"'))
			{
				strTemp += _T('"');
				i++;
			}
			else
			{
				bQuote = !bQuote;
			}
		}
		else if(ch == _T(',') && !bQuote)
		{
			array.push_back(strTemp);
			strTemp.Empty();
		}
		else
		{
			strTemp += ch;
		}
	}

	array.push_back(strTemp);
	
	return !bQuote;
}


void CListControlDlg::OnBnClickedBtnOpen()
{
	CFileDialog dlg(TRUE, _T("csv"), NULL, OFN_FILEMUSTEXIST, _T("CSV Files (*.csv)|*.csv|All Files (*.*)|*.*||"));

	if (dlg.DoModal() != IDOK)
	{
		return;
	}

	CString strFilePath = dlg.GetPathName();

	setlocale(LC_ALL, "korean");

	CStdioFile file;

	if (!file.Open(strFilePath, CFile::modeRead | CFile::typeText))
	{
		AfxMessageBox(_T("파일을 찾을 수 없습니다."));
		return;
	}

	OnBnClickedBtnClose();

	CString strLine{};
	CString strRecord{};

	bool bTopicLine = true;
	bool bRecordStarted = false;

	while (file.ReadString(strLine))
	{
		if (bRecordStarted)
		{
			strRecord += _T("\r\n");
		}

		strRecord += strLine;
		bRecordStarted = true;

		std::vector<CString> arr;

		if (!mRowString(arr, strRecord))
		{
			continue;
		}

		if (!strRecord.IsEmpty())
		{
			if (bTopicLine)
			{
				m_vecHeader = arr;

				for (int i{}; i < (int)m_vecHeader.size(); i++)
				{
					m_listCtrl.InsertColumn(i, m_vecHeader[i], LVCFMT_LEFT, 120);
				}

				bTopicLine = false;
			}
			else
			{
				if (arr.size() != m_vecHeader.size())
				{
					CString strError;

					strError.Format(
						_T("CSV 열 개수가 일치하지 않습니다.\n\n")
						_T("헤더 열 개수: %u\n")
						_T("데이터 열 개수: %u\n\n")
						_T("데이터 내용:\n%s"),
						(unsigned)m_vecHeader.size(),
						(unsigned)arr.size(),
						(LPCTSTR)strRecord.Left(300)
					);

					AfxMessageBox(strError);
					file.Close();
					OnBnClickedBtnClose();

					return; 
				}

				m_vecData.push_back(arr);
			}
		}

		strRecord.Empty();
		bRecordStarted = false;
	}

	file.Close();

	if (bRecordStarted)
	{
		AfxMessageBox(_T("CSV 파일의 큰따옴표가 닫히지 않았습니다."));
	}

	m_listCtrl.SetItemCount((int)m_vecData.size());
	m_listCtrl.Invalidate();
}



void CListControlDlg::OnBnClickedBtnClose()
{
	// TODO: Add your control notification handler code here
	m_vecHeader.clear();
	m_vecData.clear();

	// OwnerData 리스트의 행 개수 초기화
	m_listCtrl.SetItemCount(0);

	CHeaderCtrl* pHeader = m_listCtrl.GetHeaderCtrl();

	if (pHeader != nullptr)
	{
		int nColCount = pHeader->GetItemCount();

		for (int i = nColCount - 1; i >= 0; i--)
		{
			m_listCtrl.DeleteColumn(i);
		}
	}

	// 선택 상태 초기화
	m_nSelRow = -1;
	m_nSelCol = -1;

	m_editValue.SetWindowText(_T(""));
}



void CListControlDlg::OnBnClickedBtnSave()
{
	CFileDialog dlg(FALSE, _T("csv"), _T("MemberList.CSV"),
		OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST,
		_T("CSV Files (*.csv)|*.csv|All Files (*.*)|*.*||"));

	if (dlg.DoModal() == IDOK)
	{
		CString strFilePath = dlg.GetPathName();

		setlocale(LC_ALL, "korean");

		CStdioFile file;

		if (file.Open(strFilePath,
			CFile::modeCreate | CFile::modeWrite | CFile::typeText))
		{
			// CSV 저장 시 쉼표 및 큰따옴표 처리
			auto EscapeCsvField = [](const CString& text) -> CString
				{
					CString strTemp = text;

					bool bQuote = strTemp.FindOneOf(_T(",\"\r\n")) >= 0;

					strTemp.Replace(_T("\""), _T("\"\""));

					if (bQuote)
					{
						strTemp = _T("\"") + strTemp + _T("\"");
					}

					return strTemp;
				};

			CString strLine{};

			// 1. 헤더 저장
			for (size_t c{}; c < m_vecHeader.size(); c++)
			{
				if (c > 0)
					strLine += _T(",");

				strLine += EscapeCsvField(m_vecHeader[c]);
			}

			file.WriteString(strLine + _T("\n"));

			// 2. 전체 데이터 저장
			for (size_t r{}; r < m_vecData.size(); r++)
			{
				strLine.Empty();

				for (size_t c{}; c < m_vecHeader.size(); c++)
				{
					if (c > 0)
						strLine += _T(",");

					if (c < m_vecData[r].size())
						strLine += EscapeCsvField(m_vecData[r][c]);
				}

				file.WriteString(strLine + _T("\n"));
			}

			file.Close();

			AfxMessageBox(_T("저장이 완료되었습니다."));
		}
		else
		{
			AfxMessageBox(_T("파일을 저장할 수 없습니다."));
		}
	}
}



void CListControlDlg::OnBnClickedBtnEdit()
{
	if (m_nSelRow < 0 || m_nSelRow >= (int)m_vecData.size() || m_nSelCol < 0 || m_nSelCol >= (int)m_vecData[m_nSelRow].size())
	{
		AfxMessageBox(_T("수정할 칸을 선택해주세요"));
		return;
	}

	CString strNew;

	m_editValue.GetWindowText(strNew);

	m_vecData[m_nSelRow][m_nSelCol] = strNew;

	m_listCtrl.Invalidate();
}



void CListControlDlg::OnBnClickedBtnFont()
{
	// TODO: Add your control notification handler code here
	CFontDialog dlg;

	if (dlg.DoModal() == IDOK)
	{
		int nSize = dlg.GetSize();
		if (nSize < 60)
		{
			nSize = 90;
		}

		m_font.DeleteObject();
		
		CString strFontName = dlg.GetFaceName();

		if (!strFontName.IsEmpty() && strFontName[0] == _T('@'))
		{
			strFontName = strFontName.Mid(1);
		}

		m_font.CreatePointFont(nSize, strFontName);

		m_listCtrl.SetFont(&m_font);
		m_editValue.SetFont(&m_font);
	}
}



void CListControlDlg::OnNMClickList1(NMHDR* pMNHDR, LRESULT* pResult)		// 특정 셀 마우스로 클릭 시 실행되는 함수
{
	LPNMITEMACTIVATE pNM = reinterpret_cast<LPNMITEMACTIVATE>(pMNHDR);

	LVHITTESTINFO hit = { 0 };

	hit.pt = pNM->ptAction;

	m_listCtrl.SubItemHitTest(&hit);

	if (hit.iItem >= 0 && hit.iItem < (int)m_vecData.size() && hit.iSubItem >= 0 && hit.iSubItem < (int)m_vecData[hit.iItem].size())
	{
		m_nSelRow = hit.iItem;
		m_nSelCol = hit.iSubItem;

		CString strTemp = m_vecData[m_nSelRow][m_nSelCol];

		m_editValue.SetWindowText(strTemp);
	}
	else
	{
		m_nSelRow = -1;
		m_nSelCol = -1;

		m_editValue.SetWindowText(_T(""));
	}
	
	*pResult = 0;
}



void CListControlDlg::OnLvnGetdispinfoList1(NMHDR* pNMHDR, LRESULT* pResult)	// 리스트 컨트롤이 화면에 표시할 문자열을 요청할 때 실행되는 함수
{
	NMLVDISPINFO* pDisp = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);	// 포인터 형변환

	if ((pDisp->item.mask & LVIF_TEXT) && pDisp->item.pszText != nullptr && pDisp->item.cchTextMax > 0)
	{
		int x = pDisp->item.iItem;
		int y = pDisp->item.iSubItem;

		if (x >= 0 && x < (int)m_vecData.size() && y >= 0 && y < (int)m_vecData[x].size())
		{
			// item.pszText == 문자열을 복사할 목적지
			// item.cchTextMax == 목적지 버퍼의 문자 수
			// (LPCTSTR)m_vecData[x].GetString(y) == 복사할 원본 문자열
			// _TRUNCATE == 버퍼가 부족하면 잘라서 복사
			// _tcsncpy_s == Person에서 가져온 문자열을 리스트 컨트롤이 제공한 문자 버퍼에 복사하는 역할
			_tcsncpy_s(pDisp->item.pszText, pDisp->item.cchTextMax, (LPCTSTR)m_vecData[x][y], _TRUNCATE);
		}
		else
		{
			pDisp->item.pszText[0] = _T('\0');
		}
	}

	*pResult = 0;
}


void CListControlDlg::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	// TODO: Add your message handler code here and/or call default
	if (nIDCtl == IDC_LIST1)
	{
		CDC* pDC;
		CRect rect;
		int nRow = lpDrawItemStruct->itemID;
		int nCol;

		pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
		rect = lpDrawItemStruct->rcItem;

		if (nRow >= 0 && nRow < (int)m_vecData.size())
		{
			CString str;
			CBrush brush(RGB(183, 110, 121));
			CPen pen(PS_SOLID, 1, RGB(0, 0, 0));

			CBrush* pOldBrush = pDC->SelectObject(&brush);
			CPen* pOldPen = pDC->SelectObject(&pen);


			for (nCol = 0; nCol < m_vecHeader.size(); nCol++)
			{
				CRect callRect; 
				m_listCtrl.GetSubItemRect(nRow, nCol, LVIR_BOUNDS, callRect);

				pDC->Rectangle(&callRect);
				pDC->SetTextColor(RGB(255, 255, 255));

				str = m_vecData[nRow][nCol];
				pDC->TextOut(callRect.left + 6, callRect.top, str);
			}

			pDC->SelectObject(pOldBrush);
			pDC->SelectObject(pOldPen);

			return;
		}
	}

	CDialogEx::OnDrawItem(nIDCtl, lpDrawItemStruct);
}