#include<iostream>
#include<vector>
#include<string>
#include<iomanip>
#include<fstream>
using namespace std;

const string ClientFile = "Clients.txt";
const string UsersFileName = "Users.txt";


struct stClient {
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};
struct stUser {
	string UserName;
	string Password;
	int Permissions;
	bool MarkForDelete = false;
};

enum enMenuOptions {
	eListClients = 1, eAddNewClient = 2,
	eDeletClient = 3, eUpdateClient = 4,
	eFindClient = 5, eShowTransactionsMenu = 6,
	eManageUsers = 7, eExit = 8
};
enum enMainMenuePermissions {
	eAll = -1, pListClients = 1,
	pAddNewClient = 2, pDeleteClient = 4,
	pUpdateClients = 8, pFindClient = 16,
	pTranactions = 32, pManageUsers = 64
};
enum enTransactionMenuOptions { eDeposit = 1, eWithdraw = 2, eShowTotalBalance = 3, eShowMainMenue = 4 };
enum enManageUsersMenueOptions {
	eListUsers = 1, eAddNewUser = 2,
	eDeleteUser = 3, eUpdateUser = 4,
	eFindUser = 5, eMainMenue = 6
};

void PrintMenuScreen();
void PrintTransactionScreen();



stUser CurrentUser;
void ShowMainMenue();
void ShowTransactionsMenue();
void ShowManageUsersMenue();
bool CheckAccessPermission(enMainMenuePermissions Permission);
void Login();
 




string CheckChar(string word) {
	string Nword = "";
	for (int i = 0; i < size(word); i++) {
		if (isupper(word[i]))
			Nword += tolower(word[i]);
		else
			Nword += word[i];
	}
	return Nword;
}
void AddDataToFile(string File, string stData) {
	fstream MyFile;
	MyFile.open(File, ios::out | ios::app);
	if (MyFile.is_open()) {
		MyFile << stData << endl;
		MyFile.close();
	}
}
void WordToVector(string word, vector<string>& words, char Sperator1 = '/', char Sperator2 = '/') {
	string Nword = "";
	for (int i = 0; i < size(word); i++) {
		if (word[i] == Sperator1 && word[i + 1] == Sperator2) {
			words.push_back(Nword);
			Nword = "";
		}
		else if (word[i] != Sperator1 && word[i] != Sperator2) {
			Nword += word[i];

		}


	}
	words.push_back(Nword);

}
stClient stClientToVector(string word, char Sperator1, char Sperator2) {
	stClient Client;
	vector<string> vClientDate;
	WordToVector(word, vClientDate, Sperator1, Sperator2);
	if (vClientDate.size() < 5) {
		Client.AccountNumber = "";
		Client.PinCode = "";
		Client.Name = "";
		Client.Phone = "";
		Client.AccountBalance = 0;
		return Client;
	}
	Client.AccountNumber = vClientDate[0];
	Client.PinCode = vClientDate[1];
	Client.Name = vClientDate[2];
	Client.Phone = vClientDate[3];
	Client.AccountBalance = stod(vClientDate[4]);
	return Client;
}
bool CheckIfSameAccount(string AccountNumber, string FileName) {
	vector<stClient> vClient;
	fstream File;
	File.open(FileName, ios::in);
	if (File.is_open()) {
		string Line;
		stClient Client;
		while (getline(File, Line)) {
			Client = stClientToVector(Line, '/', '/');
			if (Client.AccountNumber == AccountNumber) {
				File.close();
				return true;
			}
			vClient.push_back(Client);
		}
		File.close();
	}
	return false;
}
stClient ReadNewClient() {
	stClient Client;
	cout << "Enter Account Number? ";
	getline(cin >> ws, Client.AccountNumber);
	while (CheckIfSameAccount(Client.AccountNumber, ClientFile)) {
		cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account : ";
		getline(cin >> ws, Client.AccountNumber);
	}
	cout << "Enter PinCode? ";
	getline(cin, Client.PinCode);
	cout << "Enter Name? ";
	getline(cin, Client.Name);
	cout << "Enter Phone? ";
	getline(cin, Client.Phone);
	cout << "Enter AccountBalance?";
	cin >> Client.AccountBalance;
	return Client;
}
string stClientToString(stClient Client, char Seperator1 = '/',char Sperator2 = '/') {
	string stClientRecord = "";
	stClientRecord += Client.AccountNumber + Seperator1 + Sperator2;
	stClientRecord += Client.PinCode + Seperator1 + Sperator2;
	stClientRecord += Client.Name + Seperator1 + Sperator2;
	stClientRecord += Client.Phone + Seperator1 + Sperator2;
	stClientRecord += to_string(Client.AccountBalance);
	return stClientRecord;
}
void AddNewClient() {
	stClient Client;
	Client = ReadNewClient();
	AddDataToFile(ClientFile, stClientToString(Client));
}
void AddClients() {
	string answer = "";
	do {
		system("cls");
		cout << "Addin New Client:\n\n";

		AddNewClient();
		cout << "Client Added Successfully, Do you want to add more client [yes] or [no] ? ";
		cin >> answer;

	} while (CheckChar(answer) == "yes");
}
void FinishAddClients() {
	cout << "\n-----------------------------------\n";  
	cout << "\tAdd New Clients Screen"; 
	cout << "\n-----------------------------------\n";
	AddClients();
}

