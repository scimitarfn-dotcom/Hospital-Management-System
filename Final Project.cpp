#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdio>
#include <cstring>
using namespace std;

// Structure to store patient information
struct Patient 
{
int patientId; // Patient ID
string name; // Patient name
int age;
string gender;
string contact;
double balance;
};

// Structure to store doctor information
struct Doctor
{
int doc_id; // Doctor ID
string name; // Doctor name
string specialty; // e.g., Cardiologist, ENT
int experience; // Years of experience
};

// Structure to store appointment details
struct Appointment 
{
int patientId;
int doctorId;
char date[11]; // e.g., 2026-03-30 
char time [10]; // e.g.,10:00 AM
};

// Structure to store treatment and billing details
struct Treatment 
{
int patientId;
string description; // Treatment details
double cost; // Cost of treatment
bool paid; // True if bill is paid
};

// Converts date from YYYY-MM-DD format to MM-DD-YYYY format
string convertDate(string date)
{
        if (date[4]=='-')
    {
        string year="";
        string month = "";
        string day = "";
        // Extract year (first 4 characters)
        for (int i=0; i<4; i++)
        {
            year+=date[i];
        }
        // Extract month (characters 5-6)
        for (int i=5; i<7; i++)
        {
            month+=date[i];
        }
        // Extract day (characters 8-9)
        for (int i=8; i<10; i++)
        {
            day+=date[i];
        }
        date=month+"-"+day+"-"+year;
    }
    return date;
}

// Validates that a phone number is exactly 11 numeric digits
bool isValidPhone(string phone)
{
    if(phone.length()!=11)
    {
    	return false;
	}
    for (int i=0; i<phone.length(); i++)
    {
        if (phone[i] < '0' || phone[i] > '9')
        {
        	return false;
		}
    }
    return true;
}

// Cleans and normalizes data in appointments.txt and patients.txt
// Converts dates and times to standard formats, removes duplicates and invalid records
void cleanFile()
{
	// --- Clean appointments.txt ---
	ifstream in("appointments.txt");
    string *lines = new string[500]; 
    int count = 0;
    // Read all lines from appointments file
    while (getline(in, lines[count]))
    {
        count++;
    } 
    in.close();
    // Process each appointment line
    for (int j = 0; j < count; j++)
    {
        string temp = "";
        string *parts = new string[4];
        int field = 0;
        // Split line by '#' delimiter into parts
        for (int i = 0; i < lines[j].length(); i++)
        {
            if (lines[j][i] == '#')
            {
                parts[field++] = temp;
                temp = "";
            }
            else
            {
                temp += lines[j][i];
            }
        }
    parts[field] = temp;
    // Convert date to MM-DD-YYYY format
    parts[2] = convertDate(parts[2]);
    // Convert 24-hour time to 12-hour AM/PM format
    string time = parts[3];
    int hour = stoi(time.substr(0, 2)); 
    string minutes = time.substr(3, 2);   
    string suffix;
    if (hour >= 12)
    {
    	suffix = "PM";
	}
    else
    {
    	suffix = "AM";
	}
    hour = hour % 12;       
    if (hour == 0)
    {
    	hour = 12; // Midnight/noon edge case: 0 becomes 12
	}
    // Add leading zero if hour is single digit
    string leadingZero;
    if (hour < 10)
    {
    	leadingZero = "0";
	}
    else
    {
    	leadingZero = "";
	}
    parts[3] = leadingZero + to_string(hour) + ":" + minutes + " " + suffix;
    // Reassemble the cleaned line
    lines[j] = parts[0] + "#" + parts[1] + "#" + parts[2] + "#" + parts[3];
    delete[] parts;
    }
    // Write cleaned appointment lines back to file
    ofstream out("appointments.txt");
    for (int i = 0; i < count; i++)
    {
        out << lines[i] << endl;
    }
    out.close();
    delete[] lines;

    // --- Clean patients.txt ---
    ifstream in1("patients.txt");
    string *lines1 = new string[500];
    count=0;
    char ch;
    string temp="";
    // Read file character by character to handle all line endings
    while (in1.get(ch))
    {
        if (ch=='\n')
        {
            lines1[count++]=temp;
            temp="";
        }
        else
        {
            temp+=ch;
        }
    }
    // Handle last line if it doesn't end with newline
    if (temp!="")
    {
    	lines1[count++] = temp;
	}
    in1.close();
    // Track patient IDs to detect and remove duplicates
    string *ids = new string[500];
    int *idCount = new int[500]();
    for (int j=0; j<count; j++)
    {
        string id="";
        // Extract the ID (everything before the first '#')
        for (int i=0; i<lines1[j].length(); i++)
        {
            if (lines1[j][i] == '#')
            {
            	break;
			}
            id+=lines1[j][i];
        }
        ids[j]=id;
        // Count how many lines share this ID
        for (int k=0; k<count; k++)
        {
            if (ids[j]==ids[k])
                idCount[j]++;
        }
    }
    ofstream out1("patients.txt");
    for (int j=0; j<count; j++)
    {
        // Skip duplicate records (keep only unique IDs)
        if (idCount[j] > 1)
        {
        	continue;
		}
        // Parse each field from the line
        string *parts = new string[6];
        string t="";
        int field=0;
        for (int i=0; i<lines1[j].length(); i++)
        {
            if (lines1[j][i] == '#')
            {
                parts[field++]=t;
                t="";
            }
            else
            {
                t+=lines1[j][i];
            }
        }
        parts[field] = t;
        // Skip lines that don't have exactly 6 fields
        if(field!=5)
        {
        	delete[] parts;
        	continue;
		}
		// Skip records with any empty field
		if (parts[0]=="" ||parts[1]=="" ||parts[2]=="" ||parts[3]=="" ||parts[4]=="" ||parts[5]=="" )
		{
			delete[] parts;
			continue;
		}
        // Normalize gender abbreviations to full words
        if (parts[3]=="M")
        {
        	parts[3]="Male";
		}
        else if (parts[3]=="F")
        {
        	parts[3]="Female";
		}
        // Skip records with invalid phone numbers
        if (!isValidPhone(parts[4]))
        {
        	delete[] parts;
        	continue;
		}   
        // Write valid, cleaned record back to file
        out1<<parts[0]<<"#"<<parts[1]<<"#"<<parts[2]<<"#"<<parts[3]<<"#"<<parts[4]<<"#"<<parts[5]<<endl;
        delete[] parts;
    }
    out1.close();
    delete[] lines1;
    delete[] ids;
    delete[] idCount;
}

