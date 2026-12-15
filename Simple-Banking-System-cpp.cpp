
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip> 
using namespace std;

const string fileName = "Clients.txt";
const string usersFileName = "Users.txt";

enum enMainMenuOptions { showClients = 1, Add, Delete, Update, Find, Transactions, ManageUsers, Logout };

enum enTransactionsOptions { Deposit = 1, Withdraw, TotalBalances, MainMenu };

enum enManageUsersOptions { ListUsers = 1, AddU, DeleteU, UpdateU, FindU, MainMen };

enum enMainMenuPermisions {
	eAll = -1, pshowClients = 1, pAddUser = 2, pDeleteClien = 4
	, pUpdateClient = 8, pFindClient = 16, pTransactions = 32,
	pManageUsers = 64
};


struct SdataClient
{
	string AccountNumber = "";
	string Pincode = "";
	string Name = "";
	string Phone = "";
	double AccountBalance = 0;
};

struct stUser
{
	string UserName = "";
	string Password = "";
	short Permissions = 0;
	bool MarkForDelete = false;
};

stUser CurrentUser;

bool CheckAccesPermisions(enMainMenuPermisions Permission)
{
	if (CurrentUser.Permissions == enMainMenuPermisions::eAll)
		return true;
	if ((Permission & CurrentUser.Permissions) == Permission)
		return true;
	else
		return false;

}


void  login();

void MainMenuScreen();

void PerformTransactionsScreen();

void PerformManageUsers();

bool ClientExistsByAccountNumber(string, SdataClient&);

enMainMenuOptions ReadClientInput()
{
	short answer;
	do {
		cout << "Chose What Do you want to Do? [1 to 8]???";
		cin >> answer;
	} while (answer < 1 || answer>8);
	return enMainMenuOptions(answer);

}

enTransactionsOptions ReadInput()
{
	short answer = 0;

	do {
		cout << "Chose What Do you want to Do? [1 to 4]???";
		cin >> answer;
	} while (answer < 1 || answer>4);
	return enTransactionsOptions(answer);

}

enManageUsersOptions ReadUserInput()
{
	short answer = 0;

	do {
		cout << "Chose What Do you want to Do? [1 to 6]???";
		cin >> answer;
	} while (answer < 1 || answer>6);

	return enManageUsersOptions(answer);
}


SdataClient ReadNewClient()
{
	SdataClient Client;
	cout << "Enter Account Number : ";
	getline(cin >> ws, Client.AccountNumber);
	while (ClientExistsByAccountNumber(Client.AccountNumber, Client))
	{
		cout << "Clients With Account Number [" << Client.AccountNumber << "]Already exists. ";
		cout << "enter another accout number \n";
		getline(cin >> ws, Client.AccountNumber);

	}

	cout << "Enter PinCode : ";
	getline(cin, Client.Pincode);
	cout << "Enter Name : ";
	getline(cin, Client.Name);
	cout << "Enter Phone Number : ";
	getline(cin, Client.Phone);
	cout << "Enter Account Balance : ";
	cin >> Client.AccountBalance;

	return Client;
}

string ReadString()
{
	string accountnum = "";
	cout << "Please Enter Account Number : ";
	getline(cin >> ws, accountnum);
	return accountnum;
}

void ReadUpdatedClient(vector<SdataClient>& vClients, string AccountNum)
{
	SdataClient UpdatedClient;

	for (SdataClient& c : vClients)
	{
		if (c.AccountNumber == AccountNum)
		{
			UpdatedClient.AccountNumber = AccountNum;
			cout << "Enter PinCode : ";
			getline(cin >> ws, UpdatedClient.Pincode);
			cout << "Enter Name : ";
			getline(cin, UpdatedClient.Name);
			cout << "Enter Phone Number : ";
			getline(cin, UpdatedClient.Phone);
			cout << "Enter Account Balance : ";
			cin >> UpdatedClient.AccountBalance;
			c = UpdatedClient;
			break;
		}

	}

}

