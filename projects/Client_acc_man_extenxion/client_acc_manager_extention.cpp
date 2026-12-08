/*
 File: client_account_manager.cpp
 Description: A project-style C++ exercise focused on practical logic.
 Purpose: This program was written to practice C++ logic, problem solving, and coding fundamentals.
*/
// Login note: username : Admin (note: username matching is case-sensitive) | pass : 1234
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;
const string filename = "Clients.txt";
const string file2 = "Users.txt";

enum enMainMenuOption
{
	eShowClients = 1,
	eAddClient = 2,
	eDeleteClient = 3,
	eUpdateClient = 4,
	eFindClient = 5,
	eTransactions = 6,
	eManageUsers = 7,
	eLogout = 8
};

enum enPermission : int
{
	pAll = -1,
	pShowClients = 1 << 0,	// 1
	pAddClient = 1 << 1,	// 2
	pDeleteClient = 1 << 2, // 4
	pUpdateClient = 1 << 3, // 8
	pFindClient = 1 << 4,	// 16
	pManageUsers = 1 << 5,	// 32
	pTransactions = 1 << 6	// 64
};

struct ClientInfo
{
	string accountnumber;
	string accountpincode;
	string accountphonenumber;
	double accountballance;
	string accountusername;
	bool MarkForDelete = false;
};

struct UserInfo
{
	string UserName{""};
	short UserPassword{0};
	int UserPermission{0};
	bool MarkAsForDelete = false;
};

struct MenuItem
{
	string label;
	enPermission permission;
	enMainMenuOption action;
};

UserInfo CurrentUser;