string PrintNumberWithPoint(double num,char sperator) {
	string Nnumber = "";
	string Nnumber2 = "";
	int counter = 0;
	string number = to_string(long(num));
	for (int i = size(number) - 1; i >= 0; i--) {
		Nnumber += number[i];
		counter++;
		if (counter == 3 && i != 0) {
			Nnumber += sperator;
			counter = 0;
		}
	}
	for (int i = size(Nnumber) - 1; i >= 0; i--) {
		Nnumber2 += Nnumber[i];
	}

	return Nnumber2;
}
string PhoneWithUnderScore(string number) {
	string Nnumber = "";
	string Nnumber2 = "";
	int counter = 0;
	int roll = 1;
	for (int i = size(number) - 1; i >= 0; i--) {
		Nnumber += number[i];
		counter++;
		if (counter == 3 && roll < 3 && i != 0) {
			Nnumber += "-";
			roll++;
			counter = 0;
		}
	}
	for (int i = size(Nnumber) - 1; i >= 0; i--) {
		Nnumber2 += Nnumber[i];
	}
	return Nnumber2;
}
bool DeletClientFromVector(vector<stClient>& vClient, string NumberAccount) {
	for (stClient& a : vClient) {
		if (a.AccountNumber == NumberAccount)
		{
			a.MarkForDelete = true;
			return  true;
		}
	}
	return false;
}
vector<stClient> DeletClientFromFile(string FileName, vector<stClient>& vClients) {
	fstream File;
	File.open(FileName, ios::out);
	string DataClient;
	if (File.is_open()) {
		for (stClient c : vClients) {
			if (c.MarkForDelete == false) {
				DataClient = stClientToString(c);
				File << DataClient << endl;
			}
		}
		File.close();
	}
	return vClients;
}
bool SearchClient(string NumberAccount, stClient& Client, vector<stClient> vClients) {
	for (stClient& a : vClients) {
		if (a.AccountNumber == NumberAccount)
		{
			Client = a;
			return true;
		}
	}
	return false;
}
void PrintClientRecord(stClient Client) {
	cout << "\n\nThe following is the extracted client record:\n";
	cout << "\nAccout Number  : " << Client.AccountNumber;
	cout << "\nPin Code       : " << Client.PinCode;
	cout << "\nName           : " << Client.Name;
	cout << "\nPhone          : " << PhoneWithUnderScore(Client.Phone);
	cout << "\nAccount Balance: " << PrintNumberWithPoint(Client.AccountBalance,',');

}
vector<stClient> ReadDataFromFileAndAddtoVector(string FileName) {
	vector<stClient> vClient;
	fstream File;
	File.open(FileName, ios::in);
	if (File.is_open()) {
		string Line;
		stClient Client;
		while (getline(File, Line)) {
			Client = stClientToVector(Line, '/', '/');
			if (Client.AccountNumber != "")
				vClient.push_back(Client);
		}
		File.close();
	}
	return vClient;
}
string ReadString(string massage) {
	string word;
	cout << massage << endl;
	getline(cin >> ws, word);
	return word;
}
bool Delet(string NumberAccount, vector<stClient>& vClient) {
	if (!CheckAccessPermission(enMainMenuePermissions::pManageUsers)) {
		ShowAccessDeniedMessage();
		GoBackToMenue();
		return;
	}
	stClient Client;
	string answer = "";
	if (SearchClient(NumberAccount, Client, vClient)) {
		PrintClientRecord(Client);
		cout << "\n\nAre you sure you want delete this client? [Yes] or [No]? ";
		cin >> answer;
		if (CheckChar(answer) == "yes")
		{
			DeletClientFromVector(vClient, NumberAccount);
			DeletClientFromFile(ClientFile, vClient);
			vClient = ReadDataFromFileAndAddtoVector(ClientFile);
			cout << "\n\nClient Deleted successfully.";
			return true;
		}
	}
	else
		cout << "\nClient with Account Number  (is Not Found!";
	return false;
}
void FinishDelet() {


	cout << "\n-----------------------------------\n";   
	cout << "\tDelete Client Screen";   
	cout << "\n-----------------------------------\n";
	vector<stClient> vClient = ReadDataFromFileAndAddtoVector(ClientFile);
	string AccountNumber = ReadString("Enter Account Number");
	Delet(AccountNumber, vClient);
}