string ReadUserName()
{
	string UserName = "";
	cout << "Please Enter UserName :";
	getline(cin >> ws, UserName);
	return UserName;
}

string ReadPassword()
{
	string PassWord = "";
	cout << "Please Enter Password :";
	getline(cin, PassWord);
	return PassWord;
}

short ReadPermissions()
{
	short permission = 0;
	char answer = 'y';
	cout << "\nDo You want to Give Full Access? (y/n) :";
	cin >> answer;
	if (tolower(answer) == 'y')
	{
		return -1;
	}



	else
	{
		cout << "\nDo You Want To Give Access To :";
		cout << "\n\nShow Client List? (y/n) :";
		cin >> answer;
		if (tolower(answer) == 'y')
		{
			permission = enMainMenuPermisions::pshowClients;
		}

		cout << "\n\nAdd New Client? (y/n) :";
		cin >> answer;
		if (tolower(answer) == 'y')
		{
			permission += enMainMenuPermisions::pAddUser;
		}

		cout << "\n\nDelete Client? (y/n) :";
		cin >> answer;
		if (tolower(answer) == 'y')
		{
			permission += enMainMenuPermisions::pDeleteClien;
		}

		cout << "\n\nUpdate Client? (y/n) :";
		cin >> answer;
		if (tolower(answer) == 'y')
		{
			permission += enMainMenuPermisions::pUpdateClient;
		}

		cout << "\n\nFind Client? (y/n) :";
		cin >> answer;
		if (tolower(answer) == 'y')
		{
			permission += enMainMenuPermisions::pFindClient;
		}

		cout << "\n\nTransactions? (y/n) :";
		cin >> answer;
		if (tolower(answer) == 'y')
		{
			permission += enMainMenuPermisions::pTransactions;
		}

		cout << "\n\nManage Users? (y/n) :";
		cin >> answer;
		if (tolower(answer) == 'y')
		{
			permission += enMainMenuPermisions::pManageUsers;
		}

	}
	return permission;
}


string ConvertRecordToLine(SdataClient c2, string delim)

{
	string stClientData = "";
	stClientData += c2.AccountNumber + delim;
	stClientData += c2.Pincode + delim;
	stClientData += c2.Name + delim;
	stClientData += c2.Phone + delim;
	stClientData += to_string(c2.AccountBalance);

	return stClientData;
}

vector <string> SplitStringIntoVector(string str, string delim)
{
	vector<string> vwords;
	string sword;
	size_t pos = 0;

	while ((pos = str.find(delim)) != string::npos)
	{
		sword = str.substr(0, pos);
		if (sword != " ")
			vwords.push_back(sword);
		str.erase(0, pos + delim.length());
	}
	if (str != " ")
		vwords.push_back(str);

	return vwords;
}

SdataClient convertLineToRecord(string str)
{
	SdataClient Client;
	vector<string> vDataClient = SplitStringIntoVector(str, "#//#");
	Client.AccountNumber = vDataClient[0];
	Client.Pincode = vDataClient[1];
	Client.Name = vDataClient[2];
	Client.Phone = vDataClient[3];
	Client.AccountBalance = stod(vDataClient[4]);

	return Client;
}

bool ClientExistsByAccountNumber(string accountNum, SdataClient& client)
{
	fstream myfile;
	myfile.open(fileName, ios::in);
	if (myfile.is_open())
	{

		string line;
		SdataClient C;
		while (getline(myfile, line))
		{
			C = convertLineToRecord(line);
			if (C.AccountNumber == accountNum)
			{
				client = C;
				myfile.close();
				return true;
			}
		}

	}
	return false;
}

vector<SdataClient> LoadDataFromFile()
{
	vector <SdataClient> vClients;
	fstream myfile;
	SdataClient Client;

	myfile.open(fileName, ios::in);
	if (myfile.is_open())
	{
		string stline;
		while (getline(myfile, stline))
		{
			Client = convertLineToRecord(stline);
			vClients.push_back(Client);
		}
		myfile.close();
	}
	return vClients;

}

