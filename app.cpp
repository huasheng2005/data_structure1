#define _CRT_SECURE_NO_WARNINGS 
#include	<iostream>
#include 	<fstream>
#include	<string>
#include	<cstdlib>
#include	"List.h"
#include	"Student.h"
#include    <iomanip>
#include    <cctype>
using namespace std;


bool CreateStuList(const char*, List*);
bool DeleteStudent(List*, char*);
bool PrintList(List, int);
bool InsertExamResult(const char*, List*);
bool PrintStatistic(List);
bool FilterStudent(List, List*, char*, int, int);
bool UpdateIDandPhone(List*);
bool FindPotentialFirstClass(List, List*, char*);
int menu();


int main() {

	List studentList;// for store all student
	const char* filename = "student.txt";
	char id[12];
	int source = 0;
	bool a = true;

	const char* filename1 = "exam.txt";
	//function filter:
	List studentlist1;//for store student that is/are searched by bool FilterStudent(List, List*, char*, int, int);
	char course[3];
	int year, totalcredit;

	List potentiallist;// for store student that is potential first class
	char searchcources[3];

	int choice = 0;

	do {
		choice = menu();//choice the function

		if (choice == 1) {
			if (CreateStuList(filename, &studentList)) {
				cout << "*Successfully loaded student list.*" << endl;
				//Wait user to press Enter
				cout << endl;
				cout << "Press Enter to return to the menu...";
				cin.ignore();
				cin.get();
				system("cls");//clean output
			}
			else {
				cout << "*Failed to load student list.*" << endl;
				//Wait user to press Enter
				cout << endl;
				cout << "Press Enter to return to the menu...";
				cin.ignore();
				cin.get();
				system("cls");
			}
		}

		else if (choice == 2) {
			DeleteStudent(&studentList, id);
			//Wait user to press Enter
			cout << endl;
			cout << "Press Enter to return to the menu...";
			cin.ignore();
			cin.get();
			system("cls");
		}
		else if (choice == 3) {
			cout << "1: Display to the screen" << endl;
			cout << "2: Write into to a file" << endl;
			do {
				cout << "Choose print source (1 or 2): ";
				cin >> source;
				cout << endl;
				if (source == 1 || source == 2) { //make sure user only key in 1 or 2
					break;
				}
				cout << "Must to key in 1 or 2!!!" << endl;
				cout << endl;
			} while (a);
			system("cls");
			PrintList(studentList, source);

			//Wait user to press Enter
			cout << endl;
			cout << "Press Enter to return to the menu...";
			cin.ignore();
			cin.get();
			system("cls");

		}
		else if (choice == 4) {
			InsertExamResult(filename1, &studentList);

			if (InsertExamResult(filename, &studentList)) {
				cout << "*Successfully loaded Exam.*" << endl;
				//Wait user to press Enter
				cout << endl;
				cout << "Press Enter to return to the menu...";
				cin.ignore();
				cin.get();
				system("cls");
			}
			else {
				cout << "*Failed to load data from exam.txt .*" << endl;

			}
			//Wait user to press Enter

		}
		else if (choice == 5) {
			PrintStatistic(studentList);
			//Wait user to press Enter
			cout << endl;
			cout << "Press Enter to return to the menu...";
			cin.ignore();
			cin.get();
			system("cls");
		}
		else if (choice == 6) {
			cout << "Please key in information: " << endl;
			cout << "Student course(CS, IA, IB, CT, CN): ";
			cin >> course;
			if (islower(course[0]) || islower(course[1])) {//convert from lower character to upper character
				course[0] = toupper(course[0]);
				course[1] = toupper(course[1]);
			}
			cout << "Student's year: ";
			cin >> year;
			cout << "Student's Total credit: ";
			cin >> totalcredit;
			system("cls"); // clean the cmd interface first
			FilterStudent(studentList, &studentlist1, course, year, totalcredit);
			if (PrintList(studentlist1, 1)) {
				cout << "**This is filtered list** " << endl;
			}//source is 1 mean that only use cout instead of save file
			for (int i = studentlist1.size(); i >= 1; i--) {//clear studentlist1
				studentlist1.remove(i);
			}
			// PrintList(studentlist1, 1);
			//Wait user to press Enter
			cout << endl;
			cout << "Press Enter to return to the menu...";
			cin.ignore();
			cin.get();
			system("cls");
		}
		else if (choice == 7) {
			system("cls");
			UpdateIDandPhone(&studentList);
			PrintList(studentList, source);
			//Wait user to press Enter
			cout << "**This is after updated list** " << endl;
			cout << endl;
			cout << "Press Enter to return to the menu...";
			cin.ignore();
			cin.get();
			system("cls");
		}
		else if (choice == 8) {
			int p = 1;
			cout << "Please course that you want to get potential first class (CS, IA, IB, CT, CN): ";
			cin >> searchcources;
			if (islower(searchcources[0]) || islower(searchcources[1])) {//convert from lower character to upper character
				searchcources[0] = toupper(searchcources[0]);
				searchcources[1] = toupper(searchcources[1]);
			}
			cout << endl;
			system("cls");
			if (FindPotentialFirstClass(studentList, &potentiallist, searchcources)) {
				PrintList(potentiallist, 1);
			}
			for (int i = potentiallist.size(); i >= 1; i--) {//clear potentiallist
				potentiallist.remove(i);
			} 
			cout << "Press Enter to return to the menu...";
			cin.ignore();
			cin.get();
			system("cls");
		}
		else if (choice == 9) {
			cout << "Exit the prgram." << endl;
		}
		else {
			cout << "Invalid option. Try again." << endl;
		}

	} while (choice != 9);
	system("pause");
	return 0;
}


