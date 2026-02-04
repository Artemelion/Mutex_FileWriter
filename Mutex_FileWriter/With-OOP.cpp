#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <mutex>

using namespace std;

class FileWriter
{
    string filename;
    mutex stringToFile;

public:
    FileWriter(string name) { filename = name; }

    void WriteThread(int linesInThread)
    {
        stringToFile.lock();

        ofstream file(filename, ios::app);
        if (file.is_open())
        {
            for (int i = 1; i <= linesInThread; i++)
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
};

string filename = "output.txt";
const int LINES_IN_THREAD = 7;

FileWriter fileObject(filename);

void WriteThreadFunc() { fileObject.WriteThread(LINES_IN_THREAD); }

void ReadPrintThreadFunc() { fileObject.ReadPrintThread(); }

int main()
{

    thread t1(WriteThreadFunc);
    thread t2(WriteThreadFunc);
    thread t3(WriteThreadFunc);

    t1.join();
    t2.join();
    t3.join();

    cout << "Готово" << endl;

    thread printThread(ReadPrintThreadFunc);
    printThread.join();

    cout << "Ended main thread" << endl;

    return 0;
}
