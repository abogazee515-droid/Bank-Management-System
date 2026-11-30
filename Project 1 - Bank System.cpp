#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace  std;

const string ClientDataFile = "BankClientsData.txt";

enum enMainMenue { ShowAllClients = 1, AddNewClient = 2, 
    DeleteClient = 3, UpdateClient = 4, FindClient = 5, Exit = 7, Transaction = 6};

struct stClientData {

    string AccountNumber = "";
    string PinCode = "";
    string ClientName = "";
    string PhoneNumber = "";
    double AccountBalance = 0;
    bool AccountDeletion = false;

};

enMainMenue MainMenue(short C ) {


    switch (C) {

    case 1:
        return enMainMenue::ShowAllClients;

    case 2:
        return enMainMenue::AddNewClient;

    case 3:
        return enMainMenue::DeleteClient;

    case 4:
        return enMainMenue::UpdateClient;

    case 5:
        return enMainMenue::FindClient;

    case 6:
        return enMainMenue::Exit;

    default:
        enMainMenue::Exit;

    }

}

string AccountNumber() {

    cout << " Please Enter Account Number :";

    string ClientNumber = "";
    cin >> ClientNumber;

    return ClientNumber;
}

string ConvertToOneLine(stClientData Data, string  Seperator = "/##/") {

    string Line = "";

    Line += Data.AccountNumber + Seperator;
    Line += Data.PinCode + Seperator;
    Line += Data.ClientName + Seperator;
    Line += Data.PhoneNumber + Seperator;
    Line += to_string(Data.AccountBalance);

    return Line;

}

vector <string > SplitString(string Text) {

    vector <string> vString;

    short pos = 0;
    string S1 = "";

    string delim = "/##/";

    while ((pos = Text.find(delim)) != std::string::npos) {

        S1 = Text.substr(0, pos);

        if (S1 != "") {

            vString.push_back(S1);
        }

        Text.erase(0, pos + delim.length());

    }

    if (Text != "") {

        vString.push_back(Text);

    }

    return vString;

}

stClientData FailDataintoStructViaVector(string Line) {

    stClientData Client;

    vector <string> vClientData = SplitString(Line);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.ClientName = vClientData[2];
    Client.PhoneNumber = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);

    return Client;

}

vector <stClientData> AllClientsData(string DataFile) {

    fstream MyFile;

    MyFile.open(DataFile, ios::in);

    string Line;
    vector <stClientData> vClientsData;
    stClientData ClientsData;

    if (MyFile.is_open()) {

        while (getline(MyFile, Line)) {

            if (Line != "") {
                ClientsData = FailDataintoStructViaVector(Line);

                vClientsData.push_back(ClientsData);
            }
        }

    }

    return vClientsData;


}

// The Bigen of Add New Client functions  

bool CheckAccountNumberRepeatation(vector <stClientData> &sVectorAfterAdd, string EnteredAccNum) {


    for (stClientData& C : sVectorAfterAdd) {

        if (EnteredAccNum == C.AccountNumber) { 

            cout << " Client With [" << EnteredAccNum << "] Is Already Exist Please Entet Another Number :";

            return false;

        }

    }

    return true;
}

stClientData ReadData(string FileData) {

    stClientData Client;

    vector <stClientData> VectorBeforeAdd = AllClientsData(FileData);

    cout << "____________________________\n";
    cout << "  Adding New Client Data \n ";
    cout << "----------------------------\n";

    cout << " Adding New Client: \n\n";
    cout << " Please Enter Account Number: ";
   

    bool Check;

    do {

        cin >> Client.AccountNumber;
        Check = CheckAccountNumberRepeatation(VectorBeforeAdd, Client.AccountNumber);

    } while (Check == false);


    cout << "\n Enter Pin Code:";
    cin >> Client.PinCode; cout << endl;

    cout << " Enter Client Name :";
    getline(cin >> ws, Client.ClientName); cout << endl;

    cout << " Enter Phone Number :";
    cin >> Client.PhoneNumber;

    cout << " Enter Account Balance :";
    cin >> Client.AccountBalance; cout << endl;

    return Client;


}

void PushTheNewClientToTheFile(string FileName, vector <stClientData>& vClientsData);