//question 1
bool CreateStuList(const char* filename, List* list) {
	ifstream infile(filename);
	if (!infile) {
		cout << "Cannot open file " << filename << endl;
		return false;
	}
	string s;
	Student temp;
	bool reading = true;
	int count;

	while (!infile.eof()) {
		//read the student information form student.txt
		infile.ignore(13); //skip 13 word before the data that we want to read 
		infile >> temp.id;
		infile.ignore(8);
		infile.getline(temp.name, 30);
		infile.ignore(9);
		infile >> temp.course;
		infile.ignore(15);
		infile >> temp.phone_no;
		getline(infile, s);//skip the line

		//duplicate check
		Node* cur = list->head;
		for (int i = 0; i < list->size(); i++) {
			if (cur->item.compareID(temp) == true) {//compareID to cheak the repeat student
				cout << "The student is in the list." << endl;
				reading = false;//avoiding the repeat student insert in the list
				break;
			}
			cur = cur->next;
		}
		if (reading == true) {
			count = list->size();//insert student information in the list
			count++;
			list->insert(count, temp);
		}

	}

	infile.close();
	cout << endl;
}

//question 2
bool DeleteStudent(List* list, char* id) {

	Student temp1;
	Student temp;
	int location = 0;
	bool f = false; //find person
	cout << "Student ID list" << endl;
	cout << endl;
	for(int i = 1; i <= list->size(); i++){//list all student's id
		list->get(i, temp);
		cout << temp.id << endl;
	}
	cout << "Enter the student ID that you want to delete: ";
	cin >> temp1.id;
	
	for (int i = 1; i <= list->size(); i++) {
		list->get(i, temp);
		if (temp.compareID(temp1) == true) {//use compareID to find the student we want to delete
			f = true;//valid the student is found or not
			++location;
			break;
		}
		++location;//find the student's location
	}

	if (f == true) {   // if find the student
		list->remove(location);
		cout << "Successfully remove the student information from the list" << endl;

		return true;
	}
	else { //if not fint the student
		cout << "List didn't exist the student's information." << endl;
		return false;
	}
}
//question 4
bool InsertExamResult(const char* filename1, List* list) {
	ifstream infile;
	Student temp;
	Exam Examtemp;
	Subject Subjecttemp;

	infile.open(filename1);
	if (!infile) {
		cout << "Error open file " << filename1 << endl;
		return false;
	}

	while (infile >> temp.id >> Examtemp.trimester >> Examtemp.year >> Examtemp.numOfSubjects) {//read information from exam.txt

		for (int i = 0; i < Examtemp.numOfSubjects; i++) {
			infile >> Subjecttemp.subject_code;
			infile >> Subjecttemp.subject_name;
			infile >> Subjecttemp.credit_hours;
			infile >> Subjecttemp.marks;
			Examtemp.sub[i] = Subjecttemp;
		}
		Node* cur = list->head;
		Student* stuPtr;//track each student in the list
		for (int i = 0; i < list->size(); i++) {
			stuPtr = &cur->item;
			if (cur->item.compareID(temp) == true) {
				Examtemp.calculateGPA();
				stuPtr->exam[stuPtr->exam_cnt] = Examtemp;//insert exam information
				stuPtr->exam_cnt++;//calculate trimester
				stuPtr->calculateCurrentCGPA();
			}
			cur = cur->next;
		}

	}

	infile.close();
	return true;
}
//question 3
bool PrintList(List list, int sourse) {
	if (list.empty()) {
		cout << "List is empty!" << endl;
		return false;
	}
	ostream* out;// for exchange between cout and outfile
	ofstream outfile;

	if (sourse == 2) {
		outfile.open("student_resulf.txt");
		if (!outfile) {
			cout << "Cannot open output file." << endl;
			return false;
		}
		out = &outfile;//sourse equal to 2 is meaning write file
	}
	else
		out = &cout;//sourse equal to 1 is meaning cout

	Student temp;
	for (int i = 1; i <= list.size(); i++) {
		list.get(i, temp);// save list[i] in the temp for print the information
		if (strlen(temp.id) == 0) {// if temp.id is empty, stop to output
			break;
		}
		*out << "******************************************************STUDENT " << i << "******************************************************" << endl;
		temp.print(*out); // print student inforamtion
		*out << "--------------------------------------------------PAST EXAM RESULT:-------------------------------------------------- " << endl;
		if (temp.exam_cnt == 0) {
			*out << "THIS STUDENT HAVEN'T TAKEN ANY EXAM YET" << endl;
		}
		for (int j = 0; j < temp.exam_cnt; j++) {//print each semester
			temp.exam[j].print(*out); // print exam information
		}

	}
	if (sourse == 2) {
		outfile.close();
		cout << "Output written to student_result.txt" << endl;
	}
	return true;
}