string CheckSperator(char sperator, string word) {
	string Nword = "";
	for (int i = 0; i < size(word); i++) {
		if (word[i] != sperator)
			Nword += word[i];
	}
	return Nword;
}
void PrintClientTable(stClient Client) {
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(35) << left << Client.Name;
	cout << "| " << setw(15) << left << PhoneWithUnderScore(CheckSperator('-', Client.Phone));
	cout << "| " << setw(15) << left << PrintNumberWithPoint(Client.AccountBalance,',');
}

void ShowAccessDeniedMessage() {
	cout << "\n------------------------------------\n";
	cout << "Access Denied, \nYou dont Have Permission To Do this,\nPlease Conact Your Admin."; 
	cout << "\n------------------------------------\n";
}

bool CheckAccessPermission(enMainMenuePermissions Permission) {
	if (CurrentUser.Permissions == enMainMenuePermissions::eAll)
		return true;
	if ((Permission & CurrentUser.Permissions) == Permission)
		return true;
	else
		return false;
}

void PrintAllClientData(vector<stClient> vClients) {

	if (!CheckAccessPermission(enMainMenuePermissions::pListClients)) {
		ShowAccessDeniedMessage();
		return;
	}
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(35) << "Client Name";
	cout << "| " << left << setw(15) << "Phone";
	cout << "| " << left << setw(15) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	if (vClients.size() == 0)
		cout << "\t\t\t\tNo Clients Available In the System!";
	else
	{
		for (stClient& Client : vClients) {
			PrintClientTable(Client);
			cout << endl;
		}
	}
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

}
void FinishPrintAllClientData() {
	vector<stClient> vClients = ReadDataFromFileAndAddtoVector(ClientFile);
	PrintAllClientData(vClients);
}


stClient ReadUpdateClient(string AccountNumber) {
	stClient Client;
	Client.AccountNumber = AccountNumber;
	cout << "\n\nENter PinCode? ";
	getline(cin >> ws, Client.PinCode);
	cout << "Enter Name ? ";
	getline(cin, Client.Name);
	cout << "Enter Phone? ";
	getline(cin, Client.Phone);
	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;
	return Client;
}
bool UpdateClient(string AccountNumber, vector<stClient>& vClients) {
	stClient Client;
	string answer = "yes";
	if (SearchClient(AccountNumber, Client, vClients)) {
		PrintClientRecord(Client);
		cout << "\n\nAre you sure you want update this client? [Yes] or [No] ";
		cin >> answer;
		if (CheckChar(answer) == "yes") {
			for (stClient& C : vClients) {
				if (C.AccountNumber == AccountNumber) {
					C = ReadUpdateClient(AccountNumber);
					break;
				}
			}
			DeletClientFromFile(ClientFile, vClients);
			cout << "\n\nClient Updated successfully.";
			return  true;
		}
	}
	else {
		cout << "\nClient with Account Number (is Not Found!)";
		return false;
	}
}
void FinishUpdateClient() {
	cout << "\n-----------------------------------\n";
	cout << "\tUpdate Client Info Screen";  
	cout << "\n-----------------------------------\n";
	vector<stClient> vClient = ReadDataFromFileAndAddtoVector(ClientFile);
	string AccountNumber = ReadString("Enter Account Number ");
	UpdateClient(AccountNumber, vClient);
}
void FinishFindClientPrint() {
	cout << "\n-----------------------------------\n"; 
	cout << "\tFind Client Screen";
	cout << "\n-----------------------------------\n";

	vector<stClient> vClient = ReadDataFromFileAndAddtoVector(ClientFile);
	stClient Client;
	string AccountNumber = ReadString("Enter Account Number");
	if (SearchClient(AccountNumber, Client, vClient))
	{
		PrintClientRecord(Client);
	}
	else
		cout << "\nClient with Account Number [" << AccountNumber << "] is not found!";

}

