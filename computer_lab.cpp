#include <iostream> // for input and output
#include <string.h> // for string nanipulation
#include <cstring>  // the same as string.h but it has additional features
#include <conio.h>  // for getch()
#include <fstream>  //for file
#include <stdlib.h>  // for clearing screen
#include <iomanip>   //for output decoration
using namespace std;
struct Assistant
{
char Assistant_ID[8];
char Assistant_FName[20];
char Assistant_Lname[20];
char Assistant_Phone[20];
char Assistant_Lab[8];
char Department[20];	
}AS;
struct Computer
{
char Lab_no[8];
int No_Computer;
int no_dell_type;
int no_hp_type;
}new_computer;
struct 	Maintenance
{
char LAB_No[8];
char Assistant_id[8];
char Assistant_name[20];
int no_comp;
int dell;
int hp;	
}newRecord;
int k=0, u=0;
struct Schedule {
    char day[10];          
    char LAB_No[8];       
    char subject[30];      
    char time[10];        
    char instructor[30]; 
	int section; 
};
void Computer_delete(char search_lab[8], int no_comp, int no_dell, int no_hp);
void maintainance_add(char search_lab[8], char id[8], char name[20], int l);
void Coputer_insert(char lab[8]);
int check_user_existence(const char* user_id) {
    ifstream file("labassistant.txt");
    if (!file) {
        cerr << "Error opening file!\n";
        return 0; // Return 0 if file cannot be opened
    }

    Assistant assistant;
    while (file >> assistant.Assistant_ID >> assistant.Assistant_FName >> assistant.Assistant_Lname 
                >> assistant.Assistant_Phone >> assistant.Assistant_Lab >> assistant.Department) {
        if (strcmp(assistant.Assistant_ID, user_id) == 0) {
            file.close();
            return 1; // User found
        }
    }

    file.close();
    return 0; // User not found
}
int check_lab(const char* lab_no) {
    ifstream file("labassistant.txt");
    if (!file) {
        cerr << "Error opening file!\n";
        return 0; // Return 0 if file cannot be opened
    }

    Assistant assistant;
    while (file >> assistant.Assistant_ID >> assistant.Assistant_FName >> assistant.Assistant_Lname 
                >> assistant.Assistant_Phone >> assistant.Assistant_Lab >> assistant.Department) {
        if (strcmp(assistant.Assistant_Lab , lab_no) == 0) {
            file.close();
            return 1; // User found
        }
    }

    file.close();
    return 0; // User not found
}
void Add_assistant()
{
		ofstream data;
	data.open("labassistant.txt", ios::app);
if(data.fail())
{
	cerr<<"unable to open file";
}
else
{
	//char m;
	cout << "Enter assistant information carefully:\n";
    cin.ignore();// Clear input buffer
     cout<<" NOTE!: Assistant ID Cannot be Updated \n";
     enter:
     
   cout << "Enter Assistant ID: ";
   cin.getline(AS.Assistant_ID, sizeof(AS.Assistant_ID));
  if (check_user_existence(AS.Assistant_ID)) {
  	system("cls");
	  cout<<"!THIS ID IS ALREADY TAKEN. Please Try Again\n";
	  goto enter;
  }
  	 else {
    cout << "Enter Assistant First Name: ";
    cin.getline(AS.Assistant_FName, sizeof(AS.Assistant_FName));
    cout << "Enter Assistant Last Name: ";
    cin.getline(AS.Assistant_Lname, sizeof(AS.Assistant_Lname));
   cout << "Enter Assistant Phone Number: ";
    cin.getline(AS.Assistant_Phone, sizeof(AS.Assistant_Phone));
    look:
   cout << "Enter  Lab Number For Assistant: ";
    cin.getline(AS.Assistant_Lab, sizeof(AS.Assistant_Lab));
    if (check_lab(AS.Assistant_Lab)) {
  	system("cls");
	  cout<<"!THIS LAB IS ALREADY ASSIGNED TO ANOTHER ASSISTANT. Please Try Again\n";
	  goto look;
  }
  else
  {
	  
    cout << "Enter Department For Assistant: ";
    cin.getline(AS.Department, sizeof(AS.Department));
  data <<AS.Assistant_ID << " "
         << AS.Assistant_FName << " "
         << AS.Assistant_Lname << " "
         << AS.Assistant_Phone << " "
         << AS.Assistant_Lab << " "
         <<AS.Department << "\n";
  cout << " Assistant Regestered successfully.\n";
    data.close();
    int u=0;
    maintainance_add(AS.Assistant_Lab, AS.Assistant_ID , AS.Assistant_FName, u);
    Coputer_insert(AS.Assistant_Lab);
  }
    }
	}
	}

