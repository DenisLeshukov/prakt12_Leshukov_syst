#include <iostream>
#include <windows.h>
#include <cstdlib>

#include <conio.h>
using namespace std;

bool isPrinterOff = false;
int Count = 0;
DWORD WINAPI Counter() {
    while(Count < 600) {
        Sleep(1000);
        Count++;
        if (isPrinterOff) {
            
            cout << "К принтеру подключились" << endl;
        }
    }
    isPrinterOff = true;
    Sleep(300);
    cout << "Никто не подключился" << endl;
    return 0;
}


DWORD WINAPI Printer() {

    HANDLE mutexPrinter = CreateMutex(NULL, FALSE, L"MutexPrinter");
    if (mutexPrinter == NULL) { 
        return GetLastError();
    }
    while (!isPrinterOff) {
        cout << "Ожидает команды";
        
        if (WaitForSingleObject(mutexPrinter, 0) != WAIT_OBJECT_0) {
            Count = 0;
            WaitForSingleObject(mutexPrinter, INFINITE);
            system("cls");
            cout << "Печать..";

            srand(time(0));
            int printTime = 50 + rand() % (150 - 50 + 1);
            Sleep(printTime * 100);

            if (printTime * 100 > 10000) {
                
                cout << "Ошибка печати";
                Sleep(1000);
            }
            else {
                
                cout << "Готово";
                Sleep(1000);
            }
        }
        
        ReleaseMutex(mutexPrinter);
        Sleep(200);
        system("cls");
    }
  

}


int main()
{
  
    
    
   
    
   
    
    
   
    DWORD IDThreadC;
    HANDLE hThreadC = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Counter, NULL, NULL, &IDThreadC);
    
    setlocale(LC_ALL, "rus");
    HANDLE hThread;
    DWORD IDThread;
    hThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Printer, NULL, 0, &IDThread);
    WaitForSingleObject(hThread, INFINITE);
    WaitForSingleObject(hThreadC, INFINITE);
    CloseHandle(hThreadC);
    return 0;
}

