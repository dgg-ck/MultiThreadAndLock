#include<stdio.h>
#include<afxwin.h>



int g_iCount = 0;
HANDLE hSemaphore = nullptr;


DWORD WINAPI ThreadProc1(LPVOID lpParam)
{
	while (g_iCount < 15)
	{
		WaitForSingleObject(hSemaphore, 0);
		g_iCount++;
		ReleaseSemaphore(hSemaphore, 1, nullptr);
		printf("这是线程%d, g_iCount = %d\n", GetCurrentThreadId(), g_iCount);
		Sleep(1000);

	}
	return 0;
}

DWORD WINAPI ThreadProc2(LPVOID lpParam)
{
	while (g_iCount < 15)
	{

		WaitForSingleObject(hSemaphore, 0);
		g_iCount++;
		ReleaseSemaphore(hSemaphore, 1, nullptr);
		printf("这是线程%d, g_iCount = %d\n", GetCurrentThreadId(), g_iCount);
		Sleep(1000);

	}
	return 0;
}

int main()
{
	
	HANDLE hThread1 = nullptr;
	HANDLE hThread2 = nullptr;

	//信号量初始化
	hSemaphore = CreateSemaphore(NULL, 0, 1, "Counter");
	


	//线程创建
	hThread1 = CreateThread(NULL, 0, ThreadProc1, NULL, 0, NULL);
	hThread2 = CreateThread(NULL, 0, ThreadProc2, NULL, 0, NULL);




	//Sleep(5000);
	//等待线程结束
	WaitForSingleObject(hThread1, INFINITE);
	WaitForSingleObject(hThread2, INFINITE);
	//删除锁
	CloseHandle(hSemaphore);
	CloseHandle(hThread1);
	CloseHandle(hThread2);

	printf("主线程结束\n");

	return 0;
}