void PrintClient(SdataClient client)
{


	cout << "| " << left << setw(20) << client.AccountNumber;
	cout << "| " << left << setw(15) << client.Pincode;
	cout << "| " << left << setw(40) << client.Name;
	cout << "| " << left << setw(15) << client.Phone;
	cout << "| " << left << setw(15) << client.AccountBalance << endl;

}

void PrintAllClients(SdataClient client, vector<string>& vClients)
{

	cout << "\t\t\t\t\t\t Client List (" << vClients.size() << ") Client(s)\n";
	cout << "------------------------------------------------------------------------------------------------------------\n";

	cout << "| " << left << setw(20) << "Account Number";
	cout << "| " << left << setw(15) << "Pin Code";
	cout << "| " << left << setw(40) << "Name";
	cout << "| " << left << setw(15) << "Phone";
	cout << "| " << left << setw(15) << "Balance";


	cout << "\n-------------------------------------------------------------------------------------------------------------\n";


	for (string& line : vClients)
	{
		client = convertLineToRecord(line);
		PrintClient(client);

	}



}

void PrintClientCard(SdataClient client)
{
	cout << "-------------------------------------\n";
	cout << "\nAccount Number : " << client.AccountNumber << endl;
	cout << "Pin Code : " << client.Pincode << endl;
	cout << "Name : " << client.Name << endl;
	cout << "Phone : " << client.Phone << endl;
	cout << "Balance : " << client.AccountBalance << endl;
	cout << "-------------------------------------\n";
}

void PrintMenuScreen()
{
	cout << "===========================================";
	cout << "\n                Main Menu Screen\n";
	cout << "===========================================\n";

	cout << "\t(1)Show Client List.\n";
	cout << "\t(2)Add New Client.\n";
	cout << "\t(3)Delete Client.\n";
	cout << "\t(4)Update Client Info.\n";
	cout << "\t(5)Find Client.\n";
	cout << "\t(6)Transactions.\n";
	cout << "\t(7)Manage Users.\n";
	cout << "\t(8)Logout.\n";
	cout << "===========================================\n";


}

void AddClientTOFile()
{
	fstream myfile;

	SdataClient NewClient;
	NewClient = ReadNewClient();
	myfile.open(fileName, ios::out | ios::app);

	if (myfile.is_open())
	{
		myfile << ConvertRecordToLine(NewClient, "#//#") << endl;
		myfile.close();
	}
}

bool FindClientByAccountNumber(SdataClient& client, string accountnum)
{
	vector<SdataClient> vClients;
	vClients = LoadDataFromFile();

	for (SdataClient& c : vClients)
	{

		if (c.AccountNumber == accountnum)
		{
			client = c;
			return true;
		}
	}
	return false;
}

void MainMenuBack()
{
	cout << "\nPress any ket to go back to main menu screen...";

	system("pause > nul");
	MainMenuScreen();
}

void TransactionMenuBack()
{
	cout << "press any key to go back to Transaction menu..";
	system("pause > nul");
	PerformTransactionsScreen();
}

void  PrintHeaderAdd()
{

	cout << "===============================================\n";

	cout << "                  Add New Client Screen \n";

	cout << "===============================================\n";
}

void PrintHeaderDelete()
{

	cout << "===============================================\n";

	cout << "                  Delete Client Screen \n";

	cout << "===============================================\n";

}

void PrintFindHeader()
{

	cout << "===============================================\n";

	cout << "                  Update Client Screen \n";

	cout << "===============================================\n";


}

void PrintHeaderFind()
{
	cout << "--------------------------------------\n";
	cout << "                 Find Client Screen \n";
	cout << "---------------------------------------" << endl;

}

void showAccessDeniedMessage()
{
	cout << "\n-----------------------------------------------------------------------------------\n";
	cout << "Access Denied ,\nYou Don`t Have Permission to do this,Please Contact Your Admin\n";
	cout << "\n-----------------------------------------------------------------------------------\n";
	MainMenuBack();
}

