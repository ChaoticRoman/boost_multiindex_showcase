#include <boost/multi_index_container.hpp>
#include <boost/multi_index/member.hpp>
#include <boost/multi_index/hashed_index.hpp>

#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using std::cout;
using std::string;
using std::uint64_t;
using std::vector;

// This is the domain element we are going to store
struct Employee {
  uint64_t id;
  string name;
  string position;
};

// Tags to access indices
struct by_id;
struct by_position;

#include <boost/multi_index/identity.hpp>
#include <boost/multi_index/tag.hpp>
using boost::multi_index::indexed_by;
using boost::multi_index::member;
using boost::multi_index::multi_index_container;
using boost::multi_index::hashed_unique;
using boost::multi_index::hashed_non_unique;
using boost::multi_index::tag;

// Container type with three indices:
// - id: hashed_unique (fast find/erase by id)
// - name: hashed_non_unique
// - position: hashed_non_unique (fast lookup of all by position)
using EmployeeSet = multi_index_container<
  Employee,
  indexed_by<
    hashed_unique<
      tag<by_id>,
      member<Employee, uint64_t, &Employee::id>
    >,
    hashed_non_unique<
      tag<by_position>,
      member<Employee, string, &Employee::position>
    >
  >
>;

// Collect all employee ids for a given position
vector<uint64_t> get_ids_by_position(const EmployeeSet& employees, const string& pos) {
  const auto& pos_idx = employees.get<by_position>();
  auto range = pos_idx.equal_range(pos);
  vector<uint64_t> ids;
  for (auto it = range.first; it != range.second; ++it) {
    ids.push_back(it->id);
  }
  return ids;
}

// Remove an employee by id. Returns true if removed.
bool remove_employee_by_id(EmployeeSet& employees, uint64_t id) {
  auto& id_idx = employees.get<by_id>();
  return id_idx.erase(id) > 0;
}

int main() {
  EmployeeSet employees;

  // Insert some demo employees
  employees.insert(Employee{1, "Alice",   "Engineer"});
  employees.insert(Employee{2, "Alice",   "Engineer"}); // same name and position
  employees.insert(Employee{3, "Charlie", "Manager"});
  employees.insert(Employee{4, "Diana",   "Engineer"});
  employees.insert(Employee{5, "Evan",    "HR"});
  employees.insert(Employee{6, "Alice",   "HR"}); // same name, different id/position
  employees.insert(Employee{7, "Frank",   "Manager"});

  cout << "All employees:\n";
  for (const auto &e: employees) {
    cout << e.id << " " <<  e.name << " " << e.position << "\n";
  }

  cout << "\nAll Engineer ids:\n";
  auto engineer_ids = get_ids_by_position(employees, "Engineer");
  for (auto id : engineer_ids) {
    cout << "  " << id << "\n";
  }

  cout << "\nAll Manager ids:\n";
  auto manager_ids = get_ids_by_position(employees, "Manager");
  for (auto id : manager_ids) {
    cout << "  " << id << "\n";
  }

  cout << "\nRemoving employee with id=3 (Charlie)...\n";
  bool removed = remove_employee_by_id(employees, 3);
  cout << "Removed: " << (removed ? "yes" : "no") << "\n";

  cout << "\nAll Manager ids after removal:\n";
  manager_ids = get_ids_by_position(employees, "Manager");
  for (auto id : manager_ids) {
    cout << "  " << id << "\n";
  }

  cout << "All employees:\n";
  for (const auto &e: employees) {
    cout << e.id << " " <<  e.name << " " << e.position << "\n";
  }

  // Try to remove an id that doesn't exist
  cout << "\nRemoving employee with id=999...\n";
  removed = remove_employee_by_id(employees, 999);
  cout << "Removed: " << (removed ? "yes" : "no") << "\n";

  return 0;
}