//question 5
bool PrintStatistic(List list) {
	Student temp;
	int cs = 0, ia = 0, ib = 0, cn = 0, ct = 0;//for store statistic information
	double cgpa = 0;
	int semester = 0;
	int subject = 0;
	int credits = 0;
	if (list.empty()) {
		cout << "List is empty!!" << endl;
		return false;
	}
	for (int i = 1; i <= list.size(); i++) {
		list.get(i, temp);
		if (strlen(temp.id) == 0) {
			break;
		}
		if (strcmp(temp.course, "CS") == 0) {//collect each course's student total number
			++cs;
		}
		if (strcmp(temp.course, "IA") == 0) {
			++ia;
		}
		if (strcmp(temp.course, "IB") == 0) {
			++ib;
		}
		if (strcmp(temp.course, "CN") == 0) {
			++cn;
		}
		if (strcmp(temp.course, "CT") == 0) {
			++ct;
		}
		cgpa += temp.current_cgpa;//collect total cgpa
		semester += temp.exam_cnt;//collect total semesters
		for (int i = 0; i < temp.exam_cnt; i++) {// collect total subjects taken by student
			subject += temp.exam[i].numOfSubjects;
		}
		credits += temp.totalCreditsEarned;//collect total credits student earn
	}
	cout << "Total Student:" << list.size() - 1 << endl;// display the statictis information
	cout << "	CS Students - " << cs << endl;
	cout << "	IA Students - " << ia << endl;
	cout << "	IB Students - " << ib << endl;
	cout << "	CN Students - " << cn << endl;
	cout << "	CT Students - " << ct << endl;
	cout << " " << endl;
	cout << "Average CGPA:" << cgpa / (list.size() - 1)  << endl;//get Average CGPA
	cout << "Average Subjects Taken Per Semester:" << fixed << setprecision(2) << static_cast<double>(subject) / semester  << endl;//get Average Subjects Taken Per Semester
	cout << "Average Credits Earned Per Semester:" << fixed << setprecision(2) << static_cast<double>(credits) / semester  << endl;//get Average Credits Earned Per Semester
	cout << endl;
	return true;
}
//question 6
bool FilterStudent(List list1, List* list2, char* course, int year, int totalcredit) {
	if (list1.empty()) {
		cout << "List is empty!!!" << endl;
		return false;
	}
	int count = 1;
	int id;
	Student temp;
	for (int i = 1; i <= list1.size(); i++) {
		list1.get(i, temp);
		if (strlen(temp.id) == 0) {//avoiding default information(new item)
			break;
		}
		id = 2000 + ((temp.id[0] - '0') * 10) + (temp.id[1] - '0');//read the first 2 digit of id to get the year //(temp.id[0] - '0') is change char to int
		if (strcmp(temp.course, course) == 0 && id == year && temp.totalCreditsEarned >= totalcredit) {//if meet the requirements, insert to list2
			list2->insert(count, temp);
			count++;
		}
	}
	return true;
}

