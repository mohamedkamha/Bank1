
#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <ctime>
using namespace std;

const string Clients_File = "Client25.txt"; // تخزين بيانات العملاء
const string Transactions_File = "Transactions.txt";     // تخزين عمليات المتسخدمين


struct sClient
{
    string AccountNumber;   // هو نفسه Username
    string Password;        
    string Name;
    string Number;
    double AccountBalance;
    bool MarkForDelete = false;
    string Role;            // "admin" أو "client"
};


struct sTransaction
{
    string AccountNumber;  // الحساب اللي عمل العملية
    string OperationType;  // نوع العملية (Deposit, Withdraw, Transfer In, Transfer Out)
    double Amount;         // المبلغ
    double BalanceAfter;   // الرصيد بعد العملية
    string DateTime;       // التاريخ والوقت
};

    //call from Client - Users - Transaction
    vector<string> Split(string Line, string Separator = "|")
    {
        vector<string> vWords;
        short pos = 0;
        string sWord;

        while ((pos = Line.find(Separator)) != std::string::npos)
        {
            sWord = Line.substr(0, pos);
            if (sWord != "")
                vWords.push_back(sWord);

            Line.erase(0, pos + Separator.length());
        }

        if (Line != "")
            vWords.push_back(Line);

        return vWords;
    }


  //----------------------------------------------//
 //                 3- TRANSACTION FUNCTIONS
//----------------------------------------------//
    sTransaction Convert_To_Record_Transaction(string Line)
    {
        sTransaction T;
        vector<string> v = Split(Line,"|");

        T.AccountNumber = v[0];
        T.OperationType = v[1];
        T.Amount = stod(v[2]);
        T.BalanceAfter = stod(v[3]);
        T.DateTime = v[4];

        return T;
    }
    
    vector<sTransaction> Read_TransactionsFile(string Transactions_File)
    {
        vector<sTransaction> vTransactions;
        fstream MyFile;
        string Line;

        MyFile.open(Transactions_File, ios::in);
        if (MyFile.is_open())
        {
            while (getline(MyFile, Line))
            {
                vTransactions.push_back(Convert_To_Record_Transaction(Line));
            }
            MyFile.close();
        }
        return vTransactions;
    }
     
    //
    string Convert_To_Line_Transaction(sTransaction T)
    {
        string sep = "|";
        string Line = "";

        Line += T.AccountNumber + sep;
        Line += T.OperationType + sep;
        Line += to_string(T.Amount) + sep;
        Line += to_string(T.BalanceAfter) + sep;
        Line += T.DateTime;

        return Line;
    }
    
    void Write_TransactionsFile(string Transactions_File, vector<sTransaction>& vTransactions)
    {
        fstream MyFile;
        MyFile.open(Transactions_File, ios::out);

        if (MyFile.is_open())
        {
            for (sTransaction& T : vTransactions)
            {
                MyFile << Convert_To_Line_Transaction(T) << endl;
            }
            MyFile.close();
        }
    }
  
    string GetSystemDateTime()
    {
        time_t now = time(0);
        struct tm timeinfo;
        localtime_s(&timeinfo, &now); // ✅ آمنة
        char buf[80];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
        return buf;
    }

    void RegisterTransaction(vector<sTransaction>& vTransactions, sTransaction T)
    {
        vTransactions.push_back(T);
        Write_TransactionsFile(Transactions_File, vTransactions);
    }
    
  

 //----------------------------------------------//