void ShowAllClient()
{
	if (!CheckAccesPermisions(enMainMenuPermisions::pshowClients))
	{
		showAccessDeniedMessage();
	}

	SdataClient Client;
	vector <string> vClients;
	fstream myfile;
	myfile.open(fileName, ios::in);

	if (myfile.is_open())
	{

		string stline;
		while (getline(myfile, stline))
			if (stline != "")
				vClients.push_back(stline);

		myfile.close();
	}

	PrintAllClients(Client, vClients);

	MainMenuBack();

}

void AddNewClient()
{
	if (!CheckAccesPermisions(enMainMenuPermisions::pAddUser))
	{
		showAccessDeniedMessage();
	}


	PrintHeaderAdd();

	char AddNew = 'y';

	do {

		cout << "\nAdding New Client : \n" << endl;
		AddClientTOFile();

		cout << "Client Added successfully,Do you want to add more ???";
		cin >> AddNew;
		system("cls");
	} while (AddNew == 'y' || AddNew == 'Y');

	MainMenuBack();

}

void DeleteClient(SdataClient client)
{

	vector<SdataClient> vClients;
	vClients = LoadDataFromFile();
	fstream myfile;
	myfile.open(fileName, ios::out);

	string sDataLine = "";

	if (myfile.is_open())
	{

		for (SdataClient& c : vClients)
		{
			if (c.AccountNumber != client.AccountNumber)
			{

				sDataLine = ConvertRecordToLine(c, "#//#");
				myfile << sDataLine << endl;
			}
		}

		myfile.close();
		vClients = LoadDataFromFile();
	}

}

void DeleteClientByAccountNumber()
{

	if (!CheckAccesPermisions(enMainMenuPermisions::pDeleteClien))
	{
		showAccessDeniedMessage();
	}


	PrintHeaderDelete();

	string AccountNumber = ReadString();
	SdataClient client;
	char Answer = 'y';


	if (FindClientByAccountNumber(client, AccountNumber))
	{
		cout << "the following are the client details : \n";
		PrintClient(client);
		cout << "\nAre you sure You want to delete this client ?(y/n):" << endl;
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			DeleteClient(client);
			cout << "\nclient Deleted successfully .\n";
		}

	}

	else
	{
		cout << "client with account number(" << AccountNumber << ") is not found !!\n";
	}

	MainMenuBack();
}

void UpdateClient(SdataClient& client, string AccountNum)
{
	vector<SdataClient> vClients;
	vClients = LoadDataFromFile();

	ReadUpdatedClient(vClients, AccountNum);

	fstream myfile;
	myfile.open(fileName, ios::out);

	string sDataLine = "";

	if (myfile.is_open())
	{

		for (SdataClient& c : vClients)
		{
			sDataLine = ConvertRecordToLine(c, "#//#");
			myfile << sDataLine << endl;

		}


		myfile.close();


	}

}

void UpdateClientByAccountNumber()
{

	if (!CheckAccesPermisions(enMainMenuPermisions::pUpdateClient))
	{
		showAccessDeniedMessage();
	}


	PrintFindHeader();

	string AccountNumber = ReadString();
	SdataClient client;
	char Answer = 'y';

	if (FindClientByAccountNumber(client, AccountNumber))
	{
		cout << "\nthe following are the client details : \n\n";
		PrintClientCard(client);
		cout << "\nAre you sure You want to Update this client ?(y/n) :" << endl;
		cin >> Answer;
		if (tolower(Answer) == 'y')
		{
			UpdateClient(client, AccountNumber);
			cout << "\nclient Updated successfully .\n";
		}
	}
	else
	{
		cout << "client with account number(" << AccountNumber << ") is not found !!\n";
	}

	MainMenuBack();


}

