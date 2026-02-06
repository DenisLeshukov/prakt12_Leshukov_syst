
#include <iostream>
#include <windows.h>
#include <conio.h>
using namespace std;
int main()
{
   

    HANDLE hMutex;
    hMutex = OpenMutex(SYNCHRONIZE, FALSE, L"MutexPrinter");
    if (hMutex == NULL) {

    }
    setlocale(LC_ALL, "rus");
    
    while (true) {
        cout << "1.Задать низкий приоритет\n2.Задать средний приоритет\n3.Задать высокий приоритет\n4.Отправить задание принтеру";
        Sleep(100);
        switch (_getch()) {
        case 49: SetPriorityClass(GetCurrentProcess(), IDLE_PRIORITY_CLASS); system("cls"); break;
        case 50: SetPriorityClass(GetCurrentProcess(), NORMAL_PRIORITY_CLASS); system("cls"); break;
        case 51:SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS); system("cls"); break;
        default:{
            system("cls");
            if (WaitForSingleObject(hMutex, 0) == WAIT_TIMEOUT) {
                cout << "Принтер уже печатает" << endl;
            }
            else {
                cout << "задание отправлено на печать" << endl;
                Sleep(301);
                ReleaseMutex(hMutex);
                WaitForSingleObject(hMutex, INFINITE);
                cout << "Распечаталось" << endl;
                ReleaseMutex(hMutex);

            }
        }
        }
      

        
       
        

    }
    
}

