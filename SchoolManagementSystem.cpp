

#include <bits/stdc++.h>
using namespace std;


namespace util {
    int nextId() {
        static int id = 1000;
        return ++id;
    }

    template<typename T>
    T inputValidated(const string &prompt) {
        T value;
        while (true) {
            cout << prompt;
            if (cin >> value) break;
            cout << "Invalid input. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return value;
    }
}


class Person {
protected:
    int id;
    string name;
    int age;

public:
    Person() : id(0), name(""), age(0) {}
    Person(int id, const string &name, int age) : id(id), name(name), age(age) {}
    virtual ~Person() {}

    int getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }

    void setName(const string &n) { name = n; }
    void setAge(int a) { age = a; }

    virtual void display() const = 0; 
    virtual string serialize() const = 0; 
};


class Student : public Person {
private:
    string grade; 
    vector<pair<string,int>> marks; 
    static int studentCount;

public:
    Student(): Person() { id = util::nextId(); studentCount++; }
    Student(const string &name, int age, const string &grade): Person(util::nextId(), name, age), grade(grade) { studentCount++; }
    Student(int id, const string &name, int age, const string &grade): Person(id, name, age), grade(grade) { studentCount++; }

    ~Student() { }

    void addMark(const string &subject, int m) { marks.emplace_back(subject, m); }
    void editMark(size_t idx, int newMark) {
        if (idx < marks.size()) marks[idx].second = newMark;
        else throw runtime_error("Invalid mark index");
    }

    double average() const {
        if (marks.empty()) return 0.0;
        double s = 0; for (auto &p : marks) s += p.second;
        return s / marks.size();
    }

    void display() const override {
        cout << "Student ID: " << id << " | Name: " << name << " | Age: " << age << " | Grade: " << grade << "\n";
        cout << "Marks: \n";
        for (size_t i=0;i<marks.size();++i) cout << "  " << i+1 << ") " << marks[i].first << ": " << marks[i].second << "\n";
        cout << "Average: " << average() << "\n";
    }

    string serialize() const override {
       
        string out = to_string(id) + "|" + name + "|" + to_string(age) + "|" + grade + "|";
        for (size_t i=0;i<marks.size();++i) {
            out += marks[i].first + "," + to_string(marks[i].second);
            if (i+1<marks.size()) out += ";";
        }
        return out;
    }

    static Student deserialize(const string &line) {
        stringstream ss(line);
        string part;
        vector<string> parts;
        while (getline(ss, part, '|')) parts.push_back(part);
        if (parts.size() < 5) throw runtime_error("Bad student record");
        int id = stoi(parts[0]);
        string name = parts[1];
        int age = stoi(parts[2]);
        string grade = parts[3];
        Student s(id, name, age, grade);
        string marksPart = parts[4];
        if (!marksPart.empty()) {
            stringstream ms(marksPart);
            string item;
            while (getline(ms, item, ';')) {
                if (item.empty()) continue;
                auto pos = item.find(',');
                if (pos == string::npos) continue;
                string subj = item.substr(0,pos);
                int m = stoi(item.substr(pos+1));
                s.addMark(subj, m);
            }
        }
        return s;
    }

    
    bool operator<(const Student &other) const { return average() < other.average(); }

    
    friend ostream& operator<<(ostream &os, const Student &s) {
        os << "[S#" << s.id << "] " << s.name << " (" << s.grade << ") Avg:" << s.average();
        return os;
    }

    static int count() { return studentCount; }
};
int Student::studentCount = 0;


class Teacher : public Person {
private:
    string subject;
    double salary;
    static int teacherCount;
public:
    Teacher(): Person() { id = util::nextId(); teacherCount++; }
    Teacher(const string &name, int age, const string &subject, double salary): Person(util::nextId(), name, age), subject(subject), salary(salary) { teacherCount++; }
    Teacher(int id, const string &name, int age, const string &subject, double salary): Person(id, name, age), subject(subject), salary(salary) { teacherCount++; }
    ~Teacher() {}