void FindClient()
{
	if (!CheckAccesPermisions(enMainMenuPermisions::pFindClient))
	{
		showAccessDeniedMessage();
	}


	PrintHeaderFind();

	string AccountNum = ReadString();
	SdataClient client;

	if (FindClientByAccountNumber(client, AccountNum))
	{
		PrintClientCard(client);
	}
	else
		cout << "client with account number [" << AccountNum << "]is not found!" << endl;

	MainMenuBack();
}

void PrintTransactionsScreen()
{
	cout << "=======================================\n";
	cout << "                Transactions Menu Screen\n";
	cout << "=======================================\n";

	cout << "\t(1)Deposit.\n";
	cout << "\t(2)WithDraw.\n";
	cout << "\t(3)Show Total Balances.\n";
	cout << "\t(4)Main Menu\n";
	cout << "=======================================\n";

}

void PrintDepositScreen()
{
	cout << "----------------------------------\n";
	cout << "                 Deposit Screen\n";
	cout << "----------------------------------\n";
}

void DepositClac(string accontNum, double ammount)
{
	fstream myfile;
	vector<SdataClient> vclients = LoadDataFromFile();
	for (SdataClient& c : vclients)
	{
		if (c.AccountNumber == accontNum)
		{
			c.AccountBalance += ammount;
			cout << "Done Succefully The New Balance Is " << c.AccountBalance << endl;
			break;
		}
	}

	myfile.open(fileName, ios::out);
	if (myfile.is_open())
	{
		for (SdataClient& C : vclients)
		{
			myfile << ConvertRecordToLine(C, "#//#") << endl;
		}
		myfile.close();
	}


}

void  DepositFunc()
{
	PrintDepositScreen();
	SdataClient client;
	string accountNum = ReadString();
	while (!ClientExistsByAccountNumber(accountNum, client))
	{
		cout << "Client With[" << accountNum << "]is not exist.\n";
		accountNum = ReadString();
	}
	PrintClientCard(client);

	double ammount = 0;
	cout << "Please Enter deposit ammount :";
	cin >> ammount;
	char answer = 'n';
	cout << "\nare you sure you want to perform this transaction ?";
	cin >> answer;
	if (answer == 'y' || answer == 'Y')
	{
		DepositClac(accountNum, ammount);

	}


	TransactionMenuBack();

}

void PrintWithDrawScreen()
{
	cout << "----------------------------------\n";
	cout << "                 WithDraw Screen\n";
	cout << "----------------------------------\n";

}

void WithDrawFunc()
{
	PrintWithDrawScreen();
	SdataClient client;
	string accountNum = ReadString();
	while (!ClientExistsByAccountNumber(accountNum, client))
	{
		cout << "Client With[" << accountNum << "]is not exist.\n";
		accountNum = ReadString();
	}
	PrintClientCard(client);

	double ammount = 0;
	cout << "Please Enter WithDraw ammount :";
	cin >> ammount;
	while (ammount >= client.AccountBalance)
	{
		cout << "\nammount Exceeds the balance, you can withdraw up to :"
			<< client.AccountBalance << endl;
		cin >> ammount;
	}

	char answer = 'n';
	cout << "\nare you sure you want to perform this transaction ?(y/n)";
	cin >> answer;
	if (answer == 'y' || answer == 'Y')
	{
		DepositClac(accountNum, ammount * -1);

	}

	TransactionMenuBack();

}

void PrintClientBalances(SdataClient client)
{
	cout << "| " << left << setw(20) << client.AccountNumber;
	cout << "| " << left << setw(40) << client.Name;
	cout << "| " << left << setw(15) << client.AccountBalance << endl;


}

void  ShowTotalBalances()
{
	vector<SdataClient> vClients = LoadDataFromFile();

	cout << "\t\t\t\t\t\t Client List (" << vClients.size() << ") Client(s)\n";
	cout << "------------------------------------------------------------------------------------------------------------\n";

	cout << "| " << left << setw(20) << "Account Number";
	cout << "| " << left << setw(40) << "Name";
	cout << "| " << left << setw(15) << "Balance";

	cout << "\n-------------------------------------------------------------------------------------------------------------\n";

	double totalBalances = 0;
	for (SdataClient& c : vClients)
	{
		PrintClientBalances(c);
		totalBalances += c.AccountBalance;
	}
	cout << "                                         Total Balances =" << totalBalances << endl;

	TransactionMenuBack();
}

