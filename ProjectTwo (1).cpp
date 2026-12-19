/*
 * ProjectTwo.cpp
 *
 *  Created on: Dec 12, 2026
 *      Author: kailey Lema-Church
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <climits>
#include <cctype>

using namespace std;

// Default size of hash table
const unsigned int DEFAULT_SIZE = 179;

// Structure to hold course information
struct Course {
	string courseNumber;
	string courseName;
	vector<string> prerequisites;
};

// Function declarations
string trim(string text);
string toUpperCase(string text);
bool loadCourse(string fileName, class HashTable& hashTable);
void printCourse(Course course, class HashTable& hashTable);

class HashTable {

private:
	// Structure to store all courses in the hash table
	struct Node {
		Course course;
		unsigned int key;
		Node* next;

		// Constructor
		Node() {
			key = UINT_MAX;
			next = nullptr;
		}

		// Initialize with a course
		Node(Course aCourse) : Node() {
			course = aCourse;
		}

		// Initialize with a course and key
		Node(Course aCourse, unsigned int aKey) : Node(aCourse) {
			key = aKey;
		}

	};

	vector<Node> nodes;
	unsigned int tableSize = DEFAULT_SIZE;

	// Calculate the hash value
	unsigned int hash(string courseNumber);

public:

	HashTable();
	virtual ~HashTable();

	void Insert(Course course);
	Course Search(string courseNumber);
	vector<Course> GetAllCourses();

};

// Default constructor
HashTable::HashTable() {
	nodes.resize(tableSize);
}

// Destructor
HashTable::~HashTable() {

	// Go through the linked lists and free memory
	for (unsigned int i = 0; i < nodes.size(); ++i) {

		Node* current = nodes[i].next;

		while (current != nullptr) {

			Node* nextNode = current->next;
			delete current;
			current = nextNode;
	    }

	    nodes[i].next = nullptr;
    }

}

// Calculate a hash value using the course number
unsigned int HashTable::hash(string courseNumber) {

	unsigned int hashValue = 0;

	courseNumber = toUpperCase(courseNumber);

	for (unsigned int i = 0; i < courseNumber.length(); ++i) {
		hashValue = (hashValue * 31 +
				static_cast<unsigned char>(courseNumber[i])) % tableSize;

	}

	return hashValue;
}

// Insert a course into hash table
void HashTable::Insert(Course course) {

	course.courseNumber = toUpperCase(course.courseNumber);

	unsigned int key = hash(course.courseNumber);
	Node* oldNode = &(nodes.at(key));

	// Check if bucket is empty
	if (oldNode->key == UINT_MAX) {
		oldNode->key = key;
		oldNode->course = course;
		oldNode->next = nullptr;
	}
	else {

		Node* current = oldNode;

		// Check for an existing course number
		while (current != nullptr) {

			if (current->course.courseNumber == course.courseNumber) {
				current->course = course;
				return;
			}

			if (current->next == nullptr) {
				break;
			}

			current = current->next;
		}

		// Add the course to the linked list
		current->next = new Node(course, key);

	}

}

// Search for a course using its course number
Course HashTable::Search(string courseNumber) {

	Course course;

	courseNumber = toUpperCase(courseNumber);

	unsigned int key = hash(courseNumber);
	Node* current = &(nodes.at(key));

	// Check if the bucket is empty
	if (current->key == UINT_MAX) {
		return course;
	}

	// Check the first course in the bucket
	if (current->course.courseNumber == courseNumber) {
		return current->course;
	}

	current = current->next;

	// Search linked list
	while (current != nullptr) {

		if (current->course.courseNumber == courseNumber) {
			return current->course;
		}

		current = current->next;

	}

    return course;

}

// Return all courses stored in hash table
vector<Course> HashTable::GetAllCourses() {

	vector<Course> courseList;

	for (unsigned int i = 0; i < nodes.size(); ++i) {

		if (nodes[i].key != UINT_MAX) {


			courseList.push_back(nodes[i].course);


			Node* current = nodes[i].next;


			while (current != nullptr) {
				courseList.push_back(current->course);
				current = current->next;

			}
		}
	}

	return courseList;

}

// Remove extra spaces from the beginning and end of text
string trim(string text) {

	size_t first = text.find_first_not_of(" \t\r\n");

	if (first == string::npos) {
		return "";
	}

	size_t last = text.find_last_not_of(" \t\r\n");

	return text.substr(first, last - first + 1);

}

// Convert course numbers to uppercase
string toUpperCase(string text) {

	for (unsigned int i = 0; i < text.length(); ++i) {
		text[i] = static_cast<char>(
				toupper(static_cast<unsigned char>(text[i])));
	}

	return text;

}

// Load course information from CSV file
bool loadCourse(string fileName, HashTable& hashTable) {

	ifstream inputFile(fileName);

	if (!inputFile.is_open()) {
		cout << "Error: Unable to open file " << fileName << endl;
		return false;
	}

	string line;
	int courseCount = 0;

	while (getline(inputFile, line)) {

		if (trim(line).empty()) {
			continue;
		}

		stringstream courseStream(line);
		string field;
		Course course;

		// Read the course number
		if (!getline(courseStream, field, ',')) {
			continue;
		}

		course.courseNumber = toUpperCase(trim(field));

		// Skip header row
		if (course.courseNumber == "COURSE NUMBER" ||
			course.courseNumber == "COURSE_NUMBER") {
			continue;
		}

		// Read course name
		if (!getline(courseStream, field, ',')) {
			cout << "Skipping invalid course record." << endl;
			continue;
		}

		course.courseName = trim(field);

		// Read prerequisite course numbers
		while (getline(courseStream, field, ',')) {

			field = toUpperCase(trim(field));

			if (!field.empty()) {
				course.prerequisites.push_back(field);
			}
		}

		if (course.courseNumber.empty() || course.courseName.empty()) {
			cout << "Skipping invalid course record." << endl;
			continue;
		}

		// Insert course into the hash table
		hashTable.Insert(course);
		courseCount++;
	}

	inputFile.close();

	if (courseCount == 0) {
		cout << "No courses were loaded." << endl;
		return false;
	}

	cout << courseCount << " courses loaded successfully." << endl;

	// Check that prerequisite courses exist
	vector<Course> allCourses = hashTable.GetAllCourses();

	for (unsigned int i = 0; i < allCourses.size(); ++i) {

		for (unsigned int j = 0;
			 j < allCourses[i].prerequisites.size(); ++j) {

			 Course prerequisite =
			     hashTable.Search(allCourses[i].prerequisites[j]);

			 if (prerequisite.courseNumber.empty()) {
			    	cout << "Warning: Prerequisite "
			    		 << allCourses[i].prerequisites[j]
						 << " for " << allCourses[i].courseNumber
						 << " was not found." << endl;
			 }
		}
	}

	return true;
}

// Print one course and its prerequisites
void printCourse(Course course, HashTable& hashTable) {

	cout << course.courseNumber << ": "
		 << course.courseName << endl;

	if (course.prerequisites.empty()) {
		cout << "Prerequisites: None" << endl;

	}
	else {
		cout << "Prerequisites:" << endl;

		for (unsigned int i = 0;
			i < course.prerequisites.size(); ++i) {

			Course prerequisite =
				hashTable.Search(course.prerequisites[i]);

			if (!prerequisite.courseNumber.empty()) {
				cout << " " << prerequisite.courseNumber
					 << ": " << prerequisite.courseName << endl;
			}
			else {
				cout << " " << course.prerequisites[i]
			         << ": Course not found." << endl;

			}
		}
	}
}

// Main
int main() {

	HashTable courseTable;

	string fileName;
	string courseNumber;
	int choice = 0;
	bool dataLoaded = false;

	while (choice != 9) {

		cout << endl;
		cout << "Welcome to the course planner." << endl;
		cout << endl;
		cout << "1. Load Data Structure." << endl;
		cout << "2. Print Course List." << endl;
		cout << "3. Print Course." << endl;
		cout << "9. Exit" << endl;
		cout << "Please choose from above:";

		// Check for invalid menu input and then clear input stream
		if (!(cin >> choice)) {
			cout << "Invalid input. Please enter a menu number:" << endl;
			cin.clear();
			cin.ignore(1000, '\n');
			continue;
		}

		switch (choice) {

		case 1:

			cout << "Enter the course data file name: ";
			cin.ignore(1000, '\n');
			getline(cin, fileName);
			dataLoaded = loadCourse(fileName, courseTable);

			break;

		case 2:
			if (!dataLoaded) {
				cout << "Please load the course data first." << endl;
				break;
			}

			{
				vector<Course> courseList =
						courseTable.GetAllCourses();

				// Sort courses by course number
				sort(courseList.begin(), courseList.end(),
						[](Course a, Course b) {
					        return a.courseNumber < b.courseNumber;
				        });

				cout << endl;
				cout << "Here is a sample schedule:" << endl;
				cout << endl;

				for (unsigned int i = 0;
					i < courseList.size(); ++i) {

					cout << courseList[i].courseNumber
						 << ", " << courseList[i].courseName
						 << endl;
				}
			}

			break;

		case 3:

			if (!dataLoaded) {
				cout << "Please load the course data first." << endl;
			    break;
			}

			cout << "What course would you like to see?";
			cin >> courseNumber;

			courseNumber = toUpperCase(courseNumber);

			{
				Course course = courseTable.Search(courseNumber);

				if (!course.courseNumber.empty()) {
					printCourse(course, courseTable);
				}
				else {
					cout << "Course " << courseNumber
						 << " not found." << endl;

				}
			}

			break;

		case 9:

		    cout << "Thank you for using the course planner!" << endl;
		    break;

		default:

		    cout << choice << " is not a valid option." << endl;
		    break;

		}

	}

	return 0;

}