// Converts a numeric string to a long long integer
long long strToInt(string s)
{
    long long num = 0;
    for (int i = 0; i < s.length(); i++)
    {
        num = num * 10 + (s[i] - '0');
    }
    return num;
}

// Checks if a patient record is valid (no duplicate ID, name, or contact)
bool isValidRecord_patient(int id, string name, string contact)
{
	ifstream read("patients.txt");
	string line;
    while (getline(read, line))
    {
    	string temp="";
	    string parts[6];
	    int num=0;
	    int check_id;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<6)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 6)
		{
			parts[num++] = temp;
		}
		if (num != 6)
		{
			continue;
		}
		check_id=strToInt(parts[0]);
		// Reject if ID, name, or contact matches an existing patient
		if(id==check_id || name==parts[1] || contact==parts[4] )
		{
			cout<<endl;
			cout<<"This Patient has same ID, Name or Contact as a Patient that already exists. "<<endl;
			cout<<endl;
			return false;
		}
	}
	read.close();
	return true;
}

// Prompts the user for patient details and appends a new patient record to patients.txt
void addPatient()
{
	Patient enter;
	cout<<"Enter Details of Patient: "<<endl;
	cout<<"Enter Patient ID: ";
	cin>>enter.patientId;
	cin.ignore();
	cout<<"Enter Patient Name: ";
	getline(cin, enter.name);
	cout<<"Enter Patient Age: ";
	cin>>enter.age;
	cout<<"Enter Patient Gender:  ";
	cin>>enter.gender;
	cout<<"Enter Patient Contact Number: ";
	cin>>enter.contact;
	cout<<"Enter Patient Balance: ";
	cin>>enter.balance;
	// Only write if record passes validation checks
	if((isValidRecord_patient(enter.patientId, enter.name, enter.contact)))
	{
		ofstream write("patients.txt", ios::app);
		write << enter.patientId << "#" << enter.name << "#" << enter.age<< "#" << enter.gender << "#" << enter.contact << "#" << enter.balance << endl;
		write.close();
		cout<<endl<<"Data entered successfully!"<<endl;
		cout<<endl;
	}
	
}

// Loads all patients, finds the one with the entered ID, updates their fields, and rewrites the file
void updatePatient()
{
	cin.clear();
    cin.ignore(1000, '\n');
	ifstream read("patients.txt");
	string line;
	int size=200;
    Patient* p= new Patient[size];
    int count = 0;
    // Read all patient records into array
    while (getline(read, line))
    {
    	string temp="";
	    string parts[6];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<6)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 6)
		{
			parts[num++] = temp;
		}
		if (num != 6)
		{
			continue;
		}
		p[count].patientId = strToInt(parts[0]);
        p[count].name = parts[1];
        p[count].age = strToInt(parts[2]);
        p[count].gender = parts[3];
        p[count].contact = parts[4];
        p[count].balance = strToInt(parts[5]);
        count++;
    }
    read.close();
    int enter_id;
    cout<<"Enter Patient ID to update: ";
    cin>>enter_id;
    bool found = false;
    // Search for matching patient and update their fields
    for (int i = 0; i < count; i++)
    {
    	if(enter_id==p[i].patientId)
	    {
	    	found=true;
		    cout<<"Patient Found!"<<endl;
		    cin.ignore();
		    cout<<endl<<"Enter Updated Name: ";
		    getline(cin, p[i].name);
		    cout<<endl<<"Enter Updated Age: ";
	        cin>>p[i].age;
	        cin.ignore(1000, '\n');
	    	cout<<endl<<"Enter Updated Gender: ";
	    	getline(cin, p[i].gender);
	    	cout<<endl<<"Enter Updated Contact: ";
	    	getline(cin, p[i].contact);
	    	cout<<endl<<"Enter Updated Balance: ";
	    	cin>>p[i].balance;
	    	cout<<endl;
		}
	}
	if(found==false)
	{
		cout<<"Patient not found!"<<endl;
	}
	// Rewrite all records (including updated one) back to file
	ofstream write ("patients.txt");
	for (int i = 0; i < count; i++)
	{
		write << p[i].patientId << "#" <<p[i].name<< "#" << p[i].age<< "#" << p[i].gender<< "#" << p[i].contact << "#" << p[i].balance << endl;
	}
	write.close();
	delete[] p;
}