void FinishEnd() {
	cout << "\n-----------------------------------\n";  
	cout << "\tProgram Ends :-)";   
	cout << "\n-----------------------------------\n";
}


bool AddBalanceToAccount(string AccountNumber,vector<stClient> &vClient,double AddMony) {
	string answer = "";
	cout << "\n\nAre you sure you want perfrom this transaction? [Yes] or [No]? ";
	cin >> answer;
	if (CheckChar(answer) == "yes") {
		for (stClient &C : vClient) {
			if (C.AccountNumber == AccountNumber) {
				C.AccountBalance += AddMony;
				DeletClientFromFile(ClientFile, vClient);
				cout << "\n\nDone Successfully. New balance is : " << C.AccountBalance;
				return true;
			}
		}
		return false;
	}
}
void FinishAddBalance() {
	cout << "\n-----------------------------------\n";   
	cout << "\tDeposit Screen";  
	cout << "\n-----------------------------------\n";
	
	stClient Client;
	vector<stClient> vClient = ReadDataFromFileAndAddtoVector(ClientFile);
	string AccountNumber = ReadString("Enter Account Number");
	while (!SearchClient(AccountNumber, Client, vClient)) {
		cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
		AccountNumber = ReadString("Enter Account Number again");
	}
	PrintClientRecord(Client);
	double mony = 0;
	cout << "\nPlease enter withdraw amount? ";
	cin >> mony;
	AddBalanceToAccount(AccountNumber, vClient, mony);

}

void FinishWithdrawToBalance() {
	cout << "\n-----------------------------------\n";  
	cout << "\tWithdraw Screen";  
	cout << "\n-----------------------------------\n";
	stClient Client;
	vector<stClient> vClient = ReadDataFromFileAndAddtoVector(ClientFile);
	string AccountNumber = ReadString("Enter Account Number");
	while (!SearchClient(AccountNumber, Client, vClient)) {
		cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
		AccountNumber = ReadString("Enter Account Number again");
	}
	PrintClientRecord(Client);
	double mony = 0;
	cout << "\nPlease enter withdraw amount? ";
	cin >> mony;
	while (mony > Client.AccountBalance) {
		cout << "\nAmount Exceeds the balance, you can withdraw up to : " << Client.AccountBalance << endl;  
		cout << "Please enter another amount? "; 
		cin >> mony;
	}
	AddBalanceToAccount(AccountNumber, vClient, mony * -1);
}

void PrintClientRecordBalance(stClient Client) {
	cout << "| " << setw(15) << left << Client.AccountNumber;   
	cout << "| " << setw(40) << left << Client.Name;    
	cout << "| " << setw(12) << left << PrintNumberWithPoint(Client.AccountBalance, ',');
}
void PrintTotalBalances() {
	vector<stClient> vClients = ReadDataFromFileAndAddtoVector(ClientFile);
	cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s).";  
	cout << "\n_______________________________________________________";  
	cout << "_________________________________________\n" << endl; 
	cout << "| " << left << setw(15) << "Accout Number";  
	cout << "| " << left << setw(40) << "Client Name";  
	cout << "| " << left << setw(12) << "Balance";   
	cout << "\n_______________________________________________________";  
	cout << "_________________________________________\n" << endl; 
	double TotalBalances = 0;
	if (vClients.size() == 0)    
		cout << "\t\t\t\tNo Clients Available In the System!";
	else
	{
		for (stClient Client : vClients) {
			PrintClientRecordBalance(Client);
			TotalBalances += Client.AccountBalance;
			cout << endl;
		}
	}
	cout << "\n_______________________________________________________";  
	cout << "_________________________________________\n" << endl;  
	cout << "\t\t\t\t\t   Total Balances = " << TotalBalances;

}