vector <stClientData> ToAddNewClient(string DataFile) {

    cout << "---------------------------------------------\n";
    cout << "               Add Client Page               \n";
    cout << "---------------------------------------------\n";


    vector <stClientData> VectorAfterAdd;

    char AskToAddMore = 'n';

    do {

        stClientData NewClient = ReadData(DataFile);

        char Ensure = ' ';

        cout << " Are You Sure You Want To Add This Client ?y/n";
        cin >> Ensure;

        if (Ensure == 'Y' || Ensure == 'y') {

            VectorAfterAdd.push_back(NewClient);

        }

        cout << " Client Added successfully, Do You Want To Add More Another Client ? y/n: ";
        cin >> AskToAddMore;

        PushTheNewClientToTheFile(DataFile, VectorAfterAdd);


    } while (AskToAddMore == 'y' || AskToAddMore == 'Y');

 
    return VectorAfterAdd;

}

void PushTheNewClientToTheFile(string FileName, vector <stClientData> &vClientsData) {

    fstream MyFile;

    MyFile.open(FileName, ios::out | ios::app);

   

    string Line = "";

    if (MyFile.is_open()) {

        for (stClientData& Client : vClientsData) {



            Line = ConvertToOneLine(Client, "/##/");

            MyFile << endl << Line ;

        }
       

    }

    MyFile.close();

}

// the End

// The Bigen of Delete Client functions 

void PrintClientData(stClientData Client) {

    cout << "-----------------------------------------\n";
    cout <<"Account Number :" << setw(10) << Client.AccountNumber << endl;
    cout << "Pin Code :" << setw(10) << Client.PinCode << endl;
    cout << "Client Name :" << setw(10) << Client.ClientName << endl;
    cout <<"Phone Number :" << setw(10) << Client.PhoneNumber << endl;
    cout <<"Account Balance :" << setw(10) << Client.AccountBalance << endl;

}

bool IsClientexist(vector <stClientData>& vClientsData, string AccNum) {


    for (stClientData& C : vClientsData) {

        if (C.AccountNumber == AccNum) {

            return true;

        }

    }

    return false;

}

bool MarkOfDeletion(vector <stClientData>& vClientsData, string AccNum, stClientData &Delete) {


    for (stClientData& C : vClientsData) {

        if (C.AccountNumber == AccNum) {

            C.AccountDeletion = true;
            Delete = C;

            return true;

        }

    }

    return false;


}

void PushAllClientsExceptTheMarkedOneToTheFile(string FileName, vector <stClientData>& vClientsData) {

    fstream MyFile;

    MyFile.open(FileName, ios::out);



    string Line = "";

    if (MyFile.is_open()) {

        for (stClientData& C : vClientsData) {

            if (C.AccountDeletion == false) {

                Line = ConvertToOneLine(C, "/##/");

                MyFile << endl << Line;

            }

        }


    }

    MyFile.close();

}

bool DeleteClientByAccountNumber(string DataFile) {

    cout << "---------------------------------------------\n";
    cout << "               Delete Client Page               \n";
    cout << "---------------------------------------------\n";
   
    stClientData Client;

    char Ensure = 'n';

    char AskToDeleteAgain = 'n';

    do {

        vector <stClientData> vClientsData = AllClientsData(DataFile);


        string AccNum = AccountNumber();

        if (IsClientexist(vClientsData, AccNum) == true) {

            MarkOfDeletion(vClientsData, AccNum, Client);

            PrintClientData(Client);

            cout << " Are You Sure You Want To Delete This Client ?y/n: ";
            cin >> Ensure;

            if (Ensure == 'y' || Ensure == 'Y') {

                PushAllClientsExceptTheMarkedOneToTheFile(DataFile, vClientsData);
            }

        }
        else {

            cout << " Client With Number  [" << AccNum << " ] Is Not Exist \n";

            return false;

        }

        cout << " Client Has Been Deleted seccussfully, Do You Want To Delete Another Client ?y/n : ";
        cin >> AskToDeleteAgain;

    }while(AskToDeleteAgain == 'y' || AskToDeleteAgain == 'Y');

    return true;

}

// the End

// The Bigen of Update Client functions 

stClientData EnterTheNewData( string AccNum) {

    stClientData Client;

    Client.AccountNumber = AccNum;

    cout << setw(25)<< "\n Enter New Pin Code :";
    cin >> Client.PinCode; cout << endl;

    cout << setw(25) << " Enter The New Client Name :";
    cin >> Client.ClientName; cout << endl;

    cout << setw(25) << " Enter The New Phone Number :";
    cin >> Client.PhoneNumber; cout << endl;

    cout << setw(25) << " Enter The New Balance:";
    cin >> Client.AccountBalance; cout << endl;


    return Client;



}