// Removes the patient with the specified ID from patients.txt
void deletePatient()
{   
    cin.clear();
    cin.ignore(1000, '\n');
	int enter_id;
	cout<<endl<<"Enter the Patient ID of Patient you want to DELETE: ";
	cin>>enter_id;
	cout<<endl;
	ifstream read("patients.txt");
	string line;
	int size=200;
    Patient* p= new Patient[size];
    int count = 0;
    // Load all patient records
    while (getline(read, line))
    {
    	string temp="";
	    string parts[6];
	    int num=0;
	    int check_id;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<6)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 6)
		{
			parts[num++] = temp;
		}
		if (num != 6)
		{
			continue;
		}
		p[count].patientId = strToInt(parts[0]);
        p[count].name = parts[1];
        p[count].age = strToInt(parts[2]);
        p[count].gender = parts[3];
        p[count].contact = parts[4];
        p[count].balance = strToInt(parts[5]);
        count++;
	}
	read.close();
	ofstream write ("patients.txt");
	int count_1=0;
	// Write all records except the one to be deleted
	for (int i = 0; i < count; i++)
	{
		if(p[i].patientId==enter_id)
		{
			cout<<"Patient Found and Removed!"<<endl;
			cout<<endl;
			continue; // Skip this record (effectively deleting it)
		}
		else
		{
			write << p[i].patientId << "#" <<p[i].name<< "#" << p[i].age<< "#" << p[i].gender<< "#" << p[i].contact << "#" << p[i].balance << endl;
			count_1++;
		}
	}
	// If count didn't decrease, no patient was found
	if(count==count_1)
	{
		cout<<"Patient ID does not exist!"<<endl;
		cout<<endl;
	}
	write.close();
	delete[] p;
	
}

// Displays all patient records in a formatted table
void viewPatients()
{
	cout<<endl;
	cout <<left<<setw(25)<< "ID" <<setw(25)<< "Name"<<setw(20) << "Age"<< setw(20)<< "Gender" << setw(20) <<"Contact" << setw(25)<< "Balance" << endl;
	ifstream read("patients.txt");
	string line;
    while (getline(read, line))
    {
    	string temp="";
	    string parts[6];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<6)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 6)
		{
			parts[num++] = temp;
		}
		if (num != 6)
		{
			continue;
		}
		cout <<left<<setw(25)<< parts[0] <<left<<setw(25)<< parts[1]<<left<<setw(20) << parts[2]<<left<< setw(20)<< parts[3] << left<<setw(20) << parts[4] << left<<setw(25) << parts[5] << endl;
	}
	cout<<endl;
}

// Checks if a doctor record is valid (no duplicate ID or name)
bool isValidRecord_doctors(int id, string name)
{
	ifstream read("doctors.txt");
	string line;
    while (getline(read, line))
    {
    	string temp="";
	    string parts[4];
	    int num=0;
	    int check_id;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<6)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 4)
		{
			parts[num++] = temp;
		}
		if (num != 4)
		{
			continue;
		}
		check_id=strToInt(parts[0]);
		// Reject if ID or name matches an existing doctor
		if(id==check_id || name==parts[1] )
		{
			cout<<endl;
			cout<<"This Doctor has same ID or Name as a Doctor that already exists. "<<endl;
			cout<<endl;
			return false;
		}
	}
	read.close();
	return true;
}

// Prompts the user for doctor details and appends a new doctor record to doctors.txt
void addDoctor()
{
	Doctor enter;
	cout<<"Enter Doctor ID: ";
	cin>>enter.doc_id;
	cin.ignore();
	cout<<"Enter Doctor Name: ";
	getline(cin, enter.name);
	cout<<"Enter Doctors Speciality: ";
	getline(cin, enter.specialty);
	cout<<"Enter Doctors Experiance: ";
	cin>>enter.experience;
	// Only write if record passes validation checks
	if((isValidRecord_doctors(enter.doc_id, enter.name)))
	{
		ofstream write("doctors.txt", ios::app);
		write << enter.doc_id << "#" << enter.name << "#" << enter.specialty<< "#" << enter.experience <<endl;
		write.close();
		cout<<endl<<"Data entered successfully!"<<endl;
		cout<<endl;
	}
}

// Loads all doctors, finds the one with the entered ID, updates their fields, and rewrites the file
void updateDoctor()
{
	cin.clear();
    cin.ignore(1000, '\n');
	ifstream read("doctors.txt");
	string line;
	int size=200;
    Doctor* d= new Doctor[size];
    int count = 0;
    // Read all doctor records into array
    while (getline(read, line))
    {
    	string temp="";
	    string parts[4];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<4)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 4)
		{
			parts[num++] = temp;
		}
		if (num != 4)
		{
			continue;
		}
		d[count].doc_id = strToInt(parts[0]);
        d[count].name = parts[1];
        d[count].specialty = parts[2];
        d[count].experience = strToInt(parts[3]);
        count++;
    }
    read.close();
    int enter_id;
    cout<<"Enter Doctor ID to update: ";
    cin>>enter_id;
    bool found = false;
    // Search for matching doctor and update their fields
    for (int i = 0; i < count; i++)
    {
    	if(enter_id==d[i].doc_id)
	    {
	    	found=true;
		    cout<<"Doctor Found!"<<endl;
		    cin.ignore();
		    cout<<endl<<"Enter Updated Name: ";
		    getline(cin, d[i].name);
	    	cout<<endl<<"Enter Updated Speciality: ";
	    	getline(cin, d[i].specialty);
	    	cout<<endl<<"Enter Updated Experiance: ";
	    	cin>>d[i].experience;
	    	cout<<endl;
		}
	}
	if(found==false)
	{
		cout<<"Doctor not found!"<<endl;
	}
	// Rewrite all records (including updated one) back to file
	ofstream write ("doctors.txt");
	for (int i = 0; i < count; i++)
	{
		write << d[i].doc_id << "#" <<d[i].name<< "#" << d[i].specialty<< "#" << d[i].experience<< endl;
	}
	write.close();
	delete[] d;
}

