#include<Windows.h>
#include<stdio.h>

/*
HANDLE WINAPI CreateThread(
    LPSECURITY_ATTRIBUTES lpThreadAttributes,   线程安全属性，一般传 NULL，表示默认安全属性。
    SIZE_T dwStackSize,                         线程栈大小（字节），一般传 0，表示使用默认栈大小（通常 1MB）。
    LPTHREAD_START_ROUTINE lpStartAddress,      线程函数入口地址，即线程从哪个函数开始执行
    LPVOID lpParameter,                         传递给线程函数的参数，一般传结构体指针或 this 指针。
    DWORD dwCreationFlags,                      线程创建方式，0 表示立即运行；CREATE_SUSPENDED 表示创建后先挂起。
    LPDWORD lpThreadId                          返回线程ID，可传变量地址；不需要可传 NULL。
);
*/

//线程入口函数
DWORD WINAPI ThreadProc(LPVOID lpThreadParameter)
{
    printf("线程启动了，我收到了你传的参数了:%s\n", (const char*)lpThreadParameter);

    return 0;
}

int main()
{
    //获取线程ID
    DWORD ThreadID;


    CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)ThreadProc, (LPVOID)"hello,dgg", 0, &ThreadID);


    printf("线程ID:%d", ThreadID);

    Sleep(2000);

	return 0;
}