void Read_assistant()
{
		ifstream data;
	data.open("labassistant.txt", ios::app);
if(data.fail())
{
	cerr<<"unable to open file";
}
else
{ system("cls");
cout << "+----------+-----------------+-----------------+-----------------+----------+-------------------+\n";
    cout << "| ID       | FIRST NAME      | LAST NAME       | PHONE           | LAB No   | DEPARTMENT        |\n";
    cout << "+----------+-----------------+-----------------+-----------------+----------+-------------------+\n";

    while (data >> AS.Assistant_ID >> AS.Assistant_FName >> AS.Assistant_Lname 
                >> AS.Assistant_Phone >> AS.Assistant_Lab 
                >> AS.Department) {
               cout << "| " << std::left << std::setw(9) << AS.Assistant_ID << "| "
                  << std::setw(14) << AS.Assistant_FName << "  | "
                  << std::setw(15) << AS.Assistant_Lname << " | "
                  << std::setw(15) << AS.Assistant_Phone << " | "
                  << std::setw(9) << AS.Assistant_Lab << "| "
                  << std::setw(18) << AS.Department << "| \n";
    }

    cout << "+----------+-----------------+-----------------+-----------------+----------+-------------------+\n";
     data.close();
}	
}
void Search_assistant()
{
	ifstream data;
	data.open("labassistant.txt", ios::app);
if(data.fail())
{
	cerr<<"unable to open file";
}
else
{	
 char search_id[8];
    cout << "Enter Assistant ID To Search: ";
     cin.ignore();// Clear input buffer
    cin.getline(search_id, 8);
system("cls");
     bool found = false;
    while (data >> AS.Assistant_ID >> AS.Assistant_FName >> AS.Assistant_Lname 
                >> AS.Assistant_Phone >> AS.Assistant_Lab 
                >> AS.Department) {
        if (strcmp(AS.Assistant_ID, search_id) == 0) {
            cout << "\nRecord Found:\n";
            cout << "+----------+-----------------+-----------------+-----------------+----------+-------------------+\n";
            cout << "| ID       | FIRST NAME      | LAST NAME       | PHONE           | LAB No   | DEPARTMENT        |\n";
            cout << "+----------+-----------------+-----------------+-----------------+----------+-------------------+\n";
            cout << "| " << std::left << std::setw(9) << AS.Assistant_ID << "| "
                      << std::setw(14) << AS.Assistant_FName << "  | "
                      << std::setw(15) << AS.Assistant_Lname << " | "
                      << std::setw(15) << AS.Assistant_Phone << " | "
                      << std::setw(9) << AS.Assistant_Lab << "| "
                      << std::setw(18) << AS.Department << "| \n";
            cout << "+----------+-----------------+-----------------+-----------------+----------+-------------------+\n";
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "No Assistant Found with ID: " << search_id << "\n";
    }
    data.close();
}	
}
void Update_assistant()
{
		fstream data;
	data.open("labassistant.txt");
if(data.fail())
{
	cerr<<"unable to open file";
}
else
{
	 char search_id[8];
    cout << "Enter Assistant ID To Be Updated: ";
     cin.ignore();// Clear input buffer
    cin.getline(search_id, 8);

	 ofstream temp("temp.txt", ios::app);  // Create a temporary file
    bool found = false;

    while (data >> AS.Assistant_ID >> AS.Assistant_FName >> AS.Assistant_Lname 
                >> AS.Assistant_Phone >> AS.Assistant_Lab 
                >> AS.Department) {
        if (strcmp(AS.Assistant_ID, search_id) == 0) {
        	cout << "Now . Enter new details carefully:\n";
            cout << "Enter Assistant First Name: ";
            cin.getline(AS.Assistant_FName, sizeof(AS.Assistant_FName));
            cout << "Enter Assistant Last Name: ";
            cin.getline(AS.Assistant_Lname, sizeof(AS.Assistant_Lname));
            cout << "Enter Assistant Phone Number: ";
            cin.getline(AS.Assistant_Phone, sizeof(AS.Assistant_Phone));
            cout << "Enter Lab For Assistant: ";
            cin.getline(AS.Assistant_Lab, sizeof(AS.Assistant_Lab));
            cout << "Enter Department For Assistant: ";
            cin.getline(AS.Department, sizeof(AS.Department));
            found = true;
        }
             temp << AS.Assistant_ID << " " << AS.Assistant_FName << " "
             << AS.Assistant_Lname << " " << AS.Assistant_Phone << " "
             << AS.Assistant_Lab << " " << AS.Department << "\n";
    }
    data.close();
    temp.close();
    if (found) {
        remove("labassistant.txt");
        rename("temp.txt", "labassistant.txt");
        cout << " Assistant Record updated successfully.\n";
    } else {
        cout << "No Assistant Found With ID: " << search_id << "\n";
    }
}	
}
void Delete_assistant()
{
		ifstream data;
	data.open("labassistant.txt");
if(data.fail())
{
	cerr<<"unable to open file";
}
else
{
	 char search_id[8];
    cout << "Enter Assistant ID  To Delete: ";
    cin.ignore(); // Clear input buffer
    cin.getline(search_id, 8);
 ofstream temp("temp.txt");  // Create a temporary file
    bool found = false;

     while (data >> AS.Assistant_ID >> AS.Assistant_FName >> AS.Assistant_Lname 
                >> AS.Assistant_Phone >> AS.Assistant_Lab 
                >> AS.Department) {
        if (strcmp(AS.Assistant_ID, search_id) == 0) {
            found = true;
            continue; // Skip this record
        }

        temp << AS.Assistant_ID << " " << AS.Assistant_FName << " "
             << AS.Assistant_Lname << " " << AS.Assistant_Phone << " "
             << AS.Assistant_Lab << " " << AS.Department<< "\n";
    }
    data.close();
    temp.close();
    if (found) {
        remove("labassistant.txt");
        rename("temp.txt", "labassistant.txt");
        cout << " Assistant Record deleted successfully.\n";
    } else {
        cout << "No Assistant Found With ID: " << search_id << "\n";
    }
}
}
    //    END OF ASSISTANT TASKS
//**********************************************************************************************************************
void Coputer_insert(char lab[8])
{
	 ofstream data("computerlab.txt", ios::app);
    if (!data) {
        cerr << "Unable to open file.\n";
        return;
    }

    strcpy(new_computer.Lab_no, lab);
    new_computer.No_Computer=0;
    new_computer.no_dell_type=0;
    new_computer.no_hp_type=0;
   // Write new record to the file
    data << new_computer.Lab_no << " " << new_computer.No_Computer << " "
         << new_computer.no_dell_type << " " << new_computer.no_hp_type << "\n";
    data.close();
}
void Coputer_add(char search_lab[8])
{
	fstream data("computerlab.txt", ios::in | ios::out);
    if (!data) {
        cerr << "Unable to open file.\n";
        return;
    }
    ofstream temp("temp.txt");
    bool found = false;

    Computer comp;
    while (data >> comp.Lab_no >> comp.No_Computer >> comp.no_dell_type >> comp.no_hp_type) {
        if (strcmp(comp.Lab_no, search_lab) == 0) {
            cout << "Enter details To Add:\n";
            int additional_computers, additional_dell, additional_hp;
            cout << "How Many Of Them Are Dell Computers: ";
            cin >> additional_dell;
            cout << "How Many Of Them Are  HP Computers: ";
            cin >> additional_hp;
            additional_computers=additional_dell+additional_hp;

            comp.No_Computer += additional_computers;
            comp.no_dell_type += additional_dell;
            comp.no_hp_type += additional_hp;
            found = true;
        }
   // Write updated or unchanged record to the temporary file
        temp << comp.Lab_no << " " << comp.No_Computer << " "
             << comp.no_dell_type << " " << comp.no_hp_type << "\n";
    }

    data.close();
    temp.close();

    if (found) {
        remove("computerlab.txt"); // Delete original file
        rename("temp.txt", "computerlab.txt"); // Rename temporary file
        cout << "Computer Added successfully.\n";
    } else {
        remove("temp.txt"); // Delete temporary file if not used
        cout << "No record found for Lab Number: " << search_lab << "\n";
    }
}
void Coputer_search(char search_lab[8])
{
	 ifstream data("computerlab.txt");
    if (!data) {
        cerr << "Unable to open file.\n";
        return;
    }
    bool found = false;
    Computer comp;
    while (data >> comp.Lab_no >> comp.No_Computer >> comp.no_dell_type >> comp.no_hp_type) {
        if (strcmp(comp.Lab_no, search_lab) == 0) {
        	cout << "Computer Dta In Lab Room Number: " << comp.Lab_no << " Are:\n";
            cout << "\n==================================================:\n";
            cout << "Total Computers: " << comp.No_Computer << "\n";
            cout << "Dell Type Computers: " << comp.no_dell_type << "\n";
            cout << "HP Type Computers: " << comp.no_hp_type << "\n";
            cout << "\n==================================================:\n";
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "No record found for Lab Room Number: " << search_lab << "\n";
    }
    data.close();
    getch();
}
void Computer_delete(char search_lab[8], int c, int d, int h, int k)
{
	ifstream data("computerlab.txt");
    if (!data) {
        cerr << "Unable to open file.\n";
        return;
    }
strcpy(newRecord.LAB_No, search_lab);
    ofstream temp("temp.txt");
    bool found = false;
    Computer comp;
    int sub_computers, sub_dell, sub_hp;
     sub_computers=c;
     sub_dell=d;
     sub_hp=h;
	 //Validate the input to ensure we aren't subtracting more than available
    if (sub_computers < 0 || sub_dell < 0 || sub_hp < 0) {
        cerr << "Subtraction values must be positive.\n";
        return;
    }
   // Read each record from the original file
    while (data >> comp.Lab_no >> comp.No_Computer >> comp.no_dell_type >> comp.no_hp_type) {
        if (strcmp(comp.Lab_no, newRecord.LAB_No) == 0) {
            found = true; // Found the record to delete
           // Subtract the user-defined amounts from the corresponding fields
            if (comp.No_Computer >= sub_computers) {
                comp.No_Computer -= sub_computers; // Subtract from No_Computer
            } else {
                cout << "Not enough computers to subtract!.\n";
                comp.No_Computer = 0; // Set to zero if subtraction is larger than available
            }

            if (comp.no_dell_type >= sub_dell) {
                comp.no_dell_type -= sub_dell; // Subtract from Dell Type
            } else {
                cout << "Not enough Dell computers to delete!.\n";
                comp.no_dell_type = 0; // Set to zero if subtraction is larger than available
            }

            if (comp.no_hp_type >= sub_hp) {
                comp.no_hp_type -= sub_hp; // Subtract from HP Type
            } else {
                cout << "Not enough HP computers to sdelete!.\n";
                comp.no_hp_type = 0; // Set to zero if subtraction is larger than available
            }
}

        // Write the (modified or unmodified) record to the temporary file
        temp << comp.Lab_no << " " << comp.No_Computer << " "
             << comp.no_dell_type << " " << comp.no_hp_type << "\n";
    }

    data.close();
    temp.close();

    // Handle file replacement based on whether the record was found or not
    if (found) {
        remove("computerlab.txt"); // Delete original file
        rename("temp.txt", "computerlab.txt"); // Rename temporary file
        cout << "Computer Deleted Successfully.\n";
    } else {
        remove("temp.txt"); // Remove temp file if no record was deleted
        cout << "No record found for Lab Room Number: " << search_lab << "\n";
    }
}
void Coputer_display()
{
	 ifstream data("computerlab.txt");
    if (!data) {
        cerr << "Unable to open file.\n";
        return;
    }

    cout << "+---------+--------------------+-----------------+-------------+\n";
    cout << "| Lab No  | Total Computers    | Dell Computers  | HP Computers|\n";
    cout << "+---------+--------------------+-----------------+-------------+\n";

    Computer comp;
    while (data >> comp.Lab_no >> comp.No_Computer >> comp.no_dell_type >> comp.no_hp_type) {
        cout << "| " << std::left << std::setw(8) << comp.Lab_no << "| "
                  << setw(18) << comp.No_Computer << " | "
                  << setw(15) << comp.no_dell_type << " | "
                  << setw(12) << comp.no_hp_type << "|\n";
    }

    std::cout << "+---------+--------------------+-----------------+-------------+\n";
    data.close();
}
//================================================================================================
void maintainance_add(char search_lab[8], char id[8], char name[20], int l) {
    strcpy(newRecord.LAB_No, search_lab);
    strcpy( newRecord.Assistant_id, id);
    cin.ignore();
   strcpy( newRecord.Assistant_name, name);
    newRecord.no_comp=0;
    newRecord.dell=0;
    newRecord.hp=0;
    fstream file("maintenance.txt", ios::out | ios::app);
    if (!file) {
        cerr << "Error opening file!\n";
        return;
    }

    // Write new record as a line in the file
    file << newRecord.LAB_No << " "
         << newRecord.Assistant_id << " "
         << newRecord.Assistant_name << " "
         << newRecord.no_comp << " "
         << newRecord.dell << " "
         << newRecord.hp << "\n";

    if (file.fail()) {
        cerr << "Error !\n";
    } else {

    }

    file.close();
}
void maintainance_search(char search_lab[8]) {
    ifstream file("maintenance.txt");
    if (!file) {
        cerr << "Error opening file!\n";
        return;
    }

    Maintenance temp;
    bool found = false;

    // Read file line by line
    while (file >> temp.LAB_No >> temp.Assistant_id >> temp.Assistant_name
                >> temp.no_comp >> temp.dell >> temp.hp) {
        if (strcmp(temp.LAB_No, search_lab) == 0) {
            found = true;
            cout<<"---------------------------------------------------------\n";
            cout << "Lab Room Number: " << temp.LAB_No << "\n";
            cout << "Assistant ID: " << temp.Assistant_id << "\n";
            cout << "Assistant Name: " << temp.Assistant_name << "\n";
            cout << " Total Number Of Computers: " << temp.no_comp << "\n";
            cout << " Dell Computers: " << temp.dell << "\n";
            cout << "HP Computers: " << temp.hp << "\n";
            cout<<"---------------------------------------------------------\n";
            break;
        }
    }

    if (!found) {
        cout << "No record found for lab room number: " << search_lab << "\n";
    }

    file.close();
    getch();
}
void maintainance_update(char search_lab[8]) {
    ifstream file("maintenance.txt");
    ofstream tempFile("temp.txt");
    if (!file || !tempFile) {
        cerr << "Error opening file(s)!\n";
        return;
    }

    Maintenance temp;
    bool found = false;
    int c, d, h, k=0;
 system("cls");
    // Read file line by line and write to temp file
    while (file >> temp.LAB_No >> temp.Assistant_id >> temp.Assistant_name
                >> temp.no_comp >> temp.dell >> temp.hp) {
        if (strcmp(temp.LAB_No, search_lab) == 0) {
            found = true;

            int add_no_comp, add_dell, add_hp;
            cout << "Enter Data To Delete \n";
            cout << "How Many Of Computers Are Dell Type : ";
            cin >> add_dell;
            cout << "How Many Of Computers Are HP Type : ";
            cin >> add_hp;
            add_no_comp=add_dell+add_hp;

            // Increment the values in the record
            temp.no_comp += add_no_comp;
            temp.dell += add_dell;
            temp.hp += add_hp;
            c=add_no_comp;
    d=add_dell;
    h=add_hp; }

        // Write the (possibly updated) record to the temp file
        tempFile << temp.LAB_No << " "
                 << temp.Assistant_id << " "
                 << temp.Assistant_name << " "
                 << temp.no_comp << " "
                 << temp.dell << " "
                 << temp.hp << "\n";
    }

    if (!found) {
        cout << "No record found for Lab Room Number: " << search_lab << "\n";
    }
   file.close();
    tempFile.close();
 // Replace the original file with the updated file
    remove("maintenance.txt");
    rename("temp.txt", "maintenance.txt");
    
     Computer_delete(search_lab, c, d, h, k);
}
void maintainance_display() {
    ifstream file("maintenance.txt");
    if (!file) {
        cerr << "Error opening file!\n";
        return;
    }

    Maintenance temp;
    bool isEmpty = true;
system("cls");
    // Table Header
    cout<<"THE DATA OF LAB ASSISTANTS WHO ADDED COMPUTERS TO MAINTENANCE ROOM ARE \n";
     cout << string(100, '=') << "\n";
    cout << left << setw(11) << "[Lab Room No] "
         << setw(16) << "[Assistant_ID]"
         << setw(22) << "[Assistant_Name]"
         << setw(13) << "[Total No Of Computers ]  "
         << setw(10) << "[Dell Type]  "
         << setw(10) << "[HP Type]" << "\n";
    cout << string(100, '=') << "\n";

    // Read and display each record
    while (file >> temp.LAB_No >> temp.Assistant_id >> temp.Assistant_name
                >> temp.no_comp >> temp.dell >> temp.hp) {
        isEmpty = false;
        cout << left <<"| "<< setw(16)<< temp.LAB_No<<""
             << setw(20) << temp.Assistant_id
             << setw(25) << temp.Assistant_name
             << setw(17) << temp.no_comp
             << setw(13) << temp.dell
             << setw(16) << temp.hp << "\n";
             cout << string(100, '-') << "\n";
    }

    if (isEmpty) {
        cout << "No records found in the file.\n";
    }

    file.close();
}
 
//========================================================================================================
	void add_schedule() {
    ofstream file("schedule.txt", ios::app);
    if (!file) {
        cerr << "Error opening file for writing!\n";
        return;
    }

    Schedule newSchedule;
    cout << "Enter Lab Number: ";
    cin >> newSchedule.LAB_No;
    cout << "Enter Day (e.g., Monday): ";
    cin >> newSchedule.day;
    cout << "Enter Subject: ";
    cin.ignore();
    cin.getline(newSchedule.subject, 30);
    cout << "Enter Time (e.g., 09:00): ";
    cin >> newSchedule.time;
    cout << "Enter Instructor Name: ";
    cin.ignore();
    cin.getline(newSchedule.instructor, 30);
    cout << "Enter Section: ";
    cin >> newSchedule.section;

    file << newSchedule.LAB_No << " "
         << newSchedule.day << " "
         << newSchedule.subject << " "
         << newSchedule.time << " "
         << newSchedule.instructor << " "
         << newSchedule.section << "\n";

    file.close();
    cout << "Schedule added successfully!\n";
}

void search_schedule(char labNo[8]) {
    ifstream file("schedule.txt");
    if (!file) {
        cerr << "Error opening file for reading!\n";
        return;
    }

    Schedule temp;
    bool found = false;

    cout << "\nSchedule for Lab: " << labNo << "\n";
    cout << left << setw(15) << "Day"
         << setw(20) << "Subject"
         << setw(10) << "Time"
         << setw(20) << "Instructor"
         << setw(10) << "Section" << "\n";
    cout << string(75, '-') << "\n";

    while (file >> temp.LAB_No >> temp.day >> temp.subject >> temp.time >> temp.instructor >> temp.section) {
        if (strcmp(temp.LAB_No, labNo) == 0) {
            found = true;
            cout << left << setw(15) << temp.day
                 << setw(20) << temp.subject
                 << setw(10) << temp.time
                 << setw(24) << temp.instructor
                 << setw(10) << temp.section << "\n";
        }
    }

    if (!found) {
        cout << "No schedule found for the specified lab number.\n";
    }

    file.close();
    getch();
}
void update_schedule(char labNo[8], char day[10]) {
     ifstream file("schedule.txt");
    if (!file) {
        cerr << "Error opening file for reading!\n";
        return;
    }

    ofstream tempFile("temp.txt");
    if (!tempFile) {
        cerr << "Error opening temporary file for writing!\n";
        return;
    }

    Schedule temp;
    bool found = false;

    while (file >> temp.LAB_No >> temp.day >> temp.subject >> temp.time >> temp.instructor >> temp.section) {
        if (strcmp(temp.LAB_No, labNo) == 0 && strcmp(temp.day, day) == 0) {
            found = true;
            cout << "Enter new Subject: ";
            cin.ignore();
            cin.getline(temp.subject, 30);
            cout << "Enter new Time (e.g., 09:00): ";
            cin >> temp.time;
            cout << "Enter new Instructor Name: ";
            cin.ignore();
            cin.getline(temp.instructor, 30);
            cout << "Enter new Section: ";
            cin >> temp.section;
        }
        tempFile << temp.LAB_No << " "
                 << temp.day << " "
                 << temp.subject << " "
                 << temp.time << " "
                 << temp.instructor << " "
                 << temp.section << "\n";
    }

    file.close();
    tempFile.close();

    if (found) {
        remove("schedule.txt");
        rename("temp.txt", "schedule.txt");
        cout << "Schedule updated successfully!\n";
    } else {
        cout << "No schedule found for the specified lab number and day.\n";
    }
}

void display_schedule() {
    ifstream file("schedule.txt");
    if (!file) {
        cerr << "Error opening file for reading!\n";
        return;
    }

    const int maxLabs = 100;
    char labNos[maxLabs][10];
    bool assigned[100][5] = {false}; // 5 days: Monday to Friday
    int labCount = 0;

    Schedule temp;
    while (file >> temp.LAB_No >> temp.day >> temp.subject >> temp.time >> temp.instructor >> temp.section) {
        // Check if LAB_No is already recorded
        int labIndex = -1;
        for (int i = 0; i < labCount; ++i) {
            if (strcmp(labNos[i], temp.LAB_No) == 0) {
                labIndex = i;
                break;
            }
        }

        // If new LAB_No, add it to the list
        if (labIndex == -1) {
            strcpy(labNos[labCount], temp.LAB_No);
            labIndex = labCount++;
        }

        // Mark the assigned day
        if (strcmp(temp.day, "Monday") == 0) assigned[labIndex][0] = true;
        else if (strcmp(temp.day, "Tuesday") == 0) assigned[labIndex][1] = true;
        else if (strcmp(temp.day, "Wednesday") == 0) assigned[labIndex][2] = true;
        else if (strcmp(temp.day, "Thursday") == 0) assigned[labIndex][3] = true;
        else if (strcmp(temp.day, "Friday") == 0) assigned[labIndex][4] = true;
    }

    file.close();

    // Display header
    cout << "\n===== Lab Day Availability =====\n";
    cout << left << setw(10) << "LAB_No"
         << setw(12) << "Monday"
         << setw(12) << "Tuesday"
         << setw(12) << "Wednesday"
         << setw(12) << "Thursday"
         << setw(12) << "Friday" << "\n";
    cout << string(70, '-') << "\n";

    // Display each lab's availability
    for (int i = 0; i < labCount; ++i) {
        cout << left << setw(10) << labNos[i];
        for (int j = 0; j < 5; ++j) {
            cout << setw(12) << (assigned[i][j] ? "Reserved" : "Free");
        }
        cout << "\n";
    }
}
void delete_schedule() {
    char labNo[8], day[10];
    
    // Prompt user for lab number and day
    cout << "Enter Lab Number: ";
    cin >> labNo;
    cout << "Enter Day (e.g., Monday): ";
    cin >> day;

    // Open the original file for reading
    ifstream file("schedule.txt");
    if (!file) {
        cerr << "Error opening file for reading!\n";
        return;
    }

    // Create a temporary file for writing
    ofstream tempFile("temp.txt");
    if (!tempFile) {
        cerr << "Error opening temporary file for writing!\n";
        file.close();
        return;
    }

    Schedule temp;
    bool found = false;

    // Read schedules and copy non-matching ones to the temporary file
    while (file >> temp.LAB_No >> temp.day >> temp.subject >> temp.time >> temp.instructor >> temp.section) {
        if (strcmp(temp.LAB_No, labNo) == 0 && strcmp(temp.day, day) == 0) {
            found = true; // Mark as found and skip this record
        } else {
            tempFile << temp.LAB_No << " "
                     << temp.day << " "
                     << temp.subject << " "
                     << temp.time << " "
                     << temp.instructor << " "
                     << temp.section << "\n";
        }
    }

    file.close();
    tempFile.close();

    // Replace the original file with the temporary file
    if (found) {
        remove("schedule.txt");
        rename("temp.txt", "schedule.txt");
        cout << "Schedule for Lab " << labNo << " on " << day << " has been cancelled successfully!\n";
    } else {
        remove("temp.txt"); // No match found, delete temp file
        cout << "No schedule found for Lab " << labNo << " on " << day << ".\n";
    }
}

//==================================================================================================
bool authenticate() {
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;
    return username == "admin" && password == "admin";
}
//for manager menu
void manager_menu() {
    if (!authenticate()) {
        cout << "Incorrect username or password.\n";
        return;
    }
mu:
    int choice;
    do {
        system("cls"); // Optional, replace with portable alternatives if necessary
        cout << "\n===================================================\n";
        cout << "                 MANAGER MENU\n";
        cout << "===================================================\n";
        cout << "1: Add Assistant              7: Display Computer \n";
        cout << "2: Display all Assistant      8: Search Computer\n";
        cout << "3: Search Assistant           9: Add Computer\n";
        cout << "4: Update Assistant          10: For Maintenance information\n";
        cout << "5: Delete Assistant           0: Logout\n";
        cout << "6: Schedule Setting            \n";         
        cout << "---------------------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: Add_assistant(); break;
            case 2: Read_assistant(); break;
            case 3: Search_assistant(); break;
            case 4: Update_assistant(); break;
            case 5: Delete_assistant(); break;
            case 6: {
            	mn:
            		system("cls");
            		
            	cout<<"--------------------------------------------\n";
            	cout<<"Press: 1:To Add New Schedule\n";
            	cout<<"Press: 2:To Chack Free Lab Rooms\n";
            	cout<<"Press: 3:To Search Lab Schedule\n";
            	cout<<"Press: 4:To Update Schedule\n";
            	cout<<"Press: 5:To Cancel Schedule\n";
            	cout<<"Press: 0:To Exist\n";
            	cout<<"--------------------------------------------\n";
            	int k;
            	cout<<"Enter Your Choice: ";
            	cin>>k;
            	switch(k){
					case 1:
							system("cls");
						add_schedule();
						getch();
						goto mn;
						break;
					case 2:
							system("cls");
						display_schedule();
							getch();
						goto mn;
						break;
					case 3:{
							system("cls");
						char lab[8] = {};
                cout << "Enter lab room number: ";
                cin >> setw(8) >> lab; 
						search_schedule(lab);
						goto mn;
						break;}
					case 4:{
							system("cls");
						char lab[8] = {};
						char day[10] = {};
                cout << "Enter lab room number: ";
                cin >> setw(8) >> lab;
				cout << "Enter day to update : ";
                cin >> setw(8) >> day; 
						update_schedule(lab, day);
							getch();
						goto mn;
						break;}
					 case 5:{ delete_schedule(); 
					     getch();
					 goto mn;
					 break;}
					case 0:
							system("cls");
						goto mu;
						break;
					default:
						cout<<"Invalid choice!";
						goto mu;
				}
                break;
            }
            case 7: Coputer_display(); break;
            case 8: {
                char lab[8] = {};
                cout << "Enter lab room number (max 7 characters): ";
                cin >> setw(8) >> lab; // Safely limit input to 7 characters
                Coputer_search(lab);
               // maintainance_search(lab);
                break;
            }
            case 9: {
                char lab[8] = {};
                cout << "Enter lab room number : ";
                cin >> setw(8) >> lab; // Safely limit input to 7 characters
                Coputer_add(lab);
                break;
            }
            
            case 10:
                maintainance_display();
                break;
            case 0:{
            	system("cls");
                cout << "Logged out successfully.\n";
                break;}
            default:
                cout << "Invalid choice! Please try again.\n";
        }
        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    } while (choice != 0);
}
void assistant_menu(char lab[])// for assistant menu
{
	system("cls");
	 cout << "\n===================================================\n";
                cout<< "               ASSISTANT MENU\n";
                cout << "===================================================\n";
                cout << "1: Add Computer\n";
                cout << "2: display Computer\n";
                cout << "3: Delete Computer\n";
                cout << "4: Maintenance Data\n";
                cout << "5: My Schedule\n";
                cout << "0: Logout\n";
                cout << "---------------------------------------------------\n";
                cout << "Enter your choice: ";
                int n;
                cin>>n;
            switch (n) {
            case 1:{
            		system("cls");
                Coputer_add(lab);
                assistant_menu(lab);
                break;
				}
            case 2: {
            	 	system("cls");
                Coputer_search(lab);
                assistant_menu(lab);
                break;
            }
            case 3:{
				system("cls");
                maintainance_update(lab);
                assistant_menu(lab);
                break;}
			 case 4:
            	system("cls");
            	 maintainance_search(lab);
            	 assistant_menu(lab);
				break;
			 case 5:
            	system("cls");
            	 search_schedule(lab);
				break;
            case 0:{
            	system("cls");
                cout << "Logged out successfully.\n";
                break;}
            default:
                cout << "\nInvalid choice! Please try again.\n";
        }
	}

int main()
{ 
menu:
cout<<"\t\t\t WELCOME TO COMPUTER LABORATORY MANAGEMENT SYSTEM\n";
	cout << "\n\t\t\t===================================================\n";
    cout << "\t\t\t\t\t   LOGIN AS\n";
    cout << "\t\t\t===================================================\n";
    cout << "\t\t\t\t1: Login as Manager\n";
	cout << "\t\t\t\t2: Login as Assistant\n";
    cout << "\t\t\t\t3: Exit\n";
    cout << "\t\t\t---------------------------------------------------\n";
    cout << "\t\t\tEnter your choice: ";
	int n;
	cin>>n;
	 switch (n) {
            case 1:
            	system("cls");
            	 manager_menu();
            	 system("cls");
            	 goto menu;
   	 
				break;
            case 2:{
            	system("cls");
            	char lab[]={};
            	char a_id[8];
            	cout<<"Enter your ID Number: ";
            	cin>>a_id;
            	if (check_user_existence(a_id)) {
            	cout<<" Please Enter Your Lab_no: ";
            	cin >> lab;
            	assistant_menu(lab);
				}
				else{
					cout<<"ASSISTANT WITH THIS ID DOESN'T REGISTERED\n";
					//cout<<"please try again: ";
					getch();
				}
				getch();
            	system("cls");
            	goto menu;
			
                break;
			}
            case 3:{
            	system("cls");
                cout << "\nExiting the system. Goodbye!\n";
                break;}
            default:
            	system("cls");
                cout << "\nInvalid choice! Please try again.\n";
                getch();
                system("cls");
                goto menu;
                
        }
	
		return 0;
}