void PerformTransactionsScreen()
{
	if (!CheckAccesPermisions(enMainMenuPermisions::pTransactions))
	{
		showAccessDeniedMessage();
	}


	system("cls");
	PrintTransactionsScreen();
	enTransactionsOptions choose = ReadInput();
	switch (choose)
	{
	case enTransactionsOptions::Deposit:
		system("cls");
		DepositFunc();
		break;

	case enTransactionsOptions::Withdraw:
		system("cls");
		WithDrawFunc();
		break;
	case enTransactionsOptions::TotalBalances:
		system("cls");
		ShowTotalBalances();
		break;
	case enTransactionsOptions::MainMenu:
		MainMenuScreen();
		break;
	}
}

void PrintManageUsersScreen()
{
	cout << "===================================================\n ";
	cout << "                 Manage Users Menu Screen\n";
	cout << "===================================================\n";
	cout << "[1]\t\tList Users\n";
	cout << "[2]\t\tAdd New User\n";
	cout << "[3]\t\tDelete User\n";
	cout << "[4]\t\tUpdate User\n";
	cout << "[5]\t\tFind User\n";
	cout << "[6]\t\tMain Menu\n";
	cout << "===================================================\n";

}

void 	ManageMenuBack()
{
	cout << "\n\nPress Any Key To Go Back To Manage Users Menu...";
	system("pause>nul");
	PerformManageUsers();
}

stUser convertUserLineToRecord(string Line)
{
	stUser user;
	vector<string> vDataUser = SplitStringIntoVector(Line, "#//#");
	user.UserName = vDataUser[0];
	user.Password = vDataUser[1];
	user.Permissions = stoi(vDataUser[2]);

	return user;
}

string ConvertUserRecordToLine(stUser User, string delim = "#//#")
{
	string sUserData = "";
	sUserData += User.UserName + delim;
	sUserData += User.Password + delim;
	sUserData += to_string(User.Permissions);
	return sUserData;
}


vector <stUser> LoadUsersFromFile()
{
	vector <stUser> vUsers;
	fstream myfile;
	stUser User;

	myfile.open(usersFileName, ios::in);
	if (myfile.is_open())
	{
		string stline;
		while (getline(myfile, stline))
		{
			if (stline != "")
			{
				User = convertUserLineToRecord(stline);
				vUsers.push_back(User);
			}
		}
		myfile.close();
	}
	return vUsers;
}

void saveDataUsersToFile(vector <stUser>& vUsers)
{

	fstream myfile;
	myfile.open(usersFileName, ios::out);
	if (myfile.is_open())
	{
		string line = "";
		for (stUser& U : vUsers)
		{
			if (U.MarkForDelete == false)
			{
				line = ConvertUserRecordToLine(U);
				myfile << line << endl;
			}
		}
		myfile.close();
	}
}


void PrintUsersCard(stUser User)
{
	cout << "| " << left << setw(20) << User.UserName;
	cout << "| " << left << setw(20) << User.Password;
	cout << "| " << left << setw(40) << User.Permissions;
	cout << endl;
}

void ListOfUsers()
{
	vector <stUser> Vusers = LoadUsersFromFile();
	cout << "\t\t\t\t\tUsers List (" << Vusers.size() << ") User(s).\n";

	cout << "------------------------------------------------------------------------------------------------------------\n";

	cout << "| " << left << setw(20) << "User Name";
	cout << "| " << left << setw(20) << "PassWord";
	cout << "| " << left << setw(40) << "Permisions";
	cout << "\n-------------------------------------------------------------------------------------------------------------\n";

	for (stUser& U : Vusers)
	{
		PrintUsersCard(U);
	}

	ManageMenuBack();
}