// Removes the doctor with the specified ID from doctors.txt
void deleteDoctor()
{
	cin.clear();
    cin.ignore(1000, '\n');
	int enter_id;
	cout<<endl<<"Enter the Doctor ID of Doctor you want to DELETE: ";
	cin>>enter_id;
	cout<<endl;
	ifstream read("doctors.txt");
	string line;
	int size=200;
    Doctor* d= new Doctor[size];
    int count = 0;
    // Load all doctor records
    while (getline(read, line))
    {
    	string temp="";
	    string parts[4];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<4)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 4)
		{
			parts[num++] = temp;
		}
		if (num != 4)
		{
			continue;
		}
		d[count].doc_id = strToInt(parts[0]);
        d[count].name = parts[1];
        d[count].specialty = parts[2];
        d[count].experience = strToInt(parts[3]);
        count++;
    }
    read.close();
    ofstream write ("doctors.txt");
	int count_1=0;
	// Write all records except the one to be deleted
	for (int i = 0; i < count; i++)
	{
		if(d[i].doc_id==enter_id)
		{
			cout<<"Doctor Found and Removed!"<<endl;
			cout<<endl;
			continue; // Skip this record (effectively deleting it)
		}
		else
		{
			write << d[i].doc_id << "#" <<d[i].name<< "#" << d[i].specialty<< "#" << d[i].experience<< endl;
			count_1++;
		}
	}
	// If count didn't decrease, no doctor was found
	if(count==count_1)
	{
		cout<<"Doctor ID does not exist!"<<endl;
		cout<<endl;
	}
	write.close();
	delete[] d;
}

// Displays all doctor records in a formatted table
void viewDoctors()
{
	cout<<endl;
	cout <<left<<setw(25)<< "ID" <<setw(25)<< "Name"<<setw(20) <<"Speciality" << setw(25)<< "Experiance" << endl;
	ifstream read("doctors.txt");
	string line;
    while (getline(read, line))
    {
    	string temp="";
	    string parts[4];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<4)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 4)
		{
			parts[num++] = temp;
		}
		if (num != 4)
		{
			continue;
		}
		cout <<left<<setw(25)<< parts[0] <<left<<setw(25)<< parts[1]<<left<<setw(20) << parts[2]<<left<<setw(32) << parts[3] << endl;
	}
	cout<<endl;
	read.close();
}

// Schedules a new appointment after verifying patient/doctor exist, slot is free, and balance is sufficient
void scheduleAppointment()
{
	bool app_made=true;   // Tracks whether appointment can proceed
	bool pat_found=false; // Tracks whether patient ID exists
	bool doc_found=false; // Tracks whether doctor ID exists
	int enter_pid,enter_did;
	string enter_des;
	double enter_cost;
	char enter_date[11], enter_time[10];
	cout<<endl;
	cout<<"Enter Patient ID: ";
	cin>>enter_pid;
	cout<<endl<<"Enter Doctor ID: ";
	cin>>enter_did;
	cout<<endl<<"Enter Description of Treatment: ";
	cin.ignore();
    getline(cin, enter_des);
	cout<<endl<<"Enter Cost of Treatment: ";
	cin>>enter_cost;
	cout<<endl<<"Enter Date (DD-MM-YYYY): ";
	cin.ignore();
    cin.getline(enter_date, 11);
	cout<<endl<<"Enter Time (eg. 03:00 ): ";
	cin.getline(enter_time, 10);
	// Check if the doctor already has an appointment at the same date and time
	ifstream read("appointments.txt");
	string line;
	while(getline(read, line))
	{
		string temp="";
	    string parts[4];
	    int num=0;
	    for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<4)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 4)
		{
			parts[num++] = temp;
		}
		if (num != 4)
		{
			continue;
		}
		// Conflict: same doctor, date, and time slot
		if(enter_did == strToInt(parts[1]) && string(enter_date) == parts[2] && string(enter_time) == parts[3])
		{
			cout<<endl<<"The Appointment is already booked!"<<endl;
			app_made=false;
		}
	}
	read.close();
	// Verify doctor exists in doctors.txt
	ifstream read_2("doctors.txt");
    while (getline(read_2, line))
    {
    	string temp="";
	    string parts[4];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<4)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 4)
		{
			parts[num++] = temp;
		}
		if (num != 4)
		{
			continue;
		}
		if(enter_did==strToInt(parts[0]))
		{
			doc_found=true;
		}
	}
	read_2.close();
	// Verify patient exists and deduct cost from balance if all checks pass
	ifstream read_1("patients.txt");
	int size=200;
    Patient* p= new Patient[size];
    int count = 0;
	while (getline(read_1, line))
    {
    	string temp="";
	    string parts[6];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<6)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 6)
		{
			parts[num++] = temp;
		}
		if (num != 6)
		{
			continue;
		}
		p[count].patientId = strToInt(parts[0]);
        p[count].name = parts[1];
        p[count].age = strToInt(parts[2]);
        p[count].gender = parts[3];
        p[count].contact = parts[4];
        p[count].balance = strToInt(parts[5]);
		if(enter_pid==p[count].patientId)
		{
			pat_found=true;
			// Check if patient has sufficient balance
			if(enter_cost<=p[count].balance)
			{
				// Deduct cost only if all conditions are met
				if(app_made==true && pat_found==true && doc_found==true)
				{
					p[count].balance=p[count].balance-enter_cost;
				}
			}
			else
			{
				cout<<endl<<"The Patient does not have enough Balance, Appointment can not be scheduled!"<<endl;
				cout<<endl;
				app_made=false;
			}
		}
		count++;
	}
	read_1.close();
	// Write updated patient balances back to file
	ofstream write_1("patients.txt");
	for(int i=0; i<count;i++)
	{
		write_1<<p[i].patientId<<"#"<<p[i].name<<"#"<<p[i].age<<"#"<<p[i].gender<<"#"<<p[i].contact<<"#"<<p[i].balance<<endl;
	}
	write_1.close();
	if(pat_found==false)
	{
		cout<<endl<<"The Patient ID does not exist, Hence Appointment could not be made!"<<endl;
		cout<<endl;
	}
	if(doc_found==false)
	{
		cout<<endl<<"The Doctor ID does not exist, Hence Appointment could not be made!"<<endl;
		cout<<endl;
	}
	// Write new appointment to file only if all validations passed
	if(app_made==true && pat_found==true && doc_found==true)
	{
		ofstream write("appointments.txt", ios::app);
		write<<enter_pid<<"#"<<enter_did<<"#"<<enter_date<<"#"<<enter_time<<endl;
		write.close();
		cout<<endl<<"The Appointment Has Been Made, Thank You!"<<endl;
		cout<<endl;
	}
	delete[] p;
}

