=============== task1.cpp ===============
// Task 1 - Section 1
// برنامج ياخد بيانات طالب (الاسم الكامل، ID، الدرجة)
// ويعمل ملف جديد اسمه Student ويكتب فيه البيانات

#include <iostream>
#include <fstream>
#include <string>
using namespace std;
int main() {
    string name; int id; float grade;
    cout << "Enter your full name: ";
    getline(cin, name);
    cout << "Enter your ID: ";
    cin >> id;
    cout << "Enter your grade: ";
    cin >> grade;
    ofstream myfile("Student.txt");
    myfile << "Name: " << name << endl;
    myfile << "ID: " << id << endl;
    myfile << "Grade: " << grade << endl;
    myfile.close();
    cout << "Data saved to Student.txt" << endl;
    return 0;
}

=============== task2.cpp ===============
// Task 2 - Section 2
// يقرا قايمة الفواكه من fruit.txt ويطبعها
// وبعدين يضيف Fresh Fruits في آخر نفس الملف

#include <iostream>
#include <fstream>
#include <string>
using namespace std;
int main() {
    ifstream in("fruit.txt");
    string line;
    while (getline(in, line))
        cout << line << endl;
    in.close();
    ofstream out("fruit.txt", ios::app);
    out << "Fresh Fruits" << endl;
    out.close();
    cout << "Done. Fresh Fruits added." << endl;
    return 0;
}

=============== task3.cpp ===============
// Task 3 - Section 3
// يكتب Hello Everybody في welcome.txt
// وبعدين يبدل body بـ one فتبقى Hello Everyone

#include <iostream>
#include <fstream>
#include <string>
using namespace std;
int main() {
    ofstream out("welcome.txt");
    out << "Hello Everybody";
    out.close();

    ifstream in("welcome.txt");
    string s;
    getline(in, s);
    in.close();

    s.replace(s.find("body"), 4, "one");

    ofstream out2("welcome.txt");
    out2 << s;
    out2.close();

    ifstream show("welcome.txt");
    getline(show, s);
    show.close();
    cout << s << endl;
    return 0;
}

=============== task4.cpp ===============
// Task 4 (Lab 1) - Section 4
// 1- المستخدم يدخل عدد أشخاص وبياناتهم (اسم، سن) وتتحفظ في ملف
// 2- يقرا الملف في vector<berson> ويجيب الأصغر والأكبر سنًا ويحفظهم في ملف نتايج

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;
struct Person { string name; int age; };
int main() {
    int n;
    cout << "How many persons? ";
    cin >> n;
    ofstream f("persons.txt");
    for (int i = 0; i < n; i++) {
        Person p;
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, p.name);
        cout << "Enter age: ";
        cin >> p.age;
        f << p.name << endl << p.age << endl;
    }
    f.close();

    vector<Person> v;
    ifstream in("persons.txt");
    Person p;
    while (getline(in, p.name) && (in >> p.age)) {
        in.ignore();
        v.push_back(p);
    }
    in.close();

    Person younger = v[0], older = v[0];
    for (int i = 1; i < (int)v.size(); i++) {
        if (v[i].age < younger.age) younger = v[i];
        if (v[i].age > older.age) older = v[i];
    }
    ofstream r("results.txt");
    r << "Younger: " << younger.name << " (" << younger.age << ")" << endl;
    r << "Older: " << older.name << " (" << older.age << ")" << endl;
    r.close();
    cout << "Results saved to results.txt" << endl;
    return 0;
}

=============== task5.cpp ===============
// Task 5 (Lab 2) - Section 5
// سجلات طلبة (اسم char[20]، ID، درجة) في students.txt
// يفضل يضيف طول ما المستخدم كاتب y، وكل سجل بينتهي بعلامة $

#include <iostream>
#include <fstream>
using namespace std;
int main() {
    ofstream f("students.txt", ios::app);
    char name[20]; int id; float grade; char more = 'y';
    while (more == 'y' || more == 'Y') {
        cout << "Enter name: ";
        cin.getline(name, 20);
        cout << "Enter ID: ";
        cin >> id;
        cout << "Enter grade: ";
        cin >> grade;
        f << name << ", " << id << ", " << grade << " $" << endl;
        cout << "Add more? (y/n): ";
        cin >> more;
        cin.ignore();
    }
    f.close();
    cout << "Records saved to students.txt" << endl;
    return 0;
}

=============== task6.cpp ===============
// Task 6 (Student Task) - Section 6
// 1- ينشئ grades.txt ويكتب 5 درجات
// 2- يقراهم باللوب الصح  3- يمسح درجة بملف مؤقت
// 4- يبدل الملف الأصلي ويطبع رسالة نجاح/خطأ

#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;
int main() {
    ofstream out("grades.txt");
    out << 10 << endl << 20 << endl << 30 << endl << 40 << endl << 50 << endl;
    out.close();

    ifstream in("grades.txt");
    if (in.fail()) { cout << "Unable to open the file" << endl; return 1; }
    int g;
    cout << "Grades: ";
    while (in >> g) cout << g << " ";
    cout << endl;
    in.close();

    int del;
    cout << "Enter a grade to delete: ";
    cin >> del;

    ifstream src("grades.txt");
    ofstream temp("temp.txt");
    bool found = false;
    while (src >> g) {
        if (g == del && !found) { found = true; continue; }
        temp << g << endl;
    }
    src.close();
    temp.close();

    if (found && remove("grades.txt") == 0 && rename("temp.txt", "grades.txt") == 0)
        cout << "Grade deleted successfully" << endl;
    else
        cout << "Error: grade not found or file problem" << endl;

    ifstream show("grades.txt");
    cout << "Grades after deletion: ";
    while (show >> g) cout << g << " ";
    cout << endl;
    show.close();
    return 0;
}

=============== task7.cpp ===============
// Task 7 - Section 7
// يرتب أسماء الطلبة من names.txt تصاعدي ويطبعهم

#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
using namespace std;
int main() {
    ifstream input("names.txt");
    vector<string> data;
    string line;
    while (getline(input, line))
        data.push_back(line);
    input.close();
    sort(data.begin(), data.end());
    cout << "Names sorted Successfully" << endl;
    for (int i = 0; i < (int)data.size(); i++)
        cout << data[i] << endl;
    return 0;
}