void PrintAddUserHeader()
{
	cout << "-------------------------------------------\n";
	cout << "             Add New User Screen\n";
	cout << "-------------------------------------------\n";
}


bool IsUserExistsByUserName(string username, vector <stUser> vusers)
{
	for (stUser& U : vusers)
	{
		if (U.UserName == username)
			return true;
	}
	return false;
}


stUser ReadNewUser()
{
	vector <stUser> vUsers = LoadUsersFromFile();
	stUser User;

	cout << "Enter User Name :";
	getline(cin >> ws, User.UserName);

	while (IsUserExistsByUserName(User.UserName, vUsers))
	{
		cout << endl << User.UserName << " Already Exists ,Enter Another User Name.\n";
		cout << "Enter User Name :";
		getline(cin >> ws, User.UserName);
	}

	cout << "Enter Password :";
	getline(cin, User.Password);

	User.Permissions = ReadPermissions();

	return User;
}

void AddUserToFile()
{

	stUser NewUser = ReadNewUser();

	fstream myfile;
	myfile.open(usersFileName, ios::out | ios::app);
	if (myfile.is_open())
	{
		myfile << ConvertUserRecordToLine(NewUser) << endl;
	}
	myfile.close();
}


void AddNewUser()
{

	PrintAddUserHeader();

	char Answer = 'y';
	do {
		cout << "Adding New User\n";
		AddUserToFile();
		cout << "User Added Succesfully ,Do Yoy Want To Add More Users ?";
		cin >> Answer;

	} while (tolower(Answer) == 'y');

	ManageMenuBack();
}


void PrintDeleteUserHeader()
{
	cout << "-------------------------------------------\n";
	cout << "                  Delete Users Screen\n";
	cout << "-------------------------------------------\n";
}

void PrintUserCard(stUser user)
{
	cout << "\nThe Following Are The Client Details :\n";
	cout << "-------------------------------------------\n";
	cout << "User Name :" << user.UserName << endl;
	cout << "Password :" << user.Password << endl;
	cout << "Permissions :" << user.Permissions << endl;
	cout << "-------------------------------------------\n";
}

void DeleteUser()
{
	PrintDeleteUserHeader();

	vector <stUser> vUsers = LoadUsersFromFile();
	string username = "";
	char answer = 'y';
	bool userfound = false;

	cout << "Please Enter User Name :";
	getline(cin >> ws, username);

	for (stUser& U : vUsers)
	{
		if (username == "Admin")
		{
			cout << "\nYou Can`t Delete User Admin\n";
			ManageMenuBack();
		}

		if (U.UserName == username)
		{
			userfound = true;

			U.MarkForDelete = true;
			PrintUserCard(U);
			cout << "\nare you sure you want to delete this user ? (y/n):";
			cin >> answer;
			if (tolower(answer) == 'y')
			{
				saveDataUsersToFile(vUsers);
				cout << "\nUser Deleted Successfully.\n";
				break;
			}
		}
	}
	if (!userfound)
	{
		cout << "user with user name " << username << " is not found ";
	}

	ManageMenuBack();
}

void PrintUpdateUserHeader()
{
	cout << "-----------------------------------------------\n";
	cout << "                  Update User Screen\n";
	cout << "-----------------------------------------------\n";
}

void ReadUpdatedUser(stUser& UpdateUser)
{
	UpdateUser.UserName = ReadUserName();
	UpdateUser.Password = ReadPassword();
	UpdateUser.Permissions = ReadPermissions();
}



