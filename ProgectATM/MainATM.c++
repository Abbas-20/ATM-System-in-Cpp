#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <iostream>
#include <cstdlib>
using namespace std;
string MyFiles = "D:\\Clients.txt";
struct stClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalanse;
    bool MarkDelete = false;
};
stClient CurrentClient;
enum enMainMenueOptions
{
    eQuickWithdrow = 1,
    eNormalWithdrow = 2,
    eDeposit = 3,
    eChooseBalance = 4,
    eLogout = 5
};

//////
//?   //////////////

void ShowMainMenue();

//?   //////////
void GoBackToMainMenue()
{
    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    ShowMainMenue();
}
//! قرائه عدد
int ReadMainMenueOption()
{
    int num = 1;
    cout << "Choose what do you want to do?[1 to 5]? ";
    cin >> num;
    return num;
}
//! تفكيك السترينج جايه من ملف
vector<string> Spliet(string Line, string Speretpor = "#//#")
{
    vector<string> vLine;
    string word = "";
    short pos = 0;
    while ((pos = Line.find(Speretpor)) != std::string::npos)
    {
        word = Line.substr(0, pos);
        if (word != "")
        {
            vLine.push_back(word);
        }
        Line.erase(0, pos + Speretpor.length());
    }
    if (Line != "")
    {
        vLine.push_back(Line);
    }
    return vLine;
}
//! تحويل من سترينج الي سجل
stClient CounvertLienToRecord(string ClientS, string Speretpor = "#//#")
{
    stClient Client;
    vector<string> vString = Spliet(ClientS);
    Client.AccountNumber = vString[0];
    Client.PinCode = vString[1];
    Client.Name = vString[2];
    Client.Phone = vString[3];
    Client.AccountBalanse = stod(vString[4]);
    return Client;
}

//! تحول ستريكت الى سترينج
string CounvertRecordToLine(stClient Client, string Speretpor = "#//#")
{
    string Line = "";
    return Line += Client.AccountNumber + Speretpor + Client.PinCode + Speretpor + Client.Name + Speretpor + Client.Phone + Speretpor + to_string(Client.AccountBalanse);
}
void AddDataToFile(vector<stClient> Client)
{
    fstream MyFile;
    MyFile.open(MyFiles, ios::out);
    if (MyFile.is_open())
    {
        string line = "";
        for (stClient &v : Client)
        {
            if (v.MarkDelete == false)
            {
                line = CounvertRecordToLine(v);
                MyFile << line << endl;
            }
        }
        MyFile.close();
    }
    else
    {
        cout << "\n\nNo Open File\n\n";
    }
}
//! قرائمه بيانات من ملف
vector<stClient> LoadClientdateFromFile()
{
    string Line = "";
    vector<stClient> vClinet;
    stClient Client;
    fstream MyFile;
    MyFile.open(MyFiles, ios::in);
    if (MyFile.is_open())
    {
        while (getline(MyFile, Line))
        {
            Client = CounvertLienToRecord(Line);
            vClinet.push_back(Client);
        }
        MyFile.close();
    }
    else
    {
        cout << "Sory,Not File User";
    }
    return vClinet;
}
//! ايجاد اكاونت والرمز وتخزين قيمه
bool FindClientPyAccountNumberAndPin(string AccountNumber, string Pin, stClient &Client)
{
    vector<stClient> vClient = LoadClientdateFromFile();

    for (stClient c : vClient)
    {
        if (c.AccountNumber == AccountNumber && c.PinCode == Pin)
        {
            Client = c;
            return true;
        }
    }
    return false;
}
//! تحقق من تسجيل الدخول
bool LoadClinetInfo(string AccountNumber, string Pin)
{
    if (FindClientPyAccountNumberAndPin(AccountNumber, Pin, CurrentClient))
        return true;
    else
        return false;
}
//! داله تسجيل دخول
void Login()
{
    string AccountNumber;
    string Pin;
    bool logInFaild = false;
    do
    {
        system("cls");

        cout << "\n-----------------------------\n";
        cout << "\t login screen";
        cout << "\n------------------------------\n";
        if (logInFaild)
        {
            cout << "Invalaid Account / Pin!\n";
        }
        cout << "Please Enter Account Number? ";
        cin >> AccountNumber;
        cout << "Please Enter Pin? ";
        cin >> Pin;

        logInFaild = !LoadClinetInfo(AccountNumber, Pin);
    } while (logInFaild);
    ShowMainMenue();
}