    void display() const override {
        cout << "Teacher ID: " << id << " | Name: " << name << " | Age: " << age << " | Subject: " << subject << " | Salary: " << salary << "\n";
    }

    string serialize() const override {
        return to_string(id) + "|" + name + "|" + to_string(age) + "|" + subject + "|" + to_string(salary);
    }

    static Teacher deserialize(const string &line) {
        stringstream ss(line);
        string part;
        vector<string> parts;
        while (getline(ss, part, '|')) parts.push_back(part);
        if (parts.size() < 5) throw runtime_error("Bad teacher record");
        int id = stoi(parts[0]);
        string name = parts[1];
        int age = stoi(parts[2]);
        string subject = parts[3];
        double salary = stod(parts[4]);
        return Teacher(id, name, age, subject, salary);
    }

    static int count() { return teacherCount; }
};
int Teacher::teacherCount = 0;


class SchoolSystem {
private:
    vector<Student> students;
    vector<Teacher> teachers;
    string studentsFile = "students.txt";
    string teachersFile = "teachers.txt";

public:
    SchoolSystem() { loadAll(); }

    ~SchoolSystem() { saveAll(); }

    void addStudent() {
        string name; int age; string grade;
        cout << "Enter student name: "; getline(cin, name);
        age = util::inputValidated<int>("Enter age: ");
        cout << "Enter grade (e.g., 10A): "; getline(cin, grade);
        Student s(name, age, grade);
        char ch='y';
        while (true) {
            cout << "Add a mark? (y/n): "; cin >> ch; cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (ch=='y' || ch=='Y') {
                string sub; int m;
                cout << "Subject: "; getline(cin, sub);
                m = util::inputValidated<int>("Marks (0-100): ");
                s.addMark(sub, m);
            } else break;
        }
        students.push_back(move(s));
        cout << "Student added.\n";
       }

    void listStudents() const {
        if (students.empty()) { cout << "No students.\n"; return; }
        for (auto &s : students) s.display();
    }

    void addTeacher() {
        string name; int age; string subject; double salary;
        cout << "Enter teacher name: "; getline(cin, name);
        age = util::inputValidated<int>("Enter age: ");
        cout << "Enter subject: "; getline(cin, subject);
        salary = util::inputValidated<double>("Enter salary: ");
        Teacher t(name, age, subject, salary);
        teachers.push_back(move(t));
        cout << "Teacher added.\n";
    }

    void listTeachers() const {
        if (teachers.empty()) { cout << "No teachers.\n"; return; }
        for (auto &t : teachers) t.display();
    }

   
    template<typename Container>
    int findIndexById(const Container &c, int id) const {
        int idx = 0;
        for (auto &item : c) {
            if (item.getId() == id) return idx;
            ++idx;
        }
        return -1;
    }

    void removeStudent() {
        int id = util::inputValidated<int>("Enter Student ID to remove: ");
        int idx = findIndexById(students, id);
        if (idx==-1) { cout << "Student not found.\n"; return; }
        students.erase(students.begin()+idx);
        cout << "Student removed.\n";
    }

    void removeTeacher() {
        int id = util::inputValidated<int>("Enter Teacher ID to remove: ");
        int idx = findIndexById(teachers, id);
        if (idx==-1) { cout << "Teacher not found.\n"; return; }
        teachers.erase(teachers.begin()+idx);
        cout << "Teacher removed.\n";
    }

    void saveAll() const {
        
        ofstream sf(studentsFile);
        if (!sf) { cerr << "Could not open students file for writing.\n"; }
        else {
            for (auto &s : students) sf << s.serialize() << "\n";
        }
        
        ofstream tf(teachersFile);
        if (!tf) { cerr << "Could not open teachers file for writing.\n"; }
        else {
            for (auto &t : teachers) tf << t.serialize() << "\n";
        }
    }