void UpdateUser()
{

	PrintUpdateUserHeader();

	vector <stUser> vUsers = LoadUsersFromFile();
	string username = "";
	char answer = 'y';
	bool userfound = false;

	cout << "Please Enter User Name :";
	getline(cin >> ws, username);

	if (username == "Admin" && (CurrentUser.UserName!="Admin"))
	{
		cout << "\nYou Can`t Modified Admin\n";
		ManageMenuBack();
	}


	for (stUser& U : vUsers)
	{
		if (U.UserName == username)
		{
			userfound = true;
			PrintUserCard(U);
			cout << "\nare you sure you want to Update this user ? (y/n):";
			cin >> answer;
			if (tolower(answer) == 'y')
			{
				ReadUpdatedUser(U);
				saveDataUsersToFile(vUsers);
				cout << "\nUser Updated Successfully.\n";
				break;
			}
		}
	}
	if (!userfound)
	{
		cout << "user with user name " << username << " is not found ";
	}

	ManageMenuBack();

}


void FindUser()
{
	vector <stUser> vUsers = LoadUsersFromFile();
	string UserName = "";
	bool foundUser = false;
	cout << "Please Enter user Name :";
	getline(cin >> ws, UserName);
	for (stUser U : vUsers)
	{
		if (UserName == U.UserName)
		{
			foundUser = true;
			PrintUserCard(U);
		}
	}

	if (foundUser == false)

	{
		cout << "\nuser With User Name " << UserName << " is not Found..";
	}

	ManageMenuBack();
}


void PerformManageUsers()
{
	if (!CheckAccesPermisions(enMainMenuPermisions::pManageUsers))
	{
		showAccessDeniedMessage();
	}

	system("cls");
	PrintManageUsersScreen();
	enManageUsersOptions Chose = ReadUserInput();
	switch (Chose)
	{
	case enManageUsersOptions::ListUsers:
		system("cls");
		ListOfUsers();
		break;

	case enManageUsersOptions::AddU:
		system("cls");
		AddNewUser();
		break;

	case enManageUsersOptions::DeleteU:
		system("cls");
		DeleteUser();
		break;
	case enManageUsersOptions::UpdateU:
		system("cls");
		UpdateUser();
		break;

	case enMainMenuOptions::Find:
		system("cls");
		FindUser();
		break;

	case enManageUsersOptions::MainMen:
		MainMenuScreen();

	}
}


void PerformMainMenuScreen()
{
	enMainMenuOptions chose = ReadClientInput();
	switch (chose)
	{

	case enMainMenuOptions::showClients:
		system("cls");
		ShowAllClient();
		break;
	case enMainMenuOptions::Add:
		system("cls");
		AddNewClient();
		break;
	case enMainMenuOptions::Delete:
		system("cls");
		DeleteClientByAccountNumber();
		break;
	case enMainMenuOptions::Update:
		system("cls");
		UpdateClientByAccountNumber();
		break;
	case enMainMenuOptions::Find:
		system("cls");
		FindClient();
		break;
	case enMainMenuOptions::Transactions:
		system("cls");
		PerformTransactionsScreen();
		break;

	case enMainMenuOptions::ManageUsers:
		system("cls");
		PerformManageUsers();
		break;

	case enMainMenuOptions::Logout:
		login();
		break;

	}

}


void MainMenuScreen()
{
	system("cls");

	PrintMenuScreen();

	PerformMainMenuScreen();
}

void PrintLoginScreen()
{
	cout << "-----------------------\n";
	cout << "          Login Screen\n";
	cout << "-----------------------\n";

}


bool FindUserbyUserNameAndPassword(string username, string password, stUser& User)
{
	vector <stUser>vUsers = LoadUsersFromFile();

	for (stUser& U : vUsers)
	{
		if (U.UserName == username && U.Password == password)
		{
			User = U;
			return true;
		}
	}

	return false;
}


void login()
{


	bool LoginFailed = false;
	do {

		system("cls");
		PrintLoginScreen();
		if (LoginFailed)
		{
			cout << "\nInvalid UserName/Password,Please Try Again\n";
		}

		string UserName = ReadUserName();
		string Password = ReadPassword();

		LoginFailed = !FindUserbyUserNameAndPassword(UserName, Password, CurrentUser);

	} while (LoginFailed);

	MainMenuScreen();

}

int main()
{
	login();

	system("pause > nul");
	return 0;
}