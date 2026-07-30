#include<stdio.h>
#include<afxwin.h>


//事件CreateEvent的简单使用，感受用处 
//有点类似像二元信号量，但是CreateEvent给了更多控制选项

int g_iCount = 0;
HANDLE hEvent = nullptr;


DWORD WINAPI ThreadProc1(LPVOID lpParam)
{
	while (g_iCount < 15)
	{
		WaitForSingleObject(hEvent, INFINITE);
		g_iCount++;
		printf("这是线程%d, g_iCount = %d\n", GetCurrentThreadId(), g_iCount);
		Sleep(1000);
		SetEvent(hEvent);
	}
	return 0;
}

DWORD WINAPI ThreadProc2(LPVOID lpParam)
{
	while (g_iCount < 15)
	{
		WaitForSingleObject(hEvent, INFINITE);
		g_iCount++;
		printf("这是线程%d, g_iCount = %d\n", GetCurrentThreadId(), g_iCount);
		Sleep(1000);
		SetEvent(hEvent);
	}
	return 0;
}

int main()
{
	HANDLE hThread1 = nullptr;
	HANDLE hThread2 = nullptr;

	//事件创建
	hEvent = CreateEvent(NULL, FALSE, FALSE, "calculate");

	//线程创建
	hThread1 = CreateThread(NULL, 0, ThreadProc1, NULL, 0, NULL);
	hThread2 = CreateThread(NULL, 0, ThreadProc2, NULL, 0, NULL);

	
	if (hEvent == nullptr || hThread1 == nullptr || hThread2 == nullptr)
	{
		printf("事件创建失败\n");
		return -1;
	}
	//发送信号
	SetEvent(hEvent);

	//Sleep(5000);
	//等待线程结束
	WaitForSingleObject(hThread1, INFINITE);
	WaitForSingleObject(hThread2, INFINITE);
	//关闭事件句柄
	CloseHandle(hEvent);
	printf("主线程结束\n");

	return 0;
}