// Cancels the first appointment matching the given patient and doctor IDs
void cancelAppointment()
{
	int enter_pid, enter_did;
	bool found=false; 
	cout<<endl<<"Enter the Patient ID of Patient whose appointment you want to CANCEL: ";
	cin>>enter_pid;
	cout<<endl<<"Enter the Doctor ID of Doctor with whom the appointment is scheduled: ";
	cin>>enter_did;
	ifstream read("appointments.txt");
	string line;
	int size=200;
    Appointment* a= new Appointment[size];
    int count = 0;
    // Load all appointment records
	while (getline(read, line))
    {
    	string temp="";
	    string parts[4];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<4)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 4)
		{
			parts[num++] = temp;
		}
		if (num != 4)
		{
			continue;
		}
		a[count].patientId = strToInt(parts[0]);
        a[count].doctorId = strToInt(parts[1]);
        strcpy(a[count].date, parts[2].c_str());
        strcpy(a[count].time, parts[3].c_str());
        count++;
    }
    read.close();
    ofstream write("appointments.txt");
    // Write back all appointments except the cancelled one
    for(int i=0; i<count;i++)
    {
    	if(a[i].patientId == enter_pid && a[i].doctorId == enter_did)
    	{
    		found=true;
    		continue; // Skip this record (cancels the appointment)
		}
		else
		{
			write<<a[i].patientId<<"#"<<a[i].doctorId<<"#"<<a[i].date<<"#"<<a[i].time<<endl;
		}
	}
	write.close();
	if(found==true)
	{
		cout<<endl<<"The Appointment was CANCELLED!"<<endl;
		cout<<endl;
	}
	else
	{
		cout<<endl<<"The Appointment does NOT EXIST!"<<endl;
		cout<<endl;
	}
    delete[] a;	
}

// Displays all appointments in a formatted table
void viewAppointments()
{
	cout<<endl;
	cout <<left<<setw(25)<< "Patient ID" <<setw(25)<< "Doctor ID"<<setw(20) <<"Date" << setw(25)<< "Time" << endl;
	ifstream read("appointments.txt");
	string line;
	while (getline(read, line))
    {
    	string temp="";
	    string parts[4];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<4)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 4)
		{
			parts[num++] = temp;
		}
		if (num != 4)
		{
			continue;
		}
		cout <<left<<setw(25)<<parts[0]<<setw(25)<<parts[1]<<setw(20) <<parts[2] << setw(25)<<parts[3]<< endl;
    }
    cout<<endl;
    read.close();
}

// Prompts user for treatment details and appends the record to treatments.txt
void addTreatment()
{
	Treatment enter;
	string yn;
	cout<<endl<<"Enter Patient ID: ";
	cin>>enter.patientId;
	cout<<endl<<"Enter description of Treatment: ";
	cin.ignore();
    getline(cin, enter.description);
    cout<<endl<<"Enter the Cost of treatment: ";
    cin>>enter.cost;
    cout<<endl<<"Is the bill paid? (Yes or No): ";
    cin.ignore();
    getline(cin, yn);
    cout<<endl<<"The data has been saved!"<<endl;
    cout<<endl;
    // Determine paid status based on input length (3 = "Yes", anything else = "No")
    if(yn.length()==3)
    {
    	enter.paid=true;
	}
	else
	{
		enter.paid=false;
	}
	ofstream write("treatments.txt", ios::app);
	write<<enter.patientId<<"#"<<enter.description<<"#"<<enter.cost<<"#";
	// Write boolean as string
	if(enter.paid==true)
	{
		write<<"true"<<endl;
	}
	else
	{
		write<<"false"<<endl;
	}
	write.close();
}

