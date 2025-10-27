#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
using namespace std;

// make a person struct with name and age
struct Person
{
    string name;
    int age;

    // strict weak ordering: sort by age, break ties by name
    bool operator<(const Person& other) const
    {
        if (age != other.age) return age < other.age;
        return name < other.name;
    }
};

// custom comparator to order by name (break ties by age)
struct PersonNameLess
{
    bool operator()(const Person& a, const Person& b) const
    {
        if (a.name != b.name) return a.name < b.name;
        return a.age < b.age;
    }
};

static void printVector(const vector<Person>& v, const string& title)
{
    cout << title << '\n';
    for (const auto& p : v) cout << "  " << p.name << " (" << p.age << ")\n";
    cout << '\n';
}

// make printSet a template so it can accept sets with different comparators
template <typename SetT>
static void printSet(const SetT& s, const string& title)
{
    cout << title << '\n';
    for (const auto& p : s) cout << "  " << p.name << " (" << p.age << ")\n";
    cout << '\n';
}

int main()
{
    // create some Person objects
    Person alice{ "Alice", 30 };
    Person bob{ "Bob", 25 };
    Person charlie{ "Charlie", 20 };
    Person dave{ "David", 25 };
    Person eve{ "Eve", 35 };

    // ===== std::vector: sort by age (default operator<) and by name (custom comparator) =====
    vector<Person> peopleVec = { alice, bob, charlie, dave, eve };

    printVector(peopleVec, "Vector before any sort (in insertion order):");

    // sort by age (operator< is age, then name)
    sort(peopleVec.begin(), peopleVec.end());
    printVector(peopleVec, "Vector sorted by age (operator<):");

    // sort by name using a custom comparator (lambda)
    sort(peopleVec.begin(), peopleVec.end(),
         [](const Person& a, const Person& b) {
             if (a.name != b.name) return a.name < b.name;
             return a.age < b.age;
         });
    printVector(peopleVec, "Vector sorted by name (custom comparator):");

    // ===== std::set with default comparator (by age then name) =====
    set<Person> peopleSetByAge;
    peopleSetByAge.insert(alice);
    peopleSetByAge.insert(bob);
    peopleSetByAge.insert(charlie);
    peopleSetByAge.insert(dave);
    peopleSetByAge.insert(eve);
    printSet(peopleSetByAge, "Set ordered by age (operator<):");

    // ===== std::set with custom comparator (by name) =====
    set<Person, PersonNameLess> peopleSetByName;
    peopleSetByName.insert(alice);
    peopleSetByName.insert(bob);
    peopleSetByName.insert(charlie);
    peopleSetByName.insert(dave);
    peopleSetByName.insert(eve);
    printSet(peopleSetByName, "Set ordered by name (PersonNameLess):");

    return 0;
}