short ReadChoiceTransactionMenu() {
	short Choice = 0;
	do {
		cout << "Choose what do you want to do ? [1 to 4]? ";
		cin >> Choice;
		if (Choice < 1 || Choice > 4) {
			cout << "Enter Error, You Enter : " << Choice << endl;
		}

	} while (Choice < 1 || Choice > 4);
	return Choice;
}
void GoBackToTransactionMenu() {
	cout << "\n\nPress any key to go back to Transactions Menue...";
	system("pause>0");
	PrintTransactionScreen();
}
void NumberToEnumTransaction(enTransactionMenuOptions Options) {
	switch (Options) {
	case enTransactionMenuOptions::eDeposit: {
		system("cls");
		FinishAddBalance();
		GoBackToTransactionMenu();
		break;
	}
	case enTransactionMenuOptions::eWithdraw: {
		system("cls");
		FinishWithdrawToBalance();
		GoBackToTransactionMenu();
		break;
	}
	case enTransactionMenuOptions::eShowTotalBalance: {
		system("cls");
		PrintTotalBalances();
		GoBackToTransactionMenu();
		break;
	}
	case enTransactionMenuOptions::eShowMainMenue: {
		PrintMenuScreen();
		break;
	}
	}
}
void PrintTransactionScreen() {
	system("cls");    
	cout << "===========================================\n";  
	cout << "\t\tTransactions Menue Screen\n";    
	cout << "===========================================\n";
	cout << "\t[1] Deposit.\n";   
	cout << "\t[2] Withdraw.\n";  
	cout << "\t[3] Total Balances.\n";  
	cout << "\t[4] Main Menue.\n";   
	cout << "===========================================\n";
	NumberToEnumTransaction(enTransactionMenuOptions(ReadChoiceTransactionMenu()));
}

short ReadChoiceMenu() {
	short Choice = 0;
	do {
		cout << "Choose what do you want to do ? [1 to 8]? ";
		cin >> Choice;
		if (Choice < 1 || Choice > 8) {
			cout << "Enter Error, You Enter : " << Choice << endl;
		}

	} while (Choice < 1 || Choice > 8);
	return Choice;
}
void GoBackToMenue() {
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	PrintMenuScreen();
}
void NumberToEnum(enMenuOptions UserOption) {
	switch (UserOption) {
	case enMenuOptions::eListClients: {
		system("cls");
		FinishPrintAllClientData();
		GoBackToMenue();
		break;
	}
	case enMenuOptions::eAddNewClient: {
		system("cls");
		FinishAddClients();
		GoBackToMenue();
		break;
	}
	case enMenuOptions::eDeletClient: {
		system("cls");
		FinishDelet();
		GoBackToMenue();
		break;
	}
	case enMenuOptions::eUpdateClient: {
		system("cls");
		FinishUpdateClient();
		GoBackToMenue();
		break;
	}
	case enMenuOptions::eFindClient: {
		system("cls");
		FinishFindClientPrint();
		GoBackToMenue();
		break;
	}
	case enMenuOptions::eShowTransactionsMenu: {
		system("cls");
		PrintTransactionScreen();
		break;
	}
	case enMenuOptions::eManageUsers:
		system("cls");
		ShowManageUsersMenue();
		break;
	case enMenuOptions::eExit:
		system("cls");
		Login();
		GoBackToMenue();
		break;
	}
	
}
void PrintMenuScreen() {
	system("cls");
	cout << "===========================================\n"; 
	cout << "\t\tMain Menue Screen\n"; 
	cout << "===========================================\n";  
	cout << "\t[1] Show Client List.\n";  
	cout << "\t[2] Add New Client.\n";  
	cout << "\t[3] Delete Client.\n";  
	cout << "\t[4] Update Client Info.\n"; 
	cout << "\t[5] Find Client.\n";   
	cout << "\t[6] Transactions.\n"; 
	cout << "\t[7] Manage Users.\n";
	cout << "\t[8] Logout.\n";   
	cout << "===========================================\n";
	NumberToEnum(enMenuOptions(ReadChoiceMenu()));
}

//Bank sesion two

stUser ConvertUserLinetoRecord(string word, char Sperator1, char Sperator2) {
	stUser User;
	vector<string> vUserData; 
	WordToVector(word, vUserData, Sperator1, Sperator2);
	if (vUserData.size() < 2) {
		User.UserName = "";
		User.Password = "";
		User.Permissions = 0;
		return User;
	}
	User.UserName = vUserData[0];   
	User.Password = vUserData[1]; 
	User.Permissions = stoi(vUserData[2]);
	return User; 
}
vector <stUser> LoadUsersDataFromFile(string FileName) {
	vector <stUser> vUsers; 
	fstream MyFile;   
	MyFile.open(FileName, ios::in);
	if (MyFile.is_open()) {
		string Line; 
		stUser User; 
		while (getline(MyFile, Line)) {
			User = ConvertUserLinetoRecord(Line,'/','/');
			vUsers.push_back(User);  
		}     
		MyFile.close();
	}
	return vUsers;
}