// Displays all treatment records in a formatted table
void viewTreatments()
{
	cout<<endl;
	cout <<left<<setw(25)<< "ID" <<setw(25)<< "Descriptionn"<<setw(20) <<"Cost" << setw(25)<< "Bill Paid" << endl;
	ifstream read("treatments.txt");
	string line;
    while (getline(read, line))
    {
    	string temp="";
	    string parts[4];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<4)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 4)
		{
			parts[num++] = temp;
		}
		if (num != 4)
		{
			continue;
		}
		cout <<left<<setw(25)<< parts[0] <<left<<setw(25)<< parts[1]<<left<<setw(20) << parts[2]<<left<<setw(32) << parts[3] << endl;
	}
	cout<<endl;
	read.close();
}

// Updates the payment status (Paid/Unpaid) for a patient's bill in bills.txt
void updatePayment()
{
	int enter;
	cout<<endl<<"Enter Patient ID: ";
	cin>>enter;
	string enter_1;
	bool found=false;
	ifstream read("bills.txt");
	string line;
	int * save_id= new int [200];
	int * cost= new int [200];
	string * paid=new string [200];
	int count=0;
    // Read all bill records
    while (getline(read, line))
    {
    	string temp="";
	    string parts[3];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<3)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 3)
		{
			parts[num++] = temp;
		}
		if (num != 3)
		{
			continue;
		}
		if(enter==strToInt(parts[0]))
		{
			found=true;
			cout<<endl<<"Has the Bill been Paid? (Yes or No): ";
			cin.ignore(1000, '\n');
			getline(cin, enter_1);
			// Convert input to lowercase for case-insensitive comparison
		    for(int i=0; i<enter_1.length(); i++)
			{
				enter_1[i]=tolower(enter_1[i]);
			}
			if(enter_1=="yes")
			{
				parts[2]="Paid";
			}
			else
			{
				parts[2]="Unpaid";
			}	
		}
		save_id[count]=strToInt(parts[0]);
		cost[count]=strToInt(parts[1]);
		paid[count]=parts[2];
		count++;
	}
	read.close();
	// Write updated bill records back to file
	ofstream write("bills.txt");
	for(int i=0;i<count;i++)
	{
		write<<save_id[i]<<"#"<<cost[i]<<"#"<<paid[i]<<endl;
	}
	write.close();
	if(found==false)
	{
		cout<<endl<<"The Patient was not found!"<<endl;
		cout<<endl;
	}
	else
	{
		cout<<endl<<"The Data Has been Updated!"<<endl;
		cout<<endl;
	}
	delete[] save_id;
	delete[] cost;
	delete[] paid;
}

// Generates and displays a bill summary for a patient based on their treatment records
void generateBill()
{
	double total=0;
	bool found=false;
	bool allpaid=true; // Remains true only if every treatment is marked paid
	Treatment* enter= new Treatment[200];
	ifstream read("treatments.txt");
	string line;
	int count=0;
    // Load all treatment records
    while (getline(read, line))
    {
    	string temp="";
	    string parts[4];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<4)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 4)
		{
			parts[num++] = temp;
		}
		if (num != 4)
		{
			continue;
		}
		enter[count].patientId=strToInt(parts[0]);
		enter[count].description=parts[1];
		enter[count].cost=strToInt(parts[2]);
		// Normalize paid field to lowercase before comparing
		for(int i=0; i<parts[3].length();i++)
		{
			parts[3][i]=tolower(parts[3][i]);
		}
		if(parts[3]=="true")
		{
	        enter[count].paid = true;
		}
		else
		{
			 enter[count].paid = false; 
		}
		count++;
	}
	read.close();
	int enter_id;
	cout<<endl<<"Enter Patient ID: ";
	cin>>enter_id;
	int count_1=0;
	string* desp= new string [200];
	ofstream write("bills.txt",ios::app);
	// Aggregate treatments belonging to the given patient
	for(int i=0;i<count; i++)
	{
		if(enter_id==enter[i].patientId)
		{
			found=true;
			total+=enter[i].cost;
			if(enter[i].paid==false)
			{
				allpaid=false; // At least one treatment is unpaid
			}
			desp[count_1]=enter[i].description;
			count_1++;
		}
	}
	if(found==true)
	{
		cout<<endl<<"Patient Found!"<<endl;
		cout<<endl<<"Treatments: ";
		for(int i=0; i<count_1; i++)
		{
			cout<<desp[i]<<" | ";
		}
		cout<<endl;
		cout<<endl<<"Total Cost: "<<total<<endl;
		cout<<endl<<"Payment Status: ";
		write<<enter_id<<"#"<<total<<"#";
		// Display and record overall payment status
		if(allpaid==true)
		{
			cout<<"Paid"<<endl;
			write<<"Paid"<<endl;
		}
		else
		{
			cout<<"Unpaid"<<endl;
			write<<"Unpaid"<<endl;
		}
		cout<<endl;
	}
	else
	{
		cout<<endl<<"The Patient Was not Found!"<<endl;
		cout<<endl;
	}
	write.close();
	delete[] enter;
}