void LoginPage();
void MainMenu();
void TransactionMenu();
void TotalBallance();
void Whithdraw();
void Deposit();
double ReadDepositAmmount();
double ReadWhithdrawAmmount();
void SaveAmmount(double ammount, ClientInfo &Info, vector<ClientInfo> VClient, string ID, string filename);
void ShowClientsList();
void FindClient();
void UpdateClientInfo();
void deleteandupdateclientinfile(string ID, vector<ClientInfo> &VClient, ClientInfo Info, string Filenam);
void UpdateClient(string ID, vector<ClientInfo> &VClient);
vector<ClientInfo> LoadDataFromFile1ToVector(string filename);
vector<UserInfo> LoadDataFromFile2ToVector();
void AddNewClient();
void PrintAllClientsData(vector<ClientInfo> VClient);
void TransActionPrintAllClientsData(vector<ClientInfo> VClient);
double SumOfTotalBallance(vector<ClientInfo> &VClient);
void DeleteClient();
void PrintTheList(ClientInfo Info);
bool FindClientById(string ID, vector<ClientInfo> VClient, ClientInfo &Info);
void MarkAsForDelete(string ID, vector<ClientInfo> &VClient);
void DeleteClientFromFile(string filename, vector<ClientInfo> VClient);
void DeleteClientByaccnumber(string ID, vector<ClientInfo> &VClient, string filename);
string ReadAccountNumber();
void ConvertLineIntoClientList(string text, ClientInfo &Info);
vector<string> SplitString(string S1, string Delim);
void PrintClientRecord(ClientInfo Info);
void TransActionPrintClientRecord(ClientInfo Info);
void ReadClientInfo(ClientInfo &Info);
string PrintClientInfoInOneLine(ClientInfo Info);
void CreateFile(ClientInfo Info, string filename);
bool FindUserByUserName(string Name, vector<UserInfo> VUser, UserInfo &U_Info);
void ConvertLineIntoUserList(string text, UserInfo &U_Info);
bool CheckAccessPermission(enPermission Permission);
void PrintAllUsersData(vector<UserInfo> VUser);
void PrintUserRecord(UserInfo U_Info);
bool AddUserToFile(const UserInfo &U_Info);
void ReadUserInfo(UserInfo &U_Info);
string PrintUserInfoInOneLine(const UserInfo &U_Info);
void DeleteClientFromFile2(string filename, vector<UserInfo> VUser);
void MarkAsForDeleteInFile2(string ID, vector<UserInfo> &VUser);
void DeleteUserFromFile2(const string &username);
void PrintUserList(UserInfo U_Info);
short ReadPermissions();
void ManageUsers();
void ListUsers();
void AddNewUser();
void DeleteUser();
void UpdateUser();
void FindUser();
int main()
{
	// Login note: username : Admin (note: username matching is case-sensitive) | pass : 1234
	LoginPage();
	return 0;
}
bool CheckAccessPermission(enPermission Permission)
{
	if (CurrentUser.UserPermission == enPermission::pAll)
		return true;

	return (CurrentUser.UserPermission & Permission) == Permission;
}
void ManageUsers()
{
	do
	{
		signed short Choise = 0;
		cout << "\033[2J\033[1;1H";
		cout << "\n\n--------------------------------------\n"
			 << "       Manage Users Screen\n"
			 << "--------------------------------------\n"
			 << "      [1] List Users\n"
			 << "      [2] Add New User\n"
			 << "      [3] Delete Usere\n"
			 << "      [4] Update User\n"
			 << "      [5] Find User\n"
			 << "      [6] Main Menu\n"
			 << "=======================================\n"
			 << " Chose What Do You Want To Do [1 to 6]: ";
		if (!(cin >> Choise) || (Choise > 6 || Choise < 1))
		{
			cout << "Invalid Choise . Try Again !" << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Press Enter to continue...";
			cin.get();
			continue;
		}
		switch (Choise)
		{
		case 1:
			ListUsers();
			break;
		case 2:
			AddNewUser();
			break;
		case 3:
			DeleteUser();
			break;
		case 4:
			UpdateUser();
			break;
		case 5:
			FindUser();
			break;
		case 6:
			return;
		default:
			cout << "\nInvalid Choise !";
		}
	} while (true);
}
void ListUsers()
{
	cout << "\033[2J\033[1;1H";
	vector<UserInfo> VUser = LoadDataFromFile2ToVector();
	PrintAllUsersData(VUser);
	cout << "\n Click Any Key To Return into Main Menu ...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
short ReadPermissions()
{
	short Permissions = 0;
	char Answer = 'n';

	cout << "Do You Want To Give This User All Permissions ? [y/n]: ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
		return enPermission::pAll;

	cout << "\nDo You Want To Give Access To :\n";

	struct PermEntry
	{
		const char *Name;
		enPermission Flag;
	};

	const PermEntry Entries[] = {
		{"Show Clients List",  enPermission::pShowClients},
		{"Add New Client",     enPermission::pAddClient},
		{"Delete Client",      enPermission::pDeleteClient},
		{"Update Client Info", enPermission::pUpdateClient},
		{"Find Client",        enPermission::pFindClient},
		{"Manage Users",       enPermission::pManageUsers},
		{"Transactions",       enPermission::pTransactions},
	};

	for (const auto &Entry : Entries)
	{
		cout << "  " << Entry.Name << " ? [y/n]: ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
			Permissions |= Entry.Flag;
	}

	return Permissions;
}
void AddNewUser()
{
	UserInfo U_Info;
	UserInfo U2_Info;
	cout << "\033[2J\033[1;1H";
	cout << "\n\n--------------------------------------\n"
		 << "       Adding New User ...\n"
		 << "--------------------------------------\n";

	cout << "Enter User Name : ";
	getline(cin >> ws, U_Info.UserName);

	vector<UserInfo> VUser = LoadDataFromFile2ToVector();
	while (FindUserByUserName(U_Info.UserName, VUser, U2_Info))
	{
		cout << "\nA User With [" << U_Info.UserName << "] Is Registered Before!\nTry Another One : ";
		getline(cin >> ws, U_Info.UserName);
	}

	cout << "Enter User Password : ";
	cin >> U_Info.UserPassword;
	U_Info.UserPermission = ReadPermissions();

	if (AddUserToFile(U_Info))
	{
		cout << "\nSuccessfully Added The User!\n";
	}

	cout << "\nClick Any Key To Return into Manage Users Menu ...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
void DeleteUser() {
	string username {""};
	UserInfo U_Info;
	cout << "\033[2J\033[1;1H";
	cout << "\n\n--------------------------------------\n"
		 << "       Deleting User ...\n"
		 << "--------------------------------------\n";

	cout << "Enter User Name : ";
	cin.clear();
	cin.ignore(numeric_limits<streamsize>::max(),'\n');
	getline(cin , username);
	DeleteUserFromFile2(username);
	cin.ignore(numeric_limits<streamsize>::max(),'\n');
	cin.get();
}
void UpdateUser() {
	cout << "\nI Dont Have time to do this . LOL!";
	cout << "\n Click Any Key To Return into Main Menu ...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
void FindUser() {
	cout << "\nI Dont Have time to do this . LOL!";
	cout << "\n Click Any Key To Return into Main Menu ...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
void DeleteUserFromFile2(const string &username){
	vector<UserInfo>VUser = LoadDataFromFile2ToVector();
	UserInfo U_Info;
	if (FindUserByUserName(username,VUser,U_Info) == true){
		char choise {' '};
		PrintUserList(U_Info);
		cout << "\nAre You Sure You Want To Delete This User ? y/n";
		cin >> choise;
		if (choise ==  'y' || choise =='Y'){
			MarkAsForDeleteInFile2(username,VUser);
			DeleteClientFromFile2(file2,VUser);
			cout << "\nThe User Has Been Deleted Succesfuly ...\n";
		}
	}
	else
	{
		cout << "The User Has not Been Find In The Users List .";
	}
	
}
void PrintUserList(UserInfo U_Info){
	cout << "\nUserData :\n"
	<< "User Name : "<<U_Info.UserName
	<< "\nUser Password : "<<U_Info.UserPassword
	<< "\nUser Permission : "<<U_Info.UserPermission;
}
bool AddUserToFile(const UserInfo &U_Info)
{
	fstream UserFile;
	UserFile.open(file2, ios::out | ios::app);
	if (!UserFile.is_open())
	{
		cerr << "\nError: Could not open '" << file2 << "' for writing.\n";
		return false;
	}
	UserFile << PrintUserInfoInOneLine(U_Info)<<'\n';

	if (!UserFile.good())
	{
		cerr << "\nError: Failed while writing user data to '" << file2 << "'.\n";
		UserFile.close();
		return false;
	}

	UserFile.close();
	if (UserFile.fail())
	{
		cerr << "\nError: Failed while closing '" << file2 << "'.\n";
		return false;
	}

	return true;
}
string PrintUserInfoInOneLine(const UserInfo &U_Info)
{
	string seperater = " #/# ";
	string text = "";
	text += U_Info.UserName + seperater;
	text += to_string(U_Info.UserPassword) + seperater;
	text += to_string(U_Info.UserPermission);
	return text;
}
void ReadUserInfo(UserInfo &U_Info)
{
	cout << "Enter User Name :";
	getline(cin >> ws, U_Info.UserName);
	cout << "Enter User Password :";
	cin >> U_Info.UserPassword;
}
void LoginPage()
{
	while (true)
	{
		UserInfo U_Info;
		string username{""};
		short password{0};

		cout << "\033[2J\033[1;1H";
		cout << "--------------------------------------" << endl
			 << "         	Login Screen             " << endl
			 << "--------------------------------------" << endl
			 << "\nEnter Your UserName : ";
		cin >> username;

		cout << "\nEnter Your Password : ";
		if (!(cin >> password))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "\nInvalid UserName/Password! Press Enter to try again...";
			cin.get();
			continue;
		}

		vector<UserInfo> VUser = LoadDataFromFile2ToVector();
		if (FindUserByUserName(username, VUser, U_Info) && U_Info.UserPassword == password)
		{
			CurrentUser = U_Info;
			cout << "\n\nYou Are Logged In ! ";
			cout << "\nPress Enter To Go into Main Menu ...";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cin.get();
			MainMenu();
			// When MainMenu() returns on Log Out, loop back to Login Screen cleanly
		}
		else
		{
			cout << "\nInvalid UserName/Password! Press Enter to try again...";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cin.get();
		}
	}
}
void PrintUserRecord(UserInfo U_Info)
{
	cout << "| " << setw(20) << left << U_Info.UserName;
	cout << "| " << setw(15) << left << U_Info.UserPassword;
	cout << "| " << setw(12) << left << U_Info.UserPermission;
}
void PrintAllUsersData(vector<UserInfo> VUser)
{
	cout << "\n\t\t\t\t\tUser List (" << VUser.size() << ") User(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n"
		 << endl;
	cout << "| " << left << setw(20) << "User Name";
	cout << "| " << left << setw(15) << "Password";
	cout << "| " << left << setw(12) << "Permissions";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n"
		 << endl;

	for (UserInfo U_Info : VUser)
	{
		PrintUserRecord(U_Info);
		cout << endl;
	}

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n"
		 << endl;
}
void MainMenu()
{
	const vector<MenuItem> AllItems = {
		{"Show Clients List", enPermission::pShowClients, eShowClients},
		{"Add New Client", enPermission::pAddClient, eAddClient},
		{"Delete Client", enPermission::pDeleteClient, eDeleteClient},
		{"Update Client Info", enPermission::pUpdateClient, eUpdateClient},
		{"Find Client", enPermission::pFindClient, eFindClient},
		{"Transaction Menu", enPermission::pTransactions, eTransactions},
		{"ManageUsers", enPermission::pManageUsers, eManageUsers}};

	do
	{
		vector<MenuItem> VisibleItems;
		for (const MenuItem &item : AllItems)
		{
			if (CheckAccessPermission(item.permission))
				VisibleItems.push_back(item);
		}

		int LogoutNumber = static_cast<int>(VisibleItems.size()) + 1;
		int Choise = 0;

		cout << "\033[2J\033[1;1H";
		cout << "--------------------------------------" << endl
			 << "         Main Menu Screen             " << endl
			 << "--------------------------------------" << endl;

		for (size_t i = 0; i < VisibleItems.size(); ++i)
		{
			cout << "      [" << (i + 1) << "] " << VisibleItems[i].label << endl;
		}
		cout << "      [" << LogoutNumber << "] Log Out" << endl
			 << "======================================" << endl
			 << "Choose What Do You Want To Do [1 to " << LogoutNumber << "]: ";

		if (!(cin >> Choise))
		{
			cout << "Invalid Choise . Try Again !" << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Press Enter to continue...";
			cin.get();
			continue;
		}

		if (Choise == LogoutNumber)
		{
			LoginPage();
			return;
		}

		if (Choise >= 1 && Choise <= static_cast<int>(VisibleItems.size()))
		{
			switch (VisibleItems[Choise - 1].action)
			{
			case eShowClients:
				ShowClientsList();
				break;
			case eAddClient:
				AddNewClient();
				break;
			case eDeleteClient:
				DeleteClient();
				break;
			case eUpdateClient:
				UpdateClientInfo();
				break;
			case eFindClient:
				FindClient();
				break;
			case eTransactions:
				TransactionMenu();
				break;
			case eManageUsers:
				ManageUsers();
				break;
			default:
				break;
			}
		}
		else
		{
			cout << "Invalid choice!\n";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Press Enter to continue...";
			cin.get();
		}
	} while (true);
}
void TransactionMenu()
{
	do
	{
		signed short Choise = 0;
		cout << "\033[2J\033[1;1H";
		cout << "\n\n--------------------------------------\n"
			 << "       Transaction Menu\n"
			 << "--------------------------------------\n"
			 << "      [1] Deposit\n"
			 << "      [2] Whithdraw\n"
			 << "      [3] Total Ballance\n"
			 << "      [4] Main Menu\n"
			 << "=======================================\n"
			 << " Chose What Do You Want To Do [1 to 4]: ";
		if (!(cin >> Choise))
		{
			cout << "Invalid Choise . Try Again !" << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Press Enter to continue...";
			cin.get();
			continue;
		}
		switch (Choise)
		{
		case 1:
			Deposit();
			break;
		case 2:
			Whithdraw();
			break;
		case 3:
			TotalBallance();
			break;
		case 4:
			return;
		default:
			cout << "Invalid Choise !" << endl;
			break;
		}
	} while (true);
}
void TotalBallance()
{
	vector<ClientInfo> VClient = LoadDataFromFile1ToVector(filename);
	cout << "\033[2J\033[1;1H";
	TransActionPrintAllClientsData(VClient);
	cout << "\n Click Any Key To Return into Main Menu ...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
void Whithdraw()
{
	cout << "\033[2J\033[1;1H";
	vector<ClientInfo> VClient = LoadDataFromFile1ToVector(filename);
	ClientInfo Info;
	cout << "\n\n--------------------------------------\n"
		 << "       Whithdraw Screen ...\n"
		 << "--------------------------------------\n";
	string accnumber = ReadAccountNumber();
	while ((FindClientById(accnumber, VClient, Info)) == false)
	{
		cout << "\nClient Witch " << accnumber << " does not exist !" << endl;
		cin >> accnumber;
	}
	PrintTheList(Info);
	double ammount = ReadWhithdrawAmmount();
	ammount *= -1;
	SaveAmmount(ammount, Info, VClient, accnumber, filename);
	cout << "\n Click Any Key To Return into Main Menu ...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
void Deposit()
{
	cout << "\033[2J\033[1;1H";
	vector<ClientInfo> VClient = LoadDataFromFile1ToVector(filename);
	ClientInfo Info;
	cout << "\n\n--------------------------------------\n"
		 << "       Deposit Screen ...\n"
		 << "--------------------------------------\n";
	string accnumber = ReadAccountNumber();
	while ((FindClientById(accnumber, VClient, Info)) == false)
	{
		cout << "\nClient Witch " << accnumber << " does not exist !" << endl;
		cout << "\n\nEnter Account Number :";
		cin >> accnumber;
	}
	PrintTheList(Info);
	double ammount = ReadDepositAmmount();
	SaveAmmount(ammount, Info, VClient, accnumber, filename);
	cout << "\n Click Any Key To Return into Main Menu ...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
double ReadDepositAmmount()
{
	double ammount = 0;
	cout << "\nPlease Enter Deposit Ammount:";
	cin >> ammount;
	return ammount;
}
double ReadWhithdrawAmmount()
{
	double ammount = 0;
	cout << "\nPlease Enter Whithdraw Ammount:";
	cin >> ammount;
	return ammount;
}
void SaveAmmount(double ammount, ClientInfo &Info, vector<ClientInfo> VClient, string ID, string filename)
{
	Info.accountballance += ammount;
	deleteandupdateclientinfile(ID, VClient, Info, filename);
	CreateFile(Info, filename);
}
void ShowClientsList()
{
	cout << "\033[2J\033[1;1H";
	vector<ClientInfo> VClient = LoadDataFromFile1ToVector(filename);
	PrintAllClientsData(VClient);
	cout << "\n Click Any Key To Return into Main Menu ...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
void FindClient()
{
	vector<ClientInfo> VClient;
	ClientInfo Info;
	cout << "\033[2J\033[1;1H";
	VClient = LoadDataFromFile1ToVector(filename);
	cout << "\n\n--------------------------------------\n"
		 << "       Finding Client ...\n"
		 << "--------------------------------------\n";
	string accnumber = ReadAccountNumber();
	if (FindClientById(accnumber, VClient, Info))
	{
		PrintTheList(Info);
	}
	cout << "\n Click Any Key To Return into Main Menu ...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
void UpdateClientInfo()
{
	cout << "\033[2J\033[1;1H";
	vector<ClientInfo> VClient = LoadDataFromFile1ToVector(filename);
	cout << "\n\n--------------------------------------\n"
		 << "       Updating Client Info ...\n"
		 << "--------------------------------------\n";
	string accnumber = ReadAccountNumber();
	UpdateClient(accnumber, VClient);
	cout << "\n Click Any Key To Return into Main Menu ...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
void deleteandupdateclientinfile(string ID, vector<ClientInfo> &VClient, ClientInfo Info, string Filenam)
{
	fstream ClientFile;
	ClientFile.open(Filenam, ios::out);
	if (ClientFile.is_open())
	{
		for (ClientInfo item : VClient)
		{
			if (item.accountnumber != ID)
			{
				string Text = PrintClientInfoInOneLine(item);
				ClientFile << Text << endl;
			}
		}
	}
}
void UpdateClient(string ID, vector<ClientInfo> &VClient)
{
	ClientInfo Info;
	char Choise = ' ';
	if (FindClientById(ID, VClient, Info))
	{
		PrintTheList(Info);
		cout << "\n Are You Sure you want to Update this Client ?[y/n]";
		cin >> Choise;
		if (Choise == 'Y' || Choise == 'y')
		{
			ReadClientInfo(Info);
			deleteandupdateclientinfile(ID, VClient, Info, filename);
			CreateFile(Info, filename);
		}
	}
	else
	{
		cout << "The Client Has not Been Find In The Clients List .";
	}
}
vector<ClientInfo> LoadDataFromFile1ToVector(string filename)
{
	vector<ClientInfo> VClient;
	fstream ClientFile;
	ClientFile.open(filename, ios::in);
	if (ClientFile.is_open())
	{
		string line = "";
		ClientInfo Info;
		while (getline(ClientFile, line))
		{
			ConvertLineIntoClientList(line, Info);
			VClient.push_back(Info);
		}
	}
	return VClient;
}
vector<UserInfo> LoadDataFromFile2ToVector()
{
	vector<UserInfo> VUser;
	fstream UserFile;
	UserFile.open(file2, ios::in);
	if (UserFile.is_open())
	{
		string line = "";
		UserInfo U_Info;
		while (getline(UserFile, line))
		{
			ConvertLineIntoUserList(line, U_Info);
			VUser.push_back(U_Info);
		}
	}
	UserFile.close();
	return VUser;
}
void AddNewClient()
{
	ClientInfo Info;
	cout << "\033[2J\033[1;1H";
	cout << "\n\n--------------------------------------\n"
		 << "       Adding New Client ...\n"
		 << "--------------------------------------\n";
	ReadClientInfo(Info);
	CreateFile(Info, filename);
	cout << "Succesfuly Added The Client ! " << endl;
	cout << "\n Click Any Key To Return into Main Menu ...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
void PrintAllClientsData(vector<ClientInfo> VClient)
{
	cout << "\n\t\t\t\t\tClient List (" << VClient.size() << ")Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n"
		 << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n"
		 << endl;
	for (ClientInfo Info : VClient)
	{
		PrintClientRecord(Info);
		cout << endl;
	}
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n"
		 << endl;
}
void TransActionPrintAllClientsData(vector<ClientInfo> VClient)
{
	cout << "\n\n\n\t\t\t\t\tClient List (" << VClient.size() << ")Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n"
		 << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n"
		 << endl;
	for (ClientInfo Info : VClient)
	{
		TransActionPrintClientRecord(Info);
		cout << endl;
	}
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n"
		 << endl
		 << "\t\tToTal Ballance :"
		 << fixed << setprecision(2) << SumOfTotalBallance(VClient);
}
double SumOfTotalBallance(vector<ClientInfo> &VClient)
{
	double sum = 0.0;
	for (ClientInfo &Info : VClient)
	{
		sum += Info.accountballance;
	}
	return sum;
}
void DeleteClient()
{
	cout << "\033[2J\033[1;1H";
	vector<ClientInfo> VClient = LoadDataFromFile1ToVector(filename);
	cout << "--------------------------------------\n"
		 << "       Deletting Clinet ...\n"
		 << "--------------------------------------\n";
	string accnumber = ReadAccountNumber();
	DeleteClientByaccnumber(accnumber, VClient, filename);
	cout << "\n Click Any Key To Return into Main Menu ...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
void PrintTheList(ClientInfo Info)
{
	cout << "\nClient Data : " << endl;
	cout << "Account Number : " << Info.accountnumber << endl;
	cout << "Account Pin Code : " << Info.accountpincode << endl;
	cout << "Account Name : " << Info.accountusername << endl;
	cout << "Account Phone Number : " << Info.accountphonenumber << endl;
	cout << "Account Ballance : " << Info.accountballance << endl;
}
bool FindClientById(string ID, vector<ClientInfo> VClient, ClientInfo &Info)
{
	for (ClientInfo C_Item : VClient)
	{
		if (C_Item.accountnumber == ID)
		{
			Info = C_Item;
			return true;
		}
	}
	return false;
}
bool FindUserByUserName(string Name, vector<UserInfo> VUser, UserInfo &U_Info)
{
	for (UserInfo U_Item : VUser)
	{
		if (U_Item.UserName == Name)
		{
			U_Info = U_Item;
			return true;
		}
	}
	return false;
}
void MarkAsForDelete(string ID, vector<ClientInfo> &VClient)
{
	for (ClientInfo &Info : VClient)
	{
		if (Info.accountnumber == ID)
		{
			Info.MarkForDelete = true;
		}
	}
}
void MarkAsForDeleteInFile2(string ID, vector<UserInfo> &VUser)
{
	for (UserInfo &U_Info : VUser)
	{
		if (U_Info.UserName == ID)
		{
			U_Info.MarkAsForDelete = true;
		}
	}
}
void DeleteClientFromFile(string filename, vector<ClientInfo> VClient)
{
	fstream ClientFile;
	ClientFile.open(filename, ios::out);
	if (ClientFile.is_open())
	{
		for (ClientInfo Info : VClient)
		{
			if (Info.MarkForDelete == false)
			{
				string Text = PrintClientInfoInOneLine(Info);
				ClientFile << Text << endl;
			}
		}
	}
}
void DeleteClientFromFile2(string filename, vector<UserInfo> VUser)
{
	fstream ClientFile;
	ClientFile.open(filename, ios::out);
	if (ClientFile.is_open())
	{
		for (UserInfo U_Info : VUser)
		{
			if (U_Info.MarkAsForDelete == false)
			{
				string Text = PrintUserInfoInOneLine(U_Info);
				ClientFile << Text << endl;
			}
		}
	}
}
void DeleteClientByaccnumber(string ID, vector<ClientInfo> &VClient, string filename)
{
	ClientInfo Info;
	char Choise = ' ';
	if (FindClientById(ID, VClient, Info))
	{
		PrintTheList(Info);
		cout << "\n Are You Sure you want to delete this Client ?[y/n]";
		cin >> Choise;
		if (Choise == 'Y' || Choise == 'y')
		{
			MarkAsForDelete(ID, VClient);
			DeleteClientFromFile(filename, VClient);
			cout << "\nThe Client Has Been Deleted Succesfuly ...\n";
		}
	}
	else
	{
		cout << "The Client Has not Been Find In The Clients List .";
	}
}
string ReadAccountNumber()
{
	string accnumber = "";
	cout << "\n\nEnter Account Number :";
	cin >> accnumber;
	return accnumber;
}
void ConvertLineIntoClientList(string text, ClientInfo &Info)
{
	vector<string> VClient = SplitString(text, " #/# ");
	Info.accountnumber = VClient[0];
	Info.accountpincode = VClient[1];
	Info.accountusername = VClient[2];
	Info.accountphonenumber = VClient[3];
	Info.accountballance = stod(VClient[4]);
}
void ConvertLineIntoUserList(string text, UserInfo &U_Info)
{
	vector<string> VUser = SplitString(text, " #/# ");
	U_Info.UserName = VUser[0];
	U_Info.UserPassword = static_cast<short>(stoi(VUser[1]));
	U_Info.UserPermission = stoi(VUser[2]);
}
vector<string> SplitString(string S1, string Delim)
{
	vector<string> vString;
	size_t pos = 0;
	string sWord;
	while ((pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos);
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + Delim.length());
	}
	if (S1 != "")
	{
		vString.push_back(S1);
	}
	return vString;
}
void PrintClientRecord(ClientInfo Info)
{
	cout << "| " << setw(15) << left << Info.accountnumber;
	cout << "| " << setw(10) << left << Info.accountpincode;
	cout << "| " << setw(40) << left << Info.accountusername;
	cout << "| " << setw(12) << left << Info.accountphonenumber;
	cout << "| " << setw(12) << left << Info.accountballance;
}
void TransActionPrintClientRecord(ClientInfo Info)
{
	cout << "| " << setw(15) << left << Info.accountnumber;
	cout << "| " << setw(40) << left << Info.accountusername;
	cout << "| " << setw(12) << left << Info.accountballance;
}
void ReadClientInfo(ClientInfo &Info)
{
	cout << "Enter Account Number : " << endl;
	getline(cin >> ws, Info.accountnumber);
	cout << "Enter Account Pin Code : " << endl;
	getline(cin, Info.accountpincode);
	cout << "Enter Account Name : " << endl;
	getline(cin, Info.accountusername);
	cout << "Enter Account Phone Number : " << endl;
	getline(cin, Info.accountphonenumber);
	cout << "Enter Account Ballance : " << endl;
	cin >> Info.accountballance;
}
string PrintClientInfoInOneLine(ClientInfo Info)
{
	string seperater = " #/# ";
	string text = "";
	text += Info.accountnumber + seperater;
	text += Info.accountpincode + seperater;
	text += Info.accountusername + seperater;
	text += Info.accountphonenumber + seperater;
	text += to_string(Info.accountballance);

	return text;
}
void CreateFile(ClientInfo Info, string filename)
{
	fstream ClientFile;
	ClientFile.open(filename, ios::out | ios::app);
	if (ClientFile.is_open())
	{
		ClientFile << PrintClientInfoInOneLine(Info) << endl;
	}
	ClientFile.close();
}