short ReadManageUsersMenueOption() { 

	short Choice = 0;
	do {
		cout << "Choose what do you want to do ? [1 to 6]? ";
		cin >> Choice;
		if (Choice < 1 || Choice > 6) {
			cout << "Enter Error, You Enter : " << Choice << endl;
		}

	} while (Choice < 1 || Choice > 6);
	return Choice;
}

void PrintUserRecordLine(stUser User) {
	cout << "| " << setw(15) << left << User.UserName;
	cout << "| " << setw(10) << left << User.Password;
	cout << "| " << setw(40) << left << User.Permissions;
}

void ShowAllUsersScreen() { 
	vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName); 
	cout << "\n\t\t\t\t\tUsers List (" << vUsers.size() << ") User(s).";
	cout << "\n_______________________________________________________";  
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "User Name"; 
	cout << "| " << left << setw(10) << "Password";
	cout << "| " << left << setw(40) << "Permissions"; 
	cout << "\n_______________________________________________________";  
	cout << "_________________________________________\n" << endl;
	if (vUsers.size() == 0)    
		cout << "\t\t\t\tNo Users Available In the System!";
	else
		for(stUser User : vUsers) { 
			PrintUserRecordLine(User);    
			cout << endl;
		}    
	cout << "\n_______________________________________________________"; 
	cout << "_________________________________________\n" << endl;
}

void ShowListUsersScreen() { 
	ShowAllUsersScreen(); 
}

void GoBackToManageUsersMenue() {
	cout << "\n\nPress any key to go back to Transactions Menue...";  
	system("pause>0"); 
	ShowManageUsersMenue();
}



bool UserExistsByUsername(string Username, string FileName) {
	fstream MyFile;  
	MyFile.open(FileName, ios::in);
	if (MyFile.is_open()) {
		string Line;
		stUser User;
		while (getline(MyFile, Line))         {
			User = ConvertUserLinetoRecord(Line,'/','/');
			if (User.UserName == Username)             {   
				MyFile.close(); return true;  
			}     
		}      
		MyFile.close(); 
	} return false; 
}

int ReadPermissionsToSet() {
	int Permissions = 0;
	char Answer = 'n';
	cout << "\nDo you want to give full access? y/n? ";
	cin >> Answer; if (Answer == 'y' || Answer == 'Y') {
		return -1;
	}
	cout << "\nDo you want to give access to : \n "; 
	cout << "\nShow Client List? y/n? ";
	cin >> Answer; 
	if (Answer == 'y' || Answer == 'Y') {
		Permissions += enMainMenuePermissions::pListClients;
	}
	cout << "\nAdd New Client? y/n? ";  
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y') {
		Permissions += enMainMenuePermissions::pAddNewClient;
	}   
	cout << "\nDelete Client? y/n? "; 
	cin >> Answer; if (Answer == 'y' || Answer == 'Y') { 
		Permissions += enMainMenuePermissions::pDeleteClient;
	}   
	cout << "\nUpdate Client? y/n? ";   
	cin >> Answer; 
	if (Answer == 'y' || Answer == 'Y') {
		Permissions += enMainMenuePermissions::pUpdateClients;
	}    
	cout << "\nFind Client? y/n? "; 
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y') {
		Permissions += enMainMenuePermissions::pFindClient;
	}    
	cout << "\nTransactions? y/n? ";  
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y') {
		Permissions += enMainMenuePermissions::pTranactions;
	}
	cout << "\nManage Users? y/n? ";   
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y') {
		Permissions += enMainMenuePermissions::pManageUsers;
	} 
	return Permissions;
}

stUser ReadNewUser() {
	stUser User;
	cout << "Enter Username? ";
	// Usage of std::ws will extract allthe whitespace character   
	getline(cin >> ws, User.UserName);
	while (UserExistsByUsername(User.UserName, UsersFileName))
	{      
		cout << "\nUser with [" << User.UserName << "] already exists, Enter another Username? ";
		getline(cin >> ws, User.UserName); 
	}     cout << "Enter Password? ";  
	getline(cin, User.Password);   
	User.Permissions = ReadPermissionsToSet();
	return User;
}