// Searches for and displays a patient record matching the entered patient ID
void searchPatientsByPat_ID()
{
	int enter;
	cout<<endl<<"Enter Patient ID: ";
	cin>>enter;
	cout<<endl;
	cin.clear();
    cin.ignore(1000, '\n');
	ifstream read("patients.txt");
	string line;
	int size=200;
    Patient* p= new Patient[size];
    int count = 0;
    // Load all patient records
    while (getline(read, line))
    {
    	string temp="";
	    string parts[6];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<6)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 6)
		{
			parts[num++] = temp;
		}
		if (num != 6)
		{
			continue;
		}
		p[count].patientId = strToInt(parts[0]);
        p[count].name = parts[1];
        p[count].age = strToInt(parts[2]);
        p[count].gender = parts[3];
        p[count].contact = parts[4];
        p[count].balance = strToInt(parts[5]);
        count++;
    }
    read.close();
    bool found = false;
    for (int i = 0; i < count; i++)
    {
    	if(enter==p[i].patientId)
	    {
	    	found=true;
		    cout<<"Patient Found!"<<endl;
		    cout <<left<<setw(25)<< "ID" <<setw(25)<< "Name"<<setw(20) << "Age"<< setw(20)<< "Gender" << setw(20) <<"Contact" << setw(25)<< "Balance" << endl;
		    cout <<left<<setw(25)<< p[i].patientId <<setw(25)<<p[i].name <<setw(20) <<p[i].age<< setw(20)<< p[i].gender  << setw(20) <<p[i].contact<< setw(25)<< p[i].balance << endl;
	    	cout<<endl;
		}
	}
	if(found==false)
	{
		cout<<"Patient not found!"<<endl;
	}
    delete[] p;
}

// Searches for and displays all doctors with a matching specialty
void searchDoctorBySpecialty()
{
	cin.clear();
    cin.ignore(1000, '\n');
	ifstream read("doctors.txt");
	string line;
	int size=200;
    Doctor* d= new Doctor[size];
    int count = 0;
    // Load all doctor records
    while (getline(read, line))
    {
    	string temp="";
	    string parts[4];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<4)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 4)
		{
			parts[num++] = temp;
		}
		if (num != 4)
		{
			continue;
		}
		d[count].doc_id = strToInt(parts[0]);
        d[count].name = parts[1];
        d[count].specialty = parts[2];
        d[count].experience = strToInt(parts[3]);
        count++;
    }
    read.close();
    string enter;
    cout<<endl<<"Enter Specialty: ";
    getline(cin, enter);
    bool found = false;
    // Print all doctors whose specialty matches the entered value
    for (int i = 0; i < count; i++)
    {
    	if(enter==d[i].specialty)
	    {
	    	cout <<left<<setw(25)<< "ID" <<setw(25)<< "Name"<<setw(20) <<"Speciality" << setw(25)<< "Experiance" << endl;
	    	found=true;
	    	cout <<endl<<left<<setw(25)<< d[i].doc_id<<left<<setw(25)<< d[i].name<<left<<setw(20) << d[i].specialty<<left<<setw(32) << d[i].experience << endl;
		    
		}
	}
	if(found==false)
	{
		cout<<endl<<"Doctor not found!"<<endl;
		cout<<endl;
	}
	
	delete[] d;
}

// Loads all doctors, sorts them by experience in descending order using bubble sort, and displays the result
void sortDoctorsByExperience()
{
	cin.clear();
    cin.ignore(1000, '\n');
	ifstream read("doctors.txt");
	string line;
	int size=200;
    Doctor* d= new Doctor[size];
    int count = 0;
    // Load all doctor records
    while (getline(read, line))
    {
    	string temp="";
	    string parts[4];
	    int num=0;
    	for(int i=0;i<line.length();i++)
    	{
    		if(line[i]=='#')
    		{
    			if(num<4)
    			{
    				parts[num++]=temp;
    			    temp="";
				}
			}
			else
			{
				temp+=line[i];
			}
		}
		if (num < 4)
		{
			parts[num++] = temp;
		}
		if (num != 4)
		{
			continue;
		}
		d[count].doc_id = strToInt(parts[0]);
        d[count].name = parts[1];
        d[count].specialty = parts[2];
        d[count].experience = strToInt(parts[3]);
        count++;
    }
    // Bubble sort: sort doctors in descending order of experience
    for(int i = 0; i < count - 1; i++)
    {
        for(int j = 0; j < count - i - 1; j++)
        {
            if(d[j].experience < d[j+1].experience) 
            {
                Doctor temp = d[j];
                d[j] = d[j+1];
                d[j+1] = temp;
            }
        }
    }
    cout<<endl;
	cout <<left<<setw(25)<< "ID" <<setw(25)<< "Name"<<setw(20) <<"Speciality" << setw(25)<< "Experiance" << endl;
	for(int i = 0; i < count; i++)
    {
        cout <<endl<< left << setw(25) << d[i].doc_id << setw(25) << d[i].name << setw(20) << d[i].specialty << setw(25) << d[i].experience << endl;
    }
    cout<<endl;
    delete[] d;
}