bool UpdateClientByAccountNumber(string DataFile) {

    cout << "---------------------------------------------\n";
    cout << "               Update Client Page               \n";
    cout << "---------------------------------------------\n";

    char Ensure = 'n';

    char AskToDeleteAgain = 'n';

    do {

        vector <stClientData> vClientsData = AllClientsData(DataFile);

        string AccNum = AccountNumber();

        if (IsClientexist(vClientsData, AccNum) == true) {

            for (stClientData& C : vClientsData) {

                if (C.AccountNumber == AccNum) {

                    PrintClientData(C);

                    cout << " Are You Sure You Want To Update This Client Data ?y/n: ";
                    cin >> Ensure;

                    if (Ensure == 'y' || Ensure == 'Y') {

                        C = EnterTheNewData(AccNum);


                    }
                }
            }

            PushAllClientsExceptTheMarkedOneToTheFile(DataFile, vClientsData);
            
        }
        else {

            cout << " Client With Number  [" << AccNum << " ] Is Not Exist \n";

            return false;

        }

        cout << " Client Has Been Updated seccussfully, Do You Want To Delete Another Client ?y/n : ";
        cin >> AskToDeleteAgain;

    } while (AskToDeleteAgain == 'y' || AskToDeleteAgain == 'Y');

    return true;

}

void PrintFileContent(string FileName)
{

    fstream MyFile;

    MyFile.open(FileName, ios::in);

    string Line = "";

    if (MyFile.is_open()) {

        while (getline(MyFile, Line)) {

            cout << Line << endl;

        }
    }

}
// the End

bool ToFindClient( string DataFile) {

    string AccNum = AccountNumber();

    vector <stClientData> vClientsData = AllClientsData(DataFile);
    for (stClientData& C : vClientsData) {

        if (C.AccountNumber == AccNum) {

            PrintClientData(C);
            return true;

        }

       

    }

    cout << " Client With Number  [" << AccNum << " ] Is Not Exist \n";
    return false;

}

void ShowAllClientList(string DataFile) {

    vector <stClientData> vClientsData = AllClientsData(DataFile);


    cout << setw(50) << "Client List (" << vClientsData.size() << ") Client(s)\n\n";

    cout << "-------------------------------------------------------------------------------------------------\n";
    cout << left << setw(20) << "| Account Number" << setw(13) << "| Pin Code" << setw(30) << "| Client Name" << setw(12) <<
        "| Phone Number" << setw(12) << "| Account Balance" << "|\n";
    cout << "-------------------------------------------------------------------------------------------------\n";

   

    for (stClientData& C : vClientsData) {

        cout << left << "| " << setw(18) << C.AccountNumber << "| " << setw(11) << C.PinCode << "| " << setw(28) << C.ClientName
            << "| " << setw(12)  << C.PhoneNumber << "| " << setw(16)  << C.AccountBalance << "|\n";

    }

    cout << "-------------------------------------------------------------------------------------------------\n";


}

//Main Menue 

bool dashboard(string DataFile, enMainMenue MainPage){

    switch (MainPage) {

    case enMainMenue::ShowAllClients:
        system("cls");
        ShowAllClientList(DataFile);
        break;

    case enMainMenue::AddNewClient:
        system("cls");
        ToAddNewClient(DataFile);
        break;

    case enMainMenue::DeleteClient:
        system("cls");
        DeleteClientByAccountNumber(DataFile);
        break;

    case enMainMenue::UpdateClient:
        system("cls");
        UpdateClientByAccountNumber(DataFile);
        break;

    case enMainMenue::FindClient:
        system("cls");
        ToFindClient(DataFile);
        break;

    default:

        return false;

    }


}

void Interface() {

    cout << "===========================================================\n";
    cout << setw(40) << "Main Menu Screen" << endl;
    cout << "===========================================================\n";

    cout << setw(20) << "[1] Show Client List." << endl;
    cout << setw(20) << "[2] Add New Client." << endl;
    cout << setw(20) << "[3] Delete Client." << endl;
    cout << setw(20) << "[4] Update Client Info." << endl;
    cout << setw(20) << "[5] Find Client." << endl;
    cout << setw(20) << "[6] Exit." << endl;

    cout << "===========================================================\n";
    cout << "Choose what do you want to do? [1 to 6]? ";




}

void BankSystem() {

    short i = 1;

    do {

        system("cls");

        Interface();

        cin >> i;


        dashboard(ClientDataFile, MainMenue(i));

        cout << "\nPress Any Key To Return to The Main Menu...";
        system("pause>0");

    } while ( MainMenue(i) != enMainMenue::Exit);

}

int main()
{

    BankSystem();
 
}