    void loadAll() {
        
        students.clear(); teachers.clear();
        ifstream sf(studentsFile);
        if (sf) {
            string line;
            while (getline(sf, line)) {
                if (line.empty()) continue;
                try { students.push_back(Student::deserialize(line)); }
                catch (exception &e) { cerr << "Skipping bad student record: " << e.what() << "\n"; }
            }
        }
        
        ifstream tf(teachersFile);
        if (tf) {
            string line;
            while (getline(tf, line)) {
                if (line.empty()) continue;
                try { teachers.push_back(Teacher::deserialize(line)); }
                catch (exception &e) { cerr << "Skipping bad teacher record: " << e.what() << "\n"; }
            }
        }
    }

    void sortStudentsByAverage() {
        sort(students.begin(), students.end(), [](const Student &a, const Student &b){ return a.average() > b.average(); });
        cout << "Students sorted by average (desc).\n";
    }

    void showTopStudents(int n=3) {
        sortStudentsByAverage();
        cout << "Top " << n << " students:\n";
        for (int i=0;i<min((int)students.size(), n);++i) cout << i+1 << ") " << students[i] << "\n";
    }

    void generateSampleData() {
        students.clear(); teachers.clear();
        Student s1("Amit Kumar", 16, "10A"); s1.addMark("Math", 88); s1.addMark("Physics", 79); s1.addMark("Chemistry", 85);
        Student s2("Neha Sharma", 15, "9B"); s2.addMark("Math", 95); s2.addMark("English", 90);
        Student s3("Ravi Patel", 17, "11C"); s3.addMark("Biology", 72); s3.addMark("Chemistry", 68);
        students.push_back(s1); students.push_back(s2); students.push_back(s3);

        teachers.emplace_back("Mr. Verma", 40, "Mathematics", 35000);
        teachers.emplace_back("Ms. Gupta", 32, "Physics", 32000);
        cout << "Sample data generated.\n";
    }

   
    void classReport() const {
        map<string, vector<const Student*>> byGrade;
        for (auto &s : students) byGrade[s.serialize().substr(0,0)]; 
        for (auto &s : students) {
            string ser = s.serialize();
            
            stringstream ss(ser);
            string p; vector<string> parts;
            while (getline(ss,p,'|')) parts.push_back(p);
            string grade = (parts.size()>3)?parts[3]:"Unknown";
            byGrade[grade].push_back(&s);
        }

        cout << "Class Report:\n";
        for (auto &entry : byGrade) {
            cout << "Grade: " << entry.first << " | Students: " << entry.second.size() << "\n";
            double totalAvg=0; for (auto *sp : entry.second) totalAvg += sp->average();
            cout << "  Average for grade: " << (entry.second.empty()?0: totalAvg / entry.second.size()) << "\n";
        }
    }

        void menu() {
        while (true) {
            cout << "\n=== School Management System ===\n";
            cout << "1) Add Student\n"
                 << "2) List Students\n"
                 << "3) Remove Student\n"
                 << "4) Add Teacher\n"
                 << "5) List Teachers\n"
                 << "6) Remove Teacher\n"
                 << "7) Show Top Students\n"
                 << "8) Generate Sample Data\n"
                 << "9) Save & Exit\n"
                 << "10) Class Report\n"
                 << "11) Sort Students by Average\n"
                 << "0) Exit without saving\n";

            int choice = util::inputValidated<int>("Choose option: ");
            try {
                switch (choice) {
                    case 1: addStudent(); break;
                    case 2: listStudents(); break;
                    case 3: removeStudent(); break;
                    case 4: addTeacher(); break;
                    case 5: listTeachers(); break;
                    case 6: removeTeacher(); break;
                    case 7: showTopStudents(); break;
                    case 8: generateSampleData(); break;
                    case 9: saveAll(); cout << "Saved. Exiting...\n"; return;
                    case 10: classReport(); break;
                    case 11: sortStudentsByAverage(); break;
                    case 0: cout << "Exiting without saving...\n"; return;
                    default: cout << "Invalid option.\n";
                }
            } catch (exception &e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
    }
};  
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Welcome to the School Management System (Single-file C++).\n";
    cout << "This program demonstrates core OOPs concepts and file handling.\n";

    SchoolSystem system;
    system.menu();

    return 0;
}