string ConvertUserRecordToLine(stUser User, char Seperator1 = '/', char Sperator2 = '/') {
	string stClientRecord = "";   
	stClientRecord += User.UserName + Seperator1 + Sperator2;
	stClientRecord += User.Password + Seperator1 + Sperator2;
	stClientRecord += to_string(User.Permissions); 
	return stClientRecord; 
}

void AddNewUser() {
	stUser User;
	User = ReadNewUser(); 
	AddDataToFile(UsersFileName, ConvertUserRecordToLine(User));
}

void AddNewUsers() {
	char AddMore = 'Y';
	do { //system("cls"); 
		cout << "Adding New User:\n\n";     
		AddNewUser();    
		cout << "\nUser Added Successfully, do you want to add more Users? Y/N? ";  
		cin >> AddMore;  
	} while (toupper(AddMore) == 'Y');
}

string ReadUserName() {
	string Username = "";    
	cout << "\nPlease enter Username? ";   
	cin >> Username;
	return Username;
}

bool FindUserByUsername(string Username, vector <stUser> vUsers, stUser& User) {
	for (stUser U : vUsers) { 
		if (U.UserName == Username) { 
			User = U;
			return true; 
		}
	} 
	return false;
}

void PrintUserCard(stUser User) { 
	cout << "\nThe following are the user details:\n"; 
	cout << "-----------------------------------"; 
	cout << "\nUsername    : " << User.UserName; 
	cout << "\nPassword    : " << User.Password; 
	cout << "\nPermissions : " << User.Permissions; 
	cout << "\n-----------------------------------\n";
}

bool MarkUserForDeleteByUsername(string Username, vector <stUser>& vUsers) {
	for (stUser& U : vUsers) {
		if (U.UserName == Username) {
			U.MarkForDelete = true; 
			return true;
		} 
	} 
	return false; }

vector <stUser> SaveUsersDataToFile(string FileName, vector<stUser> vUsers) {
	fstream MyFile; 
	MyFile.open(FileName, ios::out);
	//overwrite
	string DataLine;
	if (MyFile.is_open())     { 
		for (stUser U : vUsers)         { 
			if (U.MarkForDelete == false)             {
				//we only write records that are not marked for delete.
				DataLine = ConvertUserRecordToLine(U);
				MyFile << DataLine << endl; 
			}    
		}    
		MyFile.close(); 
	} 
	return vUsers;
}

bool DeleteUserByUsername(string Username, vector <stUser>& vUsers) {
	if (Username == "Admin") {
		cout << "\n\nYou cannot Delete This User.";
		return false; 
	} 
	stUser User;
	char Answer = 'n'; 
	if (FindUserByUsername(Username, vUsers, User)) {
		PrintUserCard(User);
		cout << "\n\nAre you sure you want delete this User? y/n ? ";
		cin >> Answer; 
		if (Answer == 'y' || Answer == 'Y') {
			MarkUserForDeleteByUsername(Username, vUsers); 
			SaveUsersDataToFile(UsersFileName, vUsers);
			//Refresh Clients
			vUsers = LoadUsersDataFromFile(UsersFileName);
			cout << "\n\nUser Deleted Successfully.";
			return true;  
		} 
	} 
	else 
	{  
		cout << "\nUser with Username (" << Username << ") is Not Found!";
		return false;  
	}
}

void ShowDeleteUserScreen() {
	cout << "\n-----------------------------------\n";   
	cout << "\tDelete Users Screen";   
	cout << "\n-----------------------------------\n";
	vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
	string Username = ReadUserName();   
	DeleteUserByUsername(Username, vUsers);
}

void ShowAddNewUserScreen() { 
	cout << "\n-----------------------------------\n"; 
	cout << "\tAdd New User Screen";  
	cout << "\n-----------------------------------\n";  
	AddNewUsers();
}

stUser ChangeUserRecord(string Username) {
	stUser User;
	User.UserName = Username;
	cout << "\n\nEnter Password? "; 
	getline(cin >> ws, User.Password);  
	User.Permissions = ReadPermissionsToSet();
	return User;
}

