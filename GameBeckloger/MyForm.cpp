#pragma once
#include "MyForm.h"
#include <windows.h>
#include <ShellAPI.h>
#include <thread>
#include <fstream>
#include <msclr/marshal.h>
#include <string>
#include <vector>
#include "func.h"
#include "resource.h"
#include "parser.h"
#include "DBcommand.h"


using  namespace System;
using  namespace System::Windows::Forms;
using  namespace System::Data::OleDb;
//Ws2_32.lib
//Crypt32.lib
//Wldap32.lib; Normaliz.lib;




String^ GameManager::MyForm::GetLink(String^ DBName, String^ id)
{
	String^ url = "";
	String^ connectionString = "provider=Microsoft.Jet.OLEDB.4.0;Data Source = " + DBName;
	OleDbConnection^ dbConnection = gcnew OleDbConnection(connectionString);

	dbConnection->Open();
	String^ query = "SELECT URL FROM [MyBD] WHERE ID = " + id;
	OleDbCommand^ dbComand = gcnew OleDbCommand(query, dbConnection);
	OleDbDataReader^ dbReader = dbComand->ExecuteReader();//÷èòàþ äàííûå
	if (dbReader->HasRows == false) {
		MessageBox::Show("data reading error!", "Error!", MessageBoxButtons::OK, MessageBoxIcon::Error);
	}
	else {
		while (dbReader->Read()) {
			url = dbReader["URL"]->ToString();
		}
	}
	dbReader->Close();
	dbConnection->Close();
	return url;
}



void GameManager::MyForm::readDB(String^ DBName)
{
	String^ connectionString = "provider=Microsoft.Jet.OLEDB.4.0;Data Source = " + DBName;
	OleDbConnection^ dbConnection = gcnew OleDbConnection(connectionString);
	
	dbConnection->Open();
	String^ query = "SELECT * FROM [MyBD] ";
	OleDbCommand^ dbComand = gcnew OleDbCommand(query, dbConnection);
	OleDbDataReader^ dbReader = dbComand->ExecuteReader();

	if (dbReader->HasRows == false) {
		MessageBox::Show("data reading error!", "Error!", MessageBoxButtons::OK, MessageBoxIcon::Error);
		return;
	}
	else {

		while (dbReader->Read()) {
			dataGridView1->Rows->Add(dbReader["Id"], dbReader["Game"], dbReader["Cost"], dbReader["SteamRate"], dbReader["Metascore"], dbReader["Userscore"],  dbReader["Lmain"], dbReader["Lall"], dbReader["AddDate"], dbReader["refData"]);
		}
	}
	dbReader->Close();
	dbConnection->Close();
    	saveBD(ConvertToString(DBName));
	return;
}