int main()
{
	// Clean and normalize data files on startup
	cleanFile();
	cout<<"========================="<<endl;
	cout<<"HOSPITAL MANAGEMENT SYSTEM"<<endl;
	cout<<"========================="<<endl;
	// Hardcoded employee credentials
	int id=123,enter_id;
	string pass="pass123",enter_pass;
A:	cout<<"Please login as Employee"<<endl;
    cout<<endl;
	cout<<"Enter Employee ID: ";
	cin>>enter_id;
	cout<<endl;
	cout<<"Enter Password: ";
	cin>>enter_pass;
	int enter;
	bool loop=false;
	// Validate login credentials
	if(enter_id==id && enter_pass==pass)
	{
		cout<<endl;
		cout<<"Login Successful!"<<endl;
		cout<<endl;
		cout<<"======== MAIN MENU ======="<<endl;
		cout<<endl;
		// Main menu loop
		while(loop==false)
		{
			cout<<"1. Patient Management"<<endl;
			cout<<"2. Doctor Management"<<endl;
			cout<<"3. Appointments"<<endl;
			cout<<"4. Treatments and Billing"<<endl;
			cout<<"5. Search / Reports"<<endl;
			cout<<"6. Exit"<<endl;
			cout<<endl;
			cout<<"Your Choice: ";
			cin>>enter;
			if(enter==1)
			{
				// Patient Management submenu
				cout<<endl;
				B: cout<<"1. Add Patient"<<endl;
				cout<<"2. Update Patient"<<endl;
				cout<<"3. Delete Patient"<<endl;
				cout<<"4. View All Patients"<<endl;
				cout<<endl;
				cout<<"Your Choice: ";
				cin>>enter;
				if (enter==1)
				{
					addPatient();
					cleanFile();
					continue;
				}
				else if(enter==2)
				{
					updatePatient();
					cleanFile();
					continue;
				}
				else if(enter==3)
				{
					deletePatient();
					cleanFile();
					continue;
				}
				else if(enter==4)
				{
					viewPatients();
					cleanFile();
					continue;
				}
				else
				{
					cout<<endl;
					cout<<"Enter a valid input!";
					cout<<endl;
					goto B;
				}
				
			}
			else if(enter==2)
			{
				// Doctor Management submenu
				cout<<endl;
				C: cout<<"1. Add Doctor"<<endl;
				cout<<"2. Update Doctor"<<endl;
				cout<<"3. Delete Doctor"<<endl;
				cout<<"4. View All Doctors"<<endl;
				cout<<endl;
				cout<<"Your Choice: ";
				cin>>enter;
				if (enter==1)
				{
					addDoctor();
					cleanFile();
					continue;
				}
				else if(enter==2)
				{
					updateDoctor();
					cleanFile();
					continue;
				}
				else if(enter==3)
				{
					deleteDoctor();
					cleanFile();
					continue;
				}
				else if(enter==4)
				{
					viewDoctors();
					cleanFile();
					continue;
				}
				else
				{
					cout<<endl;
					cout<<"Enter a valid input!";
					cout<<endl;
					goto C;
				}
				
			}
			else if(enter==3)
			{
				// Appointments submenu
				cout<<endl;
				D: cout<<"1. Schedule Appoinment"<<endl;
				cout<<"2. Cancel Appointment"<<endl;
				cout<<"3. View all Appointments"<<endl;
				cout<<endl;
				cout<<"Your Choice: ";
				cin>>enter;
				if (enter==1)
				{
					scheduleAppointment();
					cleanFile();
					continue;
				}
				else if(enter==2)
				{
					cancelAppointment();
					cleanFile();
					continue;
				}
				else if(enter==3)
				{
					viewAppointments();
					cleanFile();
					continue;
				}
				else
				{
					cout<<endl;
					cout<<"Enter a valid input!";
					cout<<endl;
					goto D;
				}
			}
			else if(enter==4)
			{
				// Treatments and Billing submenu
				cout<<endl;
				E: cout<<"1. Add Treatment Record for Patient "<<endl;
				cout<<"2. View Treatments "<<endl;
				cout<<"3. Update Payment Status "<<endl;
				cout<<"4. Generate Bill "<<endl;
				cout<<endl;
				cout<<"Your Choice: ";
				cin>>enter;
				if (enter==1)
				{
					addTreatment();
					cleanFile();
					continue;
				}
				else if(enter==2)
				{
					viewTreatments();
					cleanFile();
					continue;
				}
				else if(enter==3)
				{
					updatePayment();
					cleanFile();
					continue;
				}
				else if(enter==4)
				{
					generateBill();
					cleanFile();
					continue;
				}
				else
				{
					cout<<endl;
					cout<<"Enter a valid input!";
					cout<<endl;
					goto E;
				}
			}
			else if(enter==5)
			{
				// Search and Reports submenu
				cout<<endl;
				F: cout<<"1. Search Patients by Patient ID  "<<endl;
				cout<<"2. Search Doctors by Specialty  "<<endl;
				cout<<"3. Sort all doctors by years of experience  "<<endl;
				cout<<endl;
				cout<<"Your Choice: ";
				cin>>enter;
				if (enter==1)
				{
					searchPatientsByPat_ID();
					cleanFile();
					continue;
				}
				else if(enter==2)
				{
					searchDoctorBySpecialty();
					cleanFile();
					continue;
				}
				else if(enter==3)
				{
					sortDoctorsByExperience();
					cleanFile();
					continue;
				}
				else
				{
					cout<<endl;
					cout<<"Enter a valid input!";
					cout<<endl;
					goto F;
				}
			}
			else if(enter==6)
			{
				// Exit the program
				cout<<endl;
				cout<<"Thank you for using the program!";
				break;
			}
			else
			{
				cout<<endl;
				cout<<"Enter a valid input"<<endl;
				cout<<endl;
				continue;
			}
		}
	}
	else
	{
		// Login failed — prompt user to try again
		cout<<endl;
		cout<<"The Entered ID or Password is incorrect, Please try again!"<<endl;
		cout<<endl;
		goto A;
	}
	return 0;
}