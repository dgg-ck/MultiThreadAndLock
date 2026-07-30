#include<afxwin.h>
#include<iostream>
#include"resource.h"

//AfxBeginThread函数原型
/*
CWinThread* AFXAPI AfxBeginThread(
	AFX_THREADPROC pfnThreadProc,              // 线程入口函数
	LPVOID pParam,                            // 传递给线程函数的参数
	int nPriority = THREAD_PRIORITY_NORMAL,   // 线程优先级（默认普通）
	UINT nStackSize = 0,                      // 线程栈大小，0表示默认
	DWORD dwCreateFlags = 0,                  // 创建标志，0立即运行，CREATE_SUSPENDED先挂起
	LPSECURITY_ATTRIBUTES lpSecurityAttrs = NULL // 安全属性，一般传NULL
);
*/

class CMyDlg : public CDialog
{
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void DggOnOk();
	afx_msg void DggOnCancel();
	afx_msg void DggOnStart();
	afx_msg void DggOnSuspend();
	afx_msg void DggOnReStart();
	afx_msg void DggOnEnd();
	virtual void PostNcDestroy()  override;
	virtual void DoDataExchange(CDataExchange* pDX) override;
private:
	CWinThread* m_pThread = nullptr;
public:
	CStatic m_staticText;

};
BEGIN_MESSAGE_MAP(CMyDlg, CDialog)
	ON_COMMAND(IDOK, DggOnOk)
	ON_COMMAND(IDCANCEL, DggOnCancel)
	ON_COMMAND(IDC_START, DggOnStart)
	ON_COMMAND(IDC_SUSPEND, DggOnSuspend)
	ON_COMMAND(IDC_RESTART, DggOnReStart)
	ON_COMMAND(IDC_END, DggOnEnd)
END_MESSAGE_MAP()


bool g_bExit = false;
int g_iNum = 0;

//线程回调函数
UINT ThreadProc(LPVOID pParam)
{
	CMyDlg* TempDlg = (CMyDlg*)pParam;
	CString str;

	while (!g_bExit)
	{
		if (g_iNum >= 999999999)
		{
			g_iNum = 0;
		}

		g_iNum++;
		str.Format("%d",g_iNum);
		TempDlg->m_staticText.SetWindowText(str);
		Sleep(1000);
	}

	return 0;
}






class CMyApp : public CWinApp
{

public:
	virtual BOOL InitInstance() override;
};

BOOL CMyApp::InitInstance()
{
	//五模式对话框
	CMyDlg* pMyDlg = new CMyDlg;
	pMyDlg->Create(IDD_DIALOG1);
	m_pMainWnd = pMyDlg;
	pMyDlg->ShowWindow(SW_SHOW);
	pMyDlg->UpdateWindow();
	

	return TRUE;
}

CMyApp theApp;

//自定义的回调函数
void CMyDlg::DggOnOk()
{
	::DestroyWindow(this->m_hWnd);
	//调用父类
	//CDialog::OnOK();//将无模式对话框隐藏了，并没有销毁 里面调用了 ::EndDialog()
}

void CMyDlg::DggOnCancel()
{
	::DestroyWindow(this->m_hWnd);
	//CDialog::OnCancel();
}

void CMyDlg::PostNcDestroy()
{
	delete this;
	CDialog::PostNcDestroy();
}

void CMyDlg::DggOnStart()
{
	//启动线程
	if (m_pThread == nullptr)
	{
		m_pThread = AfxBeginThread(ThreadProc, (LPVOID)this);
		AfxMessageBox("线程启动成功");
	}
	else
	{
		AfxMessageBox("启动失败，线程已被启动");
		m_staticText.SetWindowText("0");
	}

}

void CMyDlg::DggOnSuspend()
{
	if (m_pThread == nullptr)
	{
		AfxMessageBox("挂起失败，线程还未启动");
	}
	else
	{
		CString str;
		int count = 0;
	
		count = SuspendThread(this->m_pThread->m_hThread);
		if (count == 0xFFFFFFFF)
		{
			count = GetLastError();
			str.Format("挂起失败，错误码为%d", count);
			AfxMessageBox(str);
		}
		str.Format("挂起成功，次数为%d", count);
		AfxMessageBox(str);
	}
	
}

void CMyDlg::DggOnReStart()
{
	if (m_pThread == nullptr)
	{
		AfxMessageBox("恢复线程失败，线程还未启动");
	}
	else
	{
		CString str;
		int count = 0;

		count = ResumeThread(this->m_pThread->m_hThread);
		if (count == 0xFFFFFFFF)
		{
			count = GetLastError();
			str.Format("恢复失败，错误码为%d", count);
			AfxMessageBox(str);
		}

		str.Format("恢复成功，剩余次数为%d", count);
		AfxMessageBox(str);
	}
}

void CMyDlg::DggOnEnd()
{
	if (m_pThread == nullptr)
	{
		AfxMessageBox("线程未启动");
		return;
	}

	g_bExit = true;

	WaitForSingleObject(m_pThread->m_hThread, INFINITE);

	m_pThread = nullptr;
	g_bExit = false;

	m_staticText.SetWindowText("0");
	AfxMessageBox("线程已结束");
}

void CMyDlg::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, IDC_STATIC1, m_staticText);
}