bool UpdateUserByUsername(string Username, vector <stUser>& vUsers) { 
	stUser User;
	char Answer = 'n'; 
	if (FindUserByUsername(Username, vUsers, User)) {
		PrintUserCard(User);
		cout << "\n\nAre you sure you want update this User? y/n ? "; 
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y') {
			for (stUser& U : vUsers) { 
				if (U.UserName == Username) {
					U = ChangeUserRecord(Username); break; 
				}
			}  
			SaveUsersDataToFile(UsersFileName, vUsers);
			cout << "\n\nUser Updated Successfully."; 
			return true;
		} 
	}
	else { cout << "\nUser with Account Number (" << Username << ") is Not Found!";
	return false;
	} 
}

void ShowUpdateUserScreen() {
	cout << "\n-----------------------------------\n";  
	cout << "\tUpdate Users Screen"; 
	cout << "\n-----------------------------------\n";
	vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
	string Username = ReadUserName();  
	UpdateUserByUsername(Username, vUsers);
}

void ShowFindUserScreen() {
	cout << "\n-----------------------------------\n"; 
	cout << "\tFind User Screen"; 
	cout << "\n-----------------------------------\n";
	vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
	stUser User;
	string Username = ReadUserName();
	if (FindUserByUsername(Username, vUsers, User)) 
		PrintUserCard(User); 
	else     
		cout << "\nUser with Username [" << Username << "] is not found!";
}

void PerfromManageUsersMenueOption(enManageUsersMenueOptions ManageUsersMenueOption) {
	switch (ManageUsersMenueOption) {
		case enManageUsersMenueOptions::eListUsers:
		{     
			system("cls"); 
			ShowListUsersScreen();
			GoBackToManageUsersMenue();
			break; 
		}
		case enManageUsersMenueOptions::eAddNewUser :
		{        
			system("cls");   
			ShowAddNewUserScreen(); 
			GoBackToManageUsersMenue();
			break;    
		} 
		case enManageUsersMenueOptions::eDeleteUser :
		{        
			system("cls");    
			ShowDeleteUserScreen();
			GoBackToManageUsersMenue();
			break;   
		} 
		case enManageUsersMenueOptions::eUpdateUser :
		{       
			system("cls");     
			ShowUpdateUserScreen();  
			GoBackToManageUsersMenue();
			break;   
		} 
		case enManageUsersMenueOptions::eFindUser :
		{    
			system("cls");  
			ShowFindUserScreen(); 
			GoBackToManageUsersMenue();
			break;   
		}
		case enManageUsersMenueOptions::eMainMenue: 
		{
			PrintMenuScreen();
		}
	}
}

void ShowManageUsersMenue() {
	if (!CheckAccessPermission(enMainMenuePermissions::pManageUsers)) {
		ShowAccessDeniedMessage();
		GoBackToMenue();
		return;
	}
	system("cls");
	cout << "===========================================\n";  
	cout << "\t\tManage Users Menue Screen\n";  
	cout << "===========================================\n";
	cout << "\t[1] List Users.\n";   
	cout << "\t[2] Add New User.\n";
	cout << "\t[3] Delete User.\n"; 
	cout << "\t[4] Update User.\n"; 
	cout << "\t[5] Find User.\n";  
	cout << "\t[6] Main Menue.\n";  
	cout << "===========================================\n";

	PerfromManageUsersMenueOption((enManageUsersMenueOptions)ReadManageUsersMenueOption());
}


bool FindUserByUsernameAndPassword(string Username, string Password, stUser& User) {
 
	vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);

 for (stUser U : vUsers) {
	 if (U.UserName == Username && U.Password == Password) {
		 User = U;
		 return true;
	 }
 }
 return false;
}

bool  LoadUserInfo(string Username, string Password) {
	if (FindUserByUsernameAndPassword(Username, Password, CurrentUser))
		return true; 
	else 
		return false;
}




void Login() { 
	bool LoginFaild = false;

	string Username, Password;
	do { 
		system("cls");
		cout << "\n---------------------------------\n"; 
		cout << "\tLogin Screen";  
		cout << "\n---------------------------------\n";

		if (LoginFaild) {
			cout << "Invlaid Username/Password!\n"; 
		}       

		cout << "Enter Username? "; 
		cin >> Username;     
		cout << "Enter Password? ";  
		cin >> Password;

		LoginFaild = !LoadUserInfo(Username, Password);
	} while (LoginFaild);  

	PrintMenuScreen();
}


int main() {
	Login();

	system("pause>0");
	return 0;
}