//                1- CLIENT FUNCTIONS
//----------------------------------------------//

    sClient Convert_to_Record(string Text)
    {
        sClient Client;
        vector <string> s2;

        s2 = Split(Text,"|");

        Client.AccountNumber  = s2[0];
        Client.Password       = s2[1];
        Client.Name           = s2[2];
        Client.Number         = s2[3];
        Client.AccountBalance = stod(s2[4]);
        Client.Role = s2[5];

        return Client;
    }
  
    vector<sClient> Read_File(string Clients_File, ios::openmode Mode)
    {
        vector<sClient>vClient;
        string Line;

        fstream MyFile;

        MyFile.open(Clients_File, Mode);

        if (MyFile.is_open())
        {
            while (getline(MyFile, Line))
            {
                vClient.push_back(Convert_to_Record(Line));
            }
        }
        MyFile.close();   // ✅ إغلاق الملف

        return vClient;
    }
   
    bool Search(string AccountNumber, vector<sClient> vClients)
    {
        for (sClient c : vClients)
        {
            if (!c.MarkForDelete && c.AccountNumber == AccountNumber)
            {
                return true;
            }
        }
        return false;
    }

    //
    string Convert_to_Line(sClient Client)
    {
        string seperator = "|";
        string s2;

        s2 += Client.AccountNumber + seperator;
        s2 += Client.Password + seperator;
        s2 += Client.Name + seperator;
        s2 += Client.Number + seperator;
        s2 += to_string(Client.AccountBalance) + seperator;
        s2 += Client.Role;

        return s2;
    }

    void Write_File(string Clients_File, vector<sClient>& vClients, ios::openmode Mode)
    {
        fstream MyFile;

        MyFile.open(Clients_File, Mode);

        if (MyFile.is_open())
        {
            for (sClient c1 : vClients)
            {
                if (c1.MarkForDelete == false) // شرط عشان فنكشن الديليت 
                {
                    MyFile << Convert_to_Line(c1) << endl;
                }
            }
        }
        MyFile.close();
    }


    vector<sClient>Add(vector<sClient>& vClients)
    {
        sClient Client;

        bool loop = true;
        char more = ' ';

        cout << "-----------------------------------" << endl;
        cout << " Add New Client Screen" << endl;
        cout << "-----------------------------------" << endl;
        cout << "Add New Client: " << endl;

        while (loop)
        {
            cout << "Enter AccountNumber ? ";
            cin >> Client.AccountNumber;

            while (Search(Client.AccountNumber, vClients)) // إذا كان الحساب موجودًا بالفعل
            {
                cout << "Client [" << Client.AccountNumber << "] already exists, Enter another Account Number";
                cin >> Client.AccountNumber;
            }
            cout << "Enter Password ? ";
            cin >> Client.Password;

            cout << "Enter Name ? ";
            cin >> Client.Name;

            cout << "Enter Number ? ";
            cin >> Client.Number;

            cout << "Enter Role ( admin/client ) ? ";
            cin >> Client.Role;
            
            
            if (Client.Role == "client")
            {
                cout << "Enter AccountBalance ? ";
                cin >> Client.AccountBalance;
            }
            else
            {
                Client.AccountBalance = 0; // الإدمن ملوش رصيد
            }



            vClients.push_back(Client);  //push in vector

            cout << "Client Added Successfully , do you want add more ? Y/N ";
            cin >> more;

            if (tolower(more) == 'n')
            {
                Write_File(Clients_File, vClients, ios::out); //عشان يكتبهم في الملف قبل الخروج
               
                loop = false;
                cout << "Press any key to go back to main menue...";
                return vClients;
            }
        }
        return vClients;
    }
    
    void printClientCard(sClient Client)
    {
        cout << "\n Client Card: \n";

        cout << "\n AccountNumber: " << Client.AccountNumber;
        cout << "\n PinCode: " << Client.Password ;
        cout << "\n Name: " << Client.Name ;
        cout << "\n Number: " << Client.Number ;
        cout << "\n AccountBalance: " << Client.AccountBalance;
        cout << "\n Role: " << Client.Role << endl;
    }

    
    vector<sClient>Update(vector<sClient>& vClients)
    {
        sClient Client;
        char ask;

        cout << "-----------------------------------" << endl;
        cout << " Update Client Info Screen" << endl;
        cout << "-----------------------------------" << endl;

        cout << " Please Enter Account Number : " << endl;
        cin >> Client.AccountNumber;

        while (!Search(Client.AccountNumber, vClients))
        {
            cout << "Client [" << Client.AccountNumber << "] NOT found, please enter another Account Number: ";
            cin >> Client.AccountNumber;
        }

        for (sClient& c : vClients) // ال& مهمه عشان يحصل التعديل على الداتا 
        {
            if (c.AccountNumber == Client.AccountNumber)
            {
                printClientCard(c); //هبعت السي بتاع العميل الي واقفين عليه ف اللوب دلوقتي

                cout << "Are You Sure You Want Update This Client? Y/N ";
                cin >> ask;

                if (tolower(ask) == 'y')
                {
                    cout << "Enter Password ? ";
                    cin >> c.Password;

                    cout << "Enter Name ? ";
                    cin >> c.Name;

                    cout << "Enter Number ? ";
                    cin >> c.Number;

                    cout << "Enter Role ( admin/client )? ";
                    cin >> Client.Role;

                    if (Client.Role == "client") // لو عميل بس مش أدمن
                    {
                        cout << "Enter AccountBalance ? ";
                        cin >> Client.AccountBalance;
                    }

                    break;
                }
                else
                {
                    cout << "Update Canceled!" << endl;
                    return vClients;
                }
            }
        }
        Write_File(Clients_File, vClients, ios::out);

        cout << "Client Update Succsessfully";

        return vClients;
    }
   
    vector <sClient>Delete_Client(vector<sClient>& vClients)
    {
        string Acc;
        char del;

        cout << "-----------------------------------" << endl;
        cout << "Delete Client Screen" << endl;
        cout << "-----------------------------------" << endl;

        cout << "Please Enter AccountNumber ? ";
        cin >> Acc;
        
        if (!Search(Acc, vClients)) // = false
        {
            cout << "Client with Account Number (" << Acc << ") is Not Found ";

            return vClients;
        }
        else
        {
            for (sClient& c : vClients)
            {
                if (c.AccountNumber == Acc)
                {
                    printClientCard(c); //هبعت السي بتاع العميل الي واقفين عليه ف اللوب دلوقتي

                    break;
                }
            }
        }
        cout << "Are you sure to Delete this Client Y/N ? ";
        cin >> del;

        if (tolower(del) == 'y')
        {

            for (sClient& c : vClients)
            {
                if (c.AccountNumber == Acc)
                {
                    c.MarkForDelete = true; // ❌ بس بنعلّم عليه
                    break;
                }
            }
            Write_File(Clients_File, vClients, ios::out); // ✅ الأول نكتب
            cout << "Client Delete Successfully.";    // ✅ بعدين نطبع الرسالة
        }

        else if (del == 'N' || del == 'n')
        {
            cout << "Delete Canceled. Press any key to go back to main menu...";
        }

        return vClients;
    }
    
    void Find(vector<sClient>& vClients)
    {
        string AccountNumber;
        cout << "-----------------------------------\n";
        cout << " Find Client Screen \n";
        cout << "-----------------------------------\n";
       
        cout << " Please Enter Account Number : ";
        cin >> AccountNumber;

        for (const sClient& c : vClients)
        {
            if (c.AccountNumber == AccountNumber && !c.MarkForDelete)
            {
                printClientCard(c);
                return;
            }
        }
        cout << "Client with Account Number (" << AccountNumber << ") is Not Found ";

    }

    void Show(vector<sClient> vClients)
    {
        int count = 0;
        for (sClient& c : vClients)
        {
            if (!c.MarkForDelete) count++;
        }

        cout << setw(20) << " Client List(" << count << ") Client(s). " << endl;
        cout << "--------------------------------------------------------------------------------------------------------------" << endl;
        cout <<left << setw(20) << "| AccountNumber"
            << left << setw(20) << "| Password"
            << left << setw(20) << "| Name"
            << left << setw(20) << "| Phone"
            << left << setw(20) << "| AccountBalance" 
            << left << setw(20) << "| Role" << endl;
        cout << "--------------------------------------------------------------------------------------------------------------" << endl;

        for (sClient c : vClients)
        {
            if (c.MarkForDelete) continue;

            cout << left << setw(20) << "| " + c.AccountNumber
                << left << setw(20) << "| " + c.Password
                << left << setw(20) << "| " + c.Name
                << left << setw(20) << "| " + c.Number
                << left << setw(20) << "| " + to_string(c.AccountBalance) 
                << left << setw(20) << "| " + c.Role << endl;
        }
    }


    /// - 2 - ///

    void GoBackToMainMenu()
    {
        cout << "\n\n Press Enter to go back to Main Menu...";

        cin.ignore(); // يخلص أي input فاصل
        cin.get();    // ينتظر Enter
    }

    vector<sClient> Deposit(vector<sClient>& vClients, vector<sTransaction>& vTransactions)
    {
        sClient Client;
        bool found = false;
        int Deposit_Amount = 0;
        char Ask = ' ';

        cout << "-----------------------------------" << endl;
        cout << " Deposit Screen " << endl;
        cout << "-----------------------------------" << endl;

        do
        {
            cout << "please Enter Account Number: ";
            cin >> Client.AccountNumber;

            for (sClient& c : vClients)
            {
                if (c.AccountNumber == Client.AccountNumber && !c.MarkForDelete)
                {
                    found = true;
                    printClientCard(c);
                    break;
                }
            }
            if (!found)
            {
                cout << "Client Not Found. Try Again." << endl;
            }
        } while (!found);

        cout << "please Enter Deposit Amount ? ";
        cin >> Deposit_Amount;
        cout << "Are You Sure You Want Perform This Transaction. Y/N ? ";
        cin >> Ask;

        if (tolower(Ask) == 'y')
        {
            for (sClient& c : vClients)
            {
                if (c.AccountNumber == Client.AccountNumber && !c.MarkForDelete)
                {
                    c.AccountBalance += Deposit_Amount;

                    Write_File(Clients_File, vClients, ios::out);
                    cout << "Deposit Successful! New Balance = " << c.AccountBalance << endl;

                    // 🟢 سجل الترانزاكشن
                    sTransaction T;
                    T.AccountNumber = c.AccountNumber;
                    T.OperationType = "Deposit";
                    T.Amount = Deposit_Amount;
                    T.BalanceAfter = c.AccountBalance;
                    T.DateTime = GetSystemDateTime();

                    RegisterTransaction(vTransactions, T);

                    break;
                }
            }
        }
        else
        {
            cout << "\nTransaction canceled.\n";
        }

        return vClients;
    }

    vector<sClient>WithDraw(vector<sClient>& vClients, vector<sTransaction>& vTransactions)
    {
        sClient Client;
        bool found = false;
        double withdraw_Amount = 0;
        char ask = ' ';

        cout << "-----------------------------------" << endl;
        cout << " WithDraw Screen " << endl;
        cout << "-----------------------------------" << endl;

        do
        {
            cout << "Please Enter Account Number: ";
            cin >> Client.AccountNumber;

            // دور على الحساب في اللستة
            for (sClient& c : vClients)
            {
                if (c.AccountNumber == Client.AccountNumber && !c.MarkForDelete)
                {
                    found = true;
                    printClientCard(c);
                    break;
                }
            }
            if (!found)
            {
                cout << "Client Not Found. Try Again." << endl;
            }

        } while (!found); // كرر المحاولة طالما لسه ما لقيناش الحساب


        cout << "Please Enter WithDraw Amount ?";
        cin >> withdraw_Amount;


        for (sClient& c1 : vClients)
        {
            if (c1.AccountNumber == Client.AccountNumber)
            {
                while (withdraw_Amount > c1.AccountBalance && !c1.MarkForDelete)
                {
                    cout << "\n\n The Amount Exceeds the balance,you can whithdraw up to :" << c1.AccountBalance << endl;
                    cout << "Please Enter another Amount ?";
                    cin >> withdraw_Amount;

                }
                if (withdraw_Amount <= c1.AccountBalance)
                {
                    cout << "are you sure you want perfrom this Transactions? Y/N ?";
                    cin >> ask;

                    if (tolower(ask) == 'y')
                    {
                        c1.AccountBalance -= withdraw_Amount;

                        Write_File(Clients_File, vClients, ios::out); //عشان يكتبهم في الملف
                        cout << "\n Withdraw Successful! New Balance = " << c1.AccountBalance << endl;


                        // 🟢 سجل الترانزاكشن

                        sTransaction T;
                        T.AccountNumber = c1.AccountNumber;
                        T.OperationType = "Withdraw";
                        T.Amount = withdraw_Amount;
                        T.BalanceAfter = c1.AccountBalance;
                        T.DateTime = GetSystemDateTime();

                        RegisterTransaction(vTransactions, T);

                        break; //  وقف اللوب بعد ما خلصنا
                    }

                    else if (tolower(ask) == 'n')
                    {
                        cout << "\n Transaction canceled.\n";

                    }
                }
            }
        }
        return vClients;
    }

    void TotalBalances(vector<sClient>& vClients)
    {
        double Total = 0;

        for (sClient c : vClients)
        {
            if (!c.MarkForDelete)
            {
                Total += c.AccountBalance;
            }
        }
        Show(vClients);
        cout << "\n\n" << setw(70) << right << "Total Balances = " << Total << endl;

    }



    void MainMenu(vector<sClient>& vClients, vector<sTransaction>& vTransactions); //just definition

    void Transactions(vector<sClient>& vClients, vector<sTransaction>& vTransactions)
    {
        int choice = 0;

        system("cls"); //clean

        cout << "-----------------------------------" << endl;
        cout << " Transactions Menue Screen " << endl;
        cout << "-----------------------------------" << endl;


        cout << "[1] Deposit." << endl;
        cout << "[2] WithDraw." << endl;
        cout << "[3] TotalBalances." << endl;
        cout << "[4] MainMenue." << endl;
        cout << "-----------------------------------" << endl;

        cout << "choose what do you want do [1 to 4]? " << endl;
        cin >> choice;

        system("cls");  //clean

        switch (choice)
        {
        case 1:
            vClients = Deposit(vClients, vTransactions);
            GoBackToMainMenu();

            break;

        case 2:
            vClients = WithDraw(vClients, vTransactions);
            GoBackToMainMenu();

            break;

        case 3:
            TotalBalances(vClients);
            GoBackToMainMenu();

            break;

        case 4:
            MainMenu(vClients,vTransactions);

            break;


        default:
            cout << "\n Invalid choice, please enter a number between 1 and 4.\n";

            break;
        }
    }

    void MainMenu(vector<sClient>& vClients, vector<sTransaction>& vTransactions)
    {
        int choice;

        while (true)
        {
            system("cls"); // تنظيف الشاشة عند بداية كل دورة

            cout << "==============================================================" << endl;
            cout << "||                                                          ||" << endl;
            cout << "||            ***  WELCOME TO ROYAL BANK SYSTEM  ***        ||" << endl;
            cout << "||                                                          ||" << endl;
            cout << "==============================================================" << endl;
            cout << "                     Manage Your Clients                     " << endl;
            cout << "--------------------------------------------------------------" << endl;

            cout << "[1]  Show All Clients." << endl;
            cout << "[2]  Add New Client." << endl;
            cout << "[3]  Delete Client." << endl;
            cout << "[4]  Update Client Info." << endl;
            cout << "[5]  Find Client." << endl;
            cout << "[6]  Transactions." << endl;
            cout << "[7]  Logout." << endl;
            cout << "--------------------------------------------------------------" << endl;

            cout << "Choose an option [1 - 7]: ";

            cin >> choice;

            system("cls"); // تنظيف الشاشة بعد الاختيار
            switch (choice)
            {
            case 1:
                Show(vClients);
                GoBackToMainMenu();

                break;
            case 2:
                vClients = Add(vClients);
                GoBackToMainMenu();

                break;

            case 3:
                vClients = Delete_Client(vClients);
                GoBackToMainMenu();


                break;

            case 4:
                vClients = Update(vClients);
                GoBackToMainMenu();

                break;

            case 5:
                Find(vClients);
                GoBackToMainMenu();

                break;

            case 6:
                Transactions(vClients, vTransactions);
                GoBackToMainMenu();

                break;

            case 7:
                return; // يخرج من MainMenu ويرجع للـ main()


            default:
                cout << "\n Invalid choice, please enter a number between 1 and 7.\n";
            }
        }
    }


  //----------------------------------------------//
 //                  USER FUNCTIONS
 //----------------------------------------------//
    //ما دام الأدمن مالوش رصيد، يبقى الدوال دي مش هتُستدعى أصلًا إلا لما User.Role == "client".
    //يعني الدوال دي محجوزة للـ client بس، والأدمن مش هيشوفها.
    vector<sClient> Deposit_User(sClient User, vector<sClient>& vClients, vector<sTransaction>& vTransactions)
    {
        int Deposit_Amount = 0;


        cout << "-----------------------------------" << endl;
        cout << " Deposit Screen " << endl;
        cout << "-----------------------------------" << endl;


        cout << "please Enter Deposit Amount ? ";
        cin >> Deposit_Amount;

        for (sClient& c : vClients)
        {
            if (c.AccountNumber == User.AccountNumber) 
            {
                c.AccountBalance += Deposit_Amount;

                Write_File(Clients_File, vClients, ios::out);
                cout << "Deposit Successful! New Balance = " << c.AccountBalance << endl;

                // 🟢 سجل الترانزاكشن
                sTransaction T;
                T.AccountNumber = c.AccountNumber;
                T.OperationType = "Deposit";
                T.Amount = Deposit_Amount;
                T.BalanceAfter = c.AccountBalance;
                T.DateTime = GetSystemDateTime();

                RegisterTransaction(vTransactions, T);

                return vClients;
            }
        }

        cout << "\nTransaction canceled.\n";

        return vClients;
    }

    vector<sClient>WithDraw_User(sClient User, vector<sClient>& vClients, vector<sTransaction>& vTransactions)
    {
        double withdraw_Amount = 0;

        cout << "-----------------------------------" << endl;
        cout << " WithDraw Screen " << endl;
        cout << "-----------------------------------" << endl;


        cout << "Please Enter WithDraw Amount ?";
        cin >> withdraw_Amount;

        for (sClient& c1 : vClients)
        {
            if (c1.AccountNumber == User.AccountNumber) 
            {
                while (withdraw_Amount > c1.AccountBalance)
                {
                    cout << "\n\n The Amount Exceeds the balance,you can whithdraw up to :" << c1.AccountBalance << endl;
                    cout << "Please Enter another Amount ?";
                    cin >> withdraw_Amount;

                }
                if (withdraw_Amount <= c1.AccountBalance)
                {
                    c1.AccountBalance -= withdraw_Amount;

                    Write_File(Clients_File, vClients, ios::out); //عشان يكتبهم في الملف
                    cout << "\n Withdraw Successful! New Balance = " << c1.AccountBalance << endl;


                    // 🟢 سجل الترانزاكشن
                    sTransaction T;
                    T.AccountNumber = c1.AccountNumber;
                    T.OperationType = "Withdraw";
                    T.Amount = withdraw_Amount;
                    T.BalanceAfter = c1.AccountBalance;
                    T.DateTime = GetSystemDateTime();

                    RegisterTransaction(vTransactions, T);

                    break; //  وقف اللوب بعد ما خلصنا
                }

                else
                {
                    cout << "\n Transaction canceled.\n";
                }
            }
        }
        return vClients;
    }

    vector<sClient>Transfer_User(sClient User, vector<sClient>& vClients, vector<sTransaction>& vTransactions)
    {
        double Transfer_Amount = 0;
        string AccountNumber;
        bool receiverFound = false;

        cout << "-----------------------------------" << endl;
        cout << " Transfer Screen " << endl;
        cout << "-----------------------------------" << endl;


        cout << "please Enter Account Number ? ";
        cin >> AccountNumber;

        cout << "please Enter Transfer Amount ? ";
        cin >> Transfer_Amount;

        for (sClient& c : vClients)
        {
            // أولاً: نتأكد إن المستقبل موجود
            if (c.AccountNumber == AccountNumber && !c.MarkForDelete)
            {
                receiverFound = true;
                break;
            }

        }
        if (!receiverFound)
        {
            cout << "❌ Receiver account not found.\n";
            return vClients;
        }

        // ثانياً: ندور على المرسل ونتأكد من الرصيد 
        for (sClient& c : vClients)
        {
            if (c.AccountNumber == User.AccountNumber) 
            {
                if (c.AccountBalance < Transfer_Amount) //نتأكد من الرصيد
                {
                    cout << " Insufficient balance.\n";
                    return vClients;
                }
                c.AccountBalance -= Transfer_Amount;  //خصم المبلغ

                // 🟢 سجل عملية خصم (Transfer Out)
                sTransaction T;
                T.AccountNumber = c.AccountNumber;
                T.OperationType = "Transfer Out";
                T.Amount = Transfer_Amount;
                T.BalanceAfter = c.AccountBalance;
                T.DateTime = GetSystemDateTime();

                RegisterTransaction(vTransactions, T);


                break;
            }
        }

        for (sClient& c : vClients) //نزود المستقبل
        {
            if (c.AccountNumber == AccountNumber)
            {
                c.AccountBalance += Transfer_Amount;

                // 🟢 سجل عملية إيداع (Transfer In)
                sTransaction T;
                T.AccountNumber = c.AccountNumber;
                T.OperationType = "Transfer In";
                T.Amount = Transfer_Amount;
                T.BalanceAfter = c.AccountBalance;
                T.DateTime = GetSystemDateTime();

                RegisterTransaction(vTransactions, T);

                break;
            }
        }

        Write_File(Clients_File, vClients, ios::out);

        cout << " Transfer Successful! Amount: " << Transfer_Amount << endl;

        return vClients;
    }

    void MainMenu_User(sClient User, vector<sClient>& vClients, vector<sTransaction>& vTransactions)
    {
        int choice;

        while (true)
        {
            system("cls"); // تنظيف الشاشة عند بداية كل دورة

            cout << "==============================================================" << endl;
            cout << "||                                                          ||" << endl;
            cout << "||          ***  WELCOME TO ROYAL BANK SYSTEM  ***          ||" << endl;
            cout << "||                                                          ||" << endl;
            cout << "==============================================================" << endl;
            cout << "                    Manage Your Account                      " << endl;
            cout << "--------------------------------------------------------------" << endl;

            cout << "[1]  Show My Account Info." << endl;
            cout << "[2]  Deposit Money." << endl;
            cout << "[3]  Withdraw Money." << endl;
            cout << "[4]  Transfer to Another Client." << endl;
            cout << "[5]  Logout." << endl;
            cout << "--------------------------------------------------------------" << endl;

            cout << "Choose an option [1 - 5]: ";

            cin >> choice;

            system("cls"); // تنظيف الشاشة بعد الاختيار

            sClient Client;

            switch (choice)
            {

            case 1:
                for (sClient& c : vClients)
                {
                    if (c.AccountNumber == User.AccountNumber) 
                    {
                        printClientCard(c);
                        GoBackToMainMenu();

                        break;
                    }
                }
                break;

            case 2:
                vClients = Deposit_User(User, vClients, vTransactions);
                GoBackToMainMenu();

                break;

            case 3:
                vClients = WithDraw_User(User, vClients, vTransactions);
                GoBackToMainMenu();

                break;
            case 4:
                vClients = Transfer_User(User, vClients, vTransactions);
                GoBackToMainMenu();

                break;

            case 5:
                return; // يخرج من MainMenu ويرجع للـ main()


            default:
                cout << "\n❌ Invalid choice, please enter a Number between 1 and 5.\n";
            }
        }
    }

    sClient Login()
    {
        while (true)
        {
            system("cls"); // مسح الشاشة (Windows)
            cout << "\n";
            cout << "********************************************\n";
            cout << "        WELCOME TO THE BANKING SYSTEM       \n";
            cout << "********************************************\n";
            cout << "                LOGIN PORTAL                \n";
            cout << "--------------------------------------------\n";
            
            string username, password;
            cout << " -> Username : ";
            cin >> username;
            cout << " -> Password : ";
            cin >> password;



            vector<sClient> vClients = Read_File(Clients_File, ios::in);

            for (sClient& c : vClients)
            {
                if (username == c.AccountNumber && password == c.Password)
                {
                    cout << "\n********************************************\n";
                    cout << "  Login Successful! Welcome, " << c.AccountNumber << "\n";
                    cout << "********************************************\n";
                    system("pause");
                    return c;
                }
            }

            cout << "\n********************************************\n";
            cout << "  Wrong Username or Password. Try again.    \n";
            cout << "********************************************\n";
            system("pause");
        }
    }

    int main()
    {
        while (true) //  لو عمل لوج أوت يرجع يسجّل دخول
        {
            sClient User = Login();

            if (User.AccountNumber == "" && User.Password == "")
            {
                cout << "Logout program..." << endl;
                return 0;  // خروج
            }

            // تحميل العملاء + العمليات
            vector<sClient> vClients = Read_File(Clients_File, ios::in);
            vector<sTransaction> vTransactions = Read_TransactionsFile(Transactions_File);

            if (User.Role == "admin")
            {
                MainMenu(vClients, vTransactions); // الأدمن
            }
            else if (User.Role == "client")
            {
                MainMenu_User(User, vClients, vTransactions); // العميل
            }
        }
    }




  