double ReadBalance()
{
    double NumberCash;
    cout << "Pleas enter is Money: ";
    cin >> NumberCash;
    return NumberCash;
}
//////////////////////////////
//? ايداع مبلغ مالي في حسابك///
/////////////////////////////
bool DepositBalanseToClientByAccountNumber(vector<stClient> vClientDepos, string Account, double Amount)
{
    char chose;
    cout << "\n\nAre you aure you want perfrom this transaction? Y/N? ";
    cin >> chose;
    if (toupper(chose) == 'Y')
    {
        for (stClient &v : vClientDepos)
        {
            if (v.AccountNumber == Account)
            {
                v.AccountBalanse += Amount;
            }
        }
        AddDataToFile(vClientDepos);
        return true;
    }

    return false;
}
void DepositBalance()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\t Deposit Balance Screen\n";
    cout << "===========================================\n";
    vector<stClient> vClient = LoadClientdateFromFile();

    double Amount = ReadBalance();
    DepositBalanseToClientByAccountNumber(vClient, CurrentClient.AccountNumber, Amount);
    CurrentClient.AccountBalanse += Amount;
}

//////////////////////////////
//?   سحب سريع///
/////////////////////////////

void PrintForma()
{
    cout << "===========================================\n";
    cout << "\t\t Qucik withdraw \n";
    cout << "===========================================\n";
    cout << "[1] 20 \t [2] 50\n";
    cout << "[3] 100\t [4] 200\n";
    cout << "[5] 400\t [6] 600\n";
    cout << "[7] 800\t [8] 1000\n";
    cout << "[9] Exit\n";
    cout << "===========================================\n";
}
short ReadNumQucik()
{
    short num;
    cout << "choose what to withdraw from [1] to [8] ? ";
    cin >> num;
    return num;
}
short WithdrawBalance(short num)
{

    switch (num)
    {
    case 1:
        return 20;
    case 2:
        return 50;
    case 3:
        return 100;
    case 4:
        return 200;
    case 5:
        return 400;
    case 6:
        return 600;
    case 7:
        return 800;
    case 8:
        return 1000;
    case 9:
        return 0;
    }
}
void QucikWithdraw()
{

    PrintForma();
    short Amount = ReadNumQucik();
    vector<stClient> vClient = LoadClientdateFromFile();

    while (CurrentClient.AccountBalanse < WithdrawBalance(Amount))
    {
        cout << "\n\n Balance: " << CurrentClient.AccountBalanse;
        cout << "\n Sorry ,";
        Amount = ReadNumQucik();
    }

    if (WithdrawBalance(Amount) == 0)
    {
        return;
    }
    DepositBalanseToClientByAccountNumber(vClient, CurrentClient.AccountNumber, WithdrawBalance(Amount) * -1);
    CurrentClient.AccountBalanse -= WithdrawBalance(Amount);
    cout << "\n\n Balance: " << CurrentClient.AccountBalanse;
}

//////////////////////////////
//?  سحب سحب  طلبك شكد تريد///
/////////////////////////////
void NormlWithdraw()
{

    system("cls");
    cout << "===========================================\n";
    cout << "\t\t Withdraw Balance Screen\n";
    cout << "===========================================\n";
    double Amount = ReadBalance();
    vector<stClient> vClient = LoadClientdateFromFile();
    while (CurrentClient.AccountBalanse < Amount)
    {
        cout << "\n\n Balance: " << CurrentClient.AccountBalanse;
        cout << "\n Sorry ,";
        Amount = ReadBalance();
    }

    DepositBalanseToClientByAccountNumber(vClient, CurrentClient.AccountNumber, Amount * -1);
    CurrentClient.AccountBalanse -= Amount;
    cout << "\n\nBalance: " << CurrentClient.AccountBalanse;
}

//////////////////////////////
//? حساب شكد رصيدك بالبنك///
/////////////////////////////
void chackBalance()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\t chack Balance Screen\n";
    cout << "===========================================\n";
    cout << "your Balance is " << CurrentClient.AccountBalanse;
}
//////////////////////////////
//? قائمه المهام عمليات//
/////////////////////////////
//! قائمه العمليات
void PerfromMainMenueOption(enMainMenueOptions eOption)
{
    system("cls");
    switch (eOption)
    {
    case eQuickWithdrow:
        QucikWithdraw();
        GoBackToMainMenue();

        break;
    case eNormalWithdrow:
        NormlWithdraw();
        GoBackToMainMenue();

        break;
    case eDeposit:
        DepositBalance();
        GoBackToMainMenue();
        break;
    case eChooseBalance:
        chackBalance();
        GoBackToMainMenue();
        break;
    case eLogout:
        Login();
        break;
    default:
        cout << "";
    }
}
//! قائمه المهام
void ShowMainMenue()
{
    system("cls");
    cout << "===========================================\n";
    cout << "\t\t ATM Main Menue Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Quick withdrow.\n";
    cout << "\t[2] norml Withdrow.\n";
    cout << "\t[3] Deposit.\n";
    cout << "\t[4] Chack Balance.\n";
    cout << "\t[5] Logout.\n";
    cout << "===========================================\n";
    PerfromMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}
int main()
{
    Login();
    system("csl");
    return 0;
}