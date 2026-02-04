#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <mutex>

using namespace std;

string filename = "output.txt";
mutex stringToFile;

void WriteThread(int lines)
{
    stringToFile.lock();
    for (int i = 1; i <= lines; i++)
    {

        ofstream file(filename, ios::app);
        if (file.is_open())
        {
            file << "line " << i << endl;
        }
    }
    stringToFile.unlock();
}

void ReadPrintThread()
{
    stringToFile.lock();

    ifstream file(filename);
    if (file.is_open())
    {
        string line;
        while (getline(file, line))
        {
            cout << line << endl;
        }
    }

    stringToFile.unlock();
}

int main()
{
    const int LINES_IN_THREAD = 7;

    thread t1(WriteThread, LINES_IN_THREAD);
    thread t2(WriteThread, LINES_IN_THREAD);
    thread t3(WriteThread, LINES_IN_THREAD);

    t1.join();
    t2.join();
    t3.join();

    thread printThread(ReadPrintThread);
    printThread.join();

    cout << "Ended main thread" << endl;

    return 0;
}