//question 7
bool UpdateIDandPhone(List* list) {
	if (list->empty()) {
		cout << "List is empty!!" << endl;
		return false;
	}
	for (int i = 1; i <= list->size(); i++) {
		Student temp;
		list->get(i, temp);
		char newId[20];//for store updated id
		if (strcmp(temp.course, "CS") == 0) {
			strcpy(newId, "BCS");
			strcat(newId, temp.id);//add BCS before original id
			strcpy(temp.id, newId);//renew the updated id in temp.id
		}
		if (strcmp(temp.course, "IA") == 0) {
			strcpy(newId, "BIA");
			strcat(newId, temp.id);
			strcpy(temp.id, newId);
		}
		if (strcmp(temp.course, "IB") == 0) {
			strcpy(newId, "BIB");
			strcat(newId, temp.id);
			strcpy(temp.id, newId);
		}
		if (strcmp(temp.course, "CN") == 0) {
			strcpy(newId, "BCN");
			strcat(newId, temp.id);
			strcpy(temp.id, newId);
		}
		if (strcmp(temp.course, "CT") == 0) {
			strcpy(newId, "BCT");
			strcat(newId, temp.id);
			strcpy(temp.id, newId);
		}
		char updated[20];
		if ((temp.phone_no[0] - '0') % 2 == 1) {//(temp.phone_no[0] - '0') is changing the char to int //Check first digit of temp.phone is odd or even number.
			strcpy(updated, "01");//odd number 
		}
		else {
			strcpy(updated, "02");//even number
		}
		int k = strlen(updated);
		for (int j = 0; temp.phone_no[j] != '\0'; ++j) {//store digit in the updated
			if (isdigit(temp.phone_no[j])) {
				updated[k++] = temp.phone_no[j];// Only keep digits
			}
			updated[9] = '\0';//Avoiding undefined memory accesses on output and ensuring the phone number is max 9 chars
		}
		strcpy(temp.phone_no, updated);//updated new phoneNo
		list->set(i, temp);
	}
	return true;
}

//question 8
bool FindPotentialFirstClass(List list1, List* list2, char* course) {
	if (list1.empty()) {
		cout << "List is empty!!" << endl;
		return false;
	}
	Student temp;
	int count = 1;//count the number of student int the list2

	for (int i = 1; i <= list1.size(); i++) {
		list1.get(i, temp);
		int gpa1 = 0;//count the semester of GPA more than and equal to 3.75
		int credit = 0;
		int gpaless = 0;//count the semester of GPA less than 3.5
		if (strcmp(temp.course, course) == 0) {
			if ((temp.exam_cnt) >= 3) {
				for (int i = 0; i < temp.exam_cnt; i++) {
					//check each sem is more than and equal to cga 3.75 
					if (temp.exam[i].calculateGPA() >= 3.75) {
						gpaless++;
					}
					//check each sem is less than cga 3.5 
					if (temp.exam[i].calculateGPA() < 3.5) {
						gpa1++;
					}
				}
			}
			if (temp.totalCreditsEarned >= 12 && gpa1 >= 3 && gpaless == 0) {//if meet the requirements, insert to list2
				list2->insert(count, temp);
				++count;
			}
		}
	}
	if (list2->empty()) {// if not any student meet the requirements
		cout << "There is no student in " << course << " that has potential to get first class" << endl;
		return false;
	}
	return true;
}


//question 9
int menu() {
	int select = 0;
	do {
		cout << "**********************************************************************************" << endl;
		cout << "\t Welcome To Management of Student Information System" << endl;
		cout << "**********************************************************************************" << endl;
		cout << "Please select a function:" << endl;
		cout << "1.Create student list \n2.Delete Student \n3.Print student list \n4.Insert exam result \n5.Print Exam Statistic \n6.Filter Student \n7.Update Student's ID and Phone \n8.Find Potential First Class Student \n9.Exit." << endl;
		cout << "\nChoose:";
		cin >> select;
		cout << endl;
		if (select == 1)
			return 1;
		if (select == 2)
			return 2;
		if (select == 3)
			return 3;
		if (select == 4)
			return 4;
		if (select == 5)
			return 5;
		if (select == 6)
			return 6;
		if (select == 7)
			return 7;
		if (select == 8)
			return 8;
		if (select == 9)
			return 9;
		cout << "Only 1 - 9!!" << endl;
		cout << endl;
	} while (select != 9);//only key in 1-9
	return 0;
}