System::Void GameManager::MyForm::buttonDell_Click(System::Object^ sender, System::EventArgs^ e)
{
	int selectedRowIndex = -1;
	if (dataGridView1->SelectedRows->Count == 0 && dataGridView1->SelectedCells->Count == 1) {
		selectedRowIndex = dataGridView1->SelectedCells[0]->RowIndex;
	}
	else if (dataGridView1->SelectedRows->Count != 1) {
		MessageBox::Show("âûáåðèòå îäíó ñòðîêó!", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
		return;
	}
	
	if (dataGridView1->Rows[selectedRowIndex]->Cells[0]->Value == nullptr)
	{
		MessageBox::Show("Âûáðàííàÿ âàìè ñòðîêà ïóñòà", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
		return;
	}

	String^ id = dataGridView1->Rows[selectedRowIndex]->Cells[0]->Value->ToString();

	if (deleteFromDB(getDB(),ConvertToString(id)))
		MessageBox::Show("×òî òî ïîøëî íå òàê!", "îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
	else {
		MessageBox::Show("Ñòðîêà óñïåøíî óäàëåíà!", "Ãîòîâî!", MessageBoxButtons::OK, MessageBoxIcon::Information);
		dataGridView1->Rows->RemoveAt(selectedRowIndex);
	}
	return System::Void();
}



System::Void GameManager::MyForm::buttonAdd_Click(System::Object^ sender, System::EventArgs^ e)
{
	if (!isOpen) {
		MessageBox::Show("Ñíà÷àëî îòêðîéòå ÁÄ!", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
		return;
	}
	String^ link = textBox1->Text;
	textBox1->Clear();
	std::string strlink = ConvertToString(link);

	if (strlink.find("https://store.steampowered.com/app/") == -1)
		MessageBox::Show("Íåâàëèäíàÿ ññûëêà Steam!", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
	else {
		vector<string> parseres = parseall(strlink);
		if (parseres[0] == "-1") {

			MessageBox::Show("Íåâàëèäíàÿ ññûëêà Steam, çàëîãèíüòåñü â Steam â áðàóçåðå ïî óìîë÷àíèþ è ïîâòîðèòå ïîïûòêó", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		if (parseres[0] == "-2") {

			MessageBox::Show("Íåïîëíàÿ ññûëêà Steam", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		int signal;
		try { 
			 signal = addtoDB(parseres, strlink, ConvertToString(curDB)); 


		}
		catch (OleDbException^ ex) // îáðàáîò÷èê èñêëþ÷åíèé òèïà const char*
		{
			MessageBox::Show("Äàííàÿ ñòðàíèöà óæå äîáàâëåíà", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		if (signal == 1) MessageBox::Show("×òî òî ïîøëî íå òàê!", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
		else MessageBox::Show("Äîáàâëåíî", "Ãîòîâî!", MessageBoxButtons::OK, MessageBoxIcon::Information);
		dataGridView1->Rows->Clear();
		readDB(curDB);
	}
	return;
}

System::Void GameManager::MyForm::buttonOpen_Click(System::Object^ sender, System::EventArgs^ e)
{
	if (!isOpen) {
		MessageBox::Show("Ñíà÷àëî îòêðîéòå ÁÄ!", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
		return;
	}
	int selectedrowindex = -1;
	if (dataGridView1->SelectedRows->Count == 0 && dataGridView1->SelectedCells->Count == 1) {
		 selectedrowindex = dataGridView1->SelectedCells[0]->RowIndex;
	}else if (dataGridView1->SelectedRows->Count != 1) {
		MessageBox::Show("âûáåðèòå îäíó ñòðîêó!", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
		return;
	}

	int index;


	if (selectedrowindex!=-1) {
		index = selectedrowindex;
	}else index = dataGridView1->SelectedRows[0]->Index;
	String^ id = dataGridView1->Rows[index]->Cells[0]->Value->ToString();
	String^ Surl = GetLink(curDB, id);
	msclr::interop::marshal_context oMarshalContext;

	//const char* Murl = oMarshalContext.marshal_as<const char*>(Surl);
	std::string url = "start ";

	std::string Murl = ConvertToString(Surl);
	url.append(Murl);
	if (url.find("store.steampowered.com") !=-1) {
		system(url.c_str());
	}
	else MessageBox::Show("Bad Steam link", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
	//ShellExecute(NULL, TEXT("open"), url, NULL, NULL, SW_SHOWNORMAL);
	return;
}

System::Void GameManager::MyForm::ToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
{

	String^ FileName = "";
	isOpen = 0;
	openFileDialogSearch->Filter = "MDB|*.mdb";
	if (openFileDialogSearch->ShowDialog() == Windows::Forms::DialogResult::OK) {
		FileName = openFileDialogSearch->FileName;
		dataGridView1->Rows->Clear();
		readDB(FileName);
		curDB = FileName;
		
	}
	isOpen = 1;
	return;

}

System::Void GameManager::MyForm::MyForm_Load(System::Object^ sender, System::EventArgs^ e)
{
	isOpen = 0;
	try {
		readDB(ConvertToString(getDB()));
		curDB = ConvertToString(getDB());
	}
	catch (OleDbException^ ex) {
		
		String^ errorMessages = "";
		
		for (int i = 0; i < ex->Errors->Count; i++)
		{
			errorMessages += "Index #" + i + "\n" +
				"Message: " + ex->Errors[i]->Message + "\n" +
				"NativeError: " + ex->Errors[i]->NativeError + "\n" +
				"Source: " + ex->Errors[i]->Source + "\n" +
				"SQLState: " + ex->Errors[i]->SQLState + "\n";
		}
		MessageBox::Show(errorMessages, "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
		return;
	}
	
	isOpen = 1;
	//MessageBox::Show("Íå óäàëîñü íàéòè myDB.mdb â äàííîé ïàïêå", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
	return;
}






System::Void GameManager::MyForm::CreateBD_Click(System::Object^ sender, System::EventArgs^ e)
{
	//TODO
	system("start https://github.com/Jaraxxxus/GameManager/raw/main/myDB.mdb");
	MessageBox::Show("Èñïîëüçóéòå ýòîò ôàéë êàê ÁÄ", "Èíôî!", MessageBoxButtons::OK, MessageBoxIcon::Information);

	String^ FileName = "";	
}

System::Void GameManager::MyForm::buttonrefresh_Click(System::Object^ sender, System::EventArgs^ e)
{
	if (!isOpen) {
		MessageBox::Show("Ñíà÷àëî îòêðîéòå ÁÄ!", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
		return;
	}

	int selectedrowindex = -1;
	if (dataGridView1->SelectedRows->Count == 0 && dataGridView1->SelectedCells->Count > 0) {
		selectedrowindex = dataGridView1->SelectedCells[0]->RowIndex;
	}
	else if (dataGridView1->SelectedRows->Count != 1) {
		MessageBox::Show("âûáåðèòå îäíó ñòðîêó!", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
		return;
	}

	int index;
	int signal;

	if (selectedrowindex != -1) {
		index = selectedrowindex;
	}
	else index = dataGridView1->SelectedRows[0]->Index;
	String^ id = dataGridView1->Rows[index]->Cells[0]->Value->ToString();
	String^ Surl = GetLink(curDB, id);
	string url = ConvertToString(Surl);
	vector<string> parseres = parseall(url);
	signal = updateDB(parseres, url, ConvertToString(curDB), ConvertToString(id));
	if (signal == 1) MessageBox::Show("×òî òî ïîøëî íå òàê!", "Îøèáêà!", MessageBoxButtons::OK, MessageBoxIcon::Error);
	else MessageBox::Show("Îáíîâëåíî", "Ãîòîâî!", MessageBoxButtons::OK, MessageBoxIcon::Information);
	dataGridView1->Rows->Clear();
	readDB